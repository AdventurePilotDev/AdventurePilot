import CTrt
import Foundation
import JetlinkKit
import JetlinkServer

#if canImport(Android)
  import Android
#endif

/// A TensorRT plan, loaded: the Swift form of the Python server's
/// trt/engine.py.
///
/// Device buffers, page-locked host buffers and the stream are made at load,
/// so a frame never allocates: the 50 ms budget is broken by the tail, not
/// the mean. The host stages straight into the pinned buffers `hostInput`
/// hands out, and each frame is replayed as a CUDA graph captured at warm-up
/// (H2D, enqueueV3, D2H), which saves the per-launch CPU work and most of its
/// jitter.
///
/// A stateful graph's queues never leave the GPU: `loopState` drops them
/// from the per-frame copies and adds a device copy of each next_state_
/// output onto its state_ input, inside the graph. That copy is 12 MB, so the
/// graph also records when the outputs are home, and `run()` returns then:
/// 0.3 ms of the reply on an Orin.
///
/// A split plan (`TrtPlan.writeSplit`, built with JETLINK_TRT_SPLIT=1) is two
/// engines: the vision trunk, which reads only the frame, and the policy,
/// which reads the trunk's output and everything else. `runAhead()` launches
/// the trunk the moment the frame is staged, without waiting for it, and
/// `run()` then launches only the policy behind it on the same stream: a
/// comma that sends its frame ahead of the request (FRAME_PART) has the trunk
/// under way while it still waits for camerad. Without `runAhead()`, `run()`
/// launches both and the model runs as one. The frame queue's state copy
/// stays with the policy half, so a trunk run on a frame that is then
/// replaced has changed nothing, and runs again.
///
/// No deinit-driven close: whoever swaps an engine out closes it.
public final class TrtEngine: EngineCore, @unchecked Sendable {
  public let trt: TensorRT
  /// The plan, or the policy half of a split one.
  private let parts: Parts
  /// The vision trunk of a split plan.
  private let vision: Parts?
  /// Every tensor's device buffer, of either half.
  private let device: [String: jl_trt_dptr]
  private var visionGraph: OpaquePointer?
  /// The trunk is launched for the frame as staged (`runAhead`).
  private var aheadRan = false
  /// A trunk launched ahead that no run has waited for yet.
  private var aheadPending = false
  private var graph: OpaquePointer?
  /// Recorded inside the graph once the outputs are home; set only when a
  /// looped state's copy follows it.
  private var replyEvent: OpaquePointer?
  private var zeroState = false
  private var copies: Copies?
  private(set) var timing: GPUTiming?
  private let faultAfter: Int?
  /// Inputs TensorRT reads where the host staged them, with no copy to the
  /// device: page-locked host memory is at the same address for the device
  /// (unified addressing), and on a Jetson it is the same memory.
  /// JETLINK_TRT_MAP_FRAME=1 maps the stateful frame input. An experiment.
  private var mapped: Set<String> = []
  private var warmed = false
  private var served = 0
  private let log = ServerLog(category: "trt")

  public var graphCaptured: Bool { graph != nil }

  public override var notes: String {
    "cuda graph \(graph != nil ? "on" : "off")" + (vision != nil ? ", vision trunk runs ahead" : "") + (timing != nil ? ", cuda-event timing on" : "")
  }

  /// Whether this plan is split, and its trunk can run ahead of a request.
  public var isSplit: Bool { vision != nil }

  /// `gpuTiming` puts a pair of timing events around every launch, off the
  /// reply's path, and logs their spread every 1,200 frames, and what is left
  /// at `flushTiming` and `close`. `faultAfter` is TrtBackend's H6 fault hook.
  public init(plan: URL, trt: TensorRT, gpuTiming: Bool = false, faultAfter: Int? = nil) throws {
    let (parts, vision) = try TrtPlan.load(plan, trt)
    self.trt = trt
    self.parts = parts
    self.vision = vision
    self.faultAfter = faultAfter
    // what the trunk hands the policy stays on the device: neither an input
    // nor an output of the model
    let handed = Set(vision?.outputs.keys.filter { parts.inputs[$0] != nil } ?? [])
    var inputs = parts.inputs.filter { !handed.contains($0.key) }
    var outputs = parts.outputs
    var device = parts.device
    if let vision {
      inputs.merge(vision.inputs) { _, trunk in trunk }
      outputs.merge(vision.outputs.filter { !handed.contains($0.key) }) { policy, _ in policy }
      device.merge(vision.device) { _, trunk in trunk }
    }
    self.device = device
    do {
      try super.init(inputs: inputs, outputs: outputs, allocator: trt.pinned)
    } catch {
      parts.release(trt)
      vision?.release(trt)
      throw error
    }
    do {
      for (name, address) in parts.device {
        try trt.check { jl_trt_context_set_address(parts.context, name, address, $0, $1) }
      }
      for name in handed {
        // the policy reads a handed tensor where the trunk wrote it
        try trt.check { jl_trt_context_set_address(parts.context, name, device[name]!, $0, $1) }
      }
      if let vision {
        for (name, address) in vision.device {
          try trt.check { jl_trt_context_set_address(vision.context, name, address, $0, $1) }
        }
        log.info("a split plan: the vision trunk hands \(handed.sorted().joined(separator: ", ")) to the policy")
      }
      if gpuTiming {
        timing = try GPUTiming(trt)
      }
      let frame = ModelConstants.statefulFrame
      if ProcessInfo.processInfo.environment["JETLINK_TRT_MAP_FRAME"] == "1", let host = buffer(frame, parity: 0),
        let reader = vision?.inputs[frame] != nil ? vision : (parts.inputs[frame] != nil ? parts : nil)
      {
        try trt.check { jl_trt_context_set_address(reader.context, frame, jl_trt_dptr(UInt(bitPattern: host)), $0, $1) }
        mapped.insert(frame)
        log.info("\(frame) is read where the host stages it, with no copy to the device")
      }
    } catch {
      close()
      throw error
    }
  }

  /// Takes each pair onto the device; a pair that differs in size or type
  /// cannot loop. Only before the graph is captured, since it changes what
  /// the graph does.
  public override func bindLoop(_ pairs: [(input: String, output: String)]) throws {
    guard graph == nil else { throw TrtError("loopState after the cuda graph was captured") }
    for pair in pairs {
      guard let a = inputs[pair.input], let b = outputs[pair.output], a.byteCount == b.byteCount, a.type == b.type else {
        throw TrtError("state \(pair.input) cannot loop from \(pair.output): sizes or types differ")
      }
    }
    // never copied again: 24 MB of page-locked memory on a board that
    // shares it with the GPU
    releaseHostBuffers(pairs.flatMap { [$0.input, $0.output] })
    copies = nil
  }

  /// Zero the looped state before the next run: empty queues.
  public override func stateDidReset() {
    zeroState = true
  }

  public override func flushTiming() {
    timing?.flush(trt, log: log)
  }

  /// One plain run so lazy CUDA state is paid for, then the graph, then one
  /// replay, so the steady state is never the first thing a frame does.
  public override func warm() throws -> String {
    try run()
    let captured = try capture()
    if captured {
      try run()
    }
    warmed = true
    return captured ? "cuda graph captured" : "cuda graph unavailable, enqueueing per frame"
  }

  public override func execute() throws {
    if let faultAfter, warmed {
      // H6: a sticky error after the first faultAfter frames, for the D15 exit
      guard served < faultAfter else {
        throw TrtError(code: Int32(JL_TRT_CUDA_STICKY), "CUDA_ERROR_ILLEGAL_ADDRESS: injected by JETLINK_FAULT_CUDA_AFTER=\(faultAfter)")
      }
      served += 1
    }
    let copies = currentCopies()
    let h = trt.handle
    let stream = parts.stream
    if zeroState {
      // outside the graph, ahead of it on the same stream; a trunk that ran
      // ahead read the state as it was, so it runs again behind this
      for zero in copies.zero {
        try trt.check { jl_trt_memset(h, zero.device, 0, zero.bytes, stream, $0, $1) }
      }
      zeroState = false
      aheadRan = false
    }
    // The warm-up's runs pay for lazy CUDA state and the capture, so the
    // timing starts after them.
    let timing = warmed ? self.timing : nil
    try timing?.begin(trt, stream: stream, log: log)
    if vision != nil, !aheadRan {
      try launchVision(copies)
    }
    aheadRan = false
    if let graph {
      try trt.check { jl_trt_graph_launch(h, graph, stream, $0, $1) }
    } else {
      try enqueue(copies, reply: nil)
    }
    try timing?.end(trt, stream: stream)
    // behind this run on the stream, so waited for with it
    aheadPending = false
    if let replyEvent {
      try trt.check { jl_trt_event_sync(h, replyEvent, $0, $1) }
    } else {
      try trt.check { jl_trt_stream_sync(h, stream, $0, $1) }
    }
  }

  /// The trunk, launched for the frame as staged and not waited for. Nothing
  /// before the warm-up (its runs capture the graphs), with a reset pending
  /// (the run zeroes the state first), or for a plan in one piece.
  @discardableResult
  public override func runAhead() throws -> Bool {
    guard vision != nil, warmed, !aheadRan, !zeroState, !isClosed else { return false }
    if aheadPending {
      // A trunk launched for a frame that was then staged again, with no
      // request between: wait for it, so frames that keep arriving without
      // requests queue one trunk on the GPU and not one each.
      try trt.check { jl_trt_stream_sync(trt.handle, parts.stream, $0, $1) }
    }
    try launchVision(currentCopies())
    aheadRan = true
    aheadPending = true
    return true
  }

  public override func invalidateAhead() {
    aheadRan = false
  }

  private func launchVision(_ copies: Copies) throws(TrtError) {
    if let visionGraph {
      try trt.check { jl_trt_graph_launch(trt.handle, visionGraph, parts.stream, $0, $1) }
    } else {
      try enqueueVision(copies)
    }
  }

  /// Sync the stream (the last frame's state copy may still be running into
  /// these buffers), let the events go, free the pinned buffers while the
  /// handle is alive, then the device's and the rest, a context before its
  /// engine.
  public override func close() {
    guard !isClosed else { return }
    let h = trt.handle
    _ = jl_trt_stream_sync(h, parts.stream, nil, 0)
    if let replyEvent {
      jl_trt_event_destroy(h, replyEvent)
      self.replyEvent = nil
    }
    timing?.flush(trt, log: log)
    timing?.destroy(trt)
    timing = nil
    super.close()
    if let graph {
      jl_trt_graph_exec_destroy(h, graph)
      self.graph = nil
    }
    if let visionGraph {
      jl_trt_graph_exec_destroy(h, visionGraph)
      self.visionGraph = nil
    }
    vision?.release(trt)
    parts.release(trt)
  }

  // MARK: the frame's work

  /// Every frame's copies, resolved once rather than looked up by name.
  private struct Copies {
    var h2d: [(device: jl_trt_dptr, host: UnsafeMutableRawPointer, bytes: Int)] = []
    /// The host inputs the vision trunk of a split plan reads: the frame.
    var h2dVision: [(device: jl_trt_dptr, host: UnsafeMutableRawPointer, bytes: Int)] = []
    var d2h: [(host: UnsafeMutableRawPointer, device: jl_trt_dptr, bytes: Int)] = []
    /// next_state_ onto state_: a copy rather than swapping addresses, which
    /// the captured graph has baked in.
    var d2d: [(state: jl_trt_dptr, next: jl_trt_dptr, bytes: Int)] = []
    var zero: [(device: jl_trt_dptr, bytes: Int)] = []
  }

  private func currentCopies() -> Copies {
    if let copies { return copies }
    var made = Copies()
    for name in hostInputs where !mapped.contains(name) {
      let copy = (device[name]!, buffer(name, parity: 0)!, inputs[name]!.byteCount)
      if vision?.inputs[name] != nil {
        made.h2dVision.append(copy)
      } else {
        made.h2d.append(copy)
      }
    }
    for name in hostOutputs {
      made.d2h.append((buffer(name, parity: 0)!, device[name]!, outputs[name]!.byteCount))
    }
    for pair in looped {
      let bytes = inputs[pair.input]!.byteCount
      made.d2d.append((device[pair.input]!, device[pair.output]!, bytes))
      made.zero.append((device[pair.input]!, bytes))
    }
    copies = made
    return made
  }

  /// The trunk of a split plan: H2D the frame, run. Its queue's state copy
  /// waits for the policy half (`enqueue`), so running it again is harmless.
  private func enqueueVision(_ copies: Copies) throws(TrtError) {
    guard let vision else { return }
    let h = trt.handle
    let stream = parts.stream
    for copy in copies.h2dVision {
      try trt.check { jl_trt_copy_h2d(h, copy.device, copy.host, copy.bytes, stream, $0, $1) }
    }
    try trt.check { jl_trt_context_enqueue(vision.context, stream, $0, $1) }
  }

  /// H2D the host's inputs, run, D2H the host's outputs, mark the reply,
  /// then advance the looped state. For a split plan this is the policy
  /// half, behind `enqueueVision` on the stream.
  private func enqueue(_ copies: Copies, reply: OpaquePointer?) throws(TrtError) {
    let h = trt.handle
    let stream = parts.stream
    for copy in copies.h2d {
      try trt.check { jl_trt_copy_h2d(h, copy.device, copy.host, copy.bytes, stream, $0, $1) }
    }
    try trt.check { jl_trt_context_enqueue(parts.context, stream, $0, $1) }
    for copy in copies.d2h {
      try trt.check { jl_trt_copy_d2h(h, copy.host, copy.device, copy.bytes, stream, $0, $1) }
    }
    if let reply {
      // the outputs are home: run() may return while the state copy runs.
      // The next frame queues behind it, and nothing it touches on the host
      // is read by the copy.
      try trt.check { jl_trt_event_record(h, reply, stream, UInt32(JL_TRT_RECORD_EXTERNAL), $0, $1) }
    }
    for copy in copies.d2d {
      try trt.check { jl_trt_copy_d2d(h, copy.state, copy.next, copy.bytes, stream, $0, $1) }
    }
  }

  /// The frame's work as a CUDA graph. Valid only because no buffer ever
  /// moves. False, with the reason logged, leaves the engine enqueueing per
  /// frame; a sticky error is thrown, since nothing will run.
  /// What `work` enqueues on the stream, as a graph ready to launch.
  private func captured(_ work: () throws -> Void) throws -> OpaquePointer? {
    let h = trt.handle
    let stream = parts.stream
    try trt.check { jl_trt_capture_begin(h, stream, $0, $1) }
    do {
      try work()
    } catch {
      // end it however the enqueue failed, so the stream stays usable
      var partial: OpaquePointer?
      _ = jl_trt_capture_end(h, stream, &partial, nil, 0)
      jl_trt_graph_destroy(h, partial)
      throw error
    }
    var recorded: OpaquePointer?
    try trt.check { jl_trt_capture_end(h, stream, &recorded, $0, $1) }
    defer { jl_trt_graph_destroy(h, recorded) }
    var exec: OpaquePointer?
    try trt.check { jl_trt_graph_instantiate(h, recorded, &exec, $0, $1) }
    return exec
  }

  private func capture() throws -> Bool {
    guard graph == nil else { return true }
    let h = trt.handle
    let stream = parts.stream
    let copies = currentCopies()
    var event: OpaquePointer?
    do {
      if !looped.isEmpty {
        // blocks rather than spins: a default event's wait cost 37% of a core on the Orin
        let flags = UInt32(JL_TRT_EVENT_BLOCKING_SYNC | JL_TRT_EVENT_DISABLE_TIMING)
        try trt.check { jl_trt_event_create(h, flags, &event, $0, $1) }
      }
      if vision != nil, visionGraph == nil {
        visionGraph = try captured { try enqueueVision(copies) }
      }
      graph = try captured { try enqueue(copies, reply: event) }
      replyEvent = event
      return true
    } catch {
      jl_trt_event_destroy(h, event)
      if (error as? TrtError)?.isFatal == true { throw error }
      log.warning("cuda graph capture failed: \(error)")
      return false
    }
  }
}

/// What a plan loads into besides the host buffers: the engine, its context
/// and stream, and a device buffer per IO tensor.
private struct Parts {
  var engine: OpaquePointer?
  var context: OpaquePointer?
  var stream: OpaquePointer?
  var inputs: [String: TensorSpec] = [:]
  var outputs: [String: TensorSpec] = [:]
  var device: [String: jl_trt_dptr] = [:]

  init(plan: UnsafeRawBufferPointer, name: String, trt: TensorRT) throws {
    let h = trt.handle
    let engine = try deserialize(plan, name, trt)
    self.engine = engine
    do {
      try trt.check { jl_trt_context_create(engine, &context, $0, $1) }
      try trt.check { jl_trt_stream_create(h, &stream, $0, $1) }
      for index in 0..<jl_trt_engine_io_count(engine) {
        let tensor = try io(engine, index, trt)
        var address: jl_trt_dptr = 0
        try trt.check { jl_trt_mem_alloc(h, max(tensor.spec.byteCount, 1), &address, $0, $1) }
        device[tensor.spec.name] = address
        if tensor.isInput {
          inputs[tensor.spec.name] = tensor.spec
        } else {
          outputs[tensor.spec.name] = tensor.spec
        }
      }
    } catch {
      release(trt)
      throw error
    }
  }

  func release(_ trt: TensorRT) {
    let h = trt.handle
    for address in device.values { jl_trt_mem_free(h, address) }
    jl_trt_context_destroy(context)
    jl_trt_engine_destroy(engine)
    jl_trt_stream_destroy(h, stream)
  }
}

/// A plan file: one TensorRT plan, or two behind a header (`writeSplit`).
enum TrtPlan {
  /// "JLSPLIT1", then the vision plan's length as a little-endian UInt64,
  /// then the vision plan, then the policy plan. A TensorRT plan starts
  /// otherwise, so a file says which it is.
  static let magic: [UInt8] = Array("JLSPLIT1".utf8)
  static let headerSize = 16

  /// The file's plans, loaded: (the plan, nil) or (the policy, the vision
  /// trunk) with the tensors the trunk hands over read where it writes them.
  /// The file is mapped read-only for the call, so a 1.7 GB plan is never
  /// read into the heap. A plan TensorRT will not take is `ArtifactInvalid`
  /// (D21): plans are valid for one TensorRT build only, and a JetPack update
  /// that keeps the tag strands them, so the host deletes it and rebuilds
  /// once.
  fileprivate static func load(_ plan: URL, _ trt: TensorRT) throws -> (Parts, Parts?) {
    let name = plan.lastPathComponent
    let fd = open(plan.path, O_RDONLY | O_CLOEXEC)
    guard fd >= 0 else { throw TrtError("cannot open \(name): \(String(cString: strerror(errno)))") }
    defer { _ = close(fd) }
    var status = stat()
    guard fstat(fd, &status) == 0 else { throw TrtError("cannot stat \(name): \(String(cString: strerror(errno)))") }
    let size = Int(status.st_size)
    guard size > 0 else { throw ArtifactInvalid("\(name): the plan is empty") }
    // Optional on Glibc, not on Bionic, whose MAP_FAILED Swift cannot import.
    let mapped: UnsafeMutableRawPointer? = mmap(nil, size, PROT_READ, MAP_PRIVATE, fd, 0)
    guard let base = mapped, base != UnsafeMutableRawPointer(bitPattern: -1) else {
      throw TrtError("cannot map \(name): \(String(cString: strerror(errno)))")
    }
    defer { munmap(base, size) }
    let bytes = UnsafeRawBufferPointer(start: base, count: size)
    guard size > headerSize, bytes.prefix(magic.count).elementsEqual(magic) else {
      return (try Parts(plan: bytes, name: name, trt: trt), nil)
    }
    // the length is the file's word: compared as it came, so no value of it overflows
    let declared = UInt64(littleEndian: bytes.loadUnaligned(fromByteOffset: magic.count, as: UInt64.self))
    guard declared > 0, declared < UInt64(size - headerSize) else { throw ArtifactInvalid("\(name): not a split plan") }
    let visionSize = Int(declared)
    let vision = try Parts(plan: UnsafeRawBufferPointer(rebasing: bytes[headerSize..<headerSize + visionSize]), name: name, trt: trt)
    do {
      var policy = try Parts(plan: UnsafeRawBufferPointer(rebasing: bytes[(headerSize + visionSize)...]), name: name, trt: trt)
      // The policy reads a handed tensor in the trunk's buffer, so the two
      // must agree on it: halves of different builds would read past its end.
      for (handed, written) in vision.outputs {
        guard let read = policy.inputs[handed] else { continue }
        guard read.byteCount == written.byteCount, read.type == written.type else {
          policy.release(trt)
          throw ArtifactInvalid("\(name): the vision trunk and the policy disagree on \(handed)")
        }
        // its own buffer for a handed tensor goes
        if let own = policy.device.removeValue(forKey: handed) {
          jl_trt_mem_free(trt.handle, own)
        }
      }
      return (policy, vision)
    } catch {
      vision.release(trt)
      throw error
    }
  }

  /// Writes a split plan file from its two plans.
  static func writeSplit(vision: URL, policy: URL, to out: URL) throws {
    let fm = FileManager.default
    guard let visionSize = (try fm.attributesOfItem(atPath: vision.path)[.size] as? NSNumber)?.uint64Value, visionSize > 0 else {
      throw TrtError("the vision plan is empty")
    }
    guard fm.createFile(atPath: out.path, contents: nil) else { throw TrtError("cannot write \(out.lastPathComponent)") }
    let handle = try FileHandle(forWritingTo: out)
    defer { try? handle.close() }
    var header = Data(magic)
    withUnsafeBytes(of: visionSize.littleEndian) { header.append(contentsOf: $0) }
    try handle.write(contentsOf: header)
    for part in [vision, policy] {
      let reader = try FileHandle(forReadingFrom: part)
      defer { try? reader.close() }
      while let chunk = try reader.read(upToCount: 8 << 20), !chunk.isEmpty {
        try handle.write(contentsOf: chunk)
      }
    }
  }
}

/// One plan's bytes into an engine. Only JL_TRT_ERROR is the plan's fault:
/// device memory that ran out, no runtime or a sticky error fails the job
/// and leaves the plan for the next.
private func deserialize(_ plan: UnsafeRawBufferPointer, _ name: String, _ trt: TensorRT) throws -> OpaquePointer {
  var engine: OpaquePointer?
  var err = [CChar](repeating: 0, count: 512)
  let rc = jl_trt_engine_deserialize(trt.handle, plan.baseAddress, plan.count, &engine, &err, err.count)
  guard rc == JL_TRT_OK, let engine else {
    let error = TrtError(code: rc, string(err))
    throw rc == JL_TRT_ERROR ? ArtifactInvalid("\(name): \(error.description)") : error as any Error
  }
  return engine
}

/// One IO tensor. jetlink builds fixed-shape engines, and stages only the
/// types ElementType names.
private func io(_ engine: OpaquePointer, _ index: Int32, _ trt: TensorRT) throws -> (spec: TensorSpec, isInput: Bool) {
  var name: UnsafePointer<CChar>?
  var isInput: Int32 = 0
  var type: Int32 = 0
  var rank: Int32 = 0
  var dims = [Int64](repeating: 0, count: Int(JL_TRT_MAX_DIMS))
  try trt.check { jl_trt_engine_io(engine, index, &name, &isInput, &type, &dims, &rank, $0, $1) }
  let tensor = String(cString: name!)
  let shape = dims.prefix(Int(rank)).map { Int($0) }
  if shape.contains(where: { $0 < 0 }) {
    throw TrtError("tensor \(tensor) has a dynamic shape \(shape); jetlink builds fixed-shape engines")
  }
  guard let element = ElementType(rawValue: type) else {
    throw TrtError("tensor \(tensor) has a type jetlink does not stage")
  }
  return (TensorSpec(name: tensor, type: element, shape: shape), isInput != 0)
}

/// A timing event pair around each launch, outside the graph. A frame's
/// times are read at the start of the next, when its events are long done,
/// so the reply never waits on them. The last frame's are read at `flush`.
final class GPUTiming {
  static let block = 1200
  private var start: OpaquePointer?
  private var stop: OpaquePointer?
  private var pending = false
  private(set) var samples: [Double] = []

  init(_ trt: TensorRT) throws {
    let h = trt.handle
    let flags = UInt32(JL_TRT_EVENT_BLOCKING_SYNC)
    do {
      try trt.check { jl_trt_event_create(h, flags, &start, $0, $1) }
      try trt.check { jl_trt_event_create(h, flags, &stop, $0, $1) }
    } catch {
      destroy(trt)
      throw error
    }
    samples.reserveCapacity(Self.block)
  }

  func begin(_ trt: TensorRT, stream: OpaquePointer?, log: ServerLog) throws(TrtError) {
    try collect(trt)
    if samples.count == Self.block {
      report(log)
    }
    try trt.check { jl_trt_event_record(trt.handle, start, stream, 0, $0, $1) }
  }

  func end(_ trt: TensorRT, stream: OpaquePointer?) throws(TrtError) {
    try trt.check { jl_trt_event_record(trt.handle, stop, stream, 0, $0, $1) }
    pending = true
  }

  /// The last launch's time, into the samples.
  private func collect(_ trt: TensorRT) throws(TrtError) {
    guard pending else { return }
    let h = trt.handle
    var ms: Float = 0
    try trt.check { jl_trt_event_sync(h, stop, $0, $1) }
    try trt.check { jl_trt_event_elapsed(h, start, stop, &ms, $0, $1) }
    pending = false
    samples.append(Double(ms))
  }

  /// Logs what the block holds so far, the last launch included, and starts
  /// a new one: at a swap, a close or a benchmark's end, which would
  /// otherwise drop a session shorter than a block without a line.
  func flush(_ trt: TensorRT, log: ServerLog) {
    if (try? collect(trt)) == nil {
      // after a sticky error: that launch has no time to read
      pending = false
    }
    report(log)
  }

  private func report(_ log: ServerLog) {
    guard !samples.isEmpty else { return }
    let stats = BenchmarkStats.of(samples)
    log.info("gpu (cuda events), \(samples.count) frames: mean \(stats.mean) p50 \(stats.p50) p99 \(stats.p99) max \(stats.max) ms")
    samples.removeAll(keepingCapacity: true)
  }

  func destroy(_ trt: TensorRT) {
    jl_trt_event_destroy(trt.handle, start)
    jl_trt_event_destroy(trt.handle, stop)
    start = nil
    stop = nil
  }
}
