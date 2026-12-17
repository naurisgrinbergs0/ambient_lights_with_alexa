#pragma once

#include <cmath>
#include "anim.h"

class GalacticNebula : public Anim {
private:
    static constexpr unsigned long frameIntervalMs = 33;
    static constexpr unsigned long fadeInMs = 650;
    static constexpr unsigned long baseMeteorDurationMs = 1350;
    static constexpr size_t cloudCount = 3;

    struct Cloud {
        RgbColor color;
        float radius;
        unsigned long period;
        unsigned long offset;
    };

    const Cloud clouds[cloudCount] = {
        {RgbColor(38, 3, 56), 0.40f, 21000, 4200},
        {RgbColor(2, 12, 49), 0.50f, 29000, 24800},
        {RgbColor(2, 47, 32), 0.28f, 34000, 23500},
    };
    unsigned long startedAt;
    unsigned long lastFrameAt;
    unsigned long meteorCycle;
    unsigned long meteorDurationMs;

    static void blendPixel(uint16_t pixel, const RgbColor& color, float amount) {
        const RgbColor background = get(pixel);
        setRGB(pixel,
            background.R + (color.R - background.R) * amount,
            background.G + (color.G - background.G) * amount,
            background.B + (color.B - background.B) * amount);
    }

    void drawClouds(unsigned long elapsed) {
        constexpr float fullTurn = 6.2831853f;
        float centers[cloudCount];
        for (size_t i = 0; i < cloudCount; ++i) {
            const Cloud& cloud = clouds[i];
            const float phase = float((elapsed + cloud.offset) % cloud.period) / cloud.period;
            centers[i] = 0.5f - 0.58f * std::cos(fullTurn * phase);
        }

        for (uint16_t i = 0; i < NUM_LEDS; ++i) {
            const float position = (i + 0.5f) / NUM_LEDS;
            float red = 1;
            float green = 1;
            float blue = 5;
            for (size_t j = 0; j < cloudCount; ++j) {
                const Cloud& cloud = clouds[j];
                const float falloff = 1.0f - std::abs(position - centers[j]) / cloud.radius;
                if (falloff > 0) {
                    const float density = falloff * falloff * (3.0f - 2.0f * falloff);
                    red += cloud.color.R * density;
                    green += cloud.color.G * density;
                    blue += cloud.color.B * density;
                }
            }
            setRGB(i, red, green, blue);
        }
    }

    void drawMeteor(unsigned long elapsed) {
        constexpr unsigned long period = 11500;
        const unsigned long cycleTime = elapsed + 5500;
        const unsigned long cycle = cycleTime / period;
        if (cycle != meteorCycle) {
            meteorCycle = cycle;
            const unsigned long speedPercent = random(100, 201);
            meteorDurationMs = (baseMeteorDurationMs * 100 + speedPercent / 2) / speedPercent;
        }

        const unsigned long progress = cycleTime % period;
        if (progress >= meteorDurationMs) {
            return;
        }

        constexpr int tailLength = NUM_LEDS / 12 + 3;
        const int head = progress * (NUM_LEDS + tailLength) / meteorDurationMs;
        const bool reverse = cycle % 2 != 0;
        const RgbColor ice(166, 218, 255);
        for (int i = 0; i < tailLength; ++i) {
            const int position = head - i;
            if (position >= 0 && position < NUM_LEDS) {
                const uint16_t pixel = reverse ? NUM_LEDS - 1 - position : position;
                const float intensity = 1.0f - float(i) / tailLength;
                blendPixel(pixel, ice, intensity * intensity);
            }
        }
    }

    void render(unsigned long elapsed) {
        setBrightness(elapsed < fadeInMs ? elapsed * 255 / fadeInMs : 255);
        drawClouds(elapsed / 2);
        drawMeteor(elapsed);
        show();
    }

public:
    void start() override {
        startedAt = millis();
        lastFrameAt = startedAt;
        meteorCycle = 0;
        meteorDurationMs = baseMeteorDurationMs;
        render(0);
    }

    void onAdvance() override {
        const unsigned long now = millis();
        if (now - lastFrameAt >= frameIntervalMs) {
            lastFrameAt = now;
            render(now - startedAt);
        }
    }
};
