#include "StateMachine.h"
#include "MenuLib.h"
#include "ModifyLib.h"
#include "DisplayLib.h"
#include "KeyWordsLib.h"
#include "StepsLib.h"
#include "TimerLib.h"
#include "AutoLib.h"
#include "DarkRoomLED.h"
State currentState = State::Startup;
static State previousState = State::Exit;

FocusMode activeFocusMode = FocusMode::Single;
bool focusActive = false;

void HandleState()
{   
    
    Button pressedButton = ReadButtons(GetButton(0), GetButton(1));

    if (pressedButton == Button::Focus)
    {
        focusActive = !focusActive;

        if (activeFocusMode == FocusMode::Single)
        {
            if (focusActive)
                DisplayGrade(gradeSingle, 100);
            else
                ClearLEDs();
        }
    }
    if (currentState != previousState)
    {
        previousState = currentState;
        DisplayW(CLEAR,0);
        DisplayW(CLEAR,1);
        switch (currentState)
        {
            case State::Startup:
                DisplayW(MENU, 0);
                break;
            
            case State::AutoSensor:
            case State::AutoTimer:
                break;
            case State::SetupMenu:
                DisplayW(SETUP,0);
                DisplayW(currentSetupMenuWord,1);
                break;

            case State::ModifyFStop:
                break;
            case State::ModifySplit:
                DisplayW(SPLIT, 0);
                DisplaySplit(
                timeSplit[0],
                timeSplit[1]
                );
                break;
            case State::ModifySingle:
                
                break;
            case State::TestStrip:
                EnterTestStripState();
                break;
            case State::Exit:
                break;
            default:
                break;
        }
    }

    switch (currentState)
    {
        case State::Startup:
            StartupMenu(pressedButton);
            break;
        case State::AutoSensor:
                AutoSensor(pressedButton);
                break;

            case State::AutoTimer:
                AutoTimer(pressedButton);
                break;
        case State::SetupMenu:
            OpenSetupMenu(pressedButton);
            if (bCmp(previousSetupMenuWord, currentSetupMenuWord)!=0)
            {
                DisplayW(currentSetupMenuWord, 1);
                previousSetupMenuWord = currentSetupMenuWord;
            }    
            break;

        case State::ModifyFStop:
            ModifyFStop(pressedButton);
            break;

        case State::ModifySplit:
            ModifySplit(pressedButton);
            break;
        case State::ModifySingle:
            ModifySingle(pressedButton);
            break;
        case State::TestStrip:
            HandleTestStrips(pressedButton);
            break;

        case State::Running:
            HandleTimer(pressedButton);
            break;

        case State::Exit:
            break;
    }
}