# Uploaded GTA V Android APK — static audit

Files inspected:
- `game_android_final.apk`
- `Turnip-v27.0.0-20261123-r2-710-720-Test.zip`

## Confirmed APK facts

- `libgtav.so` is an AArch64 ELF shared object, approximately 70.9 MB.
- `libgtav.so` directly depends on `libfzvulkan.so`.
- `libgtav.so` imports Vulkan functions including `vkCreateSwapchainKHR`, `vkAcquireNextImageKHR`, `vkQueuePresentKHR`, `vkGetPhysicalDeviceFormatProperties`, `vkGetPhysicalDeviceFeatures2`, `vkGetPhysicalDeviceProperties2`, `vkCreateImage`, `vkCmdDispatch`, `vkCreateShaderModule`, and `vkCreateComputePipelines`.
- Native engine strings include `DepthTextureMS`, `DepthBufferCopy`, `ResolvedDepthTexture`, `VelocityMapTexture`, and `Velocity Map 0/1/2/Temp RT`.
- Native engine strings include `PORT_UPSCALER_OFF`, `PORT_UPSCALER_BILINEAR`, `PORT_UPSCALER_SGSR1`.
- Native engine strings include `PORT_FRAMEGEN_AUTO`, `PORT_FRAMEGEN_2X`, `PORT_FRAMEGEN_3X`, `PORT_FRAMEGEN_4X`, and a `PortText::kFramegen` label whose text is `Frame Generation`.

## Important interpretation

The `PORT_FRAMEGEN_*` identifiers establish that the port binary contains frame-generation setting identifiers and a Frame Generation label. They do **not** establish which interpolation algorithm/backend is implemented, whether the option is exposed in the current game menu, or whether it works on Adreno 616. The APK does not show identifiable AMD FSR API imports or clear FidelityFX/FFX strings in `libgtav.so`.

The presence of depth and velocity-map names is promising but does not prove the maps have the format, coordinate convention, resolution, or frame timing expected by FSR 3.1. Their actual render-pass use must be traced or instrumented.

## Confirmed Turnip archive metadata

`meta.json` identifies the uploaded build as `Mesa Turnip v27.0.0-20261123-r2-710-720-Test`, targeting Adreno 710, 720 and 722. It labels the build experimental and unverified on real hardware, and recommends system-memory mode. It is not a build specifically targeted at Adreno 616.

The driver binary contains strings for several relevant Vulkan extensions and `PIPE_FORMAT_R16G16B16A16_UNORM`. This is not proof that the active Adreno 616 runtime advertises or correctly implements the required FSR storage-image format.

## Consequence

Do not patch the APK's frame-generation enum or force FSR on yet. First test the port's existing Frame Generation 2X option if it is actually exposed in-game, and run the included Vulkan probe on the target phone. Then integrate FSR only if the runtime reports the required format support and the engine can supply validated color, depth, motion-vector, and UI resources.
