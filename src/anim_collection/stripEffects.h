#pragma once

#include <algorithm>
#include <cmath>
#include "../util/strip.h"

namespace StripEffects {
    constexpr float end = NUM_LEDS - 1.0f;
    constexpr float fullTurn = 6.2831853f;

    inline float unit(float value) {
        return std::max(0.0f, std::min(value, 1.0f));
    }

    inline float easeOut(float progress) {
        const float remaining = 1.0f - progress;
        return 1.0f - remaining * remaining * remaining;
    }

    inline float smoothStep(float progress) {
        const float amount = unit(progress);
        return amount * amount * (3.0f - 2.0f * amount);
    }

    inline RgbColor mixColor(const RgbColor& from, const RgbColor& to, float amount) {
        return RgbColor(
            from.R + (to.R - from.R) * amount,
            from.G + (to.G - from.G) * amount,
            from.B + (to.B - from.B) * amount);
    }

    inline uint8_t addChannel(uint8_t base, uint8_t light, float intensity) {
        return std::min(base + int(light * intensity), 255);
    }

    inline void paintPixel(int pixel, const RgbColor& color, float intensity) {
        if (pixel < 0 || pixel >= NUM_LEDS || intensity <= 0.0f) {
            return;
        }

        const RgbColor base = get(pixel);
        setRGB(uint16_t(pixel),
            addChannel(base.R, color.R, intensity),
            addChannel(base.G, color.G, intensity),
            addChannel(base.B, color.B, intensity));
    }

    inline void paintPoint(float position, const RgbColor& color, float intensity) {
        const int left = int(std::floor(position));
        const float fraction = position - left;
        paintPixel(left, color, intensity * (1.0f - fraction));
        paintPixel(left + 1, color, intensity * fraction);
    }

    inline void paintGlow(float center, float radius, const RgbColor& color, float intensity) {
        const int first = std::max(0, int(std::floor(center - radius)));
        const int last = std::min(NUM_LEDS - 1, int(std::ceil(center + radius)));
        for (int i = first; i <= last; ++i) {
            const float edge = unit(1.0f - std::abs(i - center) / radius);
            paintPixel(i, color, intensity * edge * edge);
        }
    }
}
