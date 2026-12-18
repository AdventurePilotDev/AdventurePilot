import CLiteRt
import Foundation
import JetlinkServer

/// A GPU the system's Vulkan lists. On a Linux PC LiteRT's GPU accelerator
/// is WebGPU's, Dawn, which runs on Vulkan: an AMD or Intel GPU through
/// Mesa's RADV or ANV, or any other GPU with a Vulkan driver.
public struct VulkanGPU: Sendable, Equatable {
  /// VkPhysicalDeviceType.
  public enum Kind: Int32, Sendable {
    case other = 0, integrated, discrete, virtual, cpu

    var words: String {
      switch self {
      case .other: "other"
      case .integrated: "integrated"
      case .discrete: "discrete"
      case .virtual: "virtual"
      case .cpu: "CPU renderer"
      }
    }

    /// `pick`'s order: a discrete GPU first, a CPU renderer last.
    var rank: Int {
      switch self {
      case .discrete: 0
      case .integrated: 1
      case .virtual: 2
      case .other: 3
      case .cpu: 4
      }
    }
  }

  public let name: String
  public let vendorID: UInt32
  public let deviceID: UInt32
  public let kind: Kind
  /// The driver's own encoding of its release (`driverRelease`).
  public let driverVersion: UInt32
  /// What a driver changes whenever the programs it compiled stop being valid.
  public let pipelineCacheUUID: [UInt8]

  public init(name: String, vendorID: UInt32, deviceID: UInt32, kind: Kind, driverVersion: UInt32, pipelineCacheUUID: [UInt8]) {
    self.name = name
    self.vendorID = vendorID
    self.deviceID = deviceID
    self.kind = kind
    self.driverVersion = driverVersion
    self.pipelineCacheUUID = pipelineCacheUUID
  }

  /// "8086:e20b", as lspci and Mesa's MESA_VK_DEVICE_SELECT write it.
  public var pciID: String { String(format: "%04x:%04x", vendorID, deviceID) }

  /// The driver's release as it names it: NVIDIA's own 10.8.8.6 bit split,
  /// everyone else's VK_MAKE_API_VERSION (Mesa writes its release there).
  public var driverRelease: String {
    let v = driverVersion
    if vendorID == 0x10de { return "\(v >> 22).\((v >> 14) & 0xff).\((v >> 6) & 0xff)" }
    return "\(v >> 22).\((v >> 12) & 0x3ff).\(v & 0xfff)"
  }

  /// What the GPU's compiled programs are good for, the chip in a LiteRT
  /// artifact's tag: the GPU's name and its driver's pipeline cache UUID, so
  /// another card or a driver update compiles the model again.
  public var chip: String {
    "\(name) \(pipelineCacheUUID.prefix(4).map { String(format: "%02x", $0) }.joined())"
  }

  /// For the log: "AMD Radeon RX 7800 XT (RADV NAVI32), discrete, 1002:747e, driver 25.0.7".
  public var summary: String { "\(name), \(kind.words), \(pciID), driver \(driverRelease)" }

  /// Every GPU the system's Vulkan lists, in the loader's order.
  public static func all() throws -> [VulkanGPU] {
    var gpus = [jl_vulkan_gpu](repeating: jl_vulkan_gpu(), count: 16)
    var count = 0
    try LiteRtError.check(jl_vulkan_gpus(&gpus, gpus.count, &count))
    return gpus.prefix(min(count, gpus.count)).map { gpu in
      let name = withUnsafeBytes(of: gpu.name) { String(decoding: $0.prefix { $0 != 0 }, as: UTF8.self) }
      let uuid = withUnsafeBytes(of: gpu.pipeline_cache_uuid) { Array($0) }
      return VulkanGPU(
        name: name, vendorID: gpu.vendor_id, deviceID: gpu.device_id, kind: Kind(rawValue: gpu.type) ?? .other,
        driverVersion: gpu.driver_version, pipelineCacheUUID: uuid)
    }
  }

  /// The GPU LiteRT should run on: a discrete GPU before an integrated one
  /// before anything else, each in the loader's order. Mesa's CPU renderer
  /// (llvmpipe) only when `software` allows it, for the tests: it reports
  /// itself as a GPU and runs at a fraction of the CPU backend's speed.
  public static func pick(_ gpus: [VulkanGPU], software: Bool = false) -> VulkanGPU? {
    gpus
      .filter { software || $0.kind != .cpu }
      .enumerated()
      .min { ($0.element.kind.rank, $0.offset) < ($1.element.kind.rank, $1.offset) }?
      .element
  }

  /// Mesa's device-select layer reads this as the instance is made, and
  /// with the "!" hides every other GPU: so Dawn, which takes the first
  /// adapter it likes, gets the one `pick` chose rather than an integrated
  /// GPU or llvmpipe. Other vendors' drivers ignore it.
  public static let selectVariable = "MESA_VK_DEVICE_SELECT"

  /// Lets the tests run LiteRT's GPU path on Mesa's llvmpipe, where a CI
  /// runner has no GPU.
  public static let softwareVariable = "JETLINK_LITERT_SOFTWARE_VULKAN"

  /// The GPU LiteRT's WebGPU accelerator will run on, pinned for Dawn unless
  /// $MESA_VK_DEVICE_SELECT already names one, or why there is none. Called
  /// before LiteRT opens, while the process has no other threads that read
  /// the environment.
  public static func forLiteRT(
    list: () throws -> [VulkanGPU] = all, environment: [String: String] = ProcessInfo.processInfo.environment,
    setenv set: (String, String) -> Void = { setenv($0, $1, 1) }
  ) throws -> VulkanGPU {
    let gpus: [VulkanGPU]
    do {
      gpus = try list()
    } catch {
      throw LiteRtError("LiteRT's GPU runs on Vulkan here, and \(error) (on Ubuntu: sudo apt install libvulkan1 mesa-vulkan-drivers)")
    }
    let software = !(environment[softwareVariable] ?? "").isEmpty
    guard let gpu = pick(gpus, software: software) else {
      let found = gpus.isEmpty ? "no GPU at all" : "only \(gpus.map(\.summary).joined(separator: "; "))"
      throw LiteRtError(
        "Vulkan lists \(found): no GPU LiteRT can run on. Check that the GPU's kernel driver is loaded (amdgpu, xe or i915) "
          + "and its Vulkan driver installed (on Ubuntu: sudo apt install mesa-vulkan-drivers)")
    }
    // llvmpipe needs no pinning, and its vendor ID (0x10005) is no PCI one
    if (environment[selectVariable] ?? "").isEmpty && gpu.kind != .cpu {
      set(selectVariable, "\(gpu.pciID)!")
    }
    return gpu
  }
}
