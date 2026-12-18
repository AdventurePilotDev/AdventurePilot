#if os(Linux)
  import Foundation
  import JetlinkServer
  import Testing

  @testable import JetlinkLinux

  /// An AMD or Intel GPU's sensors, from sysfs as amdgpu and xe lay it out.
  @Suite("DRM telemetry")
  struct DrmTelemetryTests {
    /// An RX 7800 XT on amdgpu at card1, behind an integrated GPU at card0.
    static func amdgpu() -> Tree {
      let tree = Tree()
      tree.write("/sys/class/drm/card0/device/vendor", "0x1002\n")
      tree.write("/sys/class/drm/card0/device/device", "0x15bf\n")
      tree.makeDirectory("/sys/class/drm/card0-DP-1")
      let d = "/sys/class/drm/card1/device"
      tree.write("\(d)/vendor", "0x1002\n")
      tree.write("\(d)/device", "0x747e\n")
      tree.makeDirectory("/sys/bus/pci/drivers/amdgpu")
      tree.link("\(d)/driver", to: "../../../bus/pci/drivers/amdgpu")
      tree.write("\(d)/gpu_busy_percent", "87\n")
      tree.write("\(d)/pp_dpm_sclk", "0: 500Mhz \n1: 2430Mhz *\n2: 2565Mhz \n")
      let h = "\(d)/hwmon/hwmon3"
      tree.write("\(h)/name", "amdgpu\n")
      tree.write("\(h)/temp1_label", "edge\n")
      tree.write("\(h)/temp1_input", "61000\n")
      tree.write("\(h)/temp2_label", "junction\n")
      tree.write("\(h)/temp2_input", "78000\n")
      tree.write("\(h)/temp3_label", "mem\n")
      tree.write("\(h)/temp3_input", "70000\n")
      tree.write("\(h)/power1_average", "212000000\n")
      tree.write("\(h)/power1_cap", "263000000\n")
      tree.write("\(h)/pwm1", "102\n")
      return tree
    }

    /// An Arc B580 on xe, whose hwmon has an energy counter and no fan.
    static func xe() -> Tree {
      let tree = Tree()
      let d = "/sys/class/drm/card1/device"
      tree.write("\(d)/vendor", "0x8086\n")
      tree.write("\(d)/device", "0xe20b\n")
      tree.makeDirectory("/sys/bus/pci/drivers/xe")
      tree.link("\(d)/driver", to: "../../../bus/pci/drivers/xe")
      tree.write("\(d)/tile0/gt0/freq0/act_freq", "2850\n")
      let h = "\(d)/hwmon/hwmon5"
      tree.write("\(h)/name", "xe\n")
      tree.write("\(h)/temp2_label", "pkg\n")
      tree.write("\(h)/temp2_input", "55000\n")
      tree.write("\(h)/temp3_label", "vram\n")
      tree.write("\(h)/temp3_input", "60000\n")
      tree.write("\(h)/energy1_input", "1000000000\n")
      tree.write("\(h)/power1_max", "190000000\n")
      return tree
    }

    @Test("amdgpu: the card with the Vulkan GPU's IDs, in NVML's keys")
    func amd() throws {
      let tree = Self.amdgpu()
      let telemetry = try #require(DrmTelemetry(vendorID: 0x1002, deviceID: 0x747e, root: tree.root))
      #expect(telemetry.driver == "amdgpu")
      let sample = telemetry.read()
      #expect(sample["temp_c"] as? Double == 61.0, "the edge, not the junction")
      #expect(sample["memory_temp_c"] as? Double == 70.0)
      #expect(sample["power_w"] as? Double == 212.0)
      #expect(sample["power_limit_w"] as? Double == 263.0)
      #expect(sample["gpu_load_pct"] as? Int == 87)
      #expect(sample["gpu_clock_mhz"] as? Int == 2430)
      #expect(sample["fan_pct"] as? Int == 40)
      #expect(DrmTelemetry(vendorID: 0x1002, deviceID: 0x9999, root: tree.root) == nil)
    }

    @Test("xe: power from the energy counter's rate, the actual clock, no load or fan")
    func intel() throws {
      let tree = Self.xe()
      let now = Locked(100.0)
      let clock: @Sendable () -> TimeInterval = { now.value }
      let telemetry = try #require(DrmTelemetry(vendorID: 0x8086, deviceID: 0xe20b, root: tree.root, clock: clock))
      var sample = telemetry.read()
      #expect(sample["temp_c"] as? Double == 55.0)
      #expect(sample["memory_temp_c"] as? Double == 60.0)
      #expect(sample["power_w"] as? Double == 0, "one reading is no rate yet")
      #expect(sample["power_limit_w"] as? Double == 190.0)
      #expect(sample["gpu_clock_mhz"] as? Int == 2850)
      #expect(sample["gpu_load_pct"] as? Int == 0 && sample["fan_pct"] as? Int == 0)
      // 15 J in 0.1 s
      tree.write("/sys/class/drm/card1/device/hwmon/hwmon5/energy1_input", "1015000000\n")
      now.value = 100.1
      sample = telemetry.read()
      #expect(abs((sample["power_w"] as? Double ?? 0) - 150) < 0.01)
      // the same instant again keeps the last rate rather than dividing by zero
      #expect(abs((telemetry.read()["power_w"] as? Double ?? 0) - 150) < 0.01)
    }

    @Test("A LiteRT host reads its card's sysfs; without one it falls back to NVML")
    func picks() {
      let tree = Self.amdgpu()
      let lines = Lines()
      let noNVML: (Int) -> Result<NvmlTelemetry, NvmlUnavailable> = { _ in .failure(NvmlUnavailable(reason: "no libnvidia-ml.so.1")) }
      let drm = LinuxHost.DrmGPU(vendorID: 0x1002, deviceID: 0x747e, name: "AMD Radeon RX 7800 XT (RADV NAVI32)")
      let found = LinuxHost.telemetry(tegra: false, root: tree.root, gpu: 0, drm: drm, nvml: noNVML, log: lines.log)
      #expect(found?.name == "AMD Radeon RX 7800 XT (RADV NAVI32)" && found?.tegra == false)
      #expect(found?.read()["gpu_load_pct"] as? Int == 87)
      #expect(lines.count("telemetry from amdgpu sysfs") == 1)
      let missing = LinuxHost.DrmGPU(vendorID: 0x8086, deviceID: 0xe20b, name: "Arc")
      #expect(LinuxHost.telemetry(tegra: false, root: tree.root, gpu: 0, drm: missing, nvml: noNVML, log: lines.log) == nil)
      #expect(lines.count("no telemetry on this host") == 1)
    }
  }
#endif
