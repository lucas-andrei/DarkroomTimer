#include <Arduino.h>
#include <math.h>
#include "CalcLib.h"
#include "SettingsLib.h"
#include "StepsLib.h"

       // StepsLib.h o declara cu (float, float), dar definitia e (float, double)

#define MAX_COMP_EV   3.0f
#define LEVEL_MIN     0.0001f
#define LUX_FULL      1000.0f                    // lux ce corespunde lui 1.0 (SettingsLib cere nivele in (0, 1])

// --- CALIBRARE (valori EXEMPLU, de calibrat cu hartia) ---
#define K_EXPOSURE    0.1f                       // timp = K / whiteLevel
#define DEV_GRADE00   6.0f                       // contrast (EV) pentru grad 00 (moale)
#define DEV_GRADE5    2.0f                       // contrast (EV) pentru grad 5 (dur)

static float comp[3] = {0, 0, 0};                // compensari in EV: Black, White, Time

static void Recalculate()
{
    float w = fmaxf(fstop(whiteLevel, (double)comp[(int)CalcTarget::White]), LEVEL_MIN);
    float b = fmaxf(fstop(blackLevel, (double)comp[(int)CalcTarget::Black]), LEVEL_MIN);
    float deltaEV = fmaxf(logf(b / w) / logf(2.0f), 0.0f);
    float x = (DEV_GRADE00 - deltaEV) / (DEV_GRADE00 - DEV_GRADE5);          // 0 = grad 00, 1 = grad 5
    gradeSingle = (int)(constrain(x, 0.0f, 1.0f) * (GRADE_COUNT - 1) + 0.5f);
    time = constrain(fstop(K_EXPOSURE / w, (double)comp[(int)CalcTarget::Time]), 0.1f, 500.0f);
}

void CalcAdjust(CalcTarget t, float dir)
{
    float* ev = &comp[(int)t];
    *ev = constrain(*ev + dir * fStopStep, -MAX_COMP_EV, MAX_COMP_EV);
    Recalculate();
}

float CalcComp(CalcTarget t) { return comp[(int)t]; }

void CalcSetLevel(CalcTarget t, float lux)
{
    float level = constrain(lux / LUX_FULL, LEVEL_MIN, 1.0f);                // SettingsLib cere (0, 1]
    (t == CalcTarget::Black ? blackLevel : whiteLevel) = level;
    Recalculate();
}
