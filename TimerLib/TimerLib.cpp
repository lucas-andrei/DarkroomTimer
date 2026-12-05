
#include <Arduino.h>
#include <math.h>

#include "TimerLib.h"
#include "SettingsLib.h"
#include "StateMachine.h"
#include "DisplayLib.h"
#include "DarkRoomLED.h"

// =================================================
// CONFIGURARI GLOBALE TIMER
// =================================================

TimerMode activeTimerMode = TimerMode::Single;

bool expConsecutive = true;  // true = paralel, false = consecutiv

int testStripCount = 7;      // 3, 5, 7 sau 9
int ledIntensity = 10;       // Intensitate LED (%)

// =================================================
// STARE INTERNA TIMER
// =================================================

static bool running = false;

static unsigned long startMillis = 0;
static unsigned long lastDisplayUpdate = 0;

static const unsigned long DISPLAY_REFRESH_MS = 100;

// Split
static byte splitPhase = 0;
static bool parallelSwitched = false;

// Test Strip
static float stripDeltaTimes[9];
static float stripOffsets[9];

static int currentStripIndex = 0;
static bool waitingNextStrip = false;

// =================================================
// FUNCTII AUXILIARE
// =================================================

float CalcFStopTime(float baseTime, float deltaF)
{
    if (!isfinite(baseTime) || baseTime <= 0.0f)
        baseTime = 10;//ASTA MUSAI MODIFICAT;

    return baseTime * pow(2.0f, deltaF);
}

bool IsTimerRunning()
{
    return running;
}

// =================================================
// CALCUL TEST STRIPS
// =================================================

static void PrepareTestStrips()
{
    if (testStripCount != 3 &&
        testStripCount != 5 &&
        testStripCount != 7 &&
        testStripCount != 9)
    {
        testStripCount = 7;
    }

    int half = (testStripCount - 1) / 2;

    float previousTotal = 0.0f;

    for (int i = 0; i < testStripCount; i++)
    {
        float evOffset = (i - half) * fStopStep;

        float totalTime = CalcFStopTime(::time, evOffset);

        if (totalTime < 0.05f)
            totalTime = 0.05f;

        stripOffsets[i] = evOffset;

        stripDeltaTimes[i] =
            (i == 0) ? totalTime : totalTime - previousTotal;

        if (stripDeltaTimes[i] < 0.05f)
            stripDeltaTimes[i] = 0.05f;

        previousTotal = totalTime;
    }

    currentStripIndex = 0;
    waitingNextStrip = false;
}

// =================================================
// START TIMER
// =================================================

void StartTimer()
{
    if (running)
        return;

    running = true;

    startMillis = millis();
    lastDisplayUpdate = 0;

    splitPhase = 0;
    parallelSwitched = false;

    waitingNextStrip = false;

    switch (activeTimerMode)
    {
        // -----------------------------------------
        // SINGLE GRADE
        // -----------------------------------------

        case TimerMode::Single:
        {
            DisplayGrade(gradeSingle, ledIntensity);

            DisplaySingle(gradeSingle, ::time);

            break;
        }

        // -----------------------------------------
        // SPLIT GRADE
        // -----------------------------------------

        case TimerMode::Split:
        {
            if (focusActive)
            {
                DisplaySplitGrade(
                    gradesSplit[0],
                    gradesSplit[1],
                    ledIntensity
            );
            }

            DisplaySplit(timeSplit[0], timeSplit[1]);

            break;
        }

        // -----------------------------------------
        // TEST STRIP
        // -----------------------------------------

        case TimerMode::TestStrip:
        {
            PrepareTestStrips();

            DisplayGrade(gradeSingle, ledIntensity);

            DisplayTestStripExposure(
                currentStripIndex,
                testStripCount,
                stripDeltaTimes[currentStripIndex]
            );

            break;
        }
    }
}

// =================================================
// STOP TIMER
// =================================================

void StopTimer()
{
    running = false;

    waitingNextStrip = false;

    ClearLEDs();

    currentState = State::Startup;
}

// =================================================
// HANDLE TIMER
// Se apeleaza la fiecare loop() in State::Running
// =================================================

void HandleTimer(Button pressedButton)
{
    // ---------------------------------------------
    // OPRIRE DE URGENTA
    // ---------------------------------------------

    if (pressedButton == Button::Exit)
    {
        StopTimer();
        return;
    }

    // ---------------------------------------------
    // PAUZA INTRE BENZILE TEST STRIP
    // ---------------------------------------------

    if (activeTimerMode == TimerMode::TestStrip &&
        waitingNextStrip)
    {
        if (pressedButton == Button::Exposure ||
            pressedButton == Button::Enter)
        {
            waitingNextStrip = false;

            running = true;

            startMillis = millis();
            lastDisplayUpdate = 0;

            DisplayGrade(gradeSingle, ledIntensity);

            DisplayTestStripExposure(
                currentStripIndex,
                testStripCount,
                stripDeltaTimes[currentStripIndex]
            );
        }

        return;
    }

    // ---------------------------------------------
    // VERIFICARE TIMER
    // ---------------------------------------------

    if (!running)
    {
        currentState = State::Startup;
        return;
    }

    unsigned long now = millis();

    float elapsed =
        (float)(now - startMillis) / 1000.0f;

    // =================================================
    // 1. SINGLE GRADE
    // =================================================

    switch (activeTimerMode)
    {
        case TimerMode::Single:
        {
            float remaining = ::time - elapsed;

            if (remaining <= 0.0f)
            {
                DisplaySingle(gradeSingle, 0.0f);

                StopTimer();
                return;
            }

            if (now - lastDisplayUpdate >= DISPLAY_REFRESH_MS)
            {
                lastDisplayUpdate = now;

                DisplaySingle(gradeSingle, remaining);
            }

            break;
        }

        // =================================================
        // 2. SPLIT GRADE
        // =================================================

        case TimerMode::Split:
        {
            // -----------------------------------------
            // SPLIT PARALEL
            // -----------------------------------------

            if (expConsecutive)
            {
                float rem0 = timeSplit[0] - elapsed;
                float rem1 = timeSplit[1] - elapsed;

                if (rem0 < 0.0f)
                    rem0 = 0.0f;

                if (rem1 < 0.0f)
                    rem1 = 0.0f;

                if (rem0 <= 0.0f && rem1 <= 0.0f)
                {
                    DisplaySplit(0.0f, 0.0f);

                    StopTimer();
                    return;
                }

                // Schimbam gradul cand expira timpul mai scurt
                if (focusActive&&!parallelSwitched)
                {
                    if (rem0 <= 0.0f && rem1 > 0.0f)
                    {
                        DisplayGrade(gradesSplit[1], ledIntensity);

                        parallelSwitched = true;
                    }
                    else if (rem1 <= 0.0f && rem0 > 0.0f)
                    {
                        DisplayGrade(gradesSplit[0], ledIntensity);

                        parallelSwitched = true;
                    }
                }

                if (now - lastDisplayUpdate >= DISPLAY_REFRESH_MS)
                {
                    lastDisplayUpdate = now;

                    DisplaySplit(rem0, rem1);
                }
            }

            // -----------------------------------------
            // SPLIT CONSECUTIV
            // -----------------------------------------

            else
            {
                if (splitPhase == 0)
                {
                    float rem0 = timeSplit[0] - elapsed;

                    if (rem0 <= 0.0f)
                    {
                        splitPhase = 1;

                        startMillis = now;
                        lastDisplayUpdate = 0;

                        DisplayGrade(gradesSplit[1], ledIntensity);

                        DisplaySplit(0.0f, timeSplit[1]);

                        return;
                    }

                    if (now - lastDisplayUpdate >= DISPLAY_REFRESH_MS)
                    {
                        lastDisplayUpdate = now;

                        DisplaySplit(rem0, timeSplit[1]);
                    }
                }
                else
                {
                    float rem1 = timeSplit[1] - elapsed;

                    if (rem1 <= 0.0f)
                    {
                        DisplaySplit(0.0f, 0.0f);

                        StopTimer();
                        return;
                    }

                    if (now - lastDisplayUpdate >= DISPLAY_REFRESH_MS)
                    {
                        lastDisplayUpdate = now;

                        DisplaySplit(0.0f, rem1);
                    }
                }
            }

            break;
        }

        // =================================================
        // 3. TEST STRIP
        // =================================================

        case TimerMode::TestStrip:
        {
            float target = stripDeltaTimes[currentStripIndex];

            float remaining = target - elapsed;

            if (remaining <= 0.0f)
            {
                // Stingem LED-ul dupa expunere
                ClearLEDs();

                running = false;

                currentStripIndex++;

                // Verificam daca toate benzile au fost expuse
                if (currentStripIndex >= testStripCount)
                {
                    DisplaySingle(gradeSingle, 0.0f);

                    StopTimer();
                    return;
                }

                // -------------------------------------
                // ASTEPTAM URMATOAREA BANDA
                // -------------------------------------

                waitingNextStrip = true;

                DisplayTestStrip(
                    currentStripIndex,
                    testStripCount,
                    stripDeltaTimes[currentStripIndex],
                    stripOffsets[currentStripIndex],
                    true
                );

                return;
            }

            // -----------------------------------------
            // ACTUALIZARE COUNTDOWN
            // -----------------------------------------

            if (now - lastDisplayUpdate >= DISPLAY_REFRESH_MS)
            {
                lastDisplayUpdate = now;

                DisplayTestStripExposure(
                    currentStripIndex,
                    testStripCount,
                    remaining
                );
            }

            break;
        }
    }
}
