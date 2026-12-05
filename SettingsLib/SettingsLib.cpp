
#include <Arduino.h>
#include <EEPROM.h>
#include <math.h>
#include "SettingsLib.h"

// -------------------------------------------------
// OPTIONS
// -------------------------------------------------

const float FSTOP_OPTIONS[FSTOP_COUNT] = {
    1.0f,
    1.0f / 2.0f,
    1.0f / 3.0f,
    1.0f / 4.0f,
    1.0f / 5.0f
};

const int GRADE_OPTIONS[GRADE_COUNT] = {
    0, 1, 2, 3, 4, 5,
    6, 7, 8, 9, 10, 11
};

const int GRADE_NUMBERS[GRADE_COUNT][2] = {
    {0,0}, {-1,0},{0,5} ,{-1,1}, {1,5},
    {-1,2}, {2,5}, {-1,3}, {3,5},
    {-1,4}, {4,5}, {-1,5}
};

// -------------------------------------------------
// EEPROM
// -------------------------------------------------

#define EEPROM_MAGIC 0xD4A9
#define EEPROM_ADDRESS 0

// -------------------------------------------------
// DEFAULT VALUES
// -------------------------------------------------

#define DEFAULT_FSTOP_STEP (1.0f / 3.0f)
#define DEFAULT_TIME 10.0f
#define DEFAULT_WHITE_LEVEL 1.0f
#define DEFAULT_BLACK_LEVEL 0.01f

// -------------------------------------------------
// SETTINGS VARIABLES
// -------------------------------------------------

float fStopStep = DEFAULT_FSTOP_STEP;

float time = DEFAULT_TIME;

float whiteLevel = DEFAULT_WHITE_LEVEL;
float blackLevel = DEFAULT_BLACK_LEVEL;

int gradeSingle = GRADE_00;

const int gradesSplit[2] = {
    GRADE_00,
    GRADE_5
};

float timeSplit[2] = {
    DEFAULT_TIME,
    DEFAULT_TIME
};

// -------------------------------------------------
// VALIDATION
// -------------------------------------------------

static bool ValidGrade(int grade)
{
    return grade >= 0 && grade < GRADE_COUNT;
}

static bool ValidTime(float value)
{
    return isfinite(value) &&
           value > 0.0f &&
           value < MAX_TIME;
}

static bool ValidateSettings()
{
    return
        isfinite(fStopStep) &&
        fStopStep > 0.0f &&
        fStopStep <= 3.0f &&

        ValidTime(time) &&

        isfinite(whiteLevel) &&
        whiteLevel > 0.0f &&
        whiteLevel <= 1.0f &&

        isfinite(blackLevel) &&
        blackLevel > 0.0f &&
        blackLevel <= 1.0f &&

        ValidGrade(gradeSingle) &&

        ValidTime(timeSplit[0]) &&
        ValidTime(timeSplit[1]);
}

// -------------------------------------------------
// LOAD SETTINGS
// -------------------------------------------------

void LoadSettings()
{
    uint16_t magic;
    int address = EEPROM_ADDRESS;

    EEPROM.get(address, magic);
    address += sizeof(magic);

    if (magic != EEPROM_MAGIC)
    {
        ResetSettings();
        return;
    }

    EEPROM.get(address, fStopStep);
    address += sizeof(fStopStep);

    EEPROM.get(address, time);
    address += sizeof(time);

    EEPROM.get(address, whiteLevel);
    address += sizeof(whiteLevel);

    EEPROM.get(address, blackLevel);
    address += sizeof(blackLevel);

    EEPROM.get(address, gradeSingle);
    address += sizeof(gradeSingle);

    EEPROM.get(address, timeSplit[0]);
    address += sizeof(timeSplit[0]);

    EEPROM.get(address, timeSplit[1]);

    if (!ValidateSettings())
        ResetSettings();
}

// -------------------------------------------------
// SAVE SETTINGS
// -------------------------------------------------

void SaveSettings()
{
    if (!ValidateSettings())
        return;

    int address = EEPROM_ADDRESS;

    // Invalidam markerul
    uint16_t invalidMagic = 0;
    EEPROM.put(address, invalidMagic);
    address += sizeof(invalidMagic);

    EEPROM.put(address, fStopStep);
    address += sizeof(fStopStep);

    EEPROM.put(address, time);
    address += sizeof(time);

    EEPROM.put(address, whiteLevel);
    address += sizeof(whiteLevel);

    EEPROM.put(address, blackLevel);
    address += sizeof(blackLevel);

    EEPROM.put(address, gradeSingle);
    address += sizeof(gradeSingle);

    EEPROM.put(address, timeSplit[0]);
    address += sizeof(timeSplit[0]);

    EEPROM.put(address, timeSplit[1]);

    // Scriem markerul la final
    EEPROM.put(EEPROM_ADDRESS, (uint16_t)EEPROM_MAGIC);
}

// -------------------------------------------------
// RESET SETTINGS
// -------------------------------------------------

void ResetSettings()
{
    fStopStep = DEFAULT_FSTOP_STEP;

    time = DEFAULT_TIME;

    whiteLevel = DEFAULT_WHITE_LEVEL;
    blackLevel = DEFAULT_BLACK_LEVEL;

    gradeSingle = GRADE_00;


    timeSplit[0] = DEFAULT_TIME;
    timeSplit[1] = DEFAULT_TIME;

    SaveSettings();
}