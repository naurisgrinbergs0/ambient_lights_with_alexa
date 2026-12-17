#pragma once

#include <Arduino.h>

class ModeBlink {
private:
    const RgbColor christmasColors[4] = {
        RgbColor(255, 0, 0),
        RgbColor(0, 255, 0),
        RgbColor(255, 221, 0),
        RgbColor(0, 0, 255)
    };
    bool fadingIn;
    uint8_t targetBrightness;
    unsigned long patternStarted;
    unsigned long patternDuration;
    unsigned long fadeDuration;

    void preparePattern() {
        patternStarted = millis();
        patternDuration = random(5000, 10000);
        targetBrightness = random(50, 255);
        fadeDuration = random(1000, 5000);
        const uint16_t groupSize = random(1, 6);
        const uint16_t gapSize = random(10 - groupSize, 30);
        const uint16_t offset = random(0, gapSize);
        const RgbColor color = christmasColors[random(0, 4)];

        clear();
        for (uint16_t i = 0; i < NUM_LEDS; ++i) {
            if ((i + offset) % (groupSize + gapSize) < groupSize) {
                setRGB(i, color.R, color.G, color.B);
            }
        }
    }

public:
    void start() {
        fadingIn = true;
        preparePattern();
        setBrightness(0, true);

        Animation* animation = animo.addAnimation(fadeDuration, true);
        animation->addVar(0, 255, [this](const AnimationVariable frame) {
            const uint8_t level = fadingIn ? frame.value : 255 - frame.value;
            const uint8_t brightness = targetBrightness * level / 255;
            if (brightness != stripState.brightness) {
                setBrightness(brightness, true);
            }
        }, ANIMO_CUBIC_EASING);
        animation->setIterationFinishedCallback([this, animation]() {
            fadingIn = !fadingIn;
            if (fadingIn && millis() - patternStarted >= patternDuration) {
                preparePattern();
                animation->duration = fadeDuration;
            }
        });
        animation->start();
    }
};
