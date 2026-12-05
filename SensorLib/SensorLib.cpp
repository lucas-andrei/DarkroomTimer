#include <Arduino.h>
#include <Wire.h>
#include "SensorLib.h"

#define OPT3001_ADDR  0x44                       // pinul ADDR la GND (verificati placa)
#define SAMPLE_MS     100                        // durata unei conversii

static float lux = 0;
static uint32_t tick = 0;
static bool first = true, ready = false;

static float ReadLux()
{
    static float lastLux = 0;
    Wire.beginTransmission(OPT3001_ADDR);
    Wire.write(0x00);                                              // registrul de rezultat
    if (Wire.endTransmission() != 0 || Wire.requestFrom((uint8_t)OPT3001_ADDR, (uint8_t)2) != 2)
        return lastLux;                                            // eroare I2C: ultima valoare buna
    uint16_t raw = ((uint16_t)Wire.read() << 8) | Wire.read();
    lastLux = 0.01f * (float)(1UL << (raw >> 12)) * (float)(raw & 0x0FFF);   // 4 biti exponent, 12 mantisa
    return lastLux;
}

static void SensorBegin()
{
    // Registrul 0x01: auto-range, conversie 100 ms, mod continuu (0xC410). De verificat in datasheet.
    Wire.begin();
    Wire.beginTransmission(OPT3001_ADDR);
    Wire.write(0x01);
    Wire.write(0xC4);
    Wire.write(0x10);
    Wire.endTransmission();
}

void SensorStart()
{
    if (!ready) { SensorBegin(); ready = true; }
    first = true;
    tick = millis();                             // prima citire peste o conversie
}

bool SensorUpdate()
{
    if (millis() - tick < SAMPLE_MS) return false;
    tick = millis();
    float raw = ReadLux();
    lux = first ? raw : 0.8f * lux + 0.2f * raw;                      // filtru anti-zgomot
    first = false;
    return true;
}

float SensorLux() { return lux; }
