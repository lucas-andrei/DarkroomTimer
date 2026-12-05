#ifndef SETTINGS_LIB_H
#define SETTINGS_LIB_H

#include <Arduino.h>

#define FSTOP_COUNT 5
#define GRADE_COUNT 12
#define MAX_TIME 999
#define GRADE_00    0
#define GRADE_0     1
#define GRADE_0_5   2
#define GRADE_1     3
#define GRADE_1_5   4
#define GRADE_2     5
#define GRADE_2_5   6
#define GRADE_3     7
#define GRADE_3_5   8
#define GRADE_4     9
#define GRADE_4_5   10
#define GRADE_5     11

extern const float FSTOP_OPTIONS[FSTOP_COUNT];
extern const int GRADE_OPTIONS[GRADE_COUNT];
extern const int GRADE_NUMBERS[GRADE_COUNT][2];

// Setari generale
extern float fStopStep;
extern float time;
extern float whiteLevel;
extern float blackLevel;

// Single
extern int gradeSingle;

// Split
extern const int gradesSplit[2];
extern float timeSplit[2];

// EEPROM
void LoadSettings();
void SaveSettings();
void ResetSettings();

#endif