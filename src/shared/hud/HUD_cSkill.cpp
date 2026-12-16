// z:\rtw\depts\prog\libraries\shared\hud\component\hud_cskill.h
// Lazy accessor for the 0x14-byte HUD skill singleton (PROVISIONAL name; vtable 820A7FA0).
#include "fundamental/Memory.h"

extern char Vtbl_820A7FA0[];

struct HUD_cSkillObj
{
    void* m_pVTable;
    unsigned m_Unknown04;
    unsigned m_Unknown08;
    unsigned m_Unknown0C;
    unsigned m_Unknown10;

    HUD_cSkillObj()
    {
        m_Unknown08 = 0;
        m_Unknown0C = 0;
        m_Unknown10 = 0;
        m_pVTable = Vtbl_820A7FA0;
    }
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

static const char kSkillHeader[] = "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Component/HUD_cSkill.h";

// retail 823D8420
HUD_cSkillObj* HUD_cSkill_GetInstance()
{
    static HUD_cSkillObj* s_pInstance = new(((eMemType)0x33), kSkillHeader, 0x136) HUD_cSkillObj;
    return s_pInstance;
}
