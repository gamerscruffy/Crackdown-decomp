// z:\rtw\depts\prog\libraries\shared\physics\cPickupManager.cpp (part)
#include "fundamental/Memory.h"

extern void* sub_824EEEE8(void* pMem); // retail 824EEEE8 (ctor)

void* g_pPickupManager; // retail 82DE3F34

// retail 824EEE80
void cPickupManager_Create()
{
    void* pMem = new((eMemType)5, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\cPickupManager.cpp", 0x16) char[0x36D8];
    if (pMem)
        g_pPickupManager = sub_824EEEE8(pMem);
    else
        g_pPickupManager = 0;
}
