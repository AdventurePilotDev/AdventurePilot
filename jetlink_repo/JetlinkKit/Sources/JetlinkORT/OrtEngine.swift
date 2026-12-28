import Foundation
import JetlinkServer

/// One session of a chain: its model file, the execution provider to run it
/// on, and that provider's options.
public struct SessionPlan: Sendable, Equatable {
  public let model: URL
  /// onnxruntime's name for the provider, "CoreML" or "QNN"; nil for the CPU
  /// provider alone.
  public let provider: String?
  public let options: [String: String]
  /// The CPU provider's intra-op pool: 1 where an accelerator does the work.
  public let threads: Int
  /// The session as the log and the hello name it: "CoreML(CPUAndGPU)",
  /// "QNN(htp)", "CPU".
  public let label: String
  /// Runs on the GPU, so the Metal keep-alive helps it.
  public let usesGPU: Bool
  /// Runs on the Neural Engine or an NPU, so the CPU keep-warm helps it.
  public let usesNeuralEngine: Bool

  public init(
    model: URL, provider: String?, options: [String: String] = [:], threads: Int = 1, label: String,
    usesGPU: Bool = false, usesNeuralEngine: Bool = false
  ) {
    self.model = model
    self.provider = provider
    self.options = options
    self.threads = threads
    self.label = label
    self.usesGPU = usesGPU
    self.usesNeuralEngine = usesNeuralEngine
  }

  /// A CoreML session on `computeUnits` ("CPUAndNeuralEngine", "CPUAndGPU"
  /// or "ALL"), with CoreML's compiled model kept in `cacheDirectory` so a
  /// load does not compile again. The provider options are the ones the
  /// Python backend passes (backends/ort/__init__.py).
  public init(model: URL, computeUnits: String, cacheDirectory: URL?) {
    let neuralEngine = computeUnits == "CPUAndNeuralEngine" || computeUnits == "ALL"
    var options = [
      "ModelFormat": "MLProgram",
      "MLComputeUnits": computeUnits,
    ]
    if neuralEngine {
      // Apple's hint for a model that is predicted many times. Only where
      // the Neural Engine is in play: on the GPU it changed nothing.
      options["SpecializationStrategy"] = "FastPrediction"
    }
    if let cacheDirectory {
      options["ModelCacheDirectory"] = cacheDirectory.path
    }
    self.init(
      model: model, provider: "CoreML", options: options, label: "CoreML(\(computeUnits))",
      usesGPU: computeUnits == "CPUAndGPU" || computeUnits == "ALL", usesNeuralEngine: neuralEngine)
  }
}

/// A loaded model: a chain of onnxruntime sessions run back to back over
/// buffers the engine owns, the Swift form of the Python ort worker.
///
/// The host writes a frame's inputs into `hostInput(_:)`, calls `run()`, and
/// reads `output(_:)`. The trunk's outputs feed the policy by name without
/// leaving the engine, and after `loopState` a stateful graph's next_state_
/// outputs feed its state_ inputs on the next run by swapping two buffers:
/// the 12 MB of queues never cross to the host.
public final class OrtEngine: EngineCore, @unchecked Sendable {
  public let device: String
  public let providers: [String]
  /// Whether the CPU is kept warm beside this engine: a busy thread, or
  /// Android's performance hints.
  public var keepsCPUWarm: Bool { keepWarm != nil || hint != nil }
  public override var notes: String { "CPU keep-warm \(keepsCPUWarm ? "on" : "off")" }
  public override var coolsWhenIdle: Bool { usesNeuralEngine }

  private let chain: [OrtSession]
  private var bindings: [[OrtBinding]] = []  // [parity][session]
  /// How many of the chain's first sessions read only the frame, the state
  /// the engine loops and what the sessions before them made: the vision
  /// trunk, which `runAhead()` runs as soon as the frame is staged.
  private var aheadCount = 0
  /// Those sessions have run for the frame as staged.
  private var aheadRan = false
  private let keepAlive: MetalKeepAlive?
  private let keepWarm: CPUKeepWarm?
  private let hint: PerformanceHint?
  private let usesNeuralEngine: Bool

  /// `keepAlive` keeps the GPU clocked up between frames, `keepCPUWarm` the
  /// CPU; each only where a plan runs on that unit.
  public init(plans: [SessionPlan], device: String, keepAlive: Bool = true, keepCPUWarm: Bool = true) throws {
    self.device = device
    var chain: [OrtSession] = []
    for plan in plans {
      chain.append(try OrtSession(model: plan.model, provider: plan.provider, options: plan.options, threads: plan.threads))
    }
    self.chain = chain
    self.providers = plans.map(\.label)

    // What the host stages: every session's inputs no earlier session
    // produces. What it can read: every session's outputs no later one reads.
    var produced = Set<String>()
    var inputs: [String: TensorSpec] = [:]
    for session in chain {
      for spec in session.inputs where !produced.contains(spec.name) && inputs[spec.name] == nil {
        inputs[spec.name] = spec
      }
      produced.formUnion(session.outputs.map(\.name))
    }
    var outputs: [String: TensorSpec] = [:]
    for (index, session) in chain.enumerated() {
      let readLater = Set(chain[(index + 1)...].flatMap { $0.inputs.map(\.name) })
      for spec in session.outputs where !readLater.contains(spec.name) {
        outputs[spec.name] = spec
      }
    }
    // One buffer per tensor name: inputs, hand-offs and outputs alike.
    var sizes: [String: Int] = [:]
    for session in chain {
      for spec in session.inputs + session.outputs {
        sizes[spec.name] = max(sizes[spec.name] ?? 0, spec.byteCount)
      }
    }
    self.keepAlive = keepAlive && plans.contains(where: \.usesGPU) ? MetalKeepAlive.make() : nil
    // Android holds the clocks up when told each frame's time; elsewhere a core spins.
    usesNeuralEngine = plans.contains(where: \.usesNeuralEngine)
    let warmCPU = keepCPUWarm && usesNeuralEngine
    let hint = warmCPU ? PerformanceHint.make() : nil
    self.hint = hint
    self.keepWarm = warmCPU && hint == nil ? CPUKeepWarm() : nil
    try super.init(inputs: inputs, outputs: outputs, sizes: sizes)
    // A throw from here on closes through deinit.
    try rebind([])
  }

  deinit {
    close()
  }

  /// The state_ inputs double-buffered, the bindings made again to swap them.
  public override func bindLoop(_ pairs: [(input: String, output: String)]) throws {
    try doubleBuffer(pairs.map(\.input))
    try rebind(pairs)
  }

  /// One binding per session, or two with a loop: parity 0 reads state_ from
  /// the first buffer and writes next_state_ into the second, parity 1 the
  /// other way round. The next_state_ output has no buffer of its own.
  private func rebind(_ pairs: [(input: String, output: String)]) throws {
    let outputOf = Dictionary(uniqueKeysWithValues: pairs.map { ($0.output, $0.input) })
    var sets: [[OrtBinding]] = []
    for p in 0..<(pairs.isEmpty ? 1 : 2) {
      var set: [OrtBinding] = []
      for session in chain {
        let ins = session.inputs.map { ($0, buffer($0.name, parity: p)!) }
        let outs = session.outputs.map { spec -> (TensorSpec, UnsafeMutableRawPointer) in
          guard let input = outputOf[spec.name] else { return (spec, buffer(spec.name, parity: p)!) }
          // writes the buffer the state_ input reads next run
          return (spec, buffer(input, parity: p ^ 1)!)
        }
        set.append(try OrtBinding(session: session, inputs: ins, outputs: outs))
      }
      sets.append(set)
    }
    bindings = sets
    // what may run on the frame alone: a looped state_ input is the engine's own
    var known = Set(pairs.map(\.input) + [ModelConstants.statefulFrame])
    var count = 0
    for session in chain {
      guard session.inputs.allSatisfy({ known.contains($0.name) }) else { break }
      known.formUnion(session.outputs.map(\.name))
      count += 1
    }
    // a chain that is all trunk has nothing left to wait for the request with
    aheadCount = count < chain.count ? count : 0
    aheadRan = false
  }

  /// The trunk now, on the frame as staged: its sessions run here, on the
  /// caller's thread, and `run()` then runs only the rest. A comma that sends
  /// its frame ahead of the request (FRAME_PART) has the trunk done, or under
  /// way, by the time the request and its inputs come.
  @discardableResult
  public override func runAhead() throws -> Bool {
    guard aheadCount > 0, !aheadRan, !isClosed else { return false }
    keepAlive?.pulse()
    keepWarm?.workStarted()
    defer { keepWarm?.workEnded() }
    for binding in bindings[parity].prefix(aheadCount) {
      try binding.run()
    }
    aheadRan = true
    return true
  }

  public override func invalidateAhead() {
    aheadRan = false
  }

  /// The trunk read the state as it was: it runs again on the reset one.
  public override func stateDidReset() {
    aheadRan = false
  }

  public override func run() throws {
    keepAlive?.pulse()
    keepWarm?.workStarted()
    defer { keepWarm?.workEnded() }
    do {
      try super.run()
    } catch {
      keepAlive?.pause()
      throw error
    }
    hint?.report(lastRunNanoseconds)
  }

  /// No keep-warm or keep-alive: pulsed by every warm run between sessions
  /// they never stop, and a comma left connected with nothing to send kept a
  /// core spinning and the GPU busy.
  public override func runIdle() throws {
    try super.run()
  }

  public override func execute() throws {
    let done = aheadRan ? aheadCount : 0
    aheadRan = false
    for binding in bindings[parity].dropFirst(done) {
      try binding.run()
    }
  }

  /// CoreML and QNN allocate their working set on the first run and the
  /// second is the steady state.
  public override func warm() throws -> String {
    _ = try super.warm()
    return "onnxruntime \(OrtRuntime.version) on \(device) in process, sessions \(providers.joined(separator: " then "))"
  }

  public override func close() {
    guard !isClosed else { return }
    keepAlive?.close()
    keepWarm?.close()
    hint?.close()
    // They bind the buffers the core frees.
    bindings = []
    super.close()
  }
}
