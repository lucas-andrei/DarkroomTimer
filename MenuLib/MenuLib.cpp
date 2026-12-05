#include "TM1638.h"
#include <Arduino.h>
#include "MenuLib.h"
#include "ModifyLib.h"
#include "ButtonsLib.h"
#include "SettingsLib.h"
#include "StateMachine.h"
#include "DisplayLib.h"
#include "KeywordsLib.h"
#include "TimerLib.h"
enum class SetupOption {
    Single,
    Split,
    FStop
};

// enum class MainMenu
// {
//     None,
//     Setup,
//     Auto,
//     Manual,
//     Test,
// };
// static MainMenu currentMenu = MainMenu::None;



static SetupOption currentOption = SetupOption::Single;

// void OpenSetupMenu()
// {
//     Button pressedButton = ReadButtons(buttons1, buttons2);
//     if(pressedButton==Button::Left)
//     {
//         currentOption-=1;
//         if(currentOption<0)
//             currentOption+=sizeof(SetupOption)/sizeof(SetupOption::Single);
//     }
//     if(pressedButton==Button::Right)
//     {
//         currentOption=(currentOption+1)%3;
//     }
//     if(pressedButton==Button::Enter)
//     {
//         switch(currentOption)
//         {
//             case SetupOption::Single:
//                 break;
//             case SetupOption::Split:
//                 break;
//             case SetupOption::FStop:
//                 ModifyFstop();
//                 break;
//         }
//     }
        
// }

void StartupMenu(Button pressedButton)
{
    switch (pressedButton)
    {       // B3 - SINGLE GRADE
        case Button::SingleGrade:
            activeTimerMode = TimerMode::Single;
            activeFocusMode = FocusMode::Single;
            DisplayW(SINGLE,0);
            break;

            // B4 - SPLIT GRADE
        case Button::SplitGrade:
            activeTimerMode = TimerMode::Split;
            activeFocusMode = FocusMode::Split;
            DisplayW(SPLIT,0);
            break;
        // B7 - TEST STRIP
        case Button::Test:
            DisplayW(CLEAR,0);
            DisplayW(CLEAR,0);
            currentState=State::TestStrip;
            activeFocusMode = FocusMode::Single;
            DisplayW(TEST,0);
            break;
        // B10 - START EXPOSURE
        case Button::Exposure:
            currentState = State::Running;
            StartTimer();
            break;
        case Button::Focus:
            break;
        //VEZI CE TREBUIE SA SE INTAMPLE AICI!!!
        case Button::Setup:
            // currentMenu = MainMenu::Setup;
            currentState = State::SetupMenu;
            break;
        // case Button::Test:
        //     currentState = State::TestStrip; // vedem care teststrip ramane
            break;
        case Button::Auto:
            currentState= State::AutoSensor;
            break;
        default:
            break;
    }
}

const byte* currentSetupMenuWord = SINGLE;
const byte* previousSetupMenuWord = CLEAR;
void OpenSetupMenu(Button pressedButton)
{

    constexpr int optionCount = 3;
    int option = static_cast<int>(currentOption);
    
    switch (pressedButton)
    {
        case Button::Left:
            option = (option - 1 + optionCount) % optionCount;
            currentOption = static_cast<SetupOption>(option);
            break;

        case Button::Right:
            option = (option + 1) % optionCount;
            currentOption = static_cast<SetupOption>(option);
            break;

        case Button::Enter:
            switch (currentOption)
            {
                case SetupOption::Single:
                    currentState = State::ModifySingle;
                    break;

                case SetupOption::Split:
                    currentState = State::ModifySplit;
                    break;

                case SetupOption::FStop:
                    currentState = State::ModifyFStop;
                    break;
                default:
                    break;
            }
            //undeva savesettings
            break;
        case Button::Exit:
            currentState = State::Startup;
            break;

        default:
            break;
    }
    switch (currentOption)
    {
        case SetupOption::Single:
            currentSetupMenuWord = SINGLE;
            break;

        case SetupOption::Split:
            currentSetupMenuWord = SPLIT;
            break;

        case SetupOption::FStop:
            currentSetupMenuWord = F_STOP;
            break;
    }
}

