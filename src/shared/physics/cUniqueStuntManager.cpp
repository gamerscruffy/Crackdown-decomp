// z:\rtw\depts\prog\libraries\shared\physics\cUniqueStuntManager.cpp (part)
#include "fundamental/Memory.h"

extern void* sub_824ED3E8(void* pMem); // retail 824ED3E8 (ctor)

void* g_pUniqueStuntManager; // retail 82DE3F2C

// retail 824ED380
void cUniqueStuntManager_Create()
{
    void* pMem = new((eMemType)5, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cUniqueStuntManager.cpp", 0x15) char[0x4E0];
    if (pMem)
        g_pUniqueStuntManager = sub_824ED3E8(pMem);
    else
        g_pUniqueStuntManager = 0;
}
