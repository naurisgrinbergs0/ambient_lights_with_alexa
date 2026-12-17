#pragma once

#include <animo.h>

Animo animo;

#include "anim_collection/fadeBrightness.h"
#include "anim_collection/pixelRushLoop.h"
#include "anim_collection/FadeColor.h"
#include "anim_collection/Firework.h"
#include "anim_collection/ChristmasLoop/ChristmasLoop.h"
#include "anim_collection/galacticNebula.h"
#include "anim_collection/LavaFlow.h"
#include "anim_collection/NightTrain.h"
#include "anim_collection/LightningStorm.h"
#include "anim_collection/RedRush.h"
#include "anim_collection/KineticSand.h"
#include "anim_collection/StripScene.h"
#include "anim_collection/Window.h"

enum class LightMode {
    Off,
    White,
    PixelRush,
    NetflixAndChill,
    Christmas,
    Galaxy,
    Firework,
    LavaFlow,
    NightTrain,
    LightningStorm,
    RedRush,
    KineticSand,
};

LightMode lightMode = LightMode::Off;
PixelRushLoop pixelRushLoop;
FadeColor fadeColor(stripState.colors);
FadeBrightness fadeBrightness(stripState.brightness);
ChristmasLoop christmasLoop;
GalacticNebula galacticNebula;
Firework firework;
LavaFlow lavaFlow;
StripScene stripScene;
Window powerSweep;

bool selectLightMode(LightMode mode) {
    if (lightMode == mode) {
        return false;
    }

    animo.removeAllAnimations(false);
    animo.removeAllAnimationChains(false);
    lightMode = mode;
    return true;
}

void advanceAllAnims() {
    switch (lightMode) {
        case LightMode::PixelRush:
            pixelRushLoop.onAdvance();
            break;
        case LightMode::Christmas:
            christmasLoop.onAdvance();
            break;
        case LightMode::Galaxy:
            galacticNebula.onAdvance();
            break;
        case LightMode::Firework:
            firework.onAdvance();
            break;
        case LightMode::LavaFlow:
            lavaFlow.onAdvance();
            break;
        case LightMode::NightTrain:
        case LightMode::LightningStorm:
        case LightMode::RedRush:
        case LightMode::KineticSand:
            stripScene.onAdvance();
            break;
        default:
            break;
    }
}

void handleLightsOn() {
    if (selectLightMode(LightMode::White)) {
        setBrightness(255);
        powerSweep.start(true);
    }
}

void handleLightsOff() {
    if (selectLightMode(LightMode::Off)) {
        powerSweep.start(false);
    }
}

void handleLightToggle() {
    if (lightMode == LightMode::Off) {
        handleLightsOn();
    } else {
        handleLightsOff();
    }
}

void handlePixelRush() {
    if (selectLightMode(LightMode::PixelRush)) {
        setBrightness(255);
        pixelRushLoop.start();
    }
}

void handleNetflixAndChill() {
    if (!selectLightMode(LightMode::NetflixAndChill)) {
        return;
    }

    fadeBrightness.setTargetBrightness(80);
    fadeBrightness.setDuration(500);
    fadeBrightness.setUpdate(true);
    fadeBrightness.start();

    fadeColor.setDuration(1000);
    fadeColor.setTargetRGB(255, 33, 140);
    fadeColor.start();
}

void handleChristmasMood() {
    if (selectLightMode(LightMode::Christmas)) {
        christmasLoop.start();
    } else {
        christmasLoop.changeMode();
    }
}

void handleGalaxy() {
    if (selectLightMode(LightMode::Galaxy)) {
        galacticNebula.start();
    }
}

void handleFirework() {
    if (selectLightMode(LightMode::Firework)) {
        firework.start();
    }
}

void handleLavaFlow() {
    if (selectLightMode(LightMode::LavaFlow)) {
        lavaFlow.start();
    }
}

void handleEffectCycle() {
    // Enter at Lava Lamp from any unrelated mode, including Off.
    switch (lightMode) {
        case LightMode::LavaFlow:
            selectLightMode(LightMode::NightTrain);
            stripScene.start(NightTrain::draw);
            break;
        case LightMode::NightTrain:
            selectLightMode(LightMode::LightningStorm);
            stripScene.start(LightningStorm::draw);
            break;
        case LightMode::LightningStorm:
            selectLightMode(LightMode::RedRush);
            stripScene.start(RedRush::draw);
            break;
        case LightMode::RedRush:
            selectLightMode(LightMode::KineticSand);
            stripScene.start(KineticSand::draw);
            break;
        default:
            handleLavaFlow();
            break;
    }
}
