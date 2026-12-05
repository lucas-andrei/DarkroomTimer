#include "ModifyLib.h"
#include "ButtonsLib.h"
#include "SettingsLib.h"
#include "StateMachine.h"
#include "DisplayLib.h"

enum class SplitGrade
{
    Grade1=GRADE_00,
    Grade2=GRADE_5
};

enum class SingleGrade
{
    Grade,
    Time
};

void ModifyFStop(Button pressedButton)
{
    static byte i = 2;

    switch (pressedButton)
    {
        case Button::Up:
            i = (i + 1) % FSTOP_COUNT;
            break;

        case Button::Down:
            i = (i + FSTOP_COUNT - 1) % FSTOP_COUNT;
            break;

        case Button::Enter:
            fStopStep = FSTOP_OPTIONS[i];
            SaveSettings();
            currentState = State::SetupMenu;
            break;

        case Button::Exit:
            currentState = State::SetupMenu;
            break;

        default:
            break;
    }
    DisplayFStop(FSTOP_OPTIONS[i]);
}


void ModifySplit(Button pressedButton)
{
    static byte currentGrade = 0;
    static float timeStep = 0.1f;

    switch (pressedButton)
    {
        case Button::Setup:
            currentGrade = (currentGrade+1)%2;
            break;

        case Button::Up:
            if(timeSplit[currentGrade]+timeStep<MAX_TIME)
                timeSplit[currentGrade] += timeStep;
            else
                timeSplit[currentGrade]=MAX_TIME;
            DisplaySplit(timeSplit[0], timeSplit[1]);
            break;

        case Button::Down:
            if (timeSplit[currentGrade] > timeStep)
                timeSplit[currentGrade] -= timeStep;
            else
                timeSplit[currentGrade] = 0.1f;
            DisplaySplit(timeSplit[0], timeSplit[1]);
            break;

        case Button::Right:
            if (timeStep < 100.0f)
                timeStep *= 10.0f;
            break;

        case Button::Left:
            if (timeStep > 0.1f)
                timeStep /= 10.0f;
            break;

        case Button::Enter:
            SaveSettings();
            currentState = State::SetupMenu;
            break;

        case Button::Exit:
            currentState = State::SetupMenu;
            break;

        default:
            break;
    }

}


void ModifySingle(Button pressedButton)
{
    static SingleGrade currentGradeTime = SingleGrade::Grade;
    static byte j = static_cast<byte>(gradeSingle);
    static float i = time;
    static float timeStep = 0.1f;

    if (j >= GRADE_COUNT)
        j = 0;

    switch (pressedButton)
    {
        case Button::Setup:
            currentGradeTime =
                (currentGradeTime == SingleGrade::Grade)
                ? SingleGrade::Time
                : SingleGrade::Grade;
            break;

        case Button::Up:
            if (currentGradeTime == SingleGrade::Grade)
            {
                j = (j + 1) % GRADE_COUNT;
            }
            else
            {
                i += timeStep;
                if (i > MAX_TIME)
                    i = MAX_TIME;
            }
            break;

        case Button::Down:
            if (currentGradeTime == SingleGrade::Grade)
            {
                j = (j + GRADE_COUNT - 1) % GRADE_COUNT;
            }
            else
            {
                i -= timeStep;
                if (i < 0.1f)
                    i = 0.1f;
            }
            break;

        case Button::Right:
            if (currentGradeTime == SingleGrade::Time && timeStep < 100.0f)
                timeStep *= 10.0f;
            break;

        case Button::Left:
            if (currentGradeTime == SingleGrade::Time && timeStep > 0.1f)
                timeStep /= 10.0f;
            break;

        case Button::Enter:
            gradeSingle = j;
            time = i;
            SaveSettings();
            currentState = State::SetupMenu;
            break;

        case Button::Exit:
            currentState = State::SetupMenu;
            break;

        default:
            break;
    }

    DisplaySingle(j, i);
}
