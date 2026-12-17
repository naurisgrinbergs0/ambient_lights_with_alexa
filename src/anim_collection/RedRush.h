#pragma once

#include "stripEffects.h"

namespace RedRush {
    inline void draw(unsigned long elapsed) {
        using namespace StripEffects;
        constexpr unsigned long repeatMs = 1080;
        constexpr float patternLength = 268.0f;
        constexpr int tailLength = 13;
        const float shift = patternLength * float(elapsed % repeatMs) / repeatMs;
        const RgbColor hotRed(255, 44, 13);
        const RgbColor emberRed(204, 5, 6);

        for (float offset : {0.0f, 36.0f, 82.0f, 125.0f, 179.0f, 221.0f}) {
            const float shifted = shift + offset;
            const float first = shifted < patternLength ? shifted : shifted - patternLength;
            // Repeat the same pattern beyond both ends so the whole stream wraps without a jump.
            for (float head = first - patternLength; head < NUM_LEDS + tailLength; head += patternLength) {
                if (head <= -1.0f) {
                    continue;
                }

                for (int i = 1; i <= tailLength; ++i) {
                    const float glow = 1.0f - float(i) / (tailLength + 1);
                    paintPoint(head - i, emberRed, 0.65f * glow * glow);
                }
                paintPoint(head - 1.0f, hotRed, 0.68f);
                paintPoint(head, hotRed, 1.0f);
            }
        }
    }
}
