#ifndef TIMER_LIB_H
#define TIMER_LIB_H

#include <Arduino.h>
#include "ButtonsLib.h"

// Modurile de rulare ale timer-ului
enum class TimerMode
{
    Single,
    Split,
    TestStrip
};

// Configurari expuse pentru StateMachine / MenuLib / SettingsLib
extern TimerMode activeTimerMode;
extern bool expConsecutive;      // true = paralel (cerinta prof), false = pe rand (dodge/burn)
extern int testStripCount;       // 3, 5, 7 sau 9 (numar impar)
extern int ledIntensity;         // 0..100 (pune 10 pt teste pe birou, 100 pt camera obscura)

// Porneste timer-ul folosind variabilele curente din SettingsLib
void StartTimer();

// Oprire fortata (stinge LED-urile si iese din State::Running)
void StopTimer();

// Functia apelata continuu in StateMachine -> case State::Running
void HandleTimer(Button pressedButton);

// Utilitar matematic F-Stop: T_nou = T_baza * 2^(deltaF)
float CalcFStopTime(float baseTime, float deltaF);

// Returneaza true daca timer-ul ruleaza activ o expunere
bool IsTimerRunning();

#endif