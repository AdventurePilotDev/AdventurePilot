import Foundation

/// Copies with the casts the model's inputs need, into whatever type the engine
/// declared. The Swift form of `queues.store`, the bulk casts through Convert.
enum Stage {
  /// FRAME_SUM's two over `words` 8-byte little-endian words at `bytes`:
  /// their sum, and the sum of (index + 1) * word, both mod 2^64, so bytes
  /// in the wrong place show as well as wrong bytes. A trailing part word is
  /// left out.
  static func sums(_ bytes: UnsafeRawPointer, words: Int) -> (UInt64, UInt64) {
    var s1: UInt64 = 0
    var s2: UInt64 = 0
    for i in 0..<words {
      let w = UInt64(littleEndian: bytes.loadUnaligned(fromByteOffset: i * 8, as: UInt64.self))
      s1 &+= w
      s2 &+= UInt64(i + 1) &* w
    }
    return (s1, s2)
  }

  static func store(u8 source: UnsafeRawPointer, count: Int, into dest: UnsafeMutableRawPointer, as type: ElementType) {
    switch type {
    case .float16:
      Convert.u8ToF16(source, dest, count: count)
    case .float:
      let src = source.assumingMemoryBound(to: UInt8.self)
      let out = dest.assumingMemoryBound(to: Float.self)
      for i in 0..<count { out[i] = Float(src[i]) }
    case .uint8:
      dest.copyMemory(from: source, byteCount: count)
    default:
      preconditionFailure("images staged as \(type.name)")
    }
  }

  /// float32 off the wire (possibly unaligned) into a float32 or float16 input.
  static func store(f32 source: UnsafeRawPointer, count: Int, into dest: UnsafeMutableRawPointer, as type: ElementType) {
    switch type {
    case .float:
      dest.copyMemory(from: source, byteCount: count * 4)
    case .float16:
      Convert.f32ToF16(source, dest, count: count)
    default:
      preconditionFailure("scalars staged as \(type.name)")
    }
  }

  /// float16 bits from a queue into a float16 or float32 input, or a uint8
  /// one for an image queue.
  static func store(f16 source: UnsafePointer<UInt16>, count: Int, into dest: UnsafeMutableRawPointer, as type: ElementType) {
    switch type {
    case .float16:
      dest.copyMemory(from: source, byteCount: count * 2)
    case .float:
      Convert.f16ToF32(source, dest, count: count)
    case .uint8:
      Convert.f16ToU8(source, dest, count: count)
    default:
      preconditionFailure("queue staged as \(type.name)")
    }
  }
}

/// A fixed-length FIFO of float16 rows over a preallocated buffer. Logical row
/// i (0 = oldest) lives at physical row (head + i) % n. Ring buffers rather
/// than openpilot's rolling `cat(buf[1:], new)`, which copies 8.4 MB a frame.
final class RingQueue {
  let rows: Int
  let rowCount: Int
  private let buffer: UnsafeMutablePointer<UInt16>
  private var head = 0

  init(shape: [Int]) {
    rows = shape[0]
    rowCount = shape.dropFirst().reduce(1, *)
    buffer = .allocate(capacity: rows * rowCount)
    buffer.initialize(repeating: 0, count: rows * rowCount)
  }

  deinit {
    buffer.deallocate()
  }

  func reset() {
    buffer.update(repeating: 0, count: rows * rowCount)
    head = 0
  }

  /// The slot the oldest row occupies becomes the newest once head moves.
  func push(u8 source: UnsafeRawPointer) {
    Stage.store(u8: source, count: rowCount, into: UnsafeMutableRawPointer(buffer + head * rowCount), as: .float16)
    head = (head + 1) % rows
  }

  func push(f32 source: UnsafeRawPointer) {
    Stage.store(f32: source, count: rowCount, into: UnsafeMutableRawPointer(buffer + head * rowCount), as: .float16)
    head = (head + 1) % rows
  }

  func push(f16 source: UnsafePointer<UInt16>) {
    (buffer + head * rowCount).update(from: source, count: rowCount)
    head = (head + 1) % rows
  }

  func row(_ logical: Int) -> UnsafePointer<UInt16> {
    UnsafePointer(buffer + ((head + logical) % rows) * rowCount)
  }

  /// openpilot's `buf[::frame_skip]`: logical rows 0, step, 2*step, ... oldest
  /// first, written contiguously into `dest`.
  func gather(step: Int, into dest: UnsafeMutableRawPointer, as type: ElementType) {
    var out = 0
    var logical = 0
    while logical < rows {
      Stage.store(f16: row(logical), count: rowCount, into: dest + out * rowCount * type.size, as: type)
      out += 1
      logical += step
    }
  }
}

/// A model's server-side history. The Swift form of `queues.PolicyQueues` and
/// `queues.StateLoop`: the comma sends only the newest warped frame and the
/// packed scalars, and this turns them into the model's inputs, the hidden
/// state the last frame returned included.
protocol FrameStaging: AnyObject {
  /// The frame's sizes, worked out once at load.
  var layout: FrameLayout { get }
  /// RESET_QUEUES: empty history and nothing to feed back.
  func reset()
  /// A hello: the next frame feeds back zeros, as a new modeld's prev_feat
  /// did. The queues stay until the client resets them.
  func newClient()
  /// Writes one frame's inputs into the engine's buffers. `packed` is read
  /// where the request put it, aligned or not.
  func stage(warped: UnsafeRawPointer, packed: UnsafeRawPointer) throws
  /// The frame's driving output as the engine wrote it, all finite, which
  /// the next frame feeds back. Never after NOT_FINITE or a failed run:
  /// modeld fed back only what reached it, and those raise on the comma first.
  func keep(outputs: UnsafeRawPointer, type: ElementType)
  /// The frame FRAME_PARTs are bringing. It lives here, with the bytes it
  /// counts: whatever else writes the frame (a whole one, the idle warm run)
  /// drops it, and a new engine's staging starts without one.
  var arriving: Arriving { get set }
  /// Puts `count` bytes (more than none) of the arriving frame where they
  /// wait for its request, at `offset`. Unchecked: `stage(part:)` has
  /// counted them in.
  func write(part source: UnsafeRawPointer, offset: Int, count: Int)
  /// A frame whose image FRAME_PARTs already staged: everything else. The
  /// arriving frame is taken: it serves one request.
  func stage(packed: UnsafeRawPointer) throws
  /// Two sums over the staged frame's bytes as uint8 (`Stage.sums`), or nil
  /// where they cannot be read back as that.
  func frameSum() -> (UInt64, UInt64)?
  /// Starts what the model can do with the frame alone, once its parts are
  /// all staged; nothing for staging whose frame waits for the request.
  /// True when the engine started on it. A throw is the engine's, which the
  /// request's own run meets again and answers for.
  func frameStaged() throws -> Bool
}

extension FrameStaging {
  func frameStaged() throws -> Bool { false }

  /// Writes `count` bytes of the arriving frame at `offset`, ahead of its
  /// INFER_REQ. Throws, and the frame stays short, for bytes outside it or
  /// that came already (`Arriving.add`).
  func stage(part source: UnsafeRawPointer, offset: Int, count: Int) throws {
    try arriving.add(offset: offset, count: count)
    // nothing to write and nothing changed: what was started on the frame stands
    if count > 0 {
      write(part: source, offset: offset, count: count)
    }
  }
}

/// The frame FRAME_PARTs are bringing: whose it is and which of its bytes
/// have come. A frame is whole when every byte came exactly once, so a part
/// sent twice or a total that is not the frame's cannot pass a frame with
/// another's bytes left in it as complete.
struct Arriving {
  /// The frame's bytes: the only total a part may give.
  let size: Int
  private(set) var frameID: UInt32?
  /// A part that did not fit: the frame stays short until it starts over.
  private(set) var broken = false
  /// The bytes that have come, ascending, apart and merged where they touch.
  private var covered: [Range<Int>] = []

  /// More ranges apart than a client streaming a frame's planes in order
  /// ever leaves (four); past it the frame is broken rather than the list long.
  static let maxRanges = 64

  init(size: Int) {
    self.size = size
  }

  /// A FRAME_PART's header. Another frame's, or `restart`, starts the count
  /// over: what came before does not count.
  mutating func begin(frame: UInt32, total: Int, restart: Bool) {
    if restart || frameID != frame {
      frameID = frame
      covered.removeAll(keepingCapacity: true)
      broken = false
    }
    if total != size {
      broken = true
    }
  }

  /// Counts `count` bytes at `offset` in. Throws, and the frame is broken,
  /// when no frame is arriving, the bytes are outside it, or any of them
  /// came before.
  mutating func add(offset: Int, count: Int) throws {
    guard offset >= 0, count >= 0, offset <= size, count <= size - offset else {
      broken = true
      throw StagingError.partOutOfRange(offset, count)
    }
    let range = offset..<offset + count
    guard frameID != nil, !broken else {
      broken = true
      throw StagingError.partRepeats(offset, count)
    }
    guard !range.isEmpty else { return }
    let at = covered.firstIndex { $0.lowerBound >= range.lowerBound } ?? covered.count
    let overlaps = (at > 0 && covered[at - 1].upperBound > range.lowerBound) || (at < covered.count && covered[at].lowerBound < range.upperBound)
    var merged = range
    var from = at
    var to = at
    if at > 0, covered[at - 1].upperBound == range.lowerBound {
      merged = covered[at - 1].lowerBound..<merged.upperBound
      from = at - 1
    }
    if at < covered.count, covered[at].lowerBound == range.upperBound {
      merged = merged.lowerBound..<covered[at].upperBound
      to = at + 1
    }
    // one more range apart than the list may hold breaks the frame too
    guard !overlaps, covered.count - (to - from) + 1 <= Self.maxRanges else {
      broken = true
      throw StagingError.partRepeats(offset, count)
    }
    covered.replaceSubrange(from..<to, with: [merged])
  }

  /// How many bytes parts have brought of the last frame that came in them,
  /// until the next one starts: FRAME_SUM's count, asked for after the
  /// request as well as before it.
  var staged: Int { covered.reduce(0) { $0 + $1.count } }

  /// Whether `frame` is the one arriving and all of it has come.
  func complete(_ frame: UInt32) -> Bool {
    frameID == frame && !broken && size > 0 && covered.count == 1 && covered[0] == 0..<size
  }

  /// Nothing is arriving: the frame was taken, or written another way. No
  /// frame completes until a part begins one, which starts the count over.
  mutating func clear() {
    frameID = nil
    broken = false
  }
}

/// A model's INFER_REQ and reply as the session handles them, from the spec
/// and the engine once at load: the spec derives each size through arrays,
/// which a frame should not build.
struct FrameLayout {
  /// INFER_REQ's payload: the request head, the warped frame, the packed floats.
  let requestBytes: Int
  let warpedBytes: Int
  /// The driving output, float32 on the wire whatever the engine gives, and
  /// where the engine writes it, which stays put from load to close.
  let outputCount: Int
  let outputType: ElementType?
  let output: UnsafeRawPointer?
  /// The part of it the reply leaves out unless asked, when the model has one.
  let hidden: Range<Int>?

  init(spec: ModelSpec, engine: any Engine) {
    requestBytes = spec.inferReqBytes
    warpedBytes = spec.warpedBytes
    outputCount = spec.outputCount
    outputType = engine.outputs[ModelConstants.drivingOutput]?.type
    output = engine.output(ModelConstants.drivingOutput)
    hidden = spec.hiddenRange
  }
}

enum StagingError: Error, CustomStringConvertible {
  case missingInput(String)
  case noStatePairs
  case noHiddenState(Int)
  case partOutOfRange(Int, Int)
  case partRepeats(Int, Int)
  case unsupportedInput(String, String)

  var description: String {
    switch self {
    case .partOutOfRange(let offset, let count): return "a frame part of \(count) bytes at \(offset) is outside the frame"
    case .partRepeats(let offset, let count):
      return "a frame part of \(count) bytes at \(offset) is not this frame's, or brings bytes that came already"
    case .missingInput(let name): return "the engine has no input \(name) to stage"
    case .noStatePairs: return "the graph takes new_img but returns no next_state_ outputs"
    case .noHiddenState(let count): return "a queued graph needs a hidden_state output of \(count) floats to feed back"
    case .unsupportedInput(let name, let why): return "the graph's input \(name) cannot be fed: \(why)"
    }
  }
}

/// An engine input's host buffer and type, looked up once at load so a frame
/// looks nothing up. The buffers an engine gives for the inputs the host
/// writes stay put from load to close: EngineCore allocates them once, and
/// only a looped pair's state_ input is ever double-buffered or released,
/// which staging never writes.
struct StagingTarget {
  let pointer: UnsafeMutableRawPointer
  let type: ElementType

  init(_ engine: any Engine, _ name: String) throws {
    guard let io = engine.inputs[name], let pointer = engine.hostInput(name) else { throw StagingError.missingInput(name) }
    self.pointer = pointer
    self.type = io.type
  }
}

/// A queued graph (V1, V2): the image, feature and desire queues live here,
/// and the hidden state each frame returns, which the next pushes into the
/// feature queue where modeld's prev_feat went.
final class PolicyQueues: FrameStaging {
  let layout: FrameLayout
  var arriving: Arriving
  private let frameSkip: Int
  /// One camera's share of the warped frame.
  private let cameraBytes: Int
  // The queues hold float16, as Python's do, so the cast is paid once per row.
  private let imgQueue: RingQueue
  private let bigImgQueue: RingQueue
  private let featQueue: RingQueue
  private let desireQueue: RingQueue
  private let gathers: [(queue: RingQueue, target: StagingTarget)]
  private let desire: StagingTarget
  private let scalars: [(offset: Int, count: Int, target: StagingTarget)]
  private let desireOffset: Int
  /// Where hidden_state sits in the driving output.
  private let hidden: Range<Int>
  /// The last good frame's hidden state, in the feature queue's float16:
  /// exact whether the engine gave float16 or float32, as the comma's float32
  /// copy of a float16 output was.
  private let prevFeat: UnsafeMutablePointer<UInt16>

  init(spec: ModelSpec, engine: any Engine) throws {
    layout = FrameLayout(spec: spec, engine: engine)
    arriving = Arriving(size: layout.warpedBytes)
    frameSkip = spec.frameSkip
    cameraBytes = spec.warpedBytes / 2
    guard let hidden = spec.hiddenRange, hidden.count == spec.prevFeatCount else {
      throw StagingError.noHiddenState(spec.prevFeatCount)
    }
    self.hidden = hidden
    imgQueue = RingQueue(shape: spec.imgBufShape)
    bigImgQueue = RingQueue(shape: spec.imgBufShape)
    featQueue = RingQueue(shape: spec.featQShape)
    desireQueue = RingQueue(shape: spec.desireQShape)
    let packed = Dictionary(uniqueKeysWithValues: spec.packedLayout.map { ($0.name, $0.range) })
    gathers = try [(imgQueue, "img"), (bigImgQueue, "big_img"), (featQueue, "features_buffer")].map { ($0, try StagingTarget(engine, $1)) }
    desire = try StagingTarget(engine, "desire_pulse")
    scalars = try (["traffic_convention", "action_t"] + spec.extraInputs).map { name in
      let target = try StagingTarget(engine, name)
      return (packed[name]!.lowerBound * 4, engine.inputs[name]!.count, target)
    }
    desireOffset = packed["desire"]!.lowerBound * 4
    prevFeat = .allocate(capacity: hidden.count)
    prevFeat.initialize(repeating: 0, count: hidden.count)
  }

  deinit {
    partsBuffer?.deallocate()
    prevFeat.deallocate()
  }

  func reset() {
    for queue in [imgQueue, bigImgQueue, featQueue, desireQueue] { queue.reset() }
    newClient()
  }

  func newClient() {
    prevFeat.update(repeating: 0, count: hidden.count)
  }

  func keep(outputs: UnsafeRawPointer, type: ElementType) {
    let source = outputs + hidden.lowerBound * type.size
    switch type {
    case .float16: prevFeat.update(from: source.assumingMemoryBound(to: UInt16.self), count: hidden.count)
    default: Stage.store(f32: source, count: hidden.count, into: prevFeat, as: .float16)
    }
  }

  /// A frame that came in parts: they wait here for the request, since a
  /// queue takes a frame whole.
  private var partsBuffer: UnsafeMutableRawPointer?

  private var parts: UnsafeMutableRawPointer {
    if let partsBuffer { return partsBuffer }
    let buffer = UnsafeMutableRawPointer.allocate(byteCount: max(layout.warpedBytes, 1), alignment: 64)
    buffer.initializeMemory(as: UInt8.self, repeating: 0, count: max(layout.warpedBytes, 1))
    partsBuffer = buffer
    return buffer
  }

  func write(part source: UnsafeRawPointer, offset: Int, count: Int) {
    (parts + offset).copyMemory(from: source, byteCount: count)
  }

  func stage(packed: UnsafeRawPointer) throws {
    try stage(warped: parts, packed: packed)
  }

  func frameSum() -> (UInt64, UInt64)? {
    Stage.sums(parts, words: layout.warpedBytes / 8)
  }

  func stage(warped: UnsafeRawPointer, packed: UnsafeRawPointer) throws {
    arriving.clear()
    // push casts into the queue's float16, so the cast costs one row here
    // rather than the whole sampled window later
    imgQueue.push(u8: warped)
    bigImgQueue.push(u8: warped + cameraBytes)
    desireQueue.push(f32: packed + desireOffset)
    featQueue.push(f16: prevFeat)

    for gather in gathers {
      gather.queue.gather(step: frameSkip, into: gather.target.pointer, as: gather.target.type)
    }
    sampleDesire(into: desire.pointer, as: desire.type)
    for scalar in scalars {
      Stage.store(f32: packed + scalar.offset, count: scalar.count, into: scalar.target.pointer, as: scalar.target.type)
    }
  }

  /// openpilot: `buf.reshape(-1, frame_skip, *buf.shape[1:]).max(1)`, the
  /// strongest desire in each group of frame_skip frames. As numpy's max: a
  /// NaN wins, and of two NaNs or two equal values (0 and -0) the earlier
  /// stays, so the result is one of the group's float16s, bit for bit.
  private func sampleDesire(into dest: UnsafeMutableRawPointer, as type: ElementType) {
    let skip = frameSkip
    let width = desireQueue.rowCount
    let groups = desireQueue.rows / skip
    for group in 0..<groups {
      for column in 0..<width {
        var best = desireQueue.row(group * skip)[column]
        for k in 1..<skip {
          let value = desireQueue.row(group * skip + k)[column]
          let kept = Float(Float16(bitPattern: best))
          if !(kept >= Float(Float16(bitPattern: value)) || kept.isNaN) {
            best = value
          }
        }
        let index = group * width + column
        switch type {
        case .float16: dest.assumingMemoryBound(to: UInt16.self)[index] = best
        case .float: dest.assumingMemoryBound(to: Float.self)[index] = Float(Float16(bitPattern: best))
        default: preconditionFailure("desire_pulse staged as \(type.name)")
        }
      }
    }
  }
}

/// A stateful graph (openpilot #38916): the frame goes into new_img and the
/// scalars into their inputs as they are; the engine loops the queues itself.
final class StateLoop: FrameStaging {
  let layout: FrameLayout
  var arriving: Arriving
  private let engine: any Engine
  /// new_img's type picks the conversion: uint8 would be a plain copy, for
  /// an engine that casts on the device.
  private let frame: StagingTarget
  private let scalars: [(offset: Int, count: Int, target: StagingTarget)]

  init(spec: ModelSpec, engine: any Engine) throws {
    self.engine = engine
    layout = FrameLayout(spec: spec, engine: engine)
    arriving = Arriving(size: layout.warpedBytes)
    let pairs = spec.statePairs
    guard !pairs.isEmpty else { throw StagingError.noStatePairs }
    for name in [ModelConstants.statefulFrame] + spec.packedLayout.map(\.name) where engine.inputs[name] == nil {
      throw StagingError.missingInput(name)
    }
    // Looping first: that is when an engine settles which buffers it keeps.
    try engine.loopState(pairs)
    frame = try StagingTarget(engine, ModelConstants.statefulFrame)
    scalars = try spec.packedLayout.map { ($0.range.lowerBound * 4, $0.range.count, try StagingTarget(engine, $0.name)) }
  }

  func reset() {
    engine.resetState()
  }

  /// Nothing: the graph's state is not the client's; RESET_QUEUES clears it.
  func newClient() {}

  /// Nothing: the graph keeps its hidden state itself.
  func keep(outputs: UnsafeRawPointer, type: ElementType) {}

  func stage(warped: UnsafeRawPointer, packed: UnsafeRawPointer) throws {
    // new_img is this frame's now, whatever parts had brought
    arriving.clear()
    engine.invalidateAhead()
    Stage.store(u8: warped, count: layout.warpedBytes, into: frame.pointer, as: frame.type)
    stage(scalars: packed)
  }

  /// The frame is whole in the engine's input: its vision trunk may start
  /// now, ahead of the request and the inputs it brings.
  func frameStaged() throws -> Bool {
    do {
      return try engine.runAhead()
    } catch {
      // the request's run() starts the trunk itself
      engine.invalidateAhead()
      throw error
    }
  }

  func stage(packed: UnsafeRawPointer) throws {
    arriving.clear()
    stage(scalars: packed)
  }

  private func stage(scalars packed: UnsafeRawPointer) {
    for scalar in scalars {
      Stage.store(f32: packed + scalar.offset, count: scalar.count, into: scalar.target.pointer, as: scalar.target.type)
    }
  }

  func write(part source: UnsafeRawPointer, offset: Int, count: Int) {
    engine.invalidateAhead()
    Stage.store(u8: source, count: count, into: frame.pointer + offset * frame.type.size, as: frame.type)
  }

  func frameSum() -> (UInt64, UInt64)? {
    let words = layout.warpedBytes / 8
    switch frame.type {
    case .uint8:
      return Stage.sums(frame.pointer, words: words)
    case .float16:
      // back to the bytes that came: a debug read, so a copy is no matter
      var bytes = [UInt8](repeating: 0, count: words * 8)
      bytes.withUnsafeMutableBytes { Convert.f16ToU8(frame.pointer.assumingMemoryBound(to: UInt16.self), $0.baseAddress!, count: words * 8) }
      return bytes.withUnsafeBytes { Stage.sums($0.baseAddress!, words: words) }
    default:
      return nil
    }
  }
}

enum Staging {
  /// Queues for a queued graph, the loop for a stateful one.
  static func forModel(_ spec: ModelSpec, engine: any Engine) throws -> any FrameStaging {
    try checkExtraInputs(spec, engine: engine)
    return spec.stateful ? try StateLoop(spec: spec, engine: engine) : try PolicyQueues(spec: spec, engine: engine)
  }

  /// An extra input (behavior_cond) is staged from the request's floats: one
  /// that is not a few floats would be fed as what it is not, so the model is
  /// refused rather than run on zeros or on a frame read as floats.
  static func checkExtraInputs(_ spec: ModelSpec, engine: any Engine) throws {
    if let name = spec.oversizedInputs.first {
      throw StagingError.unsupportedInput(name, "\(spec.input(name) ?? []) is more than \(ModelConstants.maxExtraElements) values, not conditioning")
    }
    // a missing one is refused where staging looks it up
    for name in spec.extraInputs {
      if let io = engine.inputs[name], io.type != .float && io.type != .float16 {
        throw StagingError.unsupportedInput(name, "it takes \(io.type.name), and extra inputs come as floats")
      }
    }
  }
}
