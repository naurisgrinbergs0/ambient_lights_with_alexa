#pragma once

#include <animo.h>

Animo animo;

#include "anim_collection/fadeBrightness.h"
#include "anim_collection/PulseBrightnessLoop.h"
#include "anim_collection/rainbowLoop.h"
#include "anim_collection/pixelRushLoop.h"
#include "anim_collection/FadeColor.h"
#include "anim_collection/ChristmasLoop/ChristmasLoop.h"
#include "anim_collection/Window.h"

enum class LightMode {
    Off,
    White,
    NightLight,
    Rainbow,
    PixelRush,
    Danger,
    NetflixAndChill,
    Christmas,
};

LightMode lightMode = LightMode::Off;
RainbowLoop rainbowLoop(stripState.colors);
PixelRushLoop pixelRushLoop;
PulseBrightnessLoop pulseBrightnessLoop;
FadeColor fadeColor(stripState.colors);
FadeBrightness fadeBrightness(stripState.brightness);
ChristmasLoop christmasLoop;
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
    if (lightMode == LightMode::PixelRush) {
        pixelRushLoop.onAdvance();
    } else if (lightMode == LightMode::Christmas) {
        christmasLoop.onAdvance();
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

void handleNightLight() {
    if (!selectLightMode(LightMode::NightLight)) {
        return;
    }

    fadeBrightness.setTargetBrightness(255);
    fadeBrightness.setDuration(500);
    fadeBrightness.setUpdate(true);
    fadeBrightness.start();

    for (uint16_t i = 0; i < NUM_LEDS; ++i) {
        const uint8_t level = i < 110 ? 0 : 255;
        fadeColor.setTargetRGB(i, level, level, level);
    }
    fadeColor.setDuration(500);
    fadeColor.start();
}

void handleRainbow() {
    if (selectLightMode(LightMode::Rainbow)) {
        setBrightness(255);
        rainbowLoop.setDuration(10000);
        rainbowLoop.start();
    }
}

void handlePixelRush() {
    if (selectLightMode(LightMode::PixelRush)) {
        setBrightness(255);
        pixelRushLoop.start();
    }
}

void handleDanger() {
    if (selectLightMode(LightMode::Danger)) {
        setRGB(255, 0, 0);
        pulseBrightnessLoop.setFadeInDuration(2000);
        pulseBrightnessLoop.setFadeOutDuration(1000);
        pulseBrightnessLoop.setStartBrightness(0);
        pulseBrightnessLoop.setEndBrightness(255);
        pulseBrightnessLoop.start();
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
