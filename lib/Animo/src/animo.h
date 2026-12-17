#pragma once

#include "anim/animationVariable.h"
#include "anim/easingFunctions.h"
#include "anim/animation.h"
#include "anim/animationChain.h"

#define ANIMO_LINEAR_EASING linearEasing
#define ANIMO_QUADRATIC_EASING quadraticEasing
#define ANIMO_CUBIC_EASING cubicEasing
#define ANIMO_SIGMOID_EASING sigmoidEasing
#define ANIMO_FAST_SIGMOID_EASING fastSigmoidEasing

class Animo {
private:
    std::vector<Animation*> animations;
    std::vector<AnimationChain*> animationChains;

public:
    ~Animo();

    void advanceAnimations();
    void removeAllAnimations(bool allowToFinish = true);
    void removeAllAnimationChains(bool allowToFinish = true);

    Animation* addAnimation(unsigned long duration, bool isLoop = false);
    void removeAnimation(Animation* animation, bool allowToFinish = true);

    AnimationChain* addAnimationChain(bool isLoop = false, std::function<void()> finishedCallback = nullptr);
    void removeAnimationChain(AnimationChain* animation, bool allowChainToFinish = true, bool allowAnimationToFinish = true);
};
