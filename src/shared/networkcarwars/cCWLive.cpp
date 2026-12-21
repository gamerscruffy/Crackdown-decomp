// z:\rtw\depts\prog\libraries\shared\networkcarwars\cCWLive.cpp (part)
#include "fundamental/Memory.h"
#include "cCWLive.h"
#include "cCWSystemLink.h"

extern char g_Unknown820AD3F0[]; // vtable
extern char g_Unknown820A1B44[]; // vtable (base at +8)
extern char g_Unknown820AD3F4[]; // vtable (at +8)
extern char* g_pUnknown82D98EE4;
extern void sub_82744510(void* pDst, const void* pSrc, int nSize); // retail 82744510

// retail 8245E648 - PROVISIONAL name: allocates the net manager singleton and copies the 16-byte name into +0x13C.
void cCWNetManager_Create_8245E648(void* pName)
{
    char* p = new((eMemType)0x3d, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\NetworkCarWars/cCWNetManager.h", 0x7a) char[0x170];
    if (p)
    {
        *(int*)(p + 4) = 0;
        *(void**)(p + 8) = g_Unknown820A1B44;
        *(void**)p = g_Unknown820AD3F0;
        *(void**)(p + 8) = g_Unknown820AD3F4;
    }
    g_pUnknown82D98EE4 = p;
    p[0x162] = 0;
    *(int*)(p + 0x164) = 0;
    *(int*)(p + 0x168) = 0;
    p[0x163] = 0;
    p[0x160] = 0;
    p[0x161] = 0;
    sub_82744510(p + 0x13C, pName, 0x10);
}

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
            cCWNetManager_Create_8245E648(0);
            return;
        }
        ms_pInstance = 0;
    }
    cCWNetManager_Create_8245E648(0);
}
