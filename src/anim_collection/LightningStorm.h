#pragma once

#include "stripEffects.h"

namespace LightningStorm {
    inline void draw(unsigned long elapsed) {
        using namespace StripEffects;
        constexpr unsigned long cycleMs = 8250;
        const unsigned long time = elapsed % cycleMs;
        const float phase = fullTurn * float(elapsed % 22000) / 22000.0f;
        setRGB(0, 1, 6);
        paintGlow(end * (0.48f + 0.40f * std::cos(phase)), 1.0f + end * 0.42f,
            RgbColor(14, 35, 92), 0.365f);
        paintGlow(end * (0.46f + 0.41f * std::sin(phase)), 1.0f + end * 0.38f,
            RgbColor(22, 38, 82), 0.25f);

        const bool first = time < cycleMs / 2;
        const unsigned long strikeAt = first ? 1330 : 5130;
        if (time < strikeAt || time - strikeAt >= 780) {
            return;
        }

        const unsigned long age = time - strikeAt;
        const float shift = (float((elapsed / cycleMs * 7) % 17) - 8.0f) / 100.0f;
        const float origin = end * (shift + (first ? 0.19f : 0.81f));
        const float direction = first ? 1.0f : -1.0f;
        const float grow = unit(age / 46.0f);
        const float flash = unit((115.0f - age) / 69.0f);
        const float glow = 1.0f - unit(age / 780.0f);
        const float strikeLength = end * 0.36f;

        paintGlow(origin + direction * strikeLength * 0.45f, 1.0f + end * 0.22f,
            RgbColor(62, 70, 166), glow * glow * 0.90f);
        for (int segment = 0; segment < 10; ++segment) {
            const float progress = (segment + (segment % 3) * 0.25f) / 10.0f;
            if (progress <= grow) {
                const float position = origin + direction * progress * strikeLength;
                const float width = 1.0f + end * (segment % 3 == 0 ? 0.034f : 0.023f);
                paintGlow(position, width, RgbColor(83, 87, 214), glow * glow * 0.66f);
                paintGlow(position, width * 0.63f, RgbColor(219, 236, 255),
                    flash * (segment % 4 == 2 ? 0.53f : 0.96f));
            }
        }
    }
}
