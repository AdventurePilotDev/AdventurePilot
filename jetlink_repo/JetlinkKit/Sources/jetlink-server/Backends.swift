#if os(macOS) || os(Linux)
  import ArgumentParser
  import Foundation
  import JetlinkLiteRT
  import JetlinkORT
  import JetlinkServer
  #if os(Linux)
    import JetlinkLinux
    import JetlinkTRT
  #endif

  /// What runs the model. `auto` is TensorRT where it loads; on Linux then
  /// LiteRT on a Vulkan GPU (AMD, Intel); then onnxruntime.
  enum BackendName: String, CaseIterable, ExpressibleByArgument {
    case auto, trt, ort, litert
  }

  /// --backend and --device, as every command that runs a model takes them.
  struct BackendArguments: ParsableArguments {
    @Option(
      help:
        "auto, trt, ort or litert. auto takes TensorRT where it loads, then on Linux LiteRT on a Vulkan GPU, else onnxruntime; a named one that cannot run here is an error."
    )
    var backend = BackendName.auto
    @Option(
      help: ArgumentHelp(
        "trt: a CUDA device index (0). ort: ane (default), ane-both, ane-whole, coreml or cpu on a Mac; cpu on Linux. litert: gpu (default) or cpu (npu is Android's).",
        valueName: "device"))
    var device: String?
    @Flag(help: "TensorRT: time each launch with CUDA events and log their spread every 1,200 frames.")
    var gpuTiming = false
    @Option(
      help: ArgumentHelp(
        "TensorRT's libraries, a self-contained copy of libnvinfer, its ONNX parser and plugins. Default: lib/tensorrt beside bin/ when it is there, else the loader path (a Jetson's JetPack).",
        valueName: "dir"))
    var tensorrtLibs: String?
    @Option(
      help: ArgumentHelp(
        "LiteRT's libraries, libLiteRt and its GPU accelerator (the ai-edge-litert 2.2.0 wheel's). Default: $JETLINK_LITERT_DIR, else lib/litert beside bin/ when it is there.",
        valueName: "dir"))
    var litertLibs: String?

    /// The options, with "auto" read as each backend's default device.
    func options(keepAlive: Bool = true, keepCPUWarm: Bool = true) -> BackendOptions {
      BackendOptions(
        device: device == "auto" ? nil : device, keepAlive: keepAlive, keepCPUWarm: keepCPUWarm, gpuTiming: gpuTiming,
        tensorrtLibs: tensorrtLibs ?? bundledTensorRT(),
        litertLibs: litertLibs ?? LiteRtRuntime.environmentDirectory ?? bundled("lib/litert"))
    }

    /// The backend asked for; with none, logs why and exits 1. `auto` logs
    /// why it passed over each one it did not take.
    func pick(keepAlive: Bool = true, keepCPUWarm: Bool = true) throws -> any EngineBackend {
      let log = ServerLog(category: "main")
      let backend: any EngineBackend
      do {
        backend = try options(keepAlive: keepAlive, keepCPUWarm: keepCPUWarm).pick(self.backend) { name, why in
          log.info("not using \(name.rawValue): \(why)")
        }
      } catch {
        log.error("\(error)")
        throw ExitCode.failure
      }
      if gpuTiming && backend.name != BackendName.trt.rawValue {
        log.warning("--gpu-timing times TensorRT's launches; \(backend.name) has no such timing")
      }
      return backend
    }
  }

  /// What the backends read from the command line.
  struct BackendOptions {
    /// trt: a CUDA device index. ort: ane, ane-both, ane-whole, coreml or cpu on a Mac,
    /// cpu on Linux. litert: gpu or cpu. nil for each one's default.
    var device: String?
    var keepAlive = true
    var keepCPUWarm = true
    var gpuTiming = false
    /// Where TensorRT's libraries are; nil for the loader path.
    var tensorrtLibs: String?
    /// Where LiteRT's libraries are; nil for the loader path.
    var litertLibs: String?

    /// TensorRT, if it loads here and the GPU answers. A build without
    /// TensorRT's headers has the fake shim, which never loads.
    /// JETLINK_FAULT_CUDA_AFTER=N makes every frame after the first N fail
    /// as a sticky CUDA error does, to test the fatal exit.
    func trt() throws -> any EngineBackend {
      #if os(Linux)
        var index = 0
        if let device {
          guard let parsed = Int(device), parsed >= 0 else { throw HostError.invalid("--device \(device) is not a CUDA device index") }
          index = parsed
        }
        let faultAfter = ProcessInfo.processInfo.environment["JETLINK_FAULT_CUDA_AFTER"].flatMap { Int($0) }
        return TrtBackend(
          trt: try TensorRT(device: index, libraries: tensorrtLibs), gpuTiming: gpuTiming, faultAfter: faultAfter,
          available: { Platform.memAvailableBytes() })
      #else
        throw HostError.invalid("TensorRT runs on Linux only")
      #endif
    }

    /// onnxruntime: CoreML on a Mac, its CPU provider on Linux, where the
    /// library is opened at run time and may be missing.
    func ort() throws -> any EngineBackend {
      let available = OrtProfile.available
      let name = device ?? available[0].rawValue
      guard let profile = OrtProfile(rawValue: name), available.contains(profile) else {
        throw HostError.invalid("onnxruntime has no device \(name) here: \(available.map(\.rawValue).joined(separator: ", "))")
      }
      #if !canImport(Metal)
        try OrtRuntime.load()
      #endif
      return OrtBackend(profile: profile, preparer: ONNXPreparer(), keepAlive: keepAlive, keepCPUWarm: keepCPUWarm)
    }

    /// LiteRT on the GPU or the CPU, its libraries in `litertLibs` (the
    /// ai-edge-litert wheel's). On a Linux PC the GPU is Vulkan's, through
    /// WebGPU: an AMD or Intel GPU's way to drive. On a Mac, a way to try what
    /// the Android app runs on a phone without a Snapdragon.
    func litert() throws -> any EngineBackend {
      let name = device ?? LiteRtProfile.gpu.rawValue
      guard let profile = LiteRtProfile(rawValue: name) else {
        throw HostError.invalid("LiteRT has no device \(name): \(LiteRtProfile.allCases.map(\.rawValue).joined(separator: " or "))")
      }
      var vulkan: VulkanGPU?
      #if os(Linux)
        if profile == .gpu {
          // Checked before Vulkan is asked, so `auto` on a Jetson or an
          // NVIDIA PC without LiteRT loads no Vulkan driver.
          guard let litertLibs, FileManager.default.fileExists(atPath: "\(litertLibs)/libLiteRt.so") else {
            throw HostError.invalid(
              "LiteRT's libraries are not \(litertLibs.map { "in \($0)" } ?? "here"): name their directory with --litert-libs (install.sh puts them in /opt/jetlink/litert/\(LiteRtRuntime.version) for an AMD or Intel GPU)"
            )
          }
          let gpu = try VulkanGPU.forLiteRT()
          ServerLog(category: "litert").info("LiteRT's GPU: \(gpu.summary)")
          vulkan = gpu
        }
      #endif
      let backend = LiteRtBackend(
        profile: profile, preparer: ONNXPreparer(), libraries: litertLibs.map { URL(fileURLWithPath: $0, isDirectory: true) }, vulkan: vulkan)
      try backend.open()
      return backend
    }

    /// `trt`, `ort` or `litert`, made or refused.
    func make(_ name: BackendName) -> Result<any EngineBackend, any Error> {
      Result {
        switch name {
        case .trt: try trt()
        case .litert: try litert()
        case .ort, .auto: try ort()
        }
      }
    }

    /// What `auto` tries, in order: TensorRT; on Linux LiteRT on a Vulkan
    /// GPU, an AMD or Intel PC's; then onnxruntime, the CPU on Linux. LiteRT
    /// only on its default device, the GPU: a --device names one backend's.
    var autoOrder: [BackendName] {
      #if os(Linux)
        device == nil ? [.trt, .litert, .ort] : [.trt, .ort]
      #else
        [.trt, .ort]
      #endif
    }

    /// The backend `name` asks for, or why there is none. `auto` tries
    /// `autoOrder`, and says why it passed over each one it did not take.
    func pick(_ name: BackendName, skipped: (BackendName, any Error) -> Void = { _, _ in }) throws -> any EngineBackend {
      guard name == .auto else { return try make(name).get() }
      var reasons: [String] = []
      for candidate in autoOrder {
        switch make(candidate) {
        case .success(let backend): return backend
        case .failure(let why):
          skipped(candidate, why)
          reasons.append("\(candidate.rawValue): \(why)")
        }
      }
      throw HostError.failed("no backend can run here (\(reasons.joined(separator: "; ")))")
    }
  }

  #if os(Linux)
    /// The sensors of the GPU `backend` runs on: TensorRT's CUDA device, or
    /// the Vulkan GPU LiteRT runs on.
    func telemetry(for backend: any EngineBackend) -> GPUTelemetry? {
      LinuxHost.telemetry(
        gpu: (backend as? TrtBackend)?.trt.device ?? 0,
        drm: (backend as? LiteRtBackend)?.vulkan.map { LinuxHost.DrmGPU(vendorID: $0.vendorID, deviceID: $0.deviceID, name: $0.name) })
    }
  #endif

  /// lib/tensorrt beside the executable's bin/, where a release can carry
  /// TensorRT, when it is there.
  func bundledTensorRT(executable: URL? = executableURL()) -> String? {
    bundled("lib/tensorrt", executable: executable)
  }

  /// `path` (lib/tensorrt, lib/litert) beside the executable's bin/, where a
  /// release or the installer can put a runtime's libraries, when it is a
  /// directory there.
  func bundled(_ path: String, executable: URL? = executableURL()) -> String? {
    guard let directory = executable?.deletingLastPathComponent().deletingLastPathComponent().appending(path: path) else { return nil }
    var isDirectory: ObjCBool = false
    return FileManager.default.fileExists(atPath: directory.path, isDirectory: &isDirectory) && isDirectory.boolValue ? directory.path : nil
  }

  /// `jetlink-server backends`: what can run here and why the rest cannot.
  /// The installer asks it whether this machine has a usable GPU.
  struct ListBackends: ParsableCommand {
    static let configuration = CommandConfiguration(
      commandName: "backends",
      abstract: "List the backends and why each can or cannot run here.",
      discussion: "Exits 0 when one can: --backend trt tries TensorRT alone, so it asks for a GPU.")

    @OptionGroup var chosen: BackendArguments

    func run() throws {
      let options = chosen.options()
      var usable = false
      for name in chosen.backend == .auto ? options.autoOrder : [chosen.backend] {
        switch options.make(name) {
        case .success(let backend):
          let runtime = [BackendName.trt: "TensorRT", .litert: "LiteRT"][name] ?? "onnxruntime"
          var line = "\(name.rawValue): usable: \(runtime) \(backend.runtimeVersion) on \(backend.deviceTag())"
          #if os(Linux)
            if let trt = (backend as? TrtBackend)?.trt, !trt.library.isEmpty {
              line += ", libraries in \(URL(fileURLWithPath: trt.library).deletingLastPathComponent().path)"
            }
          #endif
          if let gpu = (backend as? LiteRtBackend)?.vulkan {
            line += " (\(gpu.summary))"
          }
          print(line)
          usable = true
        case .failure(let why):
          print("\(name.rawValue): not usable: \(why)")
        }
      }
      guard usable else { throw ExitCode.failure }
    }
  }
#endif
