// HUD element Clone() overrides: copy-construct a 16-byte object (vptr + 3 words) in eMem 0x33 (PROVISIONAL names).
#include "fundamental/Memory.h"
#include <string>
#include <new>

struct HUDWord3 { unsigned a, b, c; };
struct HUDWord2 { unsigned a, b; };

extern char Vtbl_820A7B2C[];
extern char Vtbl_820A7B34[];
extern char Vtbl_820A7B3C[];
extern char Vtbl_820A7B44[];
extern char Vtbl_820A7B04[];
extern char Vtbl_820A7B14[];
extern char Vtbl_820A7B1C[];

// retail 823CF498
void* HUDElementClone_823CF498(char* pThis)
{
    char* pNew = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cConfig.h", 0x92) char[0x10];
    if (pNew) {
        *(char**)pNew = Vtbl_820A7B44;
        *(HUDWord3*)(pNew + 4) = *(HUDWord3*)(pThis + 4);
        return pNew;
    }
    return 0;
}

// retail 82406DA8
void* HUDElementClone_82406DA8(char* pThis)
{
    char* pNew = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cTimer.h", 0x2c) char[0x10];
    if (pNew) {
        *(char**)pNew = Vtbl_820A7B04;
        *(unsigned*)(pNew + 4) = *(unsigned*)(pThis + 4);
        *(HUDWord2*)(pNew + 8) = *(HUDWord2*)(pThis + 8);
        return pNew;
    }
    return 0;
}

// retail 82408678
void* HUDElementClone_82408678(char* pThis)
{
    char* pNew = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cTimer.h", 0x1b) char[0x10];
    if (pNew) {
        *(char**)pNew = Vtbl_820A7B14;
        *(unsigned*)(pNew + 4) = *(unsigned*)(pThis + 4);
        *(HUDWord2*)(pNew + 8) = *(HUDWord2*)(pThis + 8);
        return pNew;
    }
    return 0;
}

// retail 82408708
void* HUDElementClone_82408708(char* pThis)
{
    char* pNew = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cTimer.h", 0x3d) char[0x10];
    if (pNew) {
        *(char**)pNew = Vtbl_820A7B1C;
        *(unsigned*)(pNew + 4) = *(unsigned*)(pThis + 4);
        *(HUDWord2*)(pNew + 8) = *(HUDWord2*)(pThis + 8);
        return pNew;
    }
    return 0;
}

// retail 823CF320
void* HUDElementClone_823CF320(char* pThis)
{
    char* pNew = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cConfig.h", 0x6b) char[8];
    if (pNew) {
        *(char**)pNew = Vtbl_820A7B2C;
        *(unsigned*)(pNew + 4) = *(unsigned*)(pThis + 4);
        return pNew;
    }
    return 0;
}

// retail 823CF398
void* HUDElementClone_823CF398(char* pThis)
{
    char* pNew = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cConfig.h", 0x78) char[8];
    if (pNew) {
        *(char**)pNew = Vtbl_820A7B34;
        *(float*)(pNew + 4) = *(float*)(pThis + 4);
        return pNew;
    }
    return 0;
}

// retail 823CF410
void* HUDElementClone_823CF410(char* pThis)
{
    char* pNew = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cConfig.h", 0x85) char[0xC];
    if (pNew) {
        *(char**)pNew = Vtbl_820A7B3C;
        *(unsigned*)(pNew + 4) = *(unsigned*)(pThis + 4);
        *(unsigned*)(pNew + 8) = *(unsigned*)(pThis + 8);
        return pNew;
    }
    return 0;
}

extern char Vtbl_820A7B24[];

// retail 823CF2A0: clone of a 0x20-byte config node (vptr + std::string at +4).
void* HUDElementClone_823CF2A0(char* pThis)
{
    char* pNew = new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cConfig.h", 0x5e) char[0x20];
    if (pNew) {
        *(char**)pNew = Vtbl_820A7B24;
        new (pNew + 4) std::string(*(std::string*)(pThis + 4));
        return pNew;
    }
    return 0;
}
