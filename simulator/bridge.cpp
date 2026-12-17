#include "util/strip.h"
#include "alexaCommands.h"

namespace {
uint32_t clockMs = 0;
uint32_t randomState = 1;
AlexaCommands alexaCommands;
}

unsigned long millis() {
    return clockMs;
}

long random(long minValue, long maxValue) {
    if (maxValue <= minValue) {
        return minValue;
    }

    randomState ^= randomState << 13;
    randomState ^= randomState >> 17;
    randomState ^= randomState << 5;
    return minValue + randomState % (maxValue - minValue);
}

extern "C" {
    void reset_preview() {
        animo.removeAllAnimations(false);
        animo.removeAllAnimationChains(false);
        alexaCommands = AlexaCommands();
        lightMode = LightMode::Off;
        clockMs = 0;
        randomState = 1;
        setBrightness(0);
        clear(true);
    }

    void advance_preview(uint32_t elapsedMs) {
        clockMs += elapsedMs;
        alexaCommands.advance();
        animo.advanceAnimations();
        advanceAllAnims();
    }

    void trigger_mode(unsigned int routine) {
        alexaCommands.receive(routine != 0, routine);
    }

    const uint8_t* strip_pixels() {
        return stripState.strip.displayedPixels();
    }

    unsigned int led_count() {
        return NUM_LEDS;
    }

    unsigned int strip_brightness() {
        return stripState.brightness;
    }

    unsigned int active_mode() {
        return static_cast<unsigned int>(lightMode);
    }
}
