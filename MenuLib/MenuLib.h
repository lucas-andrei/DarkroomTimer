
#ifndef MENU_LIB_H
#define MENU_LIB_H

#include <Arduino.h>
#include "ButtonsLib.h"
extern const byte* currentSetupMenuWord;
extern const byte* previousSetupMenuWord;
void OpenSetupMenu(Button pressedButton);
void StartupMenu(Button pressedButton);


#endif