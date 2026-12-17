#include "animationChain.h"

AnimationChain::~AnimationChain() {
    for(Animation* anim: this->animations) {
        delete anim;
    }
}

Animation* AnimationChain::currAnim() {
    return this->animations[this->playingAnimIndex];
}

void AnimationChain::update() {
    if (!isActive) {
        return;
    }

    currAnim()->update();
    if (!currAnim()->isFinished) {
        return;
    }

    if (playingAnimIndex + 1U < animations.size()) {
        ++playingAnimIndex;
        currAnim()->start();
    } else if (isLoop) {
        start();
    } else {
        isActive = false;
        isFinished = true;
        if (finishedCallback) {
            finishedCallback();
        }
    }
}

void AnimationChain::start() {
    this->playingAnimIndex = 0;
    this->isFinished = this->animations.empty();
    if (this->isFinished) {
        this->isActive = false;
        return;
    }
    this->isActive = true;

    this->currAnim()->start();
    this->currAnim()->pausedTime = 0;
}

void AnimationChain::pause() {
    this->isActive = false;
    this->currAnim()->pause();
}

Animation* AnimationChain::addAnimation(unsigned long duration) {
    Animation* animation = new Animation(duration, false);
    this->animations.push_back(animation);
    return animation;
}

void AnimationChain::removeAnimation(Animation* animation, bool allowToFinish) {
    auto it = std::find_if(animations.begin(), animations.end(),
        [animation](const Animation* anim) {
            return anim == animation;
        });

    if (it != animations.end()) {
        if (allowToFinish) {
            
        } else {
            animations.erase(it);
            delete animation;
        }
    }
}
