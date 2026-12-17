#pragma once

#include "stripEffects.h"
#include "anim.h"

class LavaFlow : public Anim {
private:
    unsigned long startedAt;
    unsigned long lastFrameAt;

    static void render(unsigned long elapsed) {
        using namespace StripEffects;
        constexpr size_t poolCount = 4;
        const unsigned long periods[poolCount] = {19500, 24600, 29200, 34700};
        const unsigned long offsets[poolCount] = {3900, 17600, 16100, 30200};
        const float radii[poolCount] = {0.26f, 0.39f, 0.23f, 0.33f};
        float centers[poolCount];
        float temperatures[poolCount];

        for (size_t i = 0; i < poolCount; ++i) {
            const float phase = float((elapsed + offsets[i]) % periods[i]) / periods[i];
            centers[i] = 0.5f - 0.59f * std::cos(fullTurn * phase);
            temperatures[i] = 0.51f + 0.20f * std::sin(fullTurn * phase * 2.0f + i);
        }

        for (uint16_t i = 0; i < NUM_LEDS; ++i) {
            const float position = (i + 0.5f) / NUM_LEDS;
            float heat = 0.0f;
            for (size_t j = 0; j < poolCount; ++j) {
                const float falloff = unit(1.0f - std::abs(position - centers[j]) / radii[j]);
                heat += temperatures[j] * falloff * falloff * (3.0f - 2.0f * falloff);
            }

            const float warm = unit(heat);
            const float hot = unit((warm - 0.42f) / 0.58f);
            const float core = hot * hot;
            setRGB(i, 8 + 120 * warm + 127 * hot, 1 + 28 * warm + 138 * core, 1 + 12 * core);
        }
        show();
    }

public:
    void start() override {
        startedAt = millis();
        lastFrameAt = startedAt;
        setBrightness(255);
        render(0);
    }

    void onAdvance() override {
        constexpr unsigned long frameIntervalMs = 33;
        const unsigned long now = millis();
        if (now - lastFrameAt >= frameIntervalMs) {
            lastFrameAt = now;
            render(now - startedAt);
        }
    }
};
