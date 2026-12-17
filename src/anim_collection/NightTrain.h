#pragma once

#include "stripEffects.h"

namespace NightTrain {
    inline void draw(unsigned long elapsed) {
        using namespace StripEffects;
        constexpr unsigned long cycleMs = 6500;
        constexpr unsigned long passMs = 5850;
        constexpr float trainScale = 2.0f / 3.0f;
        constexpr float travelPerMs = 2.22f / 6700.0f;
        const unsigned long time = elapsed % cycleMs;
        if (time >= passMs) {
            return;
        }

        const bool reversed = (elapsed / cycleMs) % 2 != 0;
        const float head = end * (-0.23f + travelPerMs * time);
        const float trainLength = end * trainScale;
        const auto orient = [reversed](float position) {
            return reversed ? StripEffects::end - position : position;
        };

        // A broad headlight sweeps ahead of the locomotive.
        paintGlow(orient(head + end * 0.079f), 1.0f + end * 0.12f, RgbColor(126, 181, 222), 0.39f);
        paintGlow(orient(head), 1.0f + end * 0.027f, RgbColor(238, 248, 255), 0.92f);
        paintPoint(orient(head), RgbColor(255, 249, 218), 0.43f);
        paintGlow(orient(head - trainLength * 0.057f), 1.0f + trainLength * 0.019f, RgbColor(248, 135, 37), 0.57f);

        constexpr float carriageSpacing = 0.19f;
        const RgbColor warmWindow(255, 171, 53);
        const RgbColor softWindow(245, 204, 125);
        for (int car = 0; car < 4; ++car) {
            const float base = head - trainLength * (0.13f + car * carriageSpacing);
            paintGlow(orient(base - trainLength * 0.060f), 1.0f + trainLength * 0.085f,
                RgbColor(12, 31, 51), 0.55f);
            for (int window = 0; window < 3; ++window) {
                const float position = base - trainLength * (0.013f + window * 0.042f);
                const RgbColor color = (car + window) % 3 == 0 ? softWindow : warmWindow;
                paintGlow(orient(position), 1.0f + trainLength * 0.019f, color, 0.92f);
            }
        }

        const float tail = orient(head - trainLength * 0.86f);
        const RgbColor red(255, 21, 12);
        paintGlow(tail, 1.0f + end * 0.026f, red, 0.64f);
        paintPoint(tail, red, 0.65f);
    }
}
