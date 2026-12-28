import Foundation
import Testing

@testable import JetlinkONNX

/// The rewrites that keep the policy on the Neural Engine, which are Swift's
/// alone: there is no Python output to hold them to, so each is held to the
/// graph it should leave.
@Suite struct NeuralEngineRewriteTests {
  /// Nothing is read from a source: every initializer here is owned.
  static var none: Source { Source(bytes: UnsafeRawBufferPointer(start: nil, count: 0)) }
  static let f16 = DataType.float16

  /// `Softmax(Where(mask, fill, scores))` over [1, 2, 3, 3], the mask through a Not or direct.
  static func attention(mask: [Bool], throughNot: Bool, fill: Float = -.infinity, reader: String = "Softmax") -> Graph {
    var g = OnnxGraphBuilder()
    g.input("scores", f16, [1, 2, 3, 3])
    g.bool("mask", [1, 1, 3, 3], mask)
    g.fp16("fill", [], [fill])
    if throughNot {
      g.node("Not", ["mask"], ["masked"])
      g.valueInfo("masked", DataType.bool, [1, 1, 3, 3])
    }
    g.node("Where", [throughNot ? "masked" : "mask", "fill", "scores"], ["filled"])
    g.node(reader, ["filled"], ["p"], reader == "Softmax" ? [.int("axis", -1)] : [])
    g.output("p", f16, [1, 2, 3, 3])
    return g.graph
  }

  static func values(_ t: Tensor) throws -> [Float] {
    try Elements.floats(Elements.littleEndian(t, none), as: t.elementType, for: t.key)
  }

  @Test func aMaskThroughANotBecomesAnAdd() throws {
    // The export's shape: the constant says what to keep, its Not what to fill.
    let keep = (0..<9).map { $0 / 3 >= $0 % 3 }
    var g = Self.attention(mask: keep, throughNot: true)
    #expect(try Patches.maskedFillAsAdd(&g, Self.none) == 1)
    #expect(g.nodes.map(\.op) == ["Add", "Softmax"])
    #expect(g.nodes[0].inputs == ["scores", "filled__mask"])
    #expect(g.nodes[0].outputs == ["filled"])
    #expect(g.initializers.map(\.key) == ["filled__mask"])
    #expect(!g.valueInfo.contains { $0.key == "masked" })
    let mask = g.initializers[0]
    #expect(mask.dims == [1, 1, 3, 3])
    #expect(mask.elementType == Self.f16)
    #expect(try Self.values(mask) == keep.map { $0 ? 0 : -10_000 })
  }

  @Test func aConstantConditionFillsWhereItIsTrue() throws {
    let fillHere = [false, true, true, false, false, true, false, false, false]
    var g = Self.attention(mask: fillHere, throughNot: false)
    #expect(try Patches.maskedFillAsAdd(&g, Self.none) == 1)
    #expect(g.nodes.map(\.op) == ["Add", "Softmax"])
    #expect(try Self.values(g.initializers[0]) == fillHere.map { $0 ? -10_000 : 0 })
  }

  @Test func whatAnAddWouldChangeStaysAWhere() throws {
    let keep = (0..<9).map { $0 / 3 >= $0 % 3 }
    // A row filled whole: its weights depend on the fill.
    var wholeRow = Self.attention(mask: [false, false, false] + Array(keep.dropFirst(3)), throughNot: true)
    #expect(try Patches.maskedFillAsAdd(&wholeRow, Self.none) == 0)
    #expect(wholeRow.nodes.map(\.op) == ["Not", "Where", "Softmax"])
    // A fill a score could reach.
    var small = Self.attention(mask: keep, throughNot: true, fill: -100)
    #expect(try Patches.maskedFillAsAdd(&small, Self.none) == 0)
    // A reader that is not a softmax sees the fill itself.
    var relu = Self.attention(mask: keep, throughNot: true, reader: "Relu")
    #expect(try Patches.maskedFillAsAdd(&relu, Self.none) == 0)
    #expect(relu.initializers.map(\.key) == ["mask", "fill"])
  }

  @Test func aFourAxisMatMulFoldsItsMiddleAxes() throws {
    var g = OnnxGraphBuilder()
    g.input("x", Self.f16, [1, 9, 32, 4])
    g.input("y", Self.f16, [1, 9, 4])
    g.fp16("w", [4, 6], [Float](repeating: 0.5, count: 24))
    g.node("MatMul", ["x", "w"], ["wide"])
    g.node("MatMul", ["y", "w"], ["narrow"])
    g.output("wide", Self.f16, [1, 9, 32, 6])
    g.output("narrow", Self.f16, [1, 9, 6])
    var graph = g.graph
    #expect(Patches.foldMatMulAxes(&graph) == 1)
    #expect(graph.nodes.map(\.op) == ["Reshape", "MatMul", "Reshape", "MatMul"])
    #expect(graph.nodes[0].inputs == ["x", "wide__folded_shape"])
    #expect(graph.nodes[1].inputs == ["wide__folded", "w"])
    #expect(graph.nodes[2].inputs == ["wide__product", "wide__out_shape"])
    #expect(graph.nodes[2].outputs == ["wide"])
    #expect(graph.nodes[3].inputs == ["y", "w"])
    let shapes = Dictionary(
      uniqueKeysWithValues: try graph.initializers.filter { $0.elementType == DataType.int64 }.map {
        ($0.key, try Elements.integers($0, Self.none))
      })
    #expect(shapes == ["wide__folded_shape": [1, 288, 4], "wide__out_shape": [1, 9, 32, 6]])
  }

  @Test func theRewritesAreForThePolicyOnTheNeuralEngineOnly() throws {
    let keep = (0..<9).map { $0 / 3 >= $0 % 3 }
    var g = OnnxGraphBuilder()
    g.graph = Self.attention(mask: keep, throughNot: true)
    let bytes = g.bytes
    let directory = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
    defer { try? FileManager.default.removeItem(at: directory) }
    try FileManager.default.createDirectory(at: directory, withIntermediateDirectories: true)
    let source = directory.appendingPathComponent("source.onnx")
    try Data(bytes).write(to: source)
    for (on, masks) in [(false, 0), (true, 1)] {
      let report = try CoreMLPreparation.prepare(
        source: source, into: directory.appendingPathComponent("\(on)"), layout: .whole, policyOnNeuralEngine: on, cacheKey: { $0 })
      #expect(report.masks == masks)
      #expect(report.folds == 0)
    }
  }
}

/// Constant gathers as slices (Patches.constantGathersAsSlices), held to the
/// graph they should leave and to the cases they must leave alone.
@Suite struct GatherAsSliceTests {
  static var none: Source { NeuralEngineRewriteTests.none }
  static let f16 = DataType.float16

  static func ints(_ g: Graph, _ name: String) throws -> [Int64] {
    try Elements.integers(try #require(g.initializers.first { $0.key == name }), none)
  }

  /// Lebowski's history pick: GatherND by [[-9]...[-1]] of [25, 1, 512], the last 9 rows.
  @Test func theLastRowsByGatherNDBecomeASlice() throws {
    var b = OnnxGraphBuilder()
    b.input("history", Self.f16, [25, 1, 512])
    b.int64("rows", Array(-9...(-1)), dims: [9, 1])
    b.node("GatherND", ["history", "rows"], ["recent"])
    b.output("recent", Self.f16, [9, 1, 512])
    var g = b.graph
    #expect(try Patches.constantGathersAsSlices(&g, Self.none) == 1)
    #expect(g.nodes.map(\.op) == ["Slice"])
    #expect(g.nodes[0].inputs == ["history", "recent__starts", "recent__ends", "recent__axes"])
    #expect(g.nodes[0].outputs == ["recent"])
    #expect(try Self.ints(g, "recent__starts") == [16] && Self.ints(g, "recent__ends") == [25] && Self.ints(g, "recent__axes") == [0])
  }

  /// Lebowski's last token: Gather(axis 1) by the scalar 8 of [1, 9, 512], to [1, 512].
  @Test func aScalarGatherBecomesASliceAndAReshape() throws {
    var b = OnnxGraphBuilder()
    b.input("tokens", Self.f16, [1, 9, 512])
    b.int64("last", [8], dims: [])
    b.node("Gather", ["tokens", "last"], ["select"], [.int("axis", 1)])
    b.output("select", Self.f16, [1, 512])
    var g = b.graph
    #expect(try Patches.constantGathersAsSlices(&g, Self.none) == 1)
    #expect(g.nodes.map(\.op) == ["Slice", "Reshape"])
    #expect(g.nodes[0].outputs == ["select__slice"] && g.nodes[1].outputs == ["select"])
    #expect(try Self.ints(g, "select__starts") == [8] && Self.ints(g, "select__ends") == [9] && Self.ints(g, "select__axes") == [1])
    #expect(try Self.ints(g, "select__shape") == [1, 512])
  }

  @Test func aRunOfIndicesBecomesASlice() throws {
    var b = OnnxGraphBuilder()
    b.input("x", Self.f16, [4, 6])
    b.int64("run", [-4, -3, -2], dims: [3])
    b.node("Gather", ["x", "run"], ["y"], [.int("axis", -1)])
    b.output("y", Self.f16, [4, 3])
    var g = b.graph
    #expect(try Patches.constantGathersAsSlices(&g, Self.none) == 1)
    #expect(g.nodes.map(\.op) == ["Slice"])
    #expect(try Self.ints(g, "y__starts") == [2] && Self.ints(g, "y__ends") == [5] && Self.ints(g, "y__axes") == [1])
  }

  /// Indices out of order or with gaps are a Slice for each run (GatherRunsTests);
  /// by a computed tensor, or batched, they stay gathers.
  @Test func whatASliceCannotSayStaysAGather() throws {
    for (indices, dims) in [([Int64(2), 0], [Int64(2)]), ([0, 2], [2])] {
      var b = OnnxGraphBuilder()
      b.input("x", Self.f16, [4, 6])
      b.int64("i", indices, dims: dims)
      b.node("Gather", ["x", "i"], ["y"])
      b.output("y", Self.f16, [2, 6])
      var g = b.graph
      #expect(try Patches.constantGathersAsSlices(&g, Self.none) == 1)
      #expect(g.nodes.map(\.op) == ["Slice", "Slice", "Concat"])
      #expect(try Self.ints(g, "y__run0__starts") == [indices[0]] && Self.ints(g, "y__run1__starts") == [indices[1]])
    }
    var b = OnnxGraphBuilder()
    b.input("x", Self.f16, [4, 6])
    b.input("i", DataType.int64, [2])
    b.node("Gather", ["x", "i"], ["y"])
    b.output("y", Self.f16, [2, 6])
    var g = b.graph
    #expect(try Patches.constantGathersAsSlices(&g, Self.none) == 0)
    var nd = OnnxGraphBuilder()
    nd.input("x", Self.f16, [2, 4, 6])
    nd.int64("rows", [0, 1], dims: [2, 1])
    nd.node("GatherND", ["x", "rows"], ["y"], [.int("batch_dims", 1)])
    nd.output("y", Self.f16, [2, 6])
    var h = nd.graph
    #expect(try Patches.constantGathersAsSlices(&h, Self.none) == 0)
  }
}

/// A Gather by a few runs of indices as Slices and a Concat
/// (Patches.constantGathersAsSlices).
@Suite struct GatherRunsTests {
  static var none: Source { NeuralEngineRewriteTests.none }
  static let f16 = DataType.float16

  /// Cinque Terre V3's desire history: windows of consecutive rows, each starting one later.
  @Test func windowsBecomeASliceEachAndAConcat() throws {
    var b = OnnxGraphBuilder()
    b.input("history", Self.f16, [1, 6, 8])
    b.int64("windows", [0, 1, 2, 3, 1, 2, 3, 4, 2, 3, 4, 5], dims: [12])
    b.node("Gather", ["history", "windows"], ["picked"], [.int("axis", 1)])
    b.output("picked", Self.f16, [1, 12, 8])
    var g = b.graph
    #expect(try Patches.constantGathersAsSlices(&g, Self.none) == 1)
    #expect(g.nodes.map(\.op) == ["Slice", "Slice", "Slice", "Concat"])
    #expect(g.nodes[3].inputs == ["picked__run0", "picked__run1", "picked__run2"] && g.nodes[3].outputs == ["picked"])
    #expect(g.nodes[3].attribute("axis")?.i == 1)
    for (run, start) in [Int64(0), 1, 2].enumerated() {
      #expect(g.nodes[run].inputs[0] == "history")
      #expect(try GatherAsSliceTests.ints(g, "picked__run\(run)__starts") == [start])
      #expect(try GatherAsSliceTests.ints(g, "picked__run\(run)__ends") == [start + 4])
      #expect(try GatherAsSliceTests.ints(g, "picked__run\(run)__axes") == [1])
    }
  }

  /// More runs than a Concat is worth, and a GatherND in runs, stay as they are.
  @Test func tooManyRunsStayAGather() throws {
    var b = OnnxGraphBuilder()
    b.input("x", Self.f16, [200, 4])
    b.int64("scattered", (0..<Int64(Patches.maxGatherRuns + 1)).map { $0 * 2 }, dims: [Int64(Patches.maxGatherRuns + 1)])
    b.node("Gather", ["x", "scattered"], ["y"])
    b.output("y", Self.f16, [Int64(Patches.maxGatherRuns + 1), 4])
    var g = b.graph
    #expect(try Patches.constantGathersAsSlices(&g, Self.none) == 0)
    #expect(g.nodes.map(\.op) == ["Gather"])
    var nd = OnnxGraphBuilder()
    nd.input("x", Self.f16, [6, 4])
    nd.int64("rows", [0, 1, 3, 4], dims: [4, 1])
    nd.node("GatherND", ["x", "rows"], ["y"])
    nd.output("y", Self.f16, [4, 4])
    var h = nd.graph
    #expect(try Patches.constantGathersAsSlices(&h, Self.none) == 0)
  }
}

/// A Slice that takes one input of a Concat back out (Patches.sliceOfConcatAsInput).
@Suite struct SliceOfConcatTests {
  static var none: Source { NeuralEngineRewriteTests.none }
  static let f16 = DataType.float16

  /// The stateful policy's shape: heads and the hidden state concatenated,
  /// cast to fp32 as `outputs`, and the hidden state sliced back out of it.
  static func policy(starts: Int64, ends: Int64, axes: Int64 = 1) -> Graph {
    var b = OnnxGraphBuilder()
    b.input("plan", f16, [1, 6])
    b.input("hidden", f16, [1, 16])
    b.fp16("pad", [1, 2], [0, 0])
    b.int64("starts", [starts])
    b.int64("ends", [ends])
    b.int64("axes", [axes])
    b.int64("steps", [1])
    b.node("Concat", ["plan", "hidden", "pad"], ["all"], [.int("axis", 1)])
    b.node("Cast", ["all"], ["outputs"], [.int("to", Int64(DataType.float))])
    b.node("Slice", ["outputs", "starts", "ends", "axes", "steps"], ["feature"])
    b.node("Unsqueeze", ["feature"], ["next"])
    b.valueInfo("all", f16, [1, 24])
    b.output("outputs", DataType.float, [1, 24])
    b.output("next", DataType.float, [1, 1, 16])
    return b.graph
  }

  @Test func theHiddenStateIsReadFromWhereItIsMade() throws {
    var g = Self.policy(starts: 6, ends: 22)
    #expect(try Patches.sliceOfConcatAsInput(&g, Self.none) == 1)
    #expect(g.nodes.map(\.op) == ["Concat", "Cast", "Cast", "Unsqueeze"])
    #expect(g.nodes[2].inputs == ["hidden"] && g.nodes[2].outputs == ["feature"])
    #expect(g.nodes[2].attribute("to")?.i == Int64(DataType.float))
  }

  /// Negative bounds count from the end, as Slice reads them.
  @Test func boundsFromTheEndCount() throws {
    var g = Self.policy(starts: -18, ends: -2, axes: -1)
    #expect(try Patches.sliceOfConcatAsInput(&g, Self.none) == 1)
    #expect(g.nodes[2].inputs == ["hidden"])
  }

  /// Part of an input, two inputs at once, or another axis stay a Slice.
  @Test func whatIsNotOneInputStaysASlice() throws {
    for (starts, ends, axes) in [(Int64(6), Int64(20), Int64(1)), (0, 22, 1), (7, 22, 1), (0, 1, 0)] {
      var g = Self.policy(starts: starts, ends: ends, axes: axes)
      #expect(try Patches.sliceOfConcatAsInput(&g, Self.none) == 0)
      #expect(g.nodes.map(\.op) == ["Concat", "Cast", "Slice", "Unsqueeze"])
    }
  }

  /// Without a Cast between, the readers take the input itself.
  @Test func aSliceOfTheConcatItselfGoes() throws {
    var b = OnnxGraphBuilder()
    b.input("a", Self.f16, [2, 3])
    b.input("b", Self.f16, [4, 3])
    b.int64("starts", [2])
    b.int64("ends", [6])
    b.int64("axes", [0])
    b.node("Concat", ["a", "b"], ["both"], [.int("axis", 0)])
    b.node("Slice", ["both", "starts", "ends", "axes"], ["tail"])
    b.node("Relu", ["tail"], ["y"])
    b.node("Relu", ["both"], ["z"])
    b.output("y", Self.f16, [4, 3])
    b.output("z", Self.f16, [6, 3])
    var g = b.graph
    #expect(try Patches.sliceOfConcatAsInput(&g, Self.none) == 1)
    #expect(g.nodes.map(\.op) == ["Concat", "Relu", "Relu"])
    #expect(g.nodes[1].inputs == ["b"])
  }
}

/// The policy's fp32 inputs and outputs as fp16 (Patches.floatEdgesAsFP16).
@Suite struct FloatEdgesTests {
  static let f16 = DataType.float16
  static let f32 = DataType.float

  /// A queue shifted in fp32 around an fp16 body, as the stateful policy has it.
  static func policy() -> OnnxGraphBuilder {
    var b = OnnxGraphBuilder()
    b.input("features", f16, [1, 4])
    b.input("state_q", f32, [3, 1, 4])
    b.int64("from", [1])
    b.int64("to", [3])
    b.int64("axis", [0])
    b.int64("row", [0])
    b.node("Slice", ["state_q", "from", "to", "axis"], ["kept"])
    b.node("Cast", ["kept"], ["kept16"], [.int("to", Int64(f16))])
    b.node("ReduceMean", ["kept16"], ["mean"], [.int("keepdims", 0)])
    b.node("Add", ["features", "mean"], ["sum"])
    b.node("Cast", ["sum"], ["outputs"], [.int("to", Int64(f32))])
    b.node("Cast", ["features"], ["new"], [.int("to", Int64(f32))])
    b.node("Unsqueeze", ["new", "row"], ["new_row"])
    b.node("Concat", ["kept", "new_row"], ["next_state_q"], [.int("axis", 0)])
    b.valueInfo("kept", f32, [2, 1, 4])
    b.valueInfo("kept16", f16, [2, 1, 4])
    b.valueInfo("sum", f16, [1, 4])
    b.valueInfo("new", f32, [1, 4])
    b.output("outputs", f32, [1, 4])
    b.output("next_state_q", f32, [3, 1, 4])
    return b
  }

  @Test func nothingIsLeftInFP32() throws {
    var g = Self.policy().graph
    #expect(Patches.floatEdgesAsFP16(&g) == 3)
    #expect((g.inputs + g.outputs + g.valueInfo).allSatisfy { $0.elemType == Self.f16 })
    // Each Cast was of fp16 to fp16 by then, and is gone: the output's takes its name with it.
    #expect(g.nodes.map(\.op) == ["Slice", "ReduceMean", "Add", "Unsqueeze", "Concat"])
    #expect(g.nodes[1].inputs == ["kept"])
    #expect(g.nodes[2].outputs == ["outputs"])
    #expect(g.nodes[3].inputs == ["features", "row"])
    #expect(g.outputs.map(\.key) == ["outputs", "next_state_q"])
  }

  /// An fp32 weight, or nothing in fp32 at the edges, leaves the part as it is.
  @Test func aPartThatComputesInFP32IsLeftAlone() throws {
    var b = Self.policy()
    b.fp32("weight", [1, 4], [1, 2, 3, 4])
    var g = b.graph
    #expect(Patches.floatEdgesAsFP16(&g) == 0)
    #expect(g.inputs[1].elemType == Self.f32 && g.nodes.count == 8)

    var plain = OnnxGraphBuilder()
    plain.input("x", Self.f16, [1, 4])
    plain.node("Relu", ["x"], ["y"])
    plain.output("y", Self.f16, [1, 4])
    var h = plain.graph
    #expect(Patches.floatEdgesAsFP16(&h) == 0)
  }

  /// A Cast of an integer to fp32 becomes one to fp16 and stays.
  @Test func aCastFromAnotherTypeStays() throws {
    var b = OnnxGraphBuilder()
    b.input("count", DataType.int64, [1, 4])
    b.input("x", Self.f32, [1, 4])
    b.node("Cast", ["count"], ["counted"], [.int("to", Int64(Self.f32))])
    b.node("Add", ["x", "counted"], ["y"])
    b.output("y", Self.f32, [1, 4])
    var g = b.graph
    #expect(Patches.floatEdgesAsFP16(&g) == 2)
    #expect(g.nodes.map(\.op) == ["Cast", "Add"])
    #expect(g.nodes[0].attribute("to")?.i == Int64(Self.f16))
  }
}
