/**
 * Rainbow loop animation
*/
#pragma once
#include <animo.h>
#include "anim.h"
#include "FadeColor.h"

class RainbowLoop : public Anim {
    private:
        unsigned long duration;
        FadeColor transition;

    public:
        RainbowLoop(RgbColor* colors): transition(colors) {}

        void setDuration(unsigned long duration) {
            this->duration = duration;
        }

        void start() override {
            Animation* anim = animo.addAnimation(duration, true);
            anim->addVar(0, 360,
                [](const AnimationVariable var) {
                    setHSV(var.value, 255, 255, true);
                },
                ANIMO_LINEAR_EASING);

            transition.setDuration(400);
            transition.setTargetRGB(255, 0, 0);
            transition.onFinished([anim]() {
                anim->start();
            });
            transition.start();
        }
};
