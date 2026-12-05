#ifndef CALC_LIB_H
#define CALC_LIB_H

#include <Arduino.h>

/*
 * CalcLib - calculul gradului si timpului din alb, negru si compensari.
 * Rezultatul se scrie in `time` si `gradeSingle` (SettingsLib), de unde il ia Manual.
 * Nu salveaza in EEPROM: apelantul decide cand apeleaza SaveSettings().
 */

enum class CalcTarget { Black, White, Time };

void  CalcAdjust(CalcTarget t, float dir);        // dir = +1 / -1: un pas de fStopStep, limitat la +-3 EV
float CalcComp(CalcTarget t);                     // compensarea curenta, in EV
void  CalcSetLevel(CalcTarget t, float lux);      // t = Black sau White: lux masurat -> nivel

#endif
