#if os(Linux)
  import Foundation
  import JetlinkServer

  /// A Jetson's or a Linux PC's side of the server: what jetlink-server passes
  /// it besides the backend and the gadget, `SysfsGadget`.
  public enum LinuxHost {
    /// The server's hooks on this machine: `telemetry`'s readings, the
    /// sleeper, the poweroff. `sleepAfter` is what was asked for; the hooks
    /// say what the host will do: 0 when it cannot suspend.
    public static func hooks(sleepAfter: Double, poweroff: Bool, telemetry: GPUTelemetry?) -> ServerHooks {
      hooks(sleepAfter: sleepAfter, poweroff: poweroff, telemetry: telemetry, root: .system)
    }

    static func hooks(
      sleepAfter: Double, poweroff: Bool, telemetry: GPUTelemetry?, root: HostRoot, log: ServerLog = ServerLog(category: "linux")
    ) -> ServerHooks {
      var hooks = ServerHooks()
      if let telemetry {
        hooks.telemetry = telemetry.read
        hooks.thermal = thermal(telemetry)
      }

      // Made whether or not this server sleeps, so `jetlink caffeinate`
      // always has something to hold.
      let lockPath = root.path(Sleeper.awakeLock)
      var lockError: KernelError?
      do throws(KernelError) {
        try Sleeper.createAwakeLock(lockPath)
      } catch {
        lockError = error
      }
      if sleepAfter > 0 {
        if Platform.canSuspend(root) {
          let sleeper = Sleeper(after: sleepAfter, root: root, lockPath: lockPath)
          hooks.gadgetIdle = { sleeper.handle($0) }
          hooks.sleepAfter = sleepAfter
          log.info("will suspend after \(Int(sleepAfter)) s without a gadget")
          if let lockError { log.warning("jetlink caffeinate cannot hold this box awake: \(lockError)") }
        } else {
          log.warning("--sleep-after needs /sys/power/state, which this host has not got: not suspending")
        }
      }
      hooks.shutdown = PowerOff.hook(enabled: poweroff)
      return hooks
    }

    /// The benchmark's thermal state from the GPU's temperature, a Jetson's
    /// junction: nominal below 80 °C, fair from 80, serious from 90, and
    /// critical from 99, where an Orin starts throttling.
    public static func thermal(_ telemetry: GPUTelemetry?) -> @Sendable () -> String {
      {
        guard let celsius = telemetry?.read()["temp_c"] as? Double, celsius > 0 else { return "unknown" }
        switch celsius {
        case ..<80: return "nominal"
        case ..<90: return "fair"
        case ..<99: return "serious"
        default: return "critical"
        }
      }
    }

    /// A GPU the server runs on through Vulkan (LiteRT), by its PCI IDs:
    /// whose DRM sysfs `DrmTelemetry` reads.
    public struct DrmGPU: Sendable {
      public let vendorID: UInt32
      public let deviceID: UInt32
      public let name: String

      public init(vendorID: UInt32, deviceID: UInt32, name: String) {
        self.vendorID = vendorID
        self.deviceID = deviceID
        self.name = name
      }
    }

    /// Tegra sysfs on a Jetson; else the DRM sysfs of `drm`, the AMD or Intel
    /// GPU LiteRT runs on; else NVML for CUDA device `gpu` where the driver
    /// has it; else none, which the comma is told as `{}` rather than zeros.
    public static func telemetry(gpu: Int, drm: DrmGPU? = nil) -> GPUTelemetry? {
      telemetry(tegra: Platform.isTegra(), root: .system, gpu: gpu, drm: drm, nvml: NvmlTelemetry.open, log: ServerLog(category: "linux"))
    }

    static func telemetry(
      tegra: Bool, root: HostRoot, gpu: Int, drm: DrmGPU? = nil, nvml: (Int) -> Result<NvmlTelemetry, NvmlUnavailable>, log: ServerLog
    ) -> GPUTelemetry? {
      if tegra {
        let telemetry = TegraTelemetry(root: root)
        log.info("telemetry from Tegra sysfs")
        return GPUTelemetry(read: { telemetry.read() }, name: nil, tegra: true)
      }
      if let drm, let telemetry = DrmTelemetry(vendorID: drm.vendorID, deviceID: drm.deviceID, root: root) {
        log.info("telemetry from \(telemetry.driver) sysfs for \(drm.name)")
        return GPUTelemetry(read: { telemetry.read() }, name: drm.name, tegra: false)
      }
      switch nvml(gpu) {
      case .success(let telemetry):
        log.info("telemetry from NVML on GPU \(gpu) (\(telemetry.name ?? "unnamed"))")
        return GPUTelemetry(read: { telemetry.read() }, name: telemetry.name, tegra: false)
      case .failure(let why):
        log.info("no telemetry on this host: \(why)")
        return nil
      }
    }
  }

  /// The GPU's readings in the keys the comma logs, from the one source this
  /// host has: the telemetry hook and the status page's hardware panel read
  /// the same one.
  public struct GPUTelemetry: Sendable {
    public let read: @Sendable () -> [String: Any]
    /// NVML's name for the GPU; nil on a Jetson, whose device tree names it.
    public let name: String?
    public let tegra: Bool
  }
#endif
