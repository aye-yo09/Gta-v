# FSR 3.1 integration plan for GTA V Android

## Goal

Add optional FSR 3.1 Super Resolution and FSR 3.1 Frame Generation (2x) to the Android GTA V port while preserving its existing renderer and fallback upscaler.

## SDK selection

Use AMD FidelityFX SDK components that include:
- FSR 3.1.6 upscaling
- FSR 3.1.6 frame generation
- FSR 3.1.7 Vulkan frame-generation swapchain

The current AMD SDK documentation describes Vulkan 1.2 support. FSR's Vulkan frame-generation swapchain replaces the application's `VkSwapchainKHR` and provides replacement create/acquire/present entry points. It requires storage-image load support for `VK_FORMAT_R16G16B16A16_UNORM`.

## Required integration work

1. **Runtime capability gate**
   - Enumerate active physical-device API version and extension set.
   - Query `VK_FORMAT_R16G16B16A16_UNORM` optimal-tiling storage-image support.
   - Query memory budget and limits before allocating intermediate resources.
   - Fail closed: keep frame generation disabled if any required check fails.

2. **Upscaling integration**
   - Locate the game's scene-color render target and its render resolution.
   - Integrate FSR 3.1 upscaling after scene rendering and before final composition.
   - Preserve the current SGSR1 and bilinear paths as fallbacks.

3. **Frame-generation inputs**
   - Identify the exact velocity-map producer and consumer.
   - Verify motion-vector direction, units, jitter handling, resolution, and whether camera/object motion is represented.
   - Identify the resolved depth texture and verify depth convention, near/far mapping, and resource layout.
   - Supply frame-time and camera information required by the selected SDK version.
   - Identify reactive/transparency masks or provide suitable fallbacks.

4. **Presentation integration**
   - Integrate the AMD FSR 3.1.7 Vulkan frame-generation swapchain at the engine's swapchain create/acquire/present path.
   - Do not merely intercept `vkQueuePresentKHR` without the SDK's required resources and synchronization.
   - Keep UI/HUD composition correct; decide which UI elements are rendered after interpolation.

5. **Settings and safety gates**
   - Add Off / FSR 3.1, 2x, and diagnostics controls only after the backend works.
   - Keep the feature off by default.
   - Hard-disable frame generation below 30 source FPS; treat 60 source FPS as the recommended starting point from AMD's guidance.
   - Do not enable FSR Frame Generation on an unsupported device merely because Vulkan 1.3 is available.

## Adreno 616 assessment

The target GPU is Adreno 616. AMD's documented FSR 3.1 frame-generation requirements list Radeon RX 5000-series graphics or equivalent, plus required storage-image capabilities. Adreno 616 is not a documented supported target, so this is an experimental port, not a supported configuration. Vulkan API version alone does not establish compatibility or adequate performance.

At the user's reported 15–22 FPS at 600p, frame generation should not be the first performance intervention. AMD recommends a much higher source rate and says sub-30 FPS should be avoided. First establish whether FSR upscaling or reduced render workload improves actual source FPS. Do not promise 2x output until measured.

## Why a complete patched APK is not produced by this starter

The supplied APK contains compiled native engine binaries but no game-engine source/render-graph source. A real FSR integration needs changes at the engine's render-resource and swapchain call sites. Adding a library or editing a setting string cannot supply the required depth/motion data or correct frame pacing. This package therefore includes a real Vulkan capability probe and a typed integration contract, not a fake FSR backend.
