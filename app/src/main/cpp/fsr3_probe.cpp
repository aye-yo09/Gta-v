#include <jni.h>
#include <vulkan/vulkan.h>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

static bool HasExt(const std::vector<VkExtensionProperties>& exts, const char* name) {
    return std::any_of(exts.begin(), exts.end(), [&](const VkExtensionProperties& e) {
        return std::string(e.extensionName) == name;
    });
}

static std::string ApiVersion(uint32_t v) {
    std::ostringstream s;
    s << VK_VERSION_MAJOR(v) << '.' << VK_VERSION_MINOR(v) << '.' << VK_VERSION_PATCH(v);
    return s.str();
}

static std::string YesNo(bool v) { return v ? "YES" : "NO"; }

extern "C" JNIEXPORT jstring JNICALL
Java_com_example_fsrprobe_MainActivity_nativeProbe(JNIEnv* env, jobject /*thiz*/) {
    std::ostringstream out;
    uint32_t loaderVersion = VK_API_VERSION_1_0;
    auto pEnumerateInstanceVersion = reinterpret_cast<PFN_vkEnumerateInstanceVersion>(
        vkGetInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceVersion"));
    if (pEnumerateInstanceVersion) pEnumerateInstanceVersion(&loaderVersion);

    out << "GTA V / FSR 3.1 Vulkan compatibility probe\n";
    out << "==========================================\n";
    out << "Vulkan loader API: " << ApiVersion(loaderVersion) << "\n\n";

    VkApplicationInfo app{VK_STRUCTURE_TYPE_APPLICATION_INFO};
    app.pApplicationName = "FSR3 Vulkan Probe";
    app.applicationVersion = 1;
    app.pEngineName = "Standalone capability probe";
    app.engineVersion = 1;
    app.apiVersion = std::min(loaderVersion, VK_API_VERSION_1_3);

    VkInstanceCreateInfo ici{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
    ici.pApplicationInfo = &app;
    VkInstance instance = VK_NULL_HANDLE;
    VkResult r = vkCreateInstance(&ici, nullptr, &instance);
    if (r != VK_SUCCESS) {
        out << "vkCreateInstance failed: " << static_cast<int>(r) << "\n";
        out << "No device-level checks could be performed.\n";
        const std::string result = out.str();
        return env->NewStringUTF(result.c_str());
    }

    uint32_t count = 0;
    r = vkEnumeratePhysicalDevices(instance, &count, nullptr);
    if (r != VK_SUCCESS || count == 0) {
        out << "No Vulkan physical device found. VkResult=" << static_cast<int>(r) << "\n";
        vkDestroyInstance(instance, nullptr);
        const std::string result = out.str();
        return env->NewStringUTF(result.c_str());
    }

    std::vector<VkPhysicalDevice> devices(count);
    vkEnumeratePhysicalDevices(instance, &count, devices.data());

    for (uint32_t i = 0; i < count; ++i) {
        VkPhysicalDeviceProperties props{};
        vkGetPhysicalDeviceProperties(devices[i], &props);
        uint32_t extCount = 0;
        vkEnumerateDeviceExtensionProperties(devices[i], nullptr, &extCount, nullptr);
        std::vector<VkExtensionProperties> exts(extCount);
        vkEnumerateDeviceExtensionProperties(devices[i], nullptr, &extCount, exts.data());

        VkFormatProperties fmt{};
        vkGetPhysicalDeviceFormatProperties(devices[i], VK_FORMAT_R16G16B16A16_UNORM, &fmt);
        const bool storageImage = (fmt.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT) != 0;
        const bool sampledImage = (fmt.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT) != 0;

        out << "DEVICE " << (i + 1) << "\n";
        out << "Name: " << props.deviceName << "\n";
        out << "Vendor ID: 0x" << std::hex << props.vendorID << std::dec << "\n";
        out << "Device ID: 0x" << std::hex << props.deviceID << std::dec << "\n";
        out << "Device API: " << ApiVersion(props.apiVersion) << "\n";
        out << "Driver version (raw): " << props.driverVersion << "\n";
        out << "Device type: " << static_cast<int>(props.deviceType) << "\n";
        out << "R16G16B16A16_UNORM optimal storage image: " << YesNo(storageImage) << "\n";
        out << "R16G16B16A16_UNORM optimal sampled image: " << YesNo(sampledImage) << "\n";

        const char* required[] = {
            "VK_KHR_swapchain",
            "VK_KHR_dynamic_rendering",
            "VK_KHR_synchronization2",
            "VK_KHR_timeline_semaphore",
            "VK_EXT_robustness2",
            "VK_KHR_external_memory",
            "VK_ANDROID_external_memory_android_hardware_buffer"
        };
        out << "Extension checks:\n";
        for (const char* e : required) out << "  " << e << ": " << YesNo(HasExt(exts, e)) << "\n";
        out << "\n";
    }

    vkDestroyInstance(instance, nullptr);
    out << "NOTES\n";
    out << "- This probes the active Android Vulkan driver, not the driver ZIP metadata.\n";
    out << "- Extension presence does not guarantee FSR compatibility or performance.\n";
    out << "- Storage-image support for R16G16B16A16_UNORM is a key FSR FG check.\n";
    out << "- This app does not load GTA V, patch its process, or enable frame generation.\n";
    const std::string result = out.str();
    return env->NewStringUTF(result.c_str());
}
