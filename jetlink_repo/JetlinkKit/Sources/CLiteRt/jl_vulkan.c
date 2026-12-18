#include "jl_vulkan.h"
#include "jl_strings.h"

#include <stdlib.h>
#include <string.h>

#if defined(__linux__) && !defined(__ANDROID__)
#include <dlfcn.h>
#endif

#if defined(__linux__) && !defined(__ANDROID__)

// The few Vulkan 1.0 types these calls take, as vulkan_core.h declares them.
// Dispatchable handles are pointers; VKAPI_CALL is the default convention on
// Linux.
typedef struct jl_VkInstance_T *jl_VkInstance;
typedef struct jl_VkPhysicalDevice_T *jl_VkPhysicalDevice;
typedef int32_t jl_VkResult;
typedef void (*jl_PFN_vkVoidFunction)(void);

typedef struct {
  int32_t sType;  // VK_STRUCTURE_TYPE_APPLICATION_INFO, 0
  const void *pNext;
  const char *pApplicationName;
  uint32_t applicationVersion;
  const char *pEngineName;
  uint32_t engineVersion;
  uint32_t apiVersion;
} jl_VkApplicationInfo;

typedef struct {
  int32_t sType;  // VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, 1
  const void *pNext;
  uint32_t flags;
  const jl_VkApplicationInfo *pApplicationInfo;
  uint32_t enabledLayerCount;
  const char *const *ppEnabledLayerNames;
  uint32_t enabledExtensionCount;
  const char *const *ppEnabledExtensionNames;
} jl_VkInstanceCreateInfo;

// VkPhysicalDeviceProperties begins with these; VkPhysicalDeviceLimits and
// VkPhysicalDeviceSparseProperties follow (824 bytes in all on x86_64), which
// the driver writes into the room after them.
typedef struct {
  uint32_t apiVersion;
  uint32_t driverVersion;
  uint32_t vendorID;
  uint32_t deviceID;
  int32_t deviceType;
  char deviceName[256];
  uint8_t pipelineCacheUUID[16];
} jl_VkPhysicalDevicePropertiesHead;

typedef union {
  jl_VkPhysicalDevicePropertiesHead head;
  _Alignas(8) unsigned char room[4096];
} jl_VkPhysicalDeviceProperties;

typedef jl_PFN_vkVoidFunction (*jl_PFN_vkGetInstanceProcAddr)(jl_VkInstance, const char *);
typedef jl_VkResult (*jl_PFN_vkCreateInstance)(const jl_VkInstanceCreateInfo *, const void *, jl_VkInstance *);
typedef void (*jl_PFN_vkDestroyInstance)(jl_VkInstance, const void *);
typedef jl_VkResult (*jl_PFN_vkEnumeratePhysicalDevices)(jl_VkInstance, uint32_t *, jl_VkPhysicalDevice *);
typedef void (*jl_PFN_vkGetPhysicalDeviceProperties)(jl_VkPhysicalDevice, jl_VkPhysicalDeviceProperties *);

// VK_ERROR_INCOMPATIBLE_DRIVER: the loader found no driver at all
#define JL_VK_ERROR_INCOMPATIBLE_DRIVER (-9)
// VK_MAKE_API_VERSION(0, 1, 1, 0): Dawn asks for 1.1 at least
#define JL_VK_API_VERSION_1_1 ((1u << 22) | (1u << 12))

char *jl_vulkan_gpus(jl_vulkan_gpu *out, size_t cap, size_t *count) {
  *count = 0;
  // Never closed: Dawn opens the same library later, and a driver unloaded
  // under the loader is not something every driver survives.
  void *library = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
  if (library == NULL) {
    const char *why = dlerror();
    return jl_format("cannot open libvulkan.so.1, the system's Vulkan loader: %s", why != NULL ? why : "not found");
  }
  jl_PFN_vkGetInstanceProcAddr get = (jl_PFN_vkGetInstanceProcAddr)dlsym(library, "vkGetInstanceProcAddr");
  if (get == NULL) {
    return jl_format("libvulkan.so.1 has no vkGetInstanceProcAddr");
  }
  jl_PFN_vkCreateInstance create = (jl_PFN_vkCreateInstance)get(NULL, "vkCreateInstance");
  if (create == NULL) {
    return jl_format("libvulkan.so.1 gives no vkCreateInstance");
  }

  jl_VkApplicationInfo app = {0, NULL, "jetlink-server", 1, "jetlink", 1, JL_VK_API_VERSION_1_1};
  jl_VkInstanceCreateInfo info = {1, NULL, 0, &app, 0, NULL, 0, NULL};
  jl_VkInstance instance = NULL;
  jl_VkResult result = create(&info, NULL, &instance);
  if (result == JL_VK_ERROR_INCOMPATIBLE_DRIVER) {
    return jl_format("the Vulkan loader found no driver for any GPU (VK_ERROR_INCOMPATIBLE_DRIVER)");
  }
  if (result != 0 || instance == NULL) {
    return jl_format("vkCreateInstance failed with VkResult %d", (int)result);
  }

  char *error = NULL;
  jl_PFN_vkDestroyInstance destroy = (jl_PFN_vkDestroyInstance)get(instance, "vkDestroyInstance");
  jl_PFN_vkEnumeratePhysicalDevices enumerate =
      (jl_PFN_vkEnumeratePhysicalDevices)get(instance, "vkEnumeratePhysicalDevices");
  jl_PFN_vkGetPhysicalDeviceProperties properties =
      (jl_PFN_vkGetPhysicalDeviceProperties)get(instance, "vkGetPhysicalDeviceProperties");
  uint32_t n = 0;
  jl_VkPhysicalDevice *devices = NULL;
  if (destroy == NULL || enumerate == NULL || properties == NULL) {
    error = jl_format("libvulkan.so.1 lacks a Vulkan 1.0 instance function");
  } else if ((result = enumerate(instance, &n, NULL)) != 0) {
    error = jl_format("vkEnumeratePhysicalDevices failed with VkResult %d", (int)result);
  } else if (n > 0) {
    devices = calloc(n, sizeof(*devices));
    if (devices == NULL) {
      error = jl_format("out of memory");
    } else if ((result = enumerate(instance, &n, devices)) < 0) {
      // VK_INCOMPLETE (5) only says fewer were written than asked for
      error = jl_format("vkEnumeratePhysicalDevices failed with VkResult %d", (int)result);
    } else {
      for (uint32_t i = 0; i < n; i++) {
        jl_VkPhysicalDeviceProperties p;
        memset(&p, 0, sizeof(p));
        properties(devices[i], &p);
        if (i < cap) {
          jl_vulkan_gpu *gpu = &out[i];
          gpu->driver_version = p.head.driverVersion;
          gpu->vendor_id = p.head.vendorID;
          gpu->device_id = p.head.deviceID;
          gpu->type = p.head.deviceType;
          memcpy(gpu->name, p.head.deviceName, sizeof(gpu->name));
          gpu->name[sizeof(gpu->name) - 1] = '\0';
          memcpy(gpu->pipeline_cache_uuid, p.head.pipelineCacheUUID, sizeof(gpu->pipeline_cache_uuid));
        }
      }
      *count = n;
    }
  }
  free(devices);
  if (destroy != NULL) {
    destroy(instance, NULL);
  }
  return error;
}

#else

char *jl_vulkan_gpus(jl_vulkan_gpu *out, size_t cap, size_t *count) {
  (void)out;
  (void)cap;
  *count = 0;
  return jl_format("Vulkan is looked at on Linux only");
}

#endif
