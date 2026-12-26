// The system's Vulkan GPUs, as LiteRT's WebGPU accelerator on Linux (Dawn,
// on Vulkan) will find them: so the server can tell a GPU from Mesa's CPU
// renderer (llvmpipe), name the one LiteRT runs on, and key the GPU's
// compiled programs to its driver.
//
// libvulkan.so.1 is opened at run time, as LiteRT's own is, so the build
// needs no Vulkan headers and a machine without Vulkan only fails this call.
// Linux only: elsewhere jl_vulkan_gpus says so.
#ifndef JL_VULKAN_H
#define JL_VULKAN_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// One physical device's VkPhysicalDeviceProperties, the fields the server reads.
typedef struct {
  // the driver's own encoding: Mesa's is VK_MAKE_API_VERSION of its release
  uint32_t driver_version;
  uint32_t vendor_id;
  uint32_t device_id;
  // VkPhysicalDeviceType: 0 other, 1 integrated, 2 discrete, 3 virtual, 4 CPU
  int32_t type;
  char name[256];
  // what a driver changes whenever its compiled programs stop being valid
  uint8_t pipeline_cache_uuid[16];
} jl_vulkan_gpu;

// The GPUs the system's Vulkan lists, the first `cap` of them in `out`, in
// the loader's order; `*count` is how many there are. NULL, or why there are
// none to list, to free with jl_litert_free.
char *jl_vulkan_gpus(jl_vulkan_gpu *out, size_t cap, size_t *count);

#ifdef __cplusplus
}
#endif

#endif
