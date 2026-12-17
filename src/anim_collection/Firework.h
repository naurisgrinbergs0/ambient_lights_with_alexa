#pragma once

#include <algorithm>
#include <cmath>
#include "anim.h"

class Firework : public Anim {
private:
    static constexpr unsigned long frameIntervalMs = 25;
    static constexpr uint16_t burstMs = 2250;
    static constexpr size_t sparkCount = 24;
    static constexpr size_t paletteCount = 4;
    static constexpr float farEnd = NUM_LEDS - 1.0f;

    struct Palette {
        RgbColor burst;
        RgbColor accent;
    };

    struct Spark {
        float distance;
        uint16_t delay;
        uint16_t lifetime;
        uint16_t flickerPeriod;
        uint16_t flickerOffset;
    };

    struct Shell {
        Spark sparks[sparkCount];
        float center;
        uint16_t delay;
        uint16_t lift;
        uint8_t palette;
        bool fromRight;
    };

    const Palette palettes[paletteCount] = {
        {RgbColor(255, 44, 104), RgbColor(255, 172, 44)},
        {RgbColor(62, 144, 255), RgbColor(197, 98, 255)},
        {RgbColor(31, 231, 153), RgbColor(90, 187, 255)},
        {RgbColor(255, 76, 24), RgbColor(255, 213, 82)},
    };
    Shell shells[2];
    unsigned long startedAt;
    unsigned long lastFrameAt;
    uint16_t volleyNumber;
    uint16_t volleyDuration;
    uint8_t shellCount;
    uint8_t primaryPalette;

    static uint8_t addChannel(uint8_t base, uint8_t light, float intensity) {
        const int combined = base + int(light * intensity);
        return std::min(combined, 255);
    }

    static void paintPixel(int pixel, const RgbColor& color, float intensity) {
        if (pixel < 0 || pixel >= NUM_LEDS || intensity <= 0.0f) {
            return;
        }

        const RgbColor base = get(pixel);
        setRGB(uint16_t(pixel),
            addChannel(base.R, color.R, intensity),
            addChannel(base.G, color.G, intensity),
            addChannel(base.B, color.B, intensity));
    }

    static void paintPoint(float position, const RgbColor& color, float intensity) {
        const int left = int(std::floor(position));
        const float fraction = position - left;
        paintPixel(left, color, intensity * (1.0f - fraction));
        paintPixel(left + 1, color, intensity * fraction);
    }

    static float easeOut(float progress) {
        const float remaining = 1.0f - progress;
        return 1.0f - remaining * remaining * remaining;
    }

    void beginVolley(unsigned long now) {
        startedAt = now;
        shellCount = volleyNumber % 3 == 2 ? 2 : 1;
        primaryPalette = (primaryPalette + random(1, paletteCount)) % paletteCount;
        uint16_t lastBurstEnd = 0;

        for (size_t i = 0; i < shellCount; ++i) {
            Shell& shell = shells[i];
            shell.fromRight = (volleyNumber + i) % 2 != 0;
            const float launchDistance = shellCount == 2
                ? random(30, 43) / 100.0f
                : random(38, 63) / 100.0f;
            shell.center = farEnd * (shell.fromRight ? 1.0f - launchDistance : launchDistance);
            shell.delay = i == 0 ? 0 : random(410, 580);
            shell.lift = random(740, 1000);
            shell.palette = (primaryPalette + 2 * i) % paletteCount;

            const uint16_t burstEnd = shell.delay + shell.lift + burstMs;
            lastBurstEnd = std::max(lastBurstEnd, burstEnd);
            for (size_t j = 0; j < sparkCount; ++j) {
                Spark& spark = shell.sparks[j];
                const float end = j % 2 == 0 ? farEnd : 0.0f;
                spark.distance = (end - shell.center) * random(20, 102) / 100.0f;
                spark.delay = random(0, 100);
                spark.lifetime = random(880, 2040);
                spark.flickerPeriod = random(160, 300);
                spark.flickerOffset = random(0, spark.flickerPeriod);
            }
        }
        volleyDuration = lastBurstEnd + random(280, 540);
    }

    static void drawLift(const Shell& shell, unsigned long elapsed) {
        constexpr int tail = NUM_LEDS / 10 + 3;
        const float start = shell.fromRight ? farEnd : 0.0f;
        const float direction = shell.fromRight ? -1.0f : 1.0f;
        const float progress = float(elapsed) / shell.lift;
        const float position = start + (shell.center - start) * progress * (2.0f - progress);
        const RgbColor gold(255, 130, 24);
        const RgbColor whiteGold(255, 245, 208);

        for (int i = 0; i < tail; ++i) {
            const float strength = 1.0f - float(i) / tail;
            paintPoint(position - i * direction, gold, 0.67f * strength * strength);
        }
        paintPoint(position, whiteGold, 1.0f);
    }

    static void drawBurstFront(const Shell& shell, const Palette& palette, unsigned long age) {
        constexpr unsigned long coreMs = 185;
        constexpr unsigned long waveMs = 860;
        if (age < coreMs) {
            const RgbColor hotWhite(255, 240, 218);
            const float remaining = 1.0f - float(age) / coreMs;
            for (int i = -6; i <= 6; ++i) {
                const float glow = (7.0f - std::abs(i)) / 7.0f;
                paintPoint(shell.center + i, hotWhite, remaining * remaining * glow * glow);
            }
        }

        if (age < waveMs) {
            const float progress = float(age) / waveMs;
            const float range = std::min(shell.center, farEnd - shell.center);
            const float distance = range * 0.92f * easeOut(progress);
            for (int side : {-1, 1}) {
                const float front = shell.center + side * distance;
                for (int i = 0; i < 6; ++i) {
                    const float glow = (6.0f - i) / 6.0f;
                    paintPoint(front - side * i, palette.burst, (1.0f - progress) * glow * glow);
                }
                paintPoint(front, palette.accent, 0.92f * (1.0f - progress));
            }
        }
    }

    void drawBurst(const Shell& shell, unsigned long age) {
        const Palette& palette = palettes[shell.palette];
        drawBurstFront(shell, palette, age);
        const RgbColor ember(255, 122, 34);
        for (size_t i = 0; i < sparkCount; ++i) {
            const Spark& spark = shell.sparks[i];
            if (age < spark.delay || age - spark.delay >= spark.lifetime) {
                continue;
            }

            const unsigned long time = age - spark.delay;
            const float progress = float(time) / spark.lifetime;
            const float position = shell.center + spark.distance * easeOut(progress);
            const float flicker = float((time + spark.flickerOffset) % spark.flickerPeriod) / spark.flickerPeriod;
            const float shimmer = 1.0f - std::abs(2.0f * flicker - 1.0f);
            const float remaining = 1.0f - progress;
            const float intensity = remaining * (0.32f + 0.68f * shimmer);
            const RgbColor& color = i % 4 == 0 ? ember : (i % 3 == 0 ? palette.accent : palette.burst);
            const float trail = spark.distance < 0 ? 1.0f : -1.0f;
            paintPoint(position, color, intensity);
            paintPoint(position + trail, color, intensity * remaining * 0.48f);
        }
    }

    void render(unsigned long elapsed) {
        clear();
        for (size_t i = 0; i < shellCount; ++i) {
            const Shell& shell = shells[i];
            if (elapsed < shell.delay) {
                continue;
            }

            const unsigned long age = elapsed - shell.delay;
            if (age < shell.lift) {
                drawLift(shell, age);
            } else if (age - shell.lift < burstMs) {
                drawBurst(shell, age - shell.lift);
            }
        }
        show();
    }

public:
    void start() override {
        volleyNumber = 0;
        primaryPalette = random(0, paletteCount);
        lastFrameAt = millis();
        setBrightness(255);
        beginVolley(lastFrameAt);
        render(0);
    }

    void onAdvance() override {
        const unsigned long now = millis();
        if (now - lastFrameAt < frameIntervalMs) {
            return;
        }

        lastFrameAt = now;
        if (now - startedAt >= volleyDuration) {
            ++volleyNumber;
            beginVolley(now);
        }
        render(now - startedAt);
    }
};
