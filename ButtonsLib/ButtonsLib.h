#ifndef BUTTONS_LIB_H
#define BUTTONS_LIB_H
#define byteSize 8
#include <Arduino.h>

enum class Button {
    None,
    Multiple,
    //Modul1
    Auto,
    Manual,
    SingleGrade,
    SplitGrade,
    Grade,
    Compensate,
    Test,
    Setup,
    //Modul2
    Focus,
    Exposure,
    Left,
    Down,
    Right,
    Up,
    Enter,
    Exit
};

Button ReadButtons(byte buttons1, byte buttons2);

#endif