#include "SettingsLib.h"
#include "DarkRoomLED.h"
#include <Adafruit_NeoPixel.h>

// Hardware configuration
#define LEDSPIN 14
#define LEDSIZE 64

// Contrast structure
struct ContrastRGB {
    int grad;
    float Y;
    float M;
    byte R;
    byte G;
    byte B;
};

// Original contrast table
static const ContrastRGB contraste[GRADE_COUNT] = {
    {GRADE_00,  115,   0,   255, 255,   0},
    {GRADE_0,   100,   5,   255, 222,   8},
    {GRADE_0_5,  87.5, 7.5, 255, 194,  12},
    {GRADE_1,    75,  10,   255, 166,  15},
    {GRADE_1_5,  63.5, 15,   255, 140,  23},
    {GRADE_2,    52,  20,   255, 115,  30},
    {GRADE_2_5,  43,  32.5, 255,  95,  49},
    {GRADE_3,    34,  45,   255,  75,  68},
    {GRADE_3_5,  25.5,60.5, 255,  57,  91},
    {GRADE_4,    17,  76,   255,  38, 114},
    {GRADE_4_5,   8.5,123,   255,  19, 185},
    {GRADE_5,     0, 170,   255,   0, 255}
};

// WS2812B ring
static Adafruit_NeoPixel strip(
    LEDSIZE,
    LEDSPIN,
    NEO_GRB + NEO_KHZ800
);

// Initialize
void begin()
{
    strip.begin();
    strip.setBrightness(255);
    strip.clear();
    strip.show();
}

// Display contrast grade
void DisplayGrade(int nGrade, int nIntensity)
{
    if (nGrade < 0 || nGrade >= GRADE_COUNT)
        return;

    nIntensity = constrain(nIntensity, 0, 100);

    byte red;

    if (nGrade < GRADE_2_5) {
        red = nIntensity * contraste[nGrade].G / 100;
    }
    else {
        red = nIntensity * contraste[nGrade].B / 100;
    }

    byte green = nIntensity * contraste[nGrade].G / 100;
    byte blue  = nIntensity * contraste[nGrade].B / 100;

    uint32_t color = strip.Color(red, green, blue);

    strip.fill(color);
    strip.show();
}

// Clear ring
void ClearLEDs()
{
    strip.clear();
    strip.show();
}

// Timed exposure
void TimedDisplay(float time, int nGrade, int nIntensity)
{
    if (time < 0)
        return;

    DisplayGrade(nGrade, nIntensity);

    delay((unsigned long)(time * 1000.0));

    ClearLEDs();
}
void SplitGrade(float times[], int grades[], int nIntensity)
{
  TimedDisplay(times[0], grades[0], nIntensity);
  TimedDisplay(times[1], grades[1], nIntensity);
}
void DisplaySplitGrade(int grade1, int grade2, int intensity)
{
    if (grade1 < 0 || grade1 >= GRADE_COUNT ||
        grade2 < 0 || grade2 >= GRADE_COUNT)
        return;

    intensity = constrain(intensity, 0, 100);

    byte red = (
        contraste[grade1].R +
        contraste[grade2].R
    ) / 2;

    byte green = (
        contraste[grade1].G +
        contraste[grade2].G
    ) / 2;

    byte blue = (
        contraste[grade1].B +
        contraste[grade2].B
    ) / 2;

    red = red * intensity / 100;
    green = green * intensity / 100;
    blue = blue * intensity / 100;

    strip.fill(strip.Color(red, green, blue));
    strip.show();
}