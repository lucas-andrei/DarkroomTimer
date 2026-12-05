#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H
enum class FocusMode
{
    Single,
    Split
};

extern FocusMode activeFocusMode;
extern bool focusActive;
enum class State
{
    Startup,
    AutoSensor,
    AutoTimer,

    SetupMenu,
    ModifyFStop,
    ModifySplit,
    ModifySingle,

    Running,
    Exit,
    TestStrip
};

extern State currentState;

void HandleState();

#endif