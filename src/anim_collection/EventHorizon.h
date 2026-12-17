#pragma once

#include "stripEffects.h"

namespace EventHorizon {
    inline void draw(unsigned long elapsed) {
        using namespace StripEffects;
        constexpr unsigned long collapseAt = 2810;
        constexpr unsigned long shockwaveMs = 1450;
        const unsigned long time = elapsed % 6350;
        const float center = end * 0.5f;
        const float rim = end * 0.062f;

        for (float side : {-1.0f, 1.0f}) {
            const RgbColor stream = side < 0.0f ? RgbColor(37, 91, 255) : RgbColor(180, 39, 242);
            const RgbColor head = side < 0.0f ? RgbColor(116, 218, 255) : RgbColor(236, 142, 255);
            for (unsigned long delay : {0UL, 190UL, 395UL, 580UL}) {
                constexpr unsigned long flightMs = 2150;
                if (time >= delay && time - delay < flightMs) {
                    const float progress = float(time - delay) / flightMs;
                    const float distance = rim + (center - rim) * (1.0f - progress * progress * progress);
                    const float strength = unit(progress * 7.0f) * unit((1.0f - progress) * 11.0f);
                    paintGlow(center + side * (distance + end * 0.038f), 1.0f + end * 0.105f, stream, strength);
                    paintGlow(center + side * distance, 1.0f + end * 0.015f, head, strength);
                }
            }

            if (time >= collapseAt && time - collapseAt < shockwaveMs) {
                const float progress = float(time - collapseAt) / shockwaveMs;
                const float distance = rim + (center - rim) * easeOut(progress);
                const float strength = (1.0f - progress) * (1.0f - progress);
                paintGlow(center + side * distance, 1.0f + end * 0.025f,
                    RgbColor(201, 188, 255), strength);
                paintGlow(center + side * std::max(rim, distance - end * 0.075f),
                    1.0f + end * 0.036f, stream, strength * 0.74f);
            }
        }

        // Clip the glow at the rim to keep a sharply defined dark center.
        for (uint16_t i = 0; i < NUM_LEDS; ++i) {
            if (std::abs(i - center) < rim * 0.8f) {
                setRGB(i, 0, 0, 0);
            }
        }
    }
}
