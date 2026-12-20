import Foundation
import JetlinkKit
import Testing

@testable import JetlinkServer

/// Graph inputs beyond the ones a layout consumes itself, behavior_cond in
/// comma's behavior-conditioned models: staged from the floats after the
/// three scalars, or the model refused rather than run on zeros.
@Suite("Extra inputs")
struct ExtraInputTests {
  /// Cinque Terre V3's layout, shrunk, with `extra` beside its inputs.
  static func spec(_ extra: [NamedShape] = [NamedShape("behavior_cond", [1, 1])]) -> ModelSpec {
    let inputs = [
      NamedShape("new_img", [2, 6, 8, 16]), NamedShape("desire", [8]), NamedShape("traffic_convention", [1, 2]),
      NamedShape("action_t", [1, 2]), NamedShape("state_feat_q", [4, 1, 16]),
    ]
    return ModelSpec(
      sha256: String(repeating: "c", count: 64), nbytes: 1, frameSkip: 4, inputShapes: inputs + extra,
      outputShapes: [NamedShape("outputs", [1, 64]), NamedShape("next_state_feat_q", [4, 1, 16])],
      outputSlices: [NamedSlice("hidden_state", 32..<48)], checkpoint: nil)
  }

  static func engine(_ spec: ModelSpec, types: [String: ElementType] = [:]) -> StagingEngine {
    StagingEngine(spec.inputShapes.map { TensorSpec(name: $0.name, type: types[$0.name] ?? ($0.name == "new_img" ? .uint8 : .float), shape: $0.shape) })
  }

  @Test("An input neither layout consumes rides after the three scalars, in name order")
  func layout() {
    let spec = Self.spec([NamedShape("behavior_cond", [1, 1]), NamedShape("alpha", [3])])
    #expect(spec.extraInputs == ["alpha", "behavior_cond"])
    #expect(spec.packedLayout.map(\.name) == ["desire", "traffic_convention", "action_t", "alpha", "behavior_cond"])
    #expect(spec.packedLayout.last!.range == 15..<16)
    #expect(spec.packedCount == 16)
    #expect(spec.dictionary()["extra_inputs"] as? [String] == ["alpha", "behavior_cond"])
    // the state queue is the graph's own, not an extra input
    #expect(!spec.extraInputs.contains("state_feat_q"))
    #expect(Self.spec([]).extraInputs.isEmpty)
  }

  @Test("A stateful graph stages its extra input from the request", arguments: [ElementType.float, .float16])
  func stages(type: ElementType) throws {
    let spec = Self.spec()
    let engine = Self.engine(spec, types: ["behavior_cond": type])
    let staging = try Staging.forModel(spec, engine: engine)
    let image = [UInt8](repeating: 7, count: spec.warpedBytes)
    var packed = [Float](repeating: 0, count: spec.packedCount)
    packed[12] = 0.75
    try image.withUnsafeBytes { frame in
      try packed.withUnsafeBytes { try staging.stage(warped: frame.baseAddress!, packed: $0.baseAddress!) }
    }
    let staged = engine.hostInput("behavior_cond")!
    let value = type == .float ? staged.load(as: Float.self) : Float(Float16(bitPattern: staged.load(as: UInt16.self)))
    #expect(value == 0.75)
  }

  @Test("A queued graph stages its extra input too")
  func queued() throws {
    let fixture = try StagingCase(frameSkip: 4)
    let base = fixture.spec
    let spec = ModelSpec(
      sha256: base.sha256, nbytes: base.nbytes, frameSkip: 4, inputShapes: base.inputShapes + [NamedShape("behavior_cond", [1, 1])],
      outputShapes: base.outputShapes, outputSlices: base.outputSlices, checkpoint: nil)
    let engine = StagingEngine(fixture.inputs + [TensorSpec(name: "behavior_cond", type: .float16, shape: [1, 1])])
    let staging = try Staging.forModel(spec, engine: engine)
    let image = [UInt8](repeating: 0, count: spec.warpedBytes)
    var packed = [Float](repeating: 0, count: spec.packedCount)
    packed[spec.packedLayout.last!.range.lowerBound] = -1.5
    try image.withUnsafeBytes { frame in
      try packed.withUnsafeBytes { try staging.stage(warped: frame.baseAddress!, packed: $0.baseAddress!) }
    }
    #expect(Float(Float16(bitPattern: engine.hostInput("behavior_cond")!.load(as: UInt16.self))) == -1.5)
  }

  @Test("An extra input that is not a few floats is refused at load")
  func refuses() {
    // a camera frame where conditioning would be: far more than conditioning
    let big = Self.spec([NamedShape("full_frame", [1, 3, 1208, 1928])])
    #expect(big.oversizedInputs == ["full_frame"])
    #expect(throws: StagingError.self) { try Staging.forModel(big, engine: Self.engine(big)) }
    // a few values, but not floats
    let spec = Self.spec()
    #expect(throws: StagingError.self) { try Staging.forModel(spec, engine: Self.engine(spec, types: ["behavior_cond": .uint8])) }
    // at the limit is still conditioning
    let edge = Self.spec([NamedShape("edge", [ModelConstants.maxExtraElements])])
    #expect(edge.oversizedInputs.isEmpty)
    #expect(Self.spec([NamedShape("edge", [ModelConstants.maxExtraElements + 1])]).oversizedInputs == ["edge"])
  }
}
