#pragma once

#include "ModeChase.h"
#include "ModeBlink.h"

class ChristmasLoop : public Anim {
private:
    ModeChase chase;
    ModeBlink blink;
    bool chasing = true;

public:
    void start() override {
        chasing = true;
        chase.start();
    }

    void changeMode() {
        animo.removeAllAnimations(false);
        chasing = !chasing;
        if (chasing) {
            chase.start();
        } else {
            blink.start();
        }
    }

    void onAdvance() override {
        if (chasing) {
            chase.advance();
        }
    }
};
