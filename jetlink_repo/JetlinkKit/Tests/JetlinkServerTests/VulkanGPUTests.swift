import Foundation
import Testing

@testable import JetlinkLiteRT
@testable import JetlinkServer

/// The GPU LiteRT's WebGPU accelerator gets on a Linux PC: chosen from what
/// Vulkan lists, pinned for Dawn, and named in the artifact's tag.
struct VulkanGPUTests {
  /// Ryzen 7 7840HS's 780M and an RX 7800 XT, as RADV lists them, and Mesa's
  /// llvmpipe, which every Mesa install has.
  static let integrated = VulkanGPU(
    name: "AMD Radeon 780M (RADV PHOENIX)", vendorID: 0x1002, deviceID: 0x15bf, kind: .integrated,
    driverVersion: (25 << 22) | (0 << 12) | 7, pipelineCacheUUID: Array(repeating: 0x11, count: 16))
  static let discrete = VulkanGPU(
    name: "AMD Radeon RX 7800 XT (RADV NAVI32)", vendorID: 0x1002, deviceID: 0x747e, kind: .discrete,
    driverVersion: (25 << 22) | (0 << 12) | 7, pipelineCacheUUID: [0xab, 0xcd, 0xef, 0x01] + Array(repeating: 0, count: 12))
  static let arc = VulkanGPU(
    name: "Intel(R) Arc(tm) B580 Graphics (BMG G21)", vendorID: 0x8086, deviceID: 0xe20b, kind: .discrete,
    driverVersion: (26 << 22) | (3 << 12) | 2, pipelineCacheUUID: Array(repeating: 0x22, count: 16))
  static let llvmpipe = VulkanGPU(
    name: "llvmpipe (LLVM 19.1.1, 256 bits)", vendorID: 0x10005, deviceID: 0, kind: .cpu,
    driverVersion: (24 << 22) | (2 << 12) | 8, pipelineCacheUUID: Array(repeating: 0x33, count: 16))

  @Test("A discrete GPU before an integrated one, whatever the loader's order; llvmpipe never unless allowed")
  func picks() {
    #expect(VulkanGPU.pick([Self.llvmpipe, Self.integrated, Self.discrete]) == Self.discrete)
    #expect(VulkanGPU.pick([Self.llvmpipe, Self.integrated]) == Self.integrated)
    #expect(VulkanGPU.pick([Self.discrete, Self.arc]) == Self.discrete, "two of a kind: the loader's first")
    #expect(VulkanGPU.pick([Self.llvmpipe]) == nil)
    #expect(VulkanGPU.pick([Self.llvmpipe], software: true) == Self.llvmpipe)
    #expect(VulkanGPU.pick([Self.llvmpipe, Self.integrated], software: true) == Self.integrated)
    #expect(VulkanGPU.pick([]) == nil)
  }

  @Test("Names: PCI IDs as Mesa takes them, the driver's release, a chip the driver's cache UUID keys")
  func names() {
    #expect(Self.arc.pciID == "8086:e20b")
    #expect(Self.arc.driverRelease == "26.3.2")
    #expect(Self.discrete.chip == "AMD Radeon RX 7800 XT (RADV NAVI32) abcdef01")
    #expect(Self.arc.summary == "Intel(R) Arc(tm) B580 Graphics (BMG G21), discrete, 8086:e20b, driver 26.3.2")
    // NVIDIA's own split: 580.95.5 is (580 << 22) | (95 << 14) | (5 << 6)
    let nvidia = VulkanGPU(
      name: "NVIDIA GeForce GTX 1080", vendorID: 0x10de, deviceID: 0x1b80, kind: .discrete, driverVersion: (580 << 22) | (95 << 14) | (5 << 6),
      pipelineCacheUUID: Array(repeating: 0, count: 16))
    #expect(nvidia.driverRelease == "580.95.5")
  }

  @Test("Another card or a driver update is another artifact: the chip is in the device tag")
  func tagFollowsTheDriver() {
    let backend = LiteRtBackend(profile: .gpu, preparer: ONNXPreparer(), vulkan: Self.discrete)
    #expect(backend.deviceTag() == "gpu-AMD_Radeon_RX_7800_XT__RADV_NAVI32__abcdef01")
    let updated = VulkanGPU(
      name: Self.discrete.name, vendorID: 0x1002, deviceID: 0x747e, kind: .discrete, driverVersion: (25 << 22) | (1 << 12),
      pipelineCacheUUID: Array(repeating: 0x44, count: 16))
    #expect(LiteRtBackend(profile: .gpu, preparer: ONNXPreparer(), vulkan: updated).deviceTag() != backend.deviceTag())
    #expect(LiteRtBackend(profile: .gpu, preparer: ONNXPreparer(), chip: "Tensor G5", vulkan: Self.discrete).deviceTag() == "gpu-Tensor_G5")
  }

  @Test("Dawn is pointed at the chosen GPU, unless MESA_VK_DEVICE_SELECT already names one")
  func pinsForDawn() throws {
    var set: [String: String] = [:]
    let gpu = try VulkanGPU.forLiteRT(list: { [Self.llvmpipe, Self.integrated, Self.discrete] }, environment: [:]) { set[$0] = $1 }
    #expect(gpu == Self.discrete)
    #expect(set == ["MESA_VK_DEVICE_SELECT": "1002:747e!"])

    set = [:]
    _ = try VulkanGPU.forLiteRT(list: { [Self.integrated] }, environment: ["MESA_VK_DEVICE_SELECT": "1002:15bf"]) { set[$0] = $1 }
    #expect(set.isEmpty, "the user's choice stands")

    set = [:]
    let software = try VulkanGPU.forLiteRT(list: { [Self.llvmpipe] }, environment: ["JETLINK_LITERT_SOFTWARE_VULKAN": "1"]) { set[$0] = $1 }
    #expect(software == Self.llvmpipe && set.isEmpty, "llvmpipe for the tests, and nothing to pin")
  }

  @Test("No GPU, or no Vulkan, is refused in words a user can act on")
  func refuses() {
    #expect {
      try VulkanGPU.forLiteRT(list: { [Self.llvmpipe] }, environment: [:]) { _, _ in }
    } throws: {
      "\($0)".contains("only llvmpipe (LLVM 19.1.1, 256 bits), CPU renderer") && "\($0)".contains("mesa-vulkan-drivers")
    }
    #expect {
      try VulkanGPU.forLiteRT(list: { [] }, environment: [:]) { _, _ in }
    } throws: {
      "\($0)".contains("no GPU at all")
    }
    #expect {
      try VulkanGPU.forLiteRT(list: { throw LiteRtError("cannot open libvulkan.so.1, the system's Vulkan loader: not found") }, environment: [:]) { _, _ in }
    } throws: {
      "\($0)".contains("runs on Vulkan here, and cannot open libvulkan.so.1") && "\($0)".contains("libvulkan1")
    }
  }

  #if os(Linux)
    /// The probe against a real Vulkan: CI's Mesa llvmpipe, where the job
    /// sets JETLINK_LITERT_SOFTWARE_VULKAN. Reads what the struct layout
    /// gets right: a name, Mesa's vendor ID, the CPU type.
    @Test("The probe lists Mesa's llvmpipe as a CPU renderer", .enabled(if: !(ProcessInfo.processInfo.environment[VulkanGPU.softwareVariable] ?? "").isEmpty))
    func realVulkan() throws {
      let gpus = try VulkanGPU.all()
      let llvmpipe = try #require(gpus.first { $0.name.hasPrefix("llvmpipe") }, "\(gpus)")
      #expect(llvmpipe.kind == .cpu && llvmpipe.vendorID == 0x10005)
      #expect(llvmpipe.pipelineCacheUUID.count == 16 && llvmpipe.pipelineCacheUUID.contains { $0 != 0 })
      #expect(VulkanGPU.pick(gpus) == gpus.first { $0.kind != .cpu }, "never llvmpipe")
    }
  #endif

  #if !os(Linux)
    @Test("Off Linux the probe says it looks on Linux only")
    func linuxOnly() {
      #expect(throws: LiteRtError.self) { try VulkanGPU.all() }
    }
  #endif
}
