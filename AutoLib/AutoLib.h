#ifndef AUTO_LIB_H
#define AUTO_LIB_H

#include <Arduino.h>
#include "ButtonsLib.h"

/*
 * AutoLib - modulul AUTO, ca stari in StateMachine.
 * HandleState() apeleaza, in functie de currentState:
 *   State::AutoSensor -> AutoSensor(pressedButton)   (ecranul principal + masurare)
 *   State::AutoTimer  -> AutoTimer(pressedButton)    (expunerea in curs)
 * Rezultatul pentru Manual ramane in `time` si `gradeSingle` (SettingsLib).
 */

void AutoSensor(Button pressedButton);
void AutoTimer(Button pressedButton);

#endif
