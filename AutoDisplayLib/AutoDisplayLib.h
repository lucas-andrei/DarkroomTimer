#ifndef AUTO_DISPLAY_LIB_H
#define AUTO_DISPLAY_LIB_H

#include <Arduino.h>

/*
 * AutoDisplayLib - ecranele modulului AUTO (afisajul 1: grad + timp; afisajul 2: dupa ecran).
 * Gradul si timpul se iau din SettingsLib (gradeSingle, time).
 */

void AutoShowComp(float evBlack, float evOther, bool timeMode);   // b +x.x  W +x.x (sau t +x.x)
void AutoShowMeasure(bool black, float lux);                     // b / W si luxii
void AutoShowTimer(float remaining);                             // timpul ramas pe afisajul 1

#endif
