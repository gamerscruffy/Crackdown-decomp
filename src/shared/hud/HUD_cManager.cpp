// z:\rtw\depts\prog\libraries\shared\hud\hud_cmanager.h
// Lazy accessor for the 0x18-byte HUD manager singleton (PROVISIONAL name; shares vtable 820A7FA0 with HUD_cSkill).
#include "fundamental/Memory.h"

extern char Vtbl_820A7FA0[];

struct HUD_cManagerObj
{
    void* m_pVTable;
    unsigned m_Unknown04;
    unsigned m_Unknown08;
    unsigned m_Unknown0C;
    unsigned m_Unknown10;
    unsigned char m_bUnknown14;
    unsigned char m_bUnknown15;

    HUD_cManagerObj()
    {
        m_pVTable = Vtbl_820A7FA0;
        m_Unknown08 = 0;
        m_Unknown0C = 0;
        m_Unknown10 = 0;
        m_bUnknown14 = 0;
        m_bUnknown15 = 0;
    }
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

static const char kManagerHeader[] = "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/HUD_cManager.h";

// retail 823E2170
HUD_cManagerObj* HUD_cManager_GetInstance()
{
    static HUD_cManagerObj* s_pInstance = new((eMemType)0x33, kManagerHeader, 0x9c) HUD_cManagerObj;
    return s_pInstance;
}
