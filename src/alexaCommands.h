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

        if (state && !isInRange(percent, 1, 50)) {
            return;
        }

        powerOnPending = false;
        if (!state || isInRange(percent, 6, 10)) { // Off - 8
            handleLightsOff();
        } else if (isInRange(percent, 1, 5)) { // White - 3
            handleLightsOn();
        } else if (isInRange(percent, 11, 15)) { // Toggle - 13
            handleLightToggle();
        } else if (isInRange(percent, 16, 20)) { // Night light - 18
            handleNightLight();
        } else if (isInRange(percent, 21, 25)) { // Rainbow - 23
            handleRainbow();
        } else if (isInRange(percent, 26, 30)) { // Pixel rush - 28
            handlePixelRush();
        } else if (isInRange(percent, 31, 35)) { // Danger - 33
            handleDanger();
        } else if (isInRange(percent, 36, 40)) { // Netflix and Chill - 38
            handleNetflixAndChill();
        } else if (isInRange(percent, 41, 45)) { // Restart - 43
            if (restart) {
                restart();
            }
        } else if (isInRange(percent, 46, 50)) { // Christmas - 48
            handleChristmasMood();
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
