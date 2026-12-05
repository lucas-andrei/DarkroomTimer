#ifndef STEPSLIB_H
#define STEPSLIB_H

#include <Arduino.h>
#include "ButtonsLib.h"
#include "SettingsLib.h"

// ============================================================================
// [TEST STRIPS] Modul Test Strips pentru Darkroom Timer
// ============================================================================
// Acest modul calculeaza secventele de expunere f-stop pentru realizarea
// benzilor de test (test strips) in camera obscura foto.
// Permite:
//  - Calcul f-stop exact: T = T_baza * 2^(k * fStopStep)
//  - Vizualizare pasi (index pas, EV offset, timp total sau timp incremental delta)
//  - Comutare intre timp cumulativ absolut (tot) si timp incremental (inc)
//  - Executie expunere temporizata non-blocanta cu numaratoare inversa pe TM1638
//  - Activare iluminare enlarger prin DarkRoomLED (folosind gradul curent de contrast)
//  - Confirmare si salvare timp selectat ca noul timp de baza (Enter)
//  - Anulare si revenire in meniul principal (Exit)
// ============================================================================

#define TEST_STRIP_MAX_STEPS 15
#define DEFAULT_TEST_STRIP_STEPS 7
#define DEFAULT_TEST_BASE_TIME 10.0f
#define DEFAULT_TEST_FSTOP_STEP (1.0f / 3.0f)
#define UNI_INTERVAL 3

// Structura care pastreaza starea completa a modului Test Strip
struct TestStripState {
    int currentStep;          // Index pas selectat curent (0 .. totalSteps - 1)
    int totalSteps;           // Numar total de pasi (implicit 7 pasi simetrici)
    bool isIncremental;       // false: mod timp total (tot); true: mod incremental delta (inc)
    bool isExposing;          // true daca lampa/LED-ul enlarger-ului este pornit pentru expunere
    unsigned long exposureStartMillis; // Timestamp millis() la pornirea expunerii
    unsigned long exposureDurationMs;  // Durata ceruta pentru expunerea curenta in ms
    unsigned long lastDisplayUpdate;   // Timestamp pentru reimprospatarea afisajului (flicker-free)

    float stepTimes[TEST_STRIP_MAX_STEPS];   // Timpi totali cumulativi pentru fiecare pas (secunde)
    float stepDeltas[TEST_STRIP_MAX_STEPS];  // Timpi incrementali (delta) pentru expuneri cu mascare
    float stepOffsets[TEST_STRIP_MAX_STEPS]; // Offset f-stop / EV relativ fata de timpul de baza
};

// Variabila globala de stare accesibila in cadrul modulului
extern TestStripState testStripState;

// ============================================================================
// [TEST STRIPS] Declaratii functii matematice si de calcul
// ============================================================================

// Calculeaza timpul de expunere la un anumit offset f-stop: T = baseTime * 2^(fStopOffset)
float fstop(float baseTime, float fStopOffset);

// Calculeaza intreaga secventa de pasi pentru test strip (timpi cumulati, delte si offset-uri)
int CalculateTestSteps(float baseTime, float stepSize, float resultTimes[], float resultDeltas[], float resultOffsets[], int maxSteps);

// Functie legacy pastrata pentru compatibilitate
int steps(float time, float result[]);

// Recalculeaza timpii pentru starea activa curenta a test strip-ului
void RecalculateSteps();

// ============================================================================
// [TEST STRIPS] Declaratii functii de control si interfata
// ============================================================================

// Initializare si afisare la intrarea in starea State::TestStrip
void EnterTestStripState();

// Handler apelat la fiecare ciclu de loop() cat timp currentState == State::TestStrip
void HandleTestStrips(Button pressedButton);

// Porneste expunerea pasului curent (aprinde LED-urile enlarger-ului)
void StartTestStripExposure();

// Intrerupe expunerea de urgenta (stinge LED-urile enlarger-ului)
void AbortTestStripExposure();

#endif
