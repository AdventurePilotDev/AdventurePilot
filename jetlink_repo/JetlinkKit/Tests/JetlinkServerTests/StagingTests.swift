import Foundation
import Testing

@testable import JetlinkServer

@Suite("Staging")
struct StagingTests {
  @Test("A frame in parts is whole when every byte came once, in any order")
  func arrivingWhole() {
    var arriving = Arriving(size: 100)
    // #expect takes no mutating call
    func add(_ range: Range<Int>) -> Bool { (try? arriving.add(offset: range.lowerBound, count: range.count)) != nil }
    #expect(!arriving.complete(7))
    arriving.begin(frame: 7, total: 100, restart: false)
    #expect(add(60..<100))
    #expect(add(0..<20))
    #expect(!arriving.complete(7) && arriving.staged == 60)
    #expect(add(20..<60))
    #expect(arriving.complete(7) && !arriving.complete(8) && arriving.staged == 100)
    // a piece that brings nothing changes nothing
    #expect(add(50..<50))
    #expect(arriving.complete(7))
    arriving.clear()
    #expect(!arriving.complete(7))
    // and nothing adds to a frame that was taken
    #expect(!add(0..<10))
    arriving.begin(frame: 7, total: 100, restart: false)
    #expect(arriving.staged == 0 && !arriving.complete(7))
  }

  @Test("Bytes sent twice, a total that is not the frame's, or parts of no frame never make a frame whole")
  func arrivingRefuses() {
    var arriving = Arriving(size: 100)
    // #expect takes no mutating call
    func add(_ range: Range<Int>) -> Bool { (try? arriving.add(offset: range.lowerBound, count: range.count)) != nil }
    // no frame is arriving
    #expect(!add(0..<100))
    // the first half twice is 100 bytes, and half a frame
    arriving.begin(frame: 1, total: 100, restart: false)
    #expect(add(0..<50))
    #expect(!add(0..<50))
    #expect(arriving.broken && !arriving.complete(1))
    // and stays short whatever comes after, until it starts over
    #expect(!add(50..<100))
    arriving.begin(frame: 1, total: 100, restart: true)
    #expect(add(0..<100) && arriving.complete(1))
    // an overlap from either side
    arriving.begin(frame: 2, total: 100, restart: false)
    #expect(add(40..<60))
    #expect(!add(59..<70))
    arriving.begin(frame: 3, total: 100, restart: false)
    #expect(add(40..<60))
    #expect(!add(30..<41))
    // a total that is not the frame's size
    for total in [10, 99, 101, 0] {
      arriving.begin(frame: 4, total: total, restart: true)
      #expect(!add(0..<min(total, 100)))
      #expect(!arriving.complete(4))
    }
    // outside the frame
    arriving.begin(frame: 5, total: 100, restart: true)
    #expect(!add(90..<101))
    // another frame's first part starts the count over
    arriving.begin(frame: 6, total: 100, restart: false)
    #expect(add(0..<100) && arriving.complete(6) && !arriving.complete(5))
  }

  @Test("Parts scattered without end break the frame rather than grow the record")
  func arrivingBounded() {
    var arriving = Arriving(size: 1000)
    arriving.begin(frame: 1, total: 1000, restart: false)
    var accepted = 0
    for i in 0..<400 where (try? arriving.add(offset: i * 2, count: 1)) != nil {
      accepted += 1
    }
    #expect(accepted == Arriving.maxRanges && arriving.broken)
  }

  @Test("A whole frame, or the request that takes it, leaves no frame arriving")
  func arrivingTaken() throws {
    let fixture = try StagingCase(frameSkip: 4)
    // the queues write into the engine's buffers and do not keep the engine
    let engine = StagingEngine(fixture.inputs)
    defer { withExtendedLifetime(engine) {} }
    let staging: any FrameStaging = try PolicyQueues(spec: fixture.spec, engine: engine)
    let size = staging.layout.warpedBytes
    let image = [UInt8](repeating: 3, count: size)
    let packed = [Float](repeating: 0, count: fixture.spec.packedCount)
    func bring(_ frame: UInt32) throws {
      staging.arriving.begin(frame: frame, total: size, restart: false)
      try image.withUnsafeBytes { try staging.stage(part: $0.baseAddress!, offset: 0, count: size) }
    }
    try bring(1)
    #expect(staging.arriving.complete(1))
    // a whole frame written over it
    try image.withUnsafeBytes { w in try packed.withUnsafeBytes { try staging.stage(warped: w.baseAddress!, packed: $0.baseAddress!) } }
    #expect(!staging.arriving.complete(1))
    // the request that takes it
    try bring(2)
    try packed.withUnsafeBytes { try staging.stage(packed: $0.baseAddress!) }
    #expect(!staging.arriving.complete(2))
    // a piece that came already is refused, and says so
    try bring(3)
    #expect(throws: StagingError.self) { try image.withUnsafeBytes { try staging.stage(part: $0.baseAddress!, offset: 0, count: 8) } }
    #expect(!staging.arriving.complete(3))
  }

  /// A queued graph cannot run without the hidden state to feed back.
  @Test("A queued graph with no hidden_state of the feature size is refused at load")
  func needsHiddenState() throws {
    let fixture = try StagingCase(frameSkip: 4)
    let spec = fixture.spec
    for slices in [[NamedSlice("plan", 0..<16)], [NamedSlice("hidden_state", 32..<60)]] {
      let other = ModelSpec(
        sha256: spec.sha256, nbytes: spec.nbytes, frameSkip: 4, inputShapes: spec.inputShapes, outputShapes: spec.outputShapes,
        outputSlices: slices, checkpoint: nil)
      #expect(throws: StagingError.self) { try PolicyQueues(spec: other, engine: StagingEngine(fixture.inputs)) }
    }
  }

  /// numpy's max, which `sample_desire` takes over each group of frame_skip
  /// frames: a NaN wins wherever it is, the first of two NaNs stays, of two
  /// equal values (0 and -0) the first stays, and whatever wins keeps its
  /// float16 bits. Each column below is one such group, pushed oldest first.
  @Test("Desire is sampled as numpy's max takes it, NaN and signed zeros included", arguments: [ElementType.float16, .float])
  func desireMax(type: ElementType) throws {
    let fixture = try StagingCase(frameSkip: 4) { $0 == "desire_pulse" ? type : .float16 }
    let spec = fixture.spec
    let engine = StagingEngine(fixture.inputs)
    let staging = try PolicyQueues(spec: spec, engine: engine)
    let nan = Float(bitPattern: 0x7FC0_0000)
    // column: the four frames' values, and the float16 numpy's max gives
    let columns: [([Float], UInt16)] = [
      ([1, nan, 2, 3], 0x7E00),
      ([1, Float(bitPattern: 0x7FC0_2000), Float(bitPattern: 0x7FC0_4000), 6], 0x7E01),
      ([0, -0.0, -1, -2], 0x0000),
      ([-0.0, 0, -1, -2], 0x8000),
      ([1, 3, 2, -1], 0x4200),
      ([Float(bitPattern: 0xFFC0_0000), 1, 2, 3], 0xFE00),
      ([-.infinity, -5, nan, 7], 0x7E00),
      ([2, .infinity, 3, 4], 0x7C00),
    ]
    let width = try #require(spec.input("desire_pulse")?.last)
    #expect(width == columns.count)
    let desire = try #require(spec.packedLayout.first { $0.name == "desire" }).range
    let warped = [UInt8](repeating: 0, count: spec.warpedBytes)
    var packed = [Float](repeating: 0, count: spec.packedCount)
    staging.reset()
    for frame in 0..<4 {
      for (column, (values, _)) in columns.enumerated() {
        packed[desire.lowerBound + column] = values[frame]
      }
      try warped.withUnsafeBytes { w in try packed.withUnsafeBytes { p in try staging.stage(warped: w.baseAddress!, packed: p.baseAddress!) } }
    }
    // The four frames fill the newest group; the older ones are still the
    // zeros a reset leaves.
    let out = engine.hostInput("desire_pulse")!
    let count = spec.input("desire_pulse")!.reduce(1, *)
    let got: [UInt16] = (0..<count).map { i in
      type == .float16 ? out.load(fromByteOffset: 2 * i, as: UInt16.self) : Float16(out.load(fromByteOffset: 4 * i, as: Float.self)).bitPattern
    }
    #expect(got.dropLast(width).allSatisfy { $0 == 0 })
    #expect(Array(got.suffix(width)) == columns.map(\.1))
  }
}
