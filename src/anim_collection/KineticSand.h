#pragma once

#include "stripEffects.h"

namespace KineticSand {
    inline void draw(unsigned long elapsed) {
        using namespace StripEffects;
        constexpr unsigned long tiltMs = 5725;
        constexpr int grainCount = NUM_LEDS < 120 ? 1 + NUM_LEDS / 4 : 30;
        const unsigned long time = elapsed % tiltMs;
        const bool reversed = (elapsed / tiltMs) % 2 != 0;
        const RgbColor colors[] = {
            RgbColor(255, 214, 11), RgbColor(225, 174, 3),
            RgbColor(255, 236, 21), RgbColor(185, 133, 2),
        };

        for (int i = 0; i < grainCount; ++i) {
            const float delay = 350.0f + i * 87.0f + (i % 4) * 18.0f;
            const float duration = 1360.0f + (i % 5) * 7.0f;
            const float age = float(time) - delay;
            const float progress = unit(age / duration);
            const float from = grainCount - 1 - i;
            const float destination = end - i;
            const float distance = (destination - from) * progress * progress;
            // The oldest grains come to rest at the edge as new grains build the pile up behind them.
            const float position = reversed ? end - from - distance : from + distance;
            const RgbColor& color = colors[std::min(i, grainCount - 1 - i) % 4];
            paintPoint(position, color, age >= 0.0f && progress < 1.0f ? 0.92f : 0.75f);
            if (age >= duration && age < duration + 180.0f) {
                paintGlow(position, 1.0f + end * 0.016f, color, 0.42f * (duration + 180.0f - age) / 180.0f);
            }
        }
    }
}
