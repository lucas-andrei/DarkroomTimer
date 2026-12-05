#include "DisplayLib.h"
#include "KeyWordsLib.h"
#include "TM16XXFonts.h"

// -------------------------------------------------
// MODULES
// -------------------------------------------------

TM1638 module[TM1638_COUNT] = {
    TM1638(TM1638_DATA, TM1638_CLK, TM1638_STB),
    TM1638(TM1638_DATA, TM1638_CLK, TM1638_STB2)
};

// -------------------------------------------------
// FONT HELPERS
// -------------------------------------------------

#define SEG_G 0b00111101
#define SEG_T 0b01111000
#define SEG_E 0b01111001
#define SEG_V 0b00101010

byte Digit(int number)
{
    if (number < 0 || number > 9)
        return 0;

    return NUMBER_FONT[number];
}

byte Character(char c)
{
    if (c >= 'A' && c <= 'Z')
        return FONT_DEFAULT[c - 32];

    if (c >= 'a' && c <= 'z')
        return FONT_DEFAULT[c - 32];

    if (c == ' ')
        return 0;

    return 0;
}

// -------------------------------------------------
// GENERAL FUNCTIONS
// -------------------------------------------------

void DisplayW(const byte word[], int i)
{
    if (i >= 0 && i < TM1638_COUNT)
        module[i].setDisplay(word);
}

byte GetButton(int i)
{
    if (i >= 0 && i < TM1638_COUNT)
        return module[i].getButtons();

    return 0;
}



void DisplaySingle(int grade, float exposureTime)
{
    byte display0[8] = {0};
    byte display1[8] = {0};

    // Display 1: GR + grade
    display0[0] = Character('G');
    display0[1] = Character('R');

    if (grade >= 0 && grade < GRADE_COUNT)
    {
        int integer = GRADE_NUMBERS[grade][0];
        int decimal = GRADE_NUMBERS[grade][1];

        if (integer >= 0)
            display0[3] = Digit(integer);

        display0[4] = Digit(decimal);
    }

    // Display 2: TIME + xx.xx
    display1[0] = Character('T');
    display1[1] = Character('I');
    display1[2] = Character('M');
    display1[3] = Character('E');

    unsigned int value =
    (unsigned int)(exposureTime * 10.0f + 0.5f);

    display1[4] = Digit((value / 1000) % 10);
    display1[5] = Digit((value / 100) % 10);
    display1[6] = Digit((value / 10) % 10) | 0b10000000;
    display1[7] = Digit(value % 10);

    module[0].setDisplay(display0);
    module[1].setDisplay(display1);
}

// -------------------------------------------------
// SPLIT
// Format:
// Gxx Txx.x
// Gxx Txxx
// -------------------------------------------------
// din cauza la asta nu merge
void DisplaySplit(float time1, float time2)
{
    byte display1[8] = {0};

    unsigned int value1 =
        (unsigned int)(time1 * 10.0);
    if(value1>MAX_TIME)
    {
        value1/=10;
    }

    unsigned int value2 =
        (unsigned int)(time2 * 10.0);
    if(value2>MAX_TIME)
    {
        value2/=10;
    }

    // Timp 1: XX.X
    display1[0] = Digit((value1 / 100) % 10);
    display1[1] = Digit((value1 / 10) % 10);
    display1[2] = Digit(value1 % 10);

    // Timp 2: XX.X
    display1[4] = Digit((value2 / 100) % 10);
    display1[5] = Digit((value2 / 10) % 10);
    display1[6] = Digit(value2 % 10);

    // Zecimale
    if(time1<=100)
        display1[1] |= 0b10000000;
    if(time2<=100)
        display1[5] |= 0b10000000;

    module[1].setDisplay(display1);
}



// -------------------------------------------------
// FSTOP
// Display 0: FSTOP
// Display 1: 0.33EV
// -------------------------------------------------

void DisplayFStop(float fStop)
{
    byte display0[8] = {0};
    byte display1[8] = {0};

    display0[0] = Character('F');
    display0[1] = Character('S');
    display0[2] = Character('T');
    display0[3] = Character('O');
    display0[4] = Character('P');

    unsigned long value =
        (unsigned long)(fStop * 100.0f + 0.5f);

    display1[2] = Digit((value / 100) % 10) | 0b10000000;
    display1[3] = Digit((value / 10) % 10);
    display1[4] = Digit(value % 10);

    display1[5] = SEG_E;
    display1[6] = SEG_V;

    module[0].setDisplay(display0);
    module[1].setDisplay(display1);
}
// ============================================================================
// [TEST STRIPS] Implementare functii afisare pentru benzile de test (Test Strips)
// ============================================================================

// Functie auxiliara pentru formatarea timpului pe 4 digiti de afisaj 7-segmente
// Daca timeVal < 100s:  afiseaza "XX.XX" (sau " X.XX" daca val < 10s)
// Daca timeVal >= 100s: afiseaza "XXX.X"
static void FormatTime4Digits(byte buffer[4], float timeVal)
{
    if (timeVal < 0.0f)
        timeVal = 0.0f;

    if (timeVal < 100.0f)
    {
        // Format zecimal cu 2 zecimale: "XX.XX"
        unsigned int val = (unsigned int)(timeVal * 100.0f + 0.5f);
        int d1 = (val / 1000) % 10;
        int d2 = (val / 100) % 10;
        int d3 = (val / 10) % 10;
        int d4 = val % 10;

        buffer[0] = (val >= 1000) ? Digit(d1) : 0; // spatiu gol daca valoarea < 10s
        buffer[1] = Digit(d2) | 0b10000000;         // punct zecimal dupa cifra unitatilor
        buffer[2] = Digit(d3);
        buffer[3] = Digit(d4);
    }
    else if (timeVal < 1000.0f)
    {
        // Format zecimal cu 1 zecimala: "XXX.X"
        unsigned int val = (unsigned int)(timeVal * 10.0f + 0.5f);
        buffer[0] = Digit((val / 1000) % 10);
        buffer[1] = Digit((val / 100) % 10);
        buffer[2] = Digit((val / 10) % 10) | 0b10000000; // punct zecimal
        buffer[3] = Digit(val % 10);
    }
    else
    {
        // Depasire scala (>999.9s)
        buffer[0] = Digit(9);
        buffer[1] = Digit(9);
        buffer[2] = Digit(9);
        buffer[3] = Digit(9);
    }
}

// Actualizeaza LED-urile discrete rosii de pe cele doua module TM1638:
// Modul 0: LED-ul corespunzator pasului curent (0..7) este aprins
// Modul 1: LED 1 aprins daca este activ modul incremental (delta), stins altfel
void SetStepLED(int stepIndex, bool isIncremental)
{
    if (stepIndex >= 0 && stepIndex < 8)
    {
        module[0].setLEDs(1 << stepIndex);
    }
    else
    {
        module[0].setLEDs(0);
    }

    if (isIncremental)
    {
        module[1].setLEDs(1 << 0);
    }
    else
    {
        module[1].setLEDs(0);
    }
}

// Afiseaza informatiile pasului selectat pentru Test Strip:
// Modul 0: "StP X/Y " (ex: Pasul 4 din 7)
// Modul 1: "tot XX.XX" (timp total cumulat) sau "inc XX.XX" (timp incremental)
void DisplayTestStrip(int currentStep, int totalSteps, float exposureTime, float evOffset, bool isIncremental)
{
    byte display0[8] = {0};
    byte display1[8] = {0};

    // Modul 0 (Stanga): "StP X/Y "
    display0[0] = Character('S');
    display0[1] = 0b01111000; // 't' minuscul
    display0[2] = Character('P');
    display0[3] = 0;          // spatiu
    display0[4] = Digit(currentStep + 1); // 1-based pentru utilizator (1..totalSteps)
    display0[5] = 0b01010010; // '/' (caracter slash)
    display0[6] = Digit(totalSteps);
    display0[7] = 0;          // spatiu

    // Modul 1 (Dreapta): "tot XX.XX" sau "inc XX.XX"
    if (isIncremental)
    {
        // "inc "
        display1[0] = 0b00000100; // 'i'
        display1[1] = 0b01010100; // 'n'
        display1[2] = 0b01011000; // 'c'
        display1[3] = 0;
    }
    else
    {
        // "tot "
        display1[0] = 0b01111000; // 't'
        display1[1] = 0b01011100; // 'o'
        display1[2] = 0b01111000; // 't'
        display1[3] = 0;
    }

    // Formatare si scriere timp pe digiti 4..7
    byte timeBuffer[4] = {0};
    FormatTime4Digits(timeBuffer, exposureTime);
    for (int k = 0; k < 4; k++)
    {
        display1[4 + k] = timeBuffer[k];
    }

    module[0].setDisplay(display0);
    module[1].setDisplay(display1);

    // Actualizam si LED-urile corespunzatoare pe TM1638
    SetStepLED(currentStep, isIncremental);
}

// Afiseaza numaratoarea inversa in timpul expunerii strip-ului:
// Modul 0: "EXPo X/Y"
// Modul 1: "t   XX.XX" (timp ramas descrescator pana la 0)
void DisplayTestStripExposure(int currentStep, int totalSteps, float remainingTime)
{
    byte display0[8] = {0};
    byte display1[8] = {0};

    // Modul 0: "EXPo X/Y"
    display0[0] = Character('E');
    display0[1] = Character('X');
    display0[2] = Character('P');
    display0[3] = 0b01011100; // 'o' minuscul
    display0[4] = Digit(currentStep + 1);
    display0[5] = 0b01010010; // '/'
    display0[6] = Digit(totalSteps);
    display0[7] = 0;

    // Modul 1: "t   XX.XX"
    display1[0] = 0b01111000; // 't'
    display1[1] = 0;
    display1[2] = 0;
    display1[3] = 0;

    byte timeBuffer[4] = {0};
    FormatTime4Digits(timeBuffer, remainingTime);
    for (int k = 0; k < 4; k++)
    {
        display1[4 + k] = timeBuffer[k];
    }

    module[0].setDisplay(display0);
    module[1].setDisplay(display1);
}

// Afiseaza confirmarea salvarii timpului ales din test strip ca timp principal:
// Modul 0: "SAVEd   "
// Modul 1: "tIME XX.XX"
void DisplayTestStripSaved(float savedTime)
{
    byte display0[8] = {0};
    byte display1[8] = {0};

    // Modul 0: "SAVEd   "
    display0[0] = Character('S');
    display0[1] = Character('A');
    display0[2] = 0b00101010; // 'v'
    display0[3] = Character('E');
    display0[4] = 0b01011110; // 'd'
    display0[5] = 0;
    display0[6] = 0;
    display0[7] = 0;

    // Modul 1: "tIME XX.XX"
    display1[0] = Character('T');
    display1[1] = Character('I');
    display1[2] = Character('M');
    display1[3] = Character('E');

    byte timeBuffer[4] = {0};
    FormatTime4Digits(timeBuffer, savedTime);
    for (int k = 0; k < 4; k++)
    {
        display1[4 + k] = timeBuffer[k];
    }

    module[0].setDisplay(display0);
    module[1].setDisplay(display1);
}
