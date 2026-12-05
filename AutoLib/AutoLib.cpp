#include <Arduino.h>
#include "AutoLib.h"
#include "StateMachine.h"
#include "SettingsLib.h"
#include "SensorLib.h"
#include "CalcLib.h"
#include "AutoDisplayLib.h"
#include "DarkRoomLED.h"

// --- PROVIZORIU: butoanele de masurare (de stabilit cu echipa) ---
#define BTN_MEASURE_BLACK  Button::Grade
#define BTN_MEASURE_WHITE  Button::Test

#define INTENSITY     10                         // % din DarkRoomLED, aceeasi la masurare si expunere
#define REFRESH_MS    250                        // la cat timp se reimprospateaza ecranul

enum class Measure { None, Black, White };

static Measure measure = Measure::None;
static uint32_t tick = 0, timerStart = 0;
static bool timeMode = false;                    // Up/Down modifica timpul in loc de alb
static bool focus = false;
static bool dirty = true;                        // ecranul trebuie redesenat

static CalcTarget Other() { return timeMode ? CalcTarget::Time : CalcTarget::White; }

static void Refresh()
{
    if (measure != Measure::None) AutoShowMeasure(measure == Measure::Black, SensorLux());
    else                          AutoShowComp(CalcComp(CalcTarget::Black), CalcComp(Other()), timeMode);
}

// ---- masurare ----
static void StartMeasure(Measure m)
{
    if (focus) return;
    measure = m;
    SensorStart();
    DisplayGrade(GRADE_2, INTENSITY);
}

static void EndMeasure(bool keep)
{
    if (keep)
    {
        CalcSetLevel(measure == Measure::Black ? CalcTarget::Black : CalcTarget::White, SensorLux());
        SaveSettings();
    }
    ClearLEDs();
    measure = Measure::None;
}

static void Leave(State next)                    // iesire din Auto
{
    if (measure != Measure::None) EndMeasure(false);
    if (focus) { focus = false; ClearLEDs(); }
    dirty = true;
    currentState = next;
}

// ---- State::AutoSensor ----
void AutoSensor(Button pressedButton)
{
    bool redraw = dirty;
    dirty = false;

    if (measure != Measure::None)
    {
        bool same = (measure == Measure::Black && pressedButton == BTN_MEASURE_BLACK) ||
                    (measure == Measure::White && pressedButton == BTN_MEASURE_WHITE);
        if (same || pressedButton == Button::Enter) { EndMeasure(true);  redraw = true; }
        else if (pressedButton == Button::Exit)     { EndMeasure(false); redraw = true; }
        else if (SensorUpdate()) redraw = true;
    }
    else if (pressedButton != Button::None)
    {
        redraw = true;
        switch (pressedButton)
        {
            case BTN_MEASURE_BLACK: StartMeasure(Measure::Black); break;
            case BTN_MEASURE_WHITE: StartMeasure(Measure::White); break;

            case Button::Left:  CalcAdjust(CalcTarget::Black, -1); break;    // negru
            case Button::Right: CalcAdjust(CalcTarget::Black, +1); break;
            case Button::Down:  CalcAdjust(Other(), -1); break;              // alb (sau timp)
            case Button::Up:    CalcAdjust(Other(), +1); break;
            case Button::Compensate: timeMode = !timeMode; break;

            case Button::Enter: SaveSettings(); break;

            case Button::Focus:                                              // lumina pornita pentru focalizare
                focus = !focus;
                if (focus) DisplayGrade(GRADE_2, INTENSITY); else ClearLEDs();
                break;

            case Button::Exposure:                                           // -> AutoTimer
                if (focus) break;
                DisplayGrade(gradeSingle, INTENSITY);
                timerStart = millis();
                tick = timerStart;
                dirty = true;
                currentState = State::AutoTimer;
                return;

            case Button::Manual: Leave(State::Running); return;             // PROVIZORIU: nu exista stare Manual
            case Button::Exit:   Leave(State::Startup); return;
            default: break;
        }
    }

    if (redraw) Refresh();
}

// ---- State::AutoTimer ----// trebuie inlocuit cu functie de timer
void AutoTimer(Button pressedButton)
{
    if (pressedButton == Button::Exit || millis() - timerStart >= (uint32_t)(time * 1000.0f))
    {
        ClearLEDs();
        dirty = true;
        currentState = State::AutoSensor;
        return;
    }
    if (dirty || millis() - tick >= REFRESH_MS)
    {
        dirty = false;
        tick = millis();
        AutoShowTimer(time - (millis() - timerStart) / 1000.0f);
    }
}
