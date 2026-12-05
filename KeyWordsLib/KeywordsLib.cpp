#include "KeyWordsLib.h"

int bCmp(const byte b1[],const byte b2[])
{
    for(int i=0;i<8;i++)
        if(b1[i]-b2[i]!=0)
            return b1[i]-b2[i];
    return 0;
}