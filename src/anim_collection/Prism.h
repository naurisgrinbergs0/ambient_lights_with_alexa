#pragma once

#include "stripEffects.h"

namespace Prism {
    inline void draw(unsigned long elapsed) {
        using namespace StripEffects;
        constexpr unsigned long cycleMs = 5350;
        constexpr unsigned long splitAt = 1350;
        const unsigned long time = elapsed % cycleMs;
        const bool reversed = (elapsed / cycleMs) % 2 != 0;
        const float prism = end * 0.33f;
        const auto orient = [reversed](float position) {
            return reversed ? StripEffects::end - position : position;
        };

        const float splitAge = std::max(0.0f, float(time) - splitAt);
        const float position = prism * unit(float(time) / splitAt);
        const float handoff = smoothStep(splitAge / 930.0f);
        const float beamStrength = smoothStep(time / 270.0f) * (1.0f - handoff);
        paintGlow(orient(position - end * 0.069f), 1.0f + end * 0.100f,
            RgbColor(84, 146, 255), beamStrength * 0.82f);
        paintGlow(orient(position), 1.0f + end * 0.020f, RgbColor(245, 249, 255), beamStrength);

        if (splitAge <= 0.0f) {
            return;
        }

        const RgbColor spectrum[] = {
            RgbColor(255, 43, 35), RgbColor(255, 136, 12), RgbColor(255, 222, 42),
            RgbColor(30, 234, 117), RgbColor(42, 166, 255), RgbColor(167, 69, 255),
        };
        constexpr float accelerationMs = 380.0f;
        const float travel = splitAge < accelerationMs
            ? splitAge * splitAge / (2.0f * accelerationMs)
            : splitAge - accelerationMs * 0.5f;
        const float saturation = smoothStep(splitAge / 1000.0f);
        const RgbColor white(243, 250, 255);
        for (size_t i = 0; i < sizeof(spectrum) / sizeof(spectrum[0]); ++i) {
            const float duration = 1800.0f + i * 250.0f;
            if (splitAge >= duration) {
                continue;
            }

            const float progress = travel / (duration - accelerationMs * 0.5f);
            const float ray = prism + (end - prism) * progress;
            const float strength = handoff * smoothStep((1.0f - progress) * 6.0f);
            const RgbColor color = mixColor(white, spectrum[i], saturation);
            paintGlow(orient(ray - end * 0.020f), 1.0f + end * 0.046f,
                color, strength * 0.43f);
            paintGlow(orient(ray), 1.0f + end * 0.028f, color, strength);
        }
    }
}
