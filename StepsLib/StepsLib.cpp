#include <Arduino.h>
#include <math.h>
#include "StepsLib.h"
#include "SettingsLib.h"
#include "DisplayLib.h"
#include "StateMachine.h"
#include "DarkRoomLED.h"

// ============================================================================
// [TEST STRIPS] Implementare modul Test Strips
// ============================================================================
// Realizeaza calculele f-stop, gestionarea starii de test strip, navigarea
// intre benzi, executia temporizata non-blocanta a expunerii si salvarea
// timpului optim selectat de utilizator.
// ============================================================================

// Instanta globala a starii modului Test Strip
TestStripState testStripState;

// ----------------------------------------------------------------------------
// [TEST STRIPS] Calcul matematic f-stop
// Formula standard de camera obscura: T = T_baza * 2^(offset_EV)
// ----------------------------------------------------------------------------
float fstop(float baseTime, float fStopOffset)
{
    if (baseTime <= 0.0f)
        baseTime = DEFAULT_TEST_BASE_TIME;

    return baseTime * pow(2.0f, fStopOffset);
}

// ----------------------------------------------------------------------------
// [TEST STRIPS] Calculul tuturor pasilor pentru test strip
// Genereaza o distributie simetrica in jurul timpului de baza:
//  - pasul central (index totalSteps / 2) corespunde timpului de baza (offset 0 EV)
//  - pasii inferiori corespund expunerilor mai scurte (-k * fStopStep)
//  - pasii superiori corespund expunerilor mai lungi (+k * fStopStep)
//  - calculeaza timpii incrementali (delta) necesari expunerilor cu mascare succesiva
// ----------------------------------------------------------------------------
int CalculateTestSteps(float baseTime, float stepSize, float resultTimes[], float resultDeltas[], float resultOffsets[], int maxSteps)
{
    if (maxSteps < 3)
        maxSteps = 3;
    if (maxSteps > TEST_STRIP_MAX_STEPS)
        maxSteps = TEST_STRIP_MAX_STEPS;

    // Asiguram o valoare valida a pasului f-stop
    if (!isfinite(stepSize) || stepSize <= 0.01f)
        stepSize = DEFAULT_TEST_FSTOP_STEP;

    // Asiguram un timp de baza valid
    if (!isfinite(baseTime) || baseTime <= 0.05f)
        baseTime = DEFAULT_TEST_BASE_TIME;

    int center = maxSteps / 2;

    for (int k = 0; k < maxSteps; k++)
    {
        // Offset relativ in trepte (ex: -3, -2, -1, 0, +1, +2, +3 pentru 7 pasi)
        int relativeIndex = k - center;
        float evOffset = relativeIndex * stepSize;

        // Calcul timp absolut cumulat
        float t = fstop(baseTime, evOffset);
        if (t < 0.05f)
            t = 0.05f;

        resultOffsets[k] = evOffset;
        resultTimes[k] = t;

        // Calcul delta incremental pentru mascare cu carton
        if (k == 0)
        {
            resultDeltas[k] = t; // primul pas primeste timpul complet
        }
        else
        {
            float delta = resultTimes[k] - resultTimes[k - 1];
            if (delta < 0.05f)
                delta = 0.05f;
            resultDeltas[k] = delta;
        }
    }

    return maxSteps;
}

// ----------------------------------------------------------------------------
// [TEST STRIPS] Functie legacy pentru compatibilitate cu prototipul existent
// ----------------------------------------------------------------------------
int steps(float timeVal, float result[])
{
    float deltas[TEST_STRIP_MAX_STEPS];
    float offsets[TEST_STRIP_MAX_STEPS];
    return CalculateTestSteps(timeVal, fStopStep, result, deltas, offsets, DEFAULT_TEST_STRIP_STEPS);
}

// ----------------------------------------------------------------------------
// [TEST STRIPS] Recalculare timpi strip pe baza setarilor curente (time, fStopStep)
// ----------------------------------------------------------------------------
void RecalculateSteps()
{
    testStripState.totalSteps = DEFAULT_TEST_STRIP_STEPS;

    CalculateTestSteps(
        time,
        fStopStep,
        testStripState.stepTimes,
        testStripState.stepDeltas,
        testStripState.stepOffsets,
        testStripState.totalSteps
    );

    // Ne asiguram ca pasul curent ramane in intervalul valid
    if (testStripState.currentStep < 0)
        testStripState.currentStep = 0;
    if (testStripState.currentStep >= testStripState.totalSteps)
        testStripState.currentStep = testStripState.totalSteps - 1;
}

// ----------------------------------------------------------------------------
// [TEST STRIPS] Initializare la intrarea in starea Test Strip
// ----------------------------------------------------------------------------
void EnterTestStripState()
{
    // Pasul initial este cel din centru (corespunde timpului de baza curent, 0 EV)
    testStripState.totalSteps = DEFAULT_TEST_STRIP_STEPS;
    testStripState.currentStep = testStripState.totalSteps / 2;
    testStripState.isIncremental = false; // implicit afisam timpul total
    testStripState.isExposing = false;
    testStripState.lastDisplayUpdate = 0;

    // Calculam valorile tuturor benzilor
    RecalculateSteps();

    // Actualizam ecranele TM1638 si LED-urile corespunzatoare pasului selectat
    float activeTime = testStripState.isIncremental
        ? testStripState.stepDeltas[testStripState.currentStep]
        : testStripState.stepTimes[testStripState.currentStep];

    DisplayTestStrip(
        testStripState.currentStep,
        testStripState.totalSteps,
        activeTime,
        testStripState.stepOffsets[testStripState.currentStep],
        testStripState.isIncremental
    );
}

// ----------------------------------------------------------------------------
// [TEST STRIPS] Pornirea expunerii temporizate a strip-ului
// Aprinde lampa/LED-ul enlarger-ului prin DarkRoomLED la gradul de contrast setat
// ----------------------------------------------------------------------------
void StartTestStripExposure()
{
    if (testStripState.isExposing)
        return;

    // Determinam timpul necesar in functie de modul activ (total vs incremental)
    float durationSec = testStripState.isIncremental
        ? testStripState.stepDeltas[testStripState.currentStep]
        : testStripState.stepTimes[testStripState.currentStep];

    if (durationSec <= 0.05f)
        durationSec = 0.05f;

    testStripState.exposureDurationMs = (unsigned long)(durationSec * 1000.0f + 0.5f);
    testStripState.exposureStartMillis = millis();
    testStripState.isExposing = true;
    testStripState.lastDisplayUpdate = 0;

    // Aprindem LED-urile de expunere la gradul de contrast curent (gradeSingle) si intensitate 100%
    DisplayGrade(gradeSingle, 100);

    // Afisam starea de expunere pe ecrane (numaratoare inversa)
    DisplayTestStripExposure(testStripState.currentStep, testStripState.totalSteps, durationSec);
}

// ----------------------------------------------------------------------------
// [TEST STRIPS] Oprirea de urgenta / anularea expunerii in curs
// ----------------------------------------------------------------------------
void AbortTestStripExposure()
{
    // Stingem imediat LED-urile enlarger-ului
    ClearLEDs();
    testStripState.isExposing = false;

    // Revenim la afisarea pasului curent
    float activeTime = testStripState.isIncremental
        ? testStripState.stepDeltas[testStripState.currentStep]
        : testStripState.stepTimes[testStripState.currentStep];

    DisplayTestStrip(
        testStripState.currentStep,
        testStripState.totalSteps,
        activeTime,
        testStripState.stepOffsets[testStripState.currentStep],
        testStripState.isIncremental
    );
}

// ----------------------------------------------------------------------------
// [TEST STRIPS] Handler principal apelat in HandleState() la fiecare loop()
// Gestioneaza atat butoanele, cat si cronometrarea non-blocanta a expunerii
// ----------------------------------------------------------------------------
void HandleTestStrips(Button pressedButton)
{
    // ------------------------------------------------------------------------
    // Cazul 1: Expunerea este in desfasurare
    // ------------------------------------------------------------------------
    if (testStripState.isExposing)
    {
        // Butonul Exit opreste imediat expunerea in caz de urgenta in camera obscura
        if (pressedButton == Button::Exit)
        {
            AbortTestStripExposure();
            return;
        }

        unsigned long elapsed = millis() - testStripState.exposureStartMillis;

        // Verificam daca expunerea s-a incheiat
        if (elapsed >= testStripState.exposureDurationMs)
        {
            ClearLEDs();
            testStripState.isExposing = false;

            // In modul incremental (mascare), avansam automat la pasul urmator
            if (testStripState.isIncremental && testStripState.currentStep < testStripState.totalSteps - 1)
            {
                testStripState.currentStep++;
            }

            // Reimprospatam afisajul dupa terminarea expunerii
            float activeTime = testStripState.isIncremental
                ? testStripState.stepDeltas[testStripState.currentStep]
                : testStripState.stepTimes[testStripState.currentStep];

            DisplayTestStrip(
                testStripState.currentStep,
                testStripState.totalSteps,
                activeTime,
                testStripState.stepOffsets[testStripState.currentStep],
                testStripState.isIncremental
            );
        }
        else
        {
            // Actualizam numaratoarea inversa pe afisaj la fiecare 50ms (flicker-free)
            if (millis() - testStripState.lastDisplayUpdate >= 50)
            {
                testStripState.lastDisplayUpdate = millis();
                float remaining = (float)(testStripState.exposureDurationMs - elapsed) / 1000.0f;
                if (remaining < 0.0f)
                    remaining = 0.0f;

                DisplayTestStripExposure(testStripState.currentStep, testStripState.totalSteps, remaining);
            }
        }

        return;
    }

    // ------------------------------------------------------------------------
    // Cazul 2: Navigare si selectie in repaus (nu se expune in acest moment)
    // ------------------------------------------------------------------------
    bool needDisplayUpdate = false;

    switch (pressedButton)
    {
        // Pasul anterior (strip mai scurt / mai inchis la pozitiv)
        case Button::Left:
            if (testStripState.currentStep > 0)
                testStripState.currentStep--;
            else
                testStripState.currentStep = testStripState.totalSteps - 1; // bucla circulara
            needDisplayUpdate = true;
            break;

        // Pasul urmator (strip mai lung / mai deschis la pozitiv)
        case Button::Right:
            if (testStripState.currentStep < testStripState.totalSteps - 1)
                testStripState.currentStep++;
            else
                testStripState.currentStep = 0; // bucla circulara
            needDisplayUpdate = true;
            break;

        // Comutare intre mod timp total (tot) si mod incremental delta (inc)
        case Button::Up:
        case Button::Down:
            testStripState.isIncremental = !testStripState.isIncremental;
            needDisplayUpdate = true;
            break;

        // Porneste expunerea pentru strip-ul curent
        case Button::Exposure:
            StartTestStripExposure();
            return;

        // Confirmare si selectare a timpului benzii de test ca timp de baza activ
        case Button::Enter:
            // Setam noul timp de baza ales din test strip
            time = testStripState.stepTimes[testStripState.currentStep];

            // Salvam setarea in EEPROM
            SaveSettings();

            // Afisam mesaj de confirmare "SAVEd" pe ecran
            DisplayTestStripSaved(time);
            delay(800); // feedback scurt pentru confirmare vizuala

            // Stingem LED-urile de pas de pe TM1638
            SetStepLED(-1, false);

            // Revenim in meniul principal
            currentState = State::Startup;
            return;

        // Anulare si iesire in meniul principal fara modificarea timpului
        case Button::Exit:
            SetStepLED(-1, false);
            currentState = State::Startup;
            return;

        default:
            break;
    }

    // Daca s-a schimbat pasul sau modul, actualizam afisajul
    if (needDisplayUpdate)
    {
        float activeTime = testStripState.isIncremental
            ? testStripState.stepDeltas[testStripState.currentStep]
            : testStripState.stepTimes[testStripState.currentStep];

        DisplayTestStrip(
            testStripState.currentStep,
            testStripState.totalSteps,
            activeTime,
            testStripState.stepOffsets[testStripState.currentStep],
            testStripState.isIncremental
        );
    }
}
