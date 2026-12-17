#pragma once

#include "handlers.h"
#include "util/util.h"

class AlexaCommands {
public:
    explicit AlexaCommands(void (*restart)() = nullptr): restart(restart) {}

    void receive(bool state, uint8_t percent) {
        if (state && percent >= 99) {
            // A plain ON can precede the brightness shortcut from an Alexa routine.
            if (!powerOnPending) {
                powerOnPending = true;
                powerOnReceivedAt = millis();
            }
            return;
        }

        if (state && !isInRange(percent, 1, 65)) {
            return;
        }

        powerOnPending = false;
        if (!state || isInRange(percent, 6, 10)) { // Off - 8
            handleLightsOff();
        } else if (isInRange(percent, 1, 5)) { // White - 3
            handleLightsOn();
        } else if (isInRange(percent, 11, 15)) { // Toggle - 13
            handleLightToggle();
        } else if (isInRange(percent, 26, 30)) { // Pixel rush - 28
            handlePixelRush();
        } else if (isInRange(percent, 36, 40)) { // Netflix and Chill - 38
            handleNetflixAndChill();
        } else if (isInRange(percent, 41, 45)) { // Restart - 43
            if (restart) {
                restart();
            }
        } else if (isInRange(percent, 46, 50)) { // Christmas - 48
            handleChristmasMood();
        } else if (isInRange(percent, 51, 55)) { // Galaxy - 53
            handleGalaxy();
        } else if (isInRange(percent, 56, 60)) { // Firework - 58
            handleFirework();
        } else if (isInRange(percent, 61, 65)) { // Cycle effects - 63
            handleEffectCycle();
        }
    }

    void advance() {
        if (powerOnPending && millis() - powerOnReceivedAt >= routineCommandWaitMs) {
            powerOnPending = false;
            handleLightsOn();
        }
    }

private:
    static constexpr unsigned long routineCommandWaitMs = 250;
    void (*restart)();
    bool powerOnPending = false;
    unsigned long powerOnReceivedAt = 0;
};
