#ifndef SENSOR_LIB_H
#define SENSOR_LIB_H

#include <Arduino.h>

/*
 * SensorLib - senzorul de lumina OPT3001 (I2C).
 * SensorStart()  : porneste o masurare (initializeaza senzorul la prima apelare, reseteaza filtrul)
 * SensorUpdate() : se apeleaza in loop; citeste senzorul la fiecare 100 ms; true cand are valoare noua
 * SensorLux()    : ultima valoare filtrata, in lux
 */

void SensorStart();
bool SensorUpdate();
float SensorLux();

#endif
