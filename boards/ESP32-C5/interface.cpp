#include "core/powerSave.h"
#include <interface.h>

#define BTN_NEXT_PIN 12
#define BTN_SEL_PIN  11
#define BTN_VGND_PIN 10

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description: initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    pinMode(BTN_VGND_PIN, OUTPUT);
    digitalWrite(BTN_VGND_PIN, LOW);

    pinMode(BTN_NEXT_PIN, INPUT_PULLUP);
    pinMode(BTN_SEL_PIN, INPUT_PULLUP);

    bruceConfigPins.i2c_bus = {(gpio_num_t)8, (gpio_num_t)9}; // sda, scl
    bruceConfigPins.rfTx = 0;
    bruceConfigPins.rfRx = 1;
    bruceConfigPins.irTx = 0;
    bruceConfigPins.irRx = 1;
    bruceConfigPins.rotation = 1;

    bruceConfig.startupApp = "WebUI";
}

void _setBrightness(uint8_t brightval) {}

/*********************************************************************
** Function: InputHandler
** Handles PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
**********************************************************************/
void InputHandler(void) {
    static unsigned long selDownTime = 0;
    static bool selHandled = false;
    static bool nextHandled = false;

    bool nextLow = (digitalRead(BTN_NEXT_PIN) == LOW);
    bool selLow  = (digitalRead(BTN_SEL_PIN) == LOW);

    if (nextLow && !nextHandled) {
        delay(25);
        if (digitalRead(BTN_NEXT_PIN) == LOW) {
            NextPress = true;
            AnyKeyPress = true;
            nextHandled = true;
        }
    } else if (!nextLow) {
        nextHandled = false;
    }

    if (selLow) {
        if (selDownTime == 0) {
            selDownTime = millis();
            selHandled = false;
        } else if (!selHandled && (millis() - selDownTime > 650)) {
            EscPress = true;
            AnyKeyPress = true;
            selHandled = true;
        }
    } else {
        if (selDownTime > 0 && !selHandled && (millis() - selDownTime > 25)) {
            SelPress = true;
            AnyKeyPress = true;
        }
        selDownTime = 0;
        selHandled = false;
    }
}

void powerOff() {}

void checkReboot() {}
