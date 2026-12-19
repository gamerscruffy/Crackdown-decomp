// z:\rtw\depts\prog\libraries\shared\networkcarwars\cCWLive.cpp (part)
#include "fundamental/Memory.h"
#include "cCWLive.h"
#include "cCWSystemLink.h"

extern void sub_8245E648(void* pArg); // retail 8245E648

cCWLive* cCWLive::ms_pInstance;

// retail 823C36E0. The instance is allocated with the header's file name (an inline there).
void cCWLive::Create()
{
    if (ms_pInstance == 0)
    {
        cCWLive* pInstance = new((eMemType)0x3d, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\NetworkCarWars/cCWLive.h", 0x24) cCWLive;
        if (pInstance != 0)
        {
            cCWSystemLink::ms_pBuffer = new((eMemType)0x3d, __FILE__, 0x1d) char[0x200];
            ms_pInstance = pInstance;
            if (cCWSystemLink::ms_pBuffer == 0)
                cCWSystemLink::ms_pBuffer = 0;
            else
                cCWSystemLink::ms_pBuffer[0x1FE] = 0;
            sub_8245E648(0);
            return;
        }
        ms_pInstance = 0;
    }
    sub_8245E648(0);
}
