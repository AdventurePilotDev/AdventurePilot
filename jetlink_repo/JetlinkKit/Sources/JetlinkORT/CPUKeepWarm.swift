import Foundation

/// Keeps the CPU clocked up between the frames of a Neural Engine session.
///
/// Paced at 20 Hz on an M1 Pro, the Neural Engine build ran 39.3 ms mean and
/// 53.9 ms p99, against 30 ms back to back; one busy CPU core made it 32.1
/// and 36.3. The CPU side of the prediction (CoreML's dispatch and the ops
/// it leaves on the CPU) runs slowly once the clocks drop, and they drop
/// within milliseconds. Keeping the Neural Engine busy, or the CPU busy only
/// around each frame, did not help.
///
/// So while frames arrive, a thread at the frame path's priority is busy in
/// the gaps between them, and rests while the engine works on one. Busy
/// through the work as well, as it first was, it took from the frame it was
/// there for where the whole model is on the Neural Engine: an M1 Pro ran
/// 30.1 ms mean and 35.0 p99 that way against 23.9 and 27.2 resting, an
/// iPhone 13 mini 38.0 and 41.8 against 32.9 and 36.8, and the iPhone once
/// hot slid to 48 ms where resting it held 34. With the policy on the GPU it
/// made no difference.
///
/// It does no useful work, touches nothing of the model's, and stops a second
/// after the last frame. It costs the gaps' share of one CPU core's power
/// while driving.
final class CPUKeepWarm: @unchecked Sendable {
  static let idleSeconds = 1.0
  private let condition = NSCondition()
  /// The engine is running a frame, or a part of one.
  private var working = false
  /// When it last finished.
  private var lastWork = 0.0
  private var closed = false
  /// Where the spin's arithmetic lands, so the compiler keeps it.
  private var sink: UInt64 = 0
  private var lookCount = 0

  init() {
    let thread = Thread { [weak self] in self?.loop() }
    thread.name = "jetlink-cpu-keepwarm"
    thread.qualityOfService = .userInteractive
    thread.start()
  }

  /// The engine starts on a frame: the thread rests until `workEnded()`.
  func workStarted() {
    condition.lock()
    working = true
    condition.unlock()
  }

  /// The engine is done with it: busy again until the next, or for `idleSeconds`.
  func workEnded() {
    condition.lock()
    working = false
    lastWork = ProcessInfo.processInfo.systemUptime
    condition.signal()
    condition.unlock()
  }

  func close() {
    condition.lock()
    closed = true
    condition.signal()
    condition.unlock()
  }

  /// How many times the thread has looked up from being busy, for the tests:
  /// it rises while the thread is busy and stands still while it rests.
  var looks: Int {
    condition.lock()
    defer { condition.unlock() }
    return lookCount
  }

  /// One look at the state from the busy thread: whether to stop being busy.
  private func mustRest() -> Bool {
    condition.lock()
    defer { condition.unlock() }
    lookCount += 1
    return closed || working
  }

  private func loop() {
    while true {
      condition.lock()
      while !closed && (working || ProcessInfo.processInfo.systemUptime - lastWork > CPUKeepWarm.idleSeconds) {
        condition.wait()
      }
      if closed {
        condition.unlock()
        return
      }
      let last = lastWork
      condition.unlock()
      // Busy until frames stop.
      spin(until: last + CPUKeepWarm.idleSeconds)
    }
  }

  /// Busy until `end`, the engine's next work, or a close.
  private func spin(until end: Double) {
    var x: UInt64 = 0x9E37_79B9_7F4A_7C15
    var n = 0
    while ProcessInfo.processInfo.systemUptime < end {
      // Some arithmetic the compiler cannot drop, and now and then a look at the state.
      for _ in 0..<256 { x = x &* 6_364_136_223_846_793_005 &+ 1 }
      n += 1
      if n % 16 == 0 && mustRest() { break }
    }
    condition.lock()
    sink ^= x
    condition.unlock()
  }
}
