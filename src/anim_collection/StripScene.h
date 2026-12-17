#pragma once

#include "stripEffects.h"

class StripScene {
public:
    using Renderer = void (*)(unsigned long elapsed);

    void start(Renderer renderer) {
        draw = renderer;
        startedAt = millis();
        lastFrameAt = startedAt;
        setBrightness(255);
        render(0);
    }

    void onAdvance() {
        constexpr unsigned long frameIntervalMs = 33;
        const unsigned long now = millis();
        if (now - lastFrameAt >= frameIntervalMs) {
            lastFrameAt = now;
            render(now - startedAt);
        }
    }

private:
    Renderer draw;
    unsigned long startedAt;
    unsigned long lastFrameAt;

    void render(unsigned long elapsed) {
        clear();
        draw(elapsed);
        show();
    }
};
