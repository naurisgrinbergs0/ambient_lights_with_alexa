#include "animation.h"

void Animation::update() {
    if (!isActive) {
        return;
    }

    const unsigned long elapsed = millis() - startTime;
    const bool finished = elapsed >= duration;
    const float progress = finished ? 1.0f : float(elapsed) / duration;
    for (AnimationVariable& var : variables) {
        var.update(progress);
    }

    if (!finished) {
        return;
    }

    if (isLoop) {
        if (iterationFinishedCallback) {
            iterationFinishedCallback();
        }
        start();
    } else {
        isActive = false;
        isFinished = true;
        if (finishedCallback) {
            finishedCallback();
        }
    }
}

void Animation::start() {
    this->isFinished = false;
    this->isActive = true;
    this->startTime = this->pausedTime == 0
        ? millis()
        : millis() - (this->pausedTime - this->startTime);
    this->pausedTime = 0;
}

void Animation::pause() {
    this->isActive = false;
    this->pausedTime = millis();
}

void Animation::addVar(int startValue, int endValue, 
    std::function<void(const AnimationVariable)> updateCallback, EasingFunction easingFunction) {
    AnimationVariable variable = AnimationVariable(startValue, endValue, updateCallback, easingFunction);
    this->variables.push_back(variable);
}

void Animation::setFinishedCallback(std::function<void()> finishedCallback) {
    this->finishedCallback = finishedCallback;
}
void Animation::setIterationFinishedCallback(std::function<void()> iterationFinishedCallback) {
    this->iterationFinishedCallback = iterationFinishedCallback;
}

void Animation::removeVar(AnimationVariable* variable) {
    auto it = std::find_if(variables.begin(), variables.end(),
        [variable](const AnimationVariable& var) {
            return &var == variable;
        });

    if (it != variables.end()) {
        variables.erase(it);
    }
}
