// Z:\RTW\Depts\Prog\Libraries\Shared\XUIFrontEnd/Screen/XUIFE_S_cOverlay.h (part)
#include "fundamental/Memory.h"

extern void* sub_82678010(void* pMem, int nArg1, int nArg2); // retail 82678010
extern void* sub_82661230(void* pMem, int nArg1, int nArg2); // retail 82661230

#define OVERLAY_H "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cOverlay.h"

// retail 8268EB28
void* XUIFE_S_Overlay_Create_8268EB28(int* pParent, int nArg)
{
    void* pMem = new((eMemType)0x34, OVERLAY_H, 0x6F) char[0x10];
    if (pMem)
        return sub_82678010(pMem, pParent[1], nArg);
    return 0;
}

// retail 8268F888
void* XUIFE_S_Overlay_Create_8268F888(int* pParent, int nArg)
{
    void* pMem = new((eMemType)0x34, OVERLAY_H, 0x6F) char[0x78];
    if (pMem)
        return sub_82661230(pMem, pParent[1], nArg);
    return 0;
}

extern char Vtbl_820E61E8[]; // retail 820E61E8
extern int g_nXUIFEObjectCount; // retail 82DE44A8 (defined in XUIFE_SingletonInstances3.cpp)

// retail 8268FCE0 (0x10-byte object with the inline constructor: vtable, +4 = 0, +8 = parent's +4, +0xC = nArg)
unsigned* XUIFE_S_Overlay_Create_8268FCE0(int* pParent, unsigned nArg)
{
    unsigned* p = (unsigned*)new((eMemType)0x34, OVERLAY_H, 0x6F) char[0x10];
    if (p == 0)
        return 0;
    unsigned nParent = pParent[1];
    p[3] = nArg;
    p[2] = nParent;
    p[1] = 0;
    p[0] = (unsigned)Vtbl_820E61E8;
    g_nXUIFEObjectCount++;
    return p;
}

extern char Glob_820E69C4[];
extern char Glob_820E671C[]; // retail 820E671C
extern char Glob_820E6724[]; // retail 820E6724
extern char Glob_820E6728[];
extern void sub_826734C8(void* pThis, int nArg); // retail 826734C8

// retail 8268F0A8 - PROVISIONAL name: 0x28-byte overlay with a virtual-base sub-object at +0x10 (inline constructor)
void* XUIFE_S_Overlay_Create_8268F0A8(int* pParent, unsigned nArg)
{
    int* p = (int*)new((eMemType)0x34, OVERLAY_H, 0x6F) char[0x28];
    if (p == 0)
        return 0;
    int nParent = pParent[1];
    p[5] = (int)Glob_820E69C4;
    p[9] = 0;
    p[8] = (int)Vtbl_820E61E8;
    p[1] = 0;
    p[2] = nParent;
    p[0] = (int)Vtbl_820E61E8;
    p[3] = (int)nArg;
    g_nXUIFEObjectCount += 2;
    sub_826734C8(p + 4, 0);
    p[0] = (int)Glob_820E671C;
    p[4] = (int)Glob_820E6724;
    *(void**)((char*)p + *(int*)(p[5] + 4) + 0x14) = Glob_820E6728;
    return p;
}
