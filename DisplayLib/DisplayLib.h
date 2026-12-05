#ifndef DISPLAY_LIB_H
#define DISPLAY_LIB_H

#include <Arduino.h>
#include "TM1638.h"
#include "SettingsLib.h"

#define TM1638_STB  2
#define TM1638_CLK  3
#define TM1638_DATA 4
#define TM1638_STB2 5

#define TM1638_COUNT 2

void DisplayW(const byte word[], int i);
byte GetButton(int i);

void DisplaySingle(int grade, float exposureTime);
void DisplaySplit(float time1, float time2);
void DisplayFStop(float fStop);// ============================================================================
// [TEST STRIPS] Functii afisare modul Test Strip
// ============================================================================
void DisplayTestStrip(int currentStep, int totalSteps, float exposureTime, float evOffset, bool isIncremental);
void DisplayTestStripExposure(int currentStep, int totalSteps, float remainingTime);
void DisplayTestStripSaved(float savedTime);
void SetStepLED(int stepIndex, bool isIncremental);

#endif