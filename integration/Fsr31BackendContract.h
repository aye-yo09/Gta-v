#pragma once

#include <cstdint>
#include <vulkan/vulkan.h>

namespace gta5fg {

enum class InitStatus : uint32_t {
    NotIntegrated = 0,
    Ready = 1,
    MissingVulkanFeature = 2,
    UnsupportedFormat = 3,
    MissingMotionVectors = 4,
    MissingDepth = 5,
    InsufficientMemory = 6,
    DeviceLost = 7,
    InternalError = 8
};

// This is an integration contract, not an implementation of AMD FSR.
// The game renderer must provide real resources with correct formats,
// layouts, coordinate conventions, and frame lifetimes.
struct FrameInputs {
    VkImage color = VK_NULL_HANDLE;
    VkImage depth = VK_NULL_HANDLE;
    VkImage motionVectors = VK_NULL_HANDLE;
    VkImage reactiveMask = VK_NULL_HANDLE; // optional; can be VK_NULL_HANDLE
    VkExtent2D renderExtent{};
    VkExtent2D displayExtent{};
    VkFormat colorFormat = VK_FORMAT_UNDEFINED;
    VkFormat depthFormat = VK_FORMAT_UNDEFINED;
    VkFormat motionVectorFormat = VK_FORMAT_UNDEFINED;
    VkImageLayout colorLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkImageLayout depthLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    VkImageLayout motionVectorLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    float frameTimeMs = 0.0f;
    uint64_t frameId = 0;
};

// The real adapter must be implemented against the exact AMD FidelityFX SDK
// package/version and the engine's render graph. Do not fake these resources.
class Fsr31Backend {
public:
    virtual ~Fsr31Backend() = default;
    virtual InitStatus Initialize(VkInstance instance,
                                  VkPhysicalDevice physicalDevice,
                                  VkDevice device,
                                  VkQueue graphicsQueue,
                                  uint32_t graphicsQueueFamily) = 0;
    virtual InitStatus Dispatch(const FrameInputs& inputs,
                                VkCommandBuffer commandBuffer) = 0;
    virtual void Shutdown() = 0;
};

} // namespace gta5fg
