#include "animationVariable.h"

void AnimationVariable::update(float time) {
    if (time <= 0.0f) {
        value = startValue;
    } else if (time >= 1.0f) {
        value = endValue;
    } else {
        easingFunction(*this, time);
    }
    this->updateCallback(*this);
}
