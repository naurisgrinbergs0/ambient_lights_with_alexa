#pragma once

#include "Arduino.h"
#include <array>

struct RgbColor {
    uint8_t R;
    uint8_t G;
    uint8_t B;

    RgbColor() = default;
    RgbColor(uint8_t red, uint8_t green, uint8_t blue): R(red), G(green), B(blue) {}
};

struct NeoGrbFeature {};
struct NeoWs2812xMethod {};

template<typename Feature, typename Method>
class NeoPixelBus {
public:
    explicit NeoPixelBus(uint16_t) {}

    void Begin() {
        pending.fill(RgbColor(0, 0, 0));
    }

    void SetPixelColor(uint16_t pixel, RgbColor color) {
        pending.at(pixel) = color;
    }

    void Show() {
        displayed = pending;
    }

    const uint8_t* displayedPixels() const {
        static_assert(sizeof(RgbColor) == 3, "The preview expects packed RGB pixels");
        return reinterpret_cast<const uint8_t*>(displayed.data());
    }

private:
    std::array<RgbColor, NUM_LEDS> pending{};
    std::array<RgbColor, NUM_LEDS> displayed{};
};
