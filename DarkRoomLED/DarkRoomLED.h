#ifndef DARKROOMLED_H
#define DARKROOMLED_H

#include <Arduino.h>


void begin();

void DisplayGrade(int nGrade, int nIntensity);

void ClearLEDs();

void TimedDisplay(
    float time,
    int nGrade,
    int nIntensity
);
void SplitGrade(float times[], int grades[], int nIntensity);
void DisplaySplitGrade(int grade1, int grade2, int intensity);
#endif