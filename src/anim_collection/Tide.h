#pragma once

#include "stripEffects.h"

namespace Tide {
    inline void draw(unsigned long elapsed) {
        using namespace StripEffects;
        constexpr unsigned long cycleMs = 7800;
        const float angle = fullTurn * float(elapsed % cycleMs) / cycleMs;
        const float current = std::sin(angle);
        const float crest = end * (0.5f - 0.47f * std::cos(angle));
        const float undertowAngle = angle - fullTurn * 0.34f;
        const float undertow = end * (0.5f - 0.5f * std::cos(undertowAngle));
        const float direction = std::sin(undertowAngle);
        const float incoming = 0.5f + 0.5f * current;

        setRGB(1, 9, 22);
        paintGlow(undertow - direction * end * 0.066f, 1.0f + end * 0.40f,
            RgbColor(13, 61, 138), 0.68f);
        paintGlow(undertow, 1.0f + end * 0.095f, RgbColor(44, 168, 217), 0.55f);

        const RgbColor water = mixColor(RgbColor(14, 68, 154), RgbColor(0, 141, 146), incoming);
        const RgbColor foam = mixColor(RgbColor(136, 197, 250), RgbColor(163, 250, 225), incoming);
        paintGlow(crest - current * end * 0.105f, 1.0f + end * 0.36f, water, 0.83f);
        paintGlow(crest, 1.0f + end * 0.112f, water, 0.7f);
        paintGlow(crest, 1.0f + end * 0.031f, foam, 0.72f);
        paintGlow(crest - current * end * 0.058f, 1.0f + end * 0.037f, foam, 0.28f);

        const float meeting = unit(1.0f - std::abs(crest - undertow) / (1.0f + end * 0.13f));
        paintGlow((crest + undertow) * 0.5f, 1.0f + end * 0.10f, RgbColor(126, 223, 237),
            0.38f * meeting * meeting);
    }
}
