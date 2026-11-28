#pragma once

#include <cstdint>

namespace gta5fg {

enum class Backend : uint8_t { Off = 0, Fsr31 = 1, ExistingPort = 2 };
enum class Multiplier : uint8_t { X2 = 2, X3 = 3, X4 = 4 };
enum class UpscaleMode : uint8_t { Native = 0, Quality = 1, Balanced = 2, Performance = 3 };

struct Config {
    Backend backend = Backend::Off;
    Multiplier multiplier = Multiplier::X2;
    UpscaleMode upscaleMode = UpscaleMode::Balanced;
    bool upscalingEnabled = false;
    bool frameGenerationEnabled = false;
    float hardMinimumSourceFps = 30.0f;
    float recommendedSourceFps = 60.0f;
};

inline bool ShouldEnableFrameGeneration(const Config& c, float measuredSourceFps) {
    return c.frameGenerationEnabled &&
           c.backend == Backend::Fsr31 &&
           measuredSourceFps >= c.hardMinimumSourceFps;
}

} // namespace gta5fg
