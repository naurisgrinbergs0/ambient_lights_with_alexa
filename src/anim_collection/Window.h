#pragma once

#include <animo.h>

class Window {
public:
    void start(bool turnOn) {
        constexpr unsigned long turnOnDurationMs = 1600;
        constexpr unsigned long turnOffDurationMs = 3200;
        const unsigned long durationMs = turnOn ? turnOnDurationMs : turnOffDurationMs;
        const uint8_t level = turnOn ? 255 : 0;
        Animation* animation = animo.addAnimation(durationMs);
        animation->addVar(0, NUM_LEDS,
            [level, drawn = 0](const AnimationVariable frame) mutable {
                if (frame.value == drawn) {
                    return;
                }

                for (; drawn < frame.value; ++drawn) {
                    setRGB(drawn, level, level, level);
                }
                show();
            }, ANIMO_LINEAR_EASING);
        animation->start();
    }
};
