#pragma once

#include <animo.h>

Animo animo;

#include "anim_collection/fadeBrightness.h"
#include "anim_collection/pixelRushLoop.h"
#include "anim_collection/FadeColor.h"
#include "anim_collection/Firework.h"
#include "anim_collection/ChristmasLoop/ChristmasLoop.h"
#include "anim_collection/galacticNebula.h"
#include "anim_collection/EventHorizon.h"
#include "anim_collection/LavaFlow.h"
#include "anim_collection/Prism.h"
#include "anim_collection/StripScene.h"
#include "anim_collection/Tide.h"
#include "anim_collection/Window.h"

enum class LightMode {
    Off,
    White,
    PixelRush,
    NetflixAndChill,
    Christmas,
    Galaxy,
    Firework,
    Tide,
    EventHorizon,
    Prism,
    LavaFlow,
};

LightMode lightMode = LightMode::Off;
PixelRushLoop pixelRushLoop;
FadeColor fadeColor(stripState.colors);
FadeBrightness fadeBrightness(stripState.brightness);
ChristmasLoop christmasLoop;
GalacticNebula galacticNebula;
Firework firework;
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
        case LightMode::Tide:
        case LightMode::EventHorizon:
        case LightMode::Prism:
        case LightMode::LavaFlow:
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

void handleStripScene(LightMode mode, StripScene::Renderer renderer) {
    if (selectLightMode(mode)) {
        stripScene.start(renderer);
    }
}

void handleSceneCycle() {
    switch (lightMode) {
        case LightMode::Tide:
            handleStripScene(LightMode::EventHorizon, EventHorizon::draw);
            break;
        case LightMode::EventHorizon:
            handleStripScene(LightMode::Prism, Prism::draw);
            break;
        case LightMode::Prism:
            handleStripScene(LightMode::LavaFlow, LavaFlow::draw);
            break;
        default:
            handleStripScene(LightMode::Tide, Tide::draw);
            break;
    }
}
