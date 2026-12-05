
#include <Arduino.h>
#include <math.h>
#include "AutoDisplayLib.h"
#include "DisplayLib.h"
#include "SettingsLib.h"
#include "TM16XXFonts.h"

#define DIGIT(n) NUMBER_FONT[n]
#define CHAR(c)  FONT_DEFAULT[(c) - 32]

static void PutEV(byte* b, byte p, float ev)
{
    int v = (int)(fabsf(ev) * 10.0f + 0.5f);

    b[p]     = ev < -0.04f ? MINUS : 0;
    b[p + 1] = DIGIT((v / 10) % 10) | 0b10000000;
    b[p + 2] = DIGIT(v % 10);
}

static void PutLux(byte* b, float lux)
{
    unsigned long v = (unsigned long)(lux + 0.5f);

    for (int p = 7; p >= 2; p--)
    {
        b[p] = (v || p == 7) ? DIGIT(v % 10) : 0;
        v /= 10;
    }
}

void AutoShowComp(float evBlack, float evOther, bool timeMode)
{
    DisplaySingle(gradeSingle, time);

    byte b[8] = {0};

    b[0] = CHAR('b');
    PutEV(b, 1, evBlack);

    b[4] = CHAR(timeMode ? 't' : 'W');
    PutEV(b, 5, evOther);

    DisplayW(b, 1);
}

void AutoShowMeasure(bool black, float lux)
{
    DisplaySingle(gradeSingle, time);

    byte b[8] = {0};

    b[0] = CHAR(black ? 'b' : 'W');
    PutLux(b, lux);

    DisplayW(b, 1);
}

void AutoShowTimer(float remaining)
{
    DisplaySingle(gradeSingle, remaining);

    byte b[8] = {0};
    DisplayW(b, 1);
}
