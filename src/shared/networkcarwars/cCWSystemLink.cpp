// z:\rtw\depts\prog\libraries\shared\networkcarwars\cCWSystemLink.cpp (part)
#include "cCWSystemLink.h"

#include "fundamental/Memory.h"
extern void cCWNetManager_Create_8245E648(void* pName); // retail 8245E648

cCWSystemLink* cCWSystemLink::ms_pInstance;
char* cCWSystemLink::ms_pBuffer;

// retail 823C3620. The instance is allocated with the header's file name (an inline there).
void cCWSystemLink::Create(void* pArg)
{
    cCWSystemLink* pInstance = new((eMemType)0x3d, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\NetworkCarWars/cCWSystemLink.h", 0x34) cCWSystemLink;
    if (pInstance == 0)
    {
        ms_pInstance = 0;
    }
    else
    {
        ms_pBuffer = new((eMemType)0x3d, __FILE__, 0x32) char[0x200];
        ms_pInstance = pInstance;
        if (ms_pBuffer == 0)
            ms_pBuffer = 0;
        else
            ms_pBuffer[0x1FE] = 0;
    }
    cCWNetManager_Create_8245E648(pArg);
}
