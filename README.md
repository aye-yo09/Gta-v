# GTA V Android — FSR 3.1 Development Kit (0.1)

This is a source-only development starter for investigating and preparing an FSR 3.1 integration in the uploaded Android GTA V port. It does **not** modify or replace the original APK.

## What's included

- `app/`: small Android Studio app that queries the phone's active Vulkan driver and displays a report.
- `integration/FrameGenerationConfig.h`: safe configuration model; frame generation is Off by default and has a 2x option.
- `integration/Fsr31BackendContract.h`: typed contract for the future native engine adapter. It is intentionally not an FSR implementation.
- `config/framegen.json`: proposed configuration, not consumed by the original APK.
- `docs/APK_AUDIT.md`: findings from the exact uploaded APK and Turnip archive.
- `docs/FSR31_INTEGRATION_PLAN.md`: required engine integration stages and limitations.

## Build the Vulkan probe

1. Open this folder in Android Studio.
2. Install Android SDK Platform 35, Android NDK, and CMake from SDK Manager.
3. Let Gradle sync.
4. Build and install the `app` application on the target Snapdragon 712 phone.
5. Open **FSR Vulkan Probe** and copy the full report or take a screenshot.

The probe queries the **currently active Android Vulkan driver**. It does not infer runtime capabilities from the Turnip ZIP's metadata.

## Important findings from the supplied APK

The engine already contains identifiers `PORT_FRAMEGEN_AUTO`, `PORT_FRAMEGEN_2X`, `PORT_FRAMEGEN_3X`, `PORT_FRAMEGEN_4X`, plus a `Frame Generation` label. This proves a frame-generation setting namespace exists in the binary, but not that it is FSR or that the option works on Adreno 616. Check the game's existing graphics menu before adding a duplicate control.

The engine also contains upscaler identifiers for Off, Bilinear, and SGSR1. It references depth and velocity-map resources, but their compatibility with FSR input requirements has not been verified.

## Why this isn't a patched game APK

FSR 3.1 must be integrated into the renderer. The actual engine source/render graph is not included in the APK. A safe integration needs the engine's real color, depth, motion-vector, UI, and Vulkan swapchain paths. This starter deliberately does not patch binary code or force unsupported GPU features.

## Driver note

The uploaded Turnip archive identifies itself as an experimental A710/A720/A722 build, not an Adreno 616-specific build. It recommends system-memory mode. The probe will report what the phone's active driver actually exposes.
