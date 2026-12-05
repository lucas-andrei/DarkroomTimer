#include <Arduino.h>
#include "ButtonsLib.h"

#define DEBOUNCE_DELAY 40

Button ReadButtons(byte buttons1, byte buttons2)
{
    static Button lastReading = Button::None;
    static Button stableButton = Button::None;

    static unsigned long lastChangeTime = 0;

    uint16_t buttons = buttons1 | ((uint16_t)buttons2 << 8);

    Button reading = Button::None;

    if (buttons & (buttons - 1))
        reading = Button::Multiple;

    // Modul 1
    else if (buttons & (1 << 0)) reading = Button::Auto;
    else if (buttons & (1 << 1)) reading = Button::Manual;
    else if (buttons & (1 << 2)) reading = Button::SingleGrade;
    else if (buttons & (1 << 3)) reading = Button::SplitGrade;
    else if (buttons & (1 << 4)) reading = Button::Grade;
    else if (buttons & (1 << 5)) reading = Button::Compensate;
    else if (buttons & (1 << 6)) reading = Button::Test;
    else if (buttons & (1 << 7)) reading = Button::Setup;

    // Modul 2
    else if (buttons & (1 << 8)) reading = Button::Focus;
    else if (buttons & (1 << 9)) reading = Button::Exposure;
    else if (buttons & (1 << 10)) reading = Button::Left;
    else if (buttons & (1 << 11)) reading = Button::Down;
    else if (buttons & (1 << 12)) reading = Button::Right;
    else if (buttons & (1 << 13)) reading = Button::Up;
    else if (buttons & (1 << 14)) reading = Button::Enter;
    else if (buttons & (1 << 15)) reading = Button::Exit;

    // Detectăm schimbarea stării
    if (reading != lastReading)
    {
        lastChangeTime = millis();
        lastReading = reading;
    }

    // Verificăm dacă starea este stabilă
    if (millis() - lastChangeTime >= DEBOUNCE_DELAY)
    {
        if (reading != stableButton)
        {
            stableButton = reading;

            // Returnăm evenimentul o singură dată la apăsare
            if (stableButton != Button::None)
                return stableButton;
        }
    }

    return Button::None;
}