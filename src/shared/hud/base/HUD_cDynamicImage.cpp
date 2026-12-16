// z:\rtw\depts\prog\libraries\shared\hud\base\HUD_cDynamicImage.h
// Lazy accessors for the 0x370-byte dynamic image resource singletons (PROVISIONAL names). Each returns the
// object + 0x10 and reports a type id (5 / 6) and a size/flag value (0x22) through its out parameters.
#include "fundamental/Memory.h"

extern void* sub_823D2BF0(void* pMem);
extern void* sub_823D2F40(void* pMem);

static const char kDynamicImageHeader[] = "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cDynamicImage.h";

// retail 823D2938
char* HUD_cDynamicImage_GetResource(void*, unsigned* pType, unsigned* pFlags)
{
    void* pMem;
    static char* s_pInstance = (pMem = new((eMemType)0x33, kDynamicImageHeader, 0x6b) char[0x370]) ? (char*)sub_823D2BF0(pMem) : 0;
    *pType = 5;
    *pFlags = 0x22;
    return s_pInstance + 0x10;
}

// retail 823D29C8
char* HUD_cDynamicImageArc_GetResource(void*, unsigned* pType, unsigned* pFlags)
{
    void* pMem;
    static char* s_pInstance = (pMem = new((eMemType)0x33, kDynamicImageHeader, 0x8e) char[0x370]) ? (char*)sub_823D2F40(pMem) : 0;
    *pType = 6;
    *pFlags = 0x22;
    return s_pInstance + 0x10;
}
