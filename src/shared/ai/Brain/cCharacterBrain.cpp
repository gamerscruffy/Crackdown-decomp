// z:\rtw\depts\prog\libraries\shared\ai\Brain/cCharacterBrain.cpp (raw-offset pass)
#include "fundamental/Memory.h"

extern char Glob_8207BDD0[]; // vtables (retail addresses)
extern char Glob_8207BE10[];
extern char Glob_8207CB08[];
extern char Glob_8207B4D0[];
extern void sub_82A1B948(void* pThis);
extern void sub_8231BB08(void* pThis);
extern void sub_8215FE40();

// retail 8215D900: PROVISIONAL name; constructor (two bases at +0 and +0x20, a 0x18-byte callback object at +0x80)
int* cCharacterBrain_Ctor_8215D900(int* pThis)
{
    sub_82A1B948(pThis);
    sub_8231BB08(pThis + 8);
    pThis[0] = (int)Glob_8207BDD0;
    pThis[8] = (int)Glob_8207BE10;
    pThis[0x1E] = 0;
    *(char*)(pThis + 0x1F) = 0;
    *((char*)pThis + 0x7D) = 0;
    *((char*)pThis + 0x7E) = 0;
    *((char*)pThis + 0x7F) = 0;
    pThis[0x21] = 0;
    pThis[0x20] = 0;
    pThis[0x23] = 0;
    pThis[0x22] = (int)Glob_8207CB08;
    for (int n = 0x24; n <= 0x55; ++n)
        pThis[n] = 0;
    int* pCb = (int*)new ((eMemType)38, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\Brain/cCharacterBrain.cpp", 0xB9) char[0x18];
    if (pCb != 0)
    {
        pCb[4] = (int)pThis;
        pCb[0] = (int)Glob_8207B4D0;
        pCb[2] = (int)sub_8215FE40;
        pCb[3] = 0;
    }
    pThis[0x20] = (int)pCb;
    return pThis;
}
