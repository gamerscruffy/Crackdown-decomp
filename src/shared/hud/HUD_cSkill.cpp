// z:\rtw\depts\prog\libraries\shared\hud\component\hud_cskill.h
// Lazy accessor for the 0x14-byte HUD skill singleton (PROVISIONAL name; vtable 820A7FA0).
#include <xtl.h>
class cSkillSet;
#include <string>
#include "fundamental/Memory.h"
#include "hud/base/HUD_cTimer.h"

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

extern char* g_pUnknown82DE3F3C_Hud;   // retail 82DE3F3C (game object with the player list entry at +0x124)
extern float g_f820722DC;              // retail 820722DC (0.0f)

// retail 823DBF08 / 823DBFB8 (PROVISIONAL names): HUD_cSkill (index at +0) reads one float of the player's stat array (vtable slot 0x4C4).
static float HUD_cSkill_ReadPlayerStat(char* pThis, int nBase)
{
    // ORIGINAL BUG: a null +0x124 entry is turned into a null object pointer and then dereferenced.
    if (g_pUnknown82DE3F3C_Hud == 0)
        return g_f820722DC;
    char* pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
    char* pObj = pEntry ? pEntry - 0x20 : 0;
    typedef float* (*tGetStats)(char*);
    if ((*(tGetStats**)pObj)[0x4C4 / 4](pObj) == 0)
        return g_f820722DC;
    pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
    pObj = pEntry ? pEntry - 0x20 : 0;
    float* pStats = (*(tGetStats**)pObj)[0x4C4 / 4](pObj);
    return pStats[*(int*)pThis + nBase];
}

float HUD_cSkill_GetStatA_823DBF08(char* pThis) { return HUD_cSkill_ReadPlayerStat(pThis, 7); }
float HUD_cSkill_GetStatB_823DBFB8(char* pThis) { return HUD_cSkill_ReadPlayerStat(pThis, 0xC); }

extern int* g_pSkillTable_82D990AC;   // retail 82D990AC (int table, 5 entries per skill from +0x88)
extern char sub_82544950(cSkillSet* pThis, int nSkill);

// retail 823DBC80 (PROVISIONAL name): current level step of this skill (index at +0) from the player's skill object (vtable slot 0x4C4); 0 if no player/skills.
int sub_823DBC80(void* pThis)
{
    if (g_pUnknown82DE3F3C_Hud != 0) {
        typedef char* (*tGetSkills)(char*);
        char* pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
        char* pObj = pEntry ? pEntry - 0x20 : 0;
        if ((*(tGetSkills**)pObj)[0x4C4 / 4](pObj) != 0) {
            pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
            pObj = pEntry ? pEntry - 0x20 : 0;
            char* pSkills = (*(tGetSkills**)pObj)[0x4C4 / 4](pObj);
            return (char)sub_82544950((cSkillSet*)pSkills, *(int*)pThis) - 1;
        }
    }
    return 0;
}

struct sHUDElementBase;
extern sHUDElementBase* HUDElementBase_Init_823D5F98(sHUDElementBase* pThis);
extern char Vtbl_820A7BC8[];
extern char Vtbl_820A7BD8[];
extern char Vtbl_820A7AF0[];
extern void HUDTimerCallback_823DC188();
struct sHUDSkillTimerCallback { char* m_pVtbl; unsigned m_pOwner; void (*m_pFunc)(); };

// retail 823DBB28 (PROVISIONAL name): HUD_cSkill constructor (skill index at +0, element base at +8, four vtable-820A7FA0 lists, stat floats at +0x40/+0x58, timer callback at +0x20).
char* HUD_cSkill_Init_823DBB28(char* pThis, int nSkill)
{
    HUDElementBase_Init_823D5F98((sHUDElementBase*)(pThis + 8));
    pThis[0xC] = 0;
    *(char**)(pThis + 0x8) = Vtbl_820A7BC8;
    *(int*)(pThis + 0x24) = 0;
    *(char**)(pThis + 0x20) = Vtbl_820A7BD8;
    *(char**)(pThis + 0x2C) = Vtbl_820A7FA0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x38) = 0;
    *(int*)(pThis + 0x3C) = 0;
    *(char**)(pThis + 0x44) = Vtbl_820A7FA0;
    *(int*)(pThis + 0x4C) = 0;
    *(int*)(pThis + 0x50) = 0;
    *(int*)(pThis + 0x54) = 0;
    *(char**)(pThis + 0x64) = Vtbl_820A7FA0;
    *(int*)(pThis + 0x6C) = 0;
    *(int*)(pThis + 0x70) = 0;
    *(int*)(pThis + 0x74) = 0;
    *(char**)(pThis + 0x78) = Vtbl_820A7FA0;
    *(int*)(pThis + 0x80) = 0;
    *(int*)(pThis + 0x84) = 0;
    *(int*)(pThis + 0x88) = 0;
    *(int*)pThis = nSkill;
    *(int*)(pThis + 0x28) = sub_823DBC80(pThis);
    *(float*)(pThis + 0x40) = HUD_cSkill_GetStatA_823DBF08(pThis);
    *(float*)(pThis + 0x58) = HUD_cSkill_GetStatB_823DBFB8(pThis);
    pThis[0x5E] = 0;
    *(int*)(pThis + 0x60) = 0;
    pThis[0x5C] = 0;
    pThis[0x5D] = 0;
    pThis[0x5F] = 0;
    sHUDSkillTimerCallback* pRaw = (sHUDSkillTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    sHUDSkillTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pThis;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pRaw->m_pFunc = HUDTimerCallback_823DC188;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x20), (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now); // retail 827438A0
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(long long*)(pThis + 0x18) = now.QuadPart;
    pThis[0xC] = 1;
    return pThis;
}

// retail 823DBD30 (PROVISIONAL name): true if the player's skill object has a valid pending entry (index byte +0x148 < count +0x14C, entry flag set) and byte +0x16 is positive.
bool HUD_cSkill_HasPendingEntry_823DBD30()
{
    typedef char* (*tGetSkills)(char*);
    // ORIGINAL BUG: g_pUnknown82DE3F3C_Hud is dereferenced without a null check.
    char* pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
    char* pObj = pEntry ? pEntry - 0x20 : 0;
    if ((*(tGetSkills**)pObj)[0x4C4 / 4](pObj) != 0) {
        pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
        pObj = pEntry ? pEntry - 0x20 : 0;
        char* pSkills = (*(tGetSkills**)pObj)[0x4C4 / 4](pObj);
        if ((int)(unsigned char)pSkills[0x148] < *(int*)(pSkills + 0x14C)
            && pSkills[(unsigned char)pSkills[0x148] * 0x40 + 0x4D] != 0)
            return pSkills[0x16] > 0;
    }
    return false;
}

// retail 823DBE08 (PROVISIONAL name): true when a pending entry exists (823DBD30) but its slot is invalid, unflagged, or its float +0x7C is below 0.25.
bool HUD_cSkill_PendingEntryIdle_823DBE08()
{
    typedef char* (*tGetSkills)(char*);
    if (g_pUnknown82DE3F3C_Hud != 0) {
        char* pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
        char* pObj = pEntry ? pEntry - 0x20 : 0;
        if ((*(tGetSkills**)pObj)[0x4C4 / 4](pObj) != 0) {
            char cPending = (g_pUnknown82DE3F3C_Hud == 0) ? 0 : HUD_cSkill_HasPendingEntry_823DBD30();
            if (cPending != 0) {
                pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
                pObj = pEntry ? pEntry - 0x20 : 0;
                char* pSkills = (*(tGetSkills**)pObj)[0x4C4 / 4](pObj);
                if (*(int*)(pSkills + 0x14C) <= (int)(unsigned char)pSkills[0x148])
                    return true;
                char* pSlot = pSkills + (unsigned char)pSkills[0x148] * 0x40;
                if (pSlot[0x4D] == 0 || *(float*)(pSlot + 0x7C) < 0.25f)
                    return true;
            }
        }
    }
    return false;
}

// retail 823DC068 (PROVISIONAL name): table value (+0xA1 block) for this skill's next step; 0 if the table is absent.
float HUD_cSkill_GetNextStepValue_823DC068(char* pThis)
{
    if (g_pSkillTable_82D990AC == 0)
        return g_f820722DC;
    unsigned char nStep = (unsigned char)(sub_823DBC80(pThis) + 1);
    int nSkill = *(int*)pThis;
    return (float)(unsigned)g_pSkillTable_82D990AC[nSkill * 5 + nStep + 0xA1];
}

// retail 823D2538 (defined in HUD_cElement.cpp): called with (this+0x3C, 0, 0.0f, ratio, this+0x28)
extern void HUD_cElement_SetBand_823D2538(char* pThis, int n, float fLo, float fHi, const float* pVec);

void HUD_cSkill_StartStepFill_823DBAB8(char* pThis); // defined below

// retail 823DBAB0 (PROVISIONAL name): timer setter - stores the progress value (+0x38) then restarts the step fill
void HUDTimerCallback_823DBAB0(char* pThis, float fValue)
{
    *(float*)(pThis + 0x38) = fValue;
    HUD_cSkill_StartStepFill_823DBAB8(pThis);
}

// retail 823DBAB8 (PROVISIONAL name): if the progress value (+0x38) has not passed the next step value and that
// value is non-negligible (> epsilon at 820722D0), start the fill with ratio progress/step.
void HUD_cSkill_StartStepFill_823DBAB8(char* pThis)
{
    float fStep = HUD_cSkill_GetNextStepValue_823DC068(*(char**)(pThis + 0x34));
    float fProgress = *(float*)(pThis + 0x38);
    if (fProgress <= fStep)
    {
        if (fabsf(fStep) > (&g_f820722DC)[-3])
            HUD_cElement_SetBand_823D2538(pThis + 0x3C, 0, g_f820722DC, fProgress / fStep, (const float*)(pThis + 0x28));
    }
}

// retail 823DC0F8 (PROVISIONAL name): float value of the table entry for this skill's current step (step + 1, wrapped to a byte).
float HUD_cSkill_GetTableValue_823DC0F8(char* pThis)
{
    if (g_pSkillTable_82D990AC == 0)
        return g_f820722DC;
    unsigned char nStep = (unsigned char)(sub_823DBC80(pThis) + 1);
    int nSkill = *(int*)pThis;
    return (float)g_pSkillTable_82D990AC[nSkill * 5 + nStep + 0x88];
}

// retail 823DB150 (PROVISIONAL name): arms the level-up timer (member +0x38) with the "cycle" duration of
// "skills.levels.level_up" from the "Skills" HUD config file.
extern void* HUD_SingletonInstance_823CF528();
extern void* sub_823D8168(void* pConfig, const void* pFile);
extern void* sub_82405268(void* pFile, const std::wstring& key);
extern float sub_823CF038(void* pFile, const void* pKey, const std::wstring& section);
extern void HUDTimerCallback_823DB218(char* pThis);
extern void HUDTimerCallback_823DB2C0(char* pThis, float fT);
extern void HUDTimerInit_82407548(char* pThis, unsigned pOwner, int, void (*pFunc2)(), float fDuration);

void HUD_cSkill_InitLevelUpTimer_823DB150(char* pThis)
{
    std::wstring sKey(L"skills.levels.level_up");
    std::wstring sFile(L"Skills");
    float fDuration;
    {
        std::wstring sSection(L"cycle");
        fDuration = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), &sKey, sSection);
    }
    HUDTimerInit_82407548(pThis + 0x38, (unsigned)pThis, (int)HUDTimerCallback_823DB2C0, (void (*)())HUDTimerCallback_823DB218, fDuration);
}

// retail 823DB218: level-up timer end callback, snaps opacity to the configured maximum.
void HUDTimerCallback_823DB218(char* pThis)
{
    std::wstring sKey(L"skills.levels.level_up.opacity.max");
    std::wstring sFile(L"skills");
    *(float*)(pThis + 0x78) = ((float*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), sKey))[1];
    ((void (*)(void*))(*(void***)(pThis + 0x38))[2])(pThis + 0x38);
}

// retail 823DB2C0: level-up timer update callback, blends opacity from max to min.
void HUDTimerCallback_823DB2C0(char* pThis, float fT)
{
    float fMax, fMin;
    {
        std::wstring sKey(L"skills.levels.level_up.opacity.max");
        std::wstring sFile(L"skills");
        fMax = ((float*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), sKey))[1];
    }
    {
        std::wstring sKey(L"skills.levels.level_up.opacity.min");
        std::wstring sFile(L"skills");
        fMin = ((float*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), sKey))[1];
    }
    *(float*)(pThis + 0x78) = (fMin - fMax) * fT + fMax;
}

// retail 823DB908: pulse end callback; the configured max opacity is looked up but unused.
void HUDTimerCallback_823DB908(char* pThis)
{
    {
        std::wstring sKey(L"skills.bar.pulse.opacity.max");
        std::wstring sFile(L"skills");
        sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), sKey);
    }
    ((void (*)(void*))(*(void***)(pThis + 0x1E0))[2])(pThis + 0x1E0);
    *(float*)(pThis + 0x4C) = g_f820722DC;
}

// ---- retail 823DA070 (PROVISIONAL name): timer callback; resets the sub-object at +0x60 and restarts the +0x28 timer ----
extern void HUDTimerInit_82405920(char* pThis, unsigned pOwner, int, int, void (*pFunc2)(), float f0);
extern void HUDTimerCallback_823DA0E8(char* pThis);

void HUDTimerCallback_823DA070(char* pThis)
{
    char* pSub = pThis + 0x60;
    (*(void (**)(char*))(*(char**)pSub + 8))(pSub);
    HUDTimerInit_82405920(pThis + 0x28, (unsigned)pThis, 0, 0, (void (*)())(unsigned)HUDTimerCallback_823DA0E8, 0.0f);
}

// ---- retail 823DA498 (PROVISIONAL name): picks the skill strip colour; white (1,0,0) when the skill is not in its highlight window ----
extern float* sub_823D84E0(float* pOut, int nSkill); // retail 823D84E0: colour for a skill id from the "skills.colours.*" config

float* HUDSkill_GetStripColour_823DA498(float* pOut, char* pThis)
{
    unsigned nStep = (unsigned)sub_823DBC80(*(void**)(pThis + 0x9C));
    if (*(unsigned*)(pThis + 0x1158) <= nStep)
    {
        char* pSkill = *(char**)(pThis + 0x9C);
        float fRatio = HUD_cSkill_GetStatB_823DBFB8(pSkill) / HUD_cSkill_GetTableValue_823DC0F8(pSkill);
        if (*(float*)(pThis + 0x1160) <= fRatio
            || *(unsigned*)(pThis + 0x1158) < (unsigned)sub_823DBC80(pSkill)
            || (double)*(float*)(pThis + 0x115C) < (double)HUD_cSkill_GetStatA_823DBF08(pSkill))
            return sub_823D84E0(pOut, **(int**)(pThis + 0x9C));
    }
    ((unsigned*)pOut)[0] = 0x3F800000;
    ((unsigned*)pOut)[1] = 0;
    ((unsigned*)pOut)[2] = 0;
    return pOut;
}

// ---- retail 823DB3C0 (PROVISIONAL name): shows the localised message (string ids 0x97..0x9B) for the skill-type in **pArg; caller 82543E70 ----
#include "fundamental/cString.h"
#include <string.h>
extern const wchar_t* sub_82381F28(int nStringId); // retail 82381F28 (localised string lookup)
extern void* HUD_SingletonInstance_823DD660();
extern void sub_823DD778(void* pMessage, const Fun_Runtime::cString& sText);

void HUDSkill_ShowTypeMessage_823DB3C0(int** pArg)
{
    int nId;
    switch (**pArg)
    {
    default: nId = 0x97; break;
    case 1: nId = 0x98; break;
    case 2: nId = 0x99; break;
    case 3: nId = 0x9A; break;
    case 4: nId = 0x9B; break;
    }
    Fun_Runtime::cString sWide(sub_82381F28(nId));
    Fun_Runtime::cString sText;
    sText.assign(sWide, 0, (size_t)-1);
    sub_823DD778(HUD_SingletonInstance_823DD660(), sText);
}

// ---- retail 823DB4B0 (PROVISIONAL name): skills bar image element constructor (vtable 820A7F54). Loads "skills.bar.image" from the
// "skills" HUD config file through the sprite sub-object at +0x3C (owner HUD object at +0x34), registers the observer (UpdateImage_823DB6C0)
// on the owner's list at +0x48 and runs it once. ----
extern char Vtbl_820A7F54[];
extern char Vtbl_820A7B0C[];
extern char Glob_820A7698[]; // retail 820A7698, source path used for the observer allocation
extern void sub_823D2488(char* pThis);
extern void sub_823D6C10(char* pThis);
extern void sub_823D6398(char* pThis);
extern void* HUD_SingletonInstance_823CF528();
extern void* sub_823D8168(void* pConfig, const void* pFile);
extern void* sub_82381650(int nSize, int nTag, const char* pFile, int nLine);
extern void sub_82400520(char* pObj, void* pBuffer);
extern void sub_823DB6C0(char* pThis);

char* HUD_cSkillBarImage_Construct_823DB4B0(char* pThis, unsigned pOwner)
{
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    pThis[0xC] = 1;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    *(int*)(pThis + 0x10) = 0x3f800000;
    *(int*)(pThis + 0x14) = 0;
    *(char**)pThis = Vtbl_820A7F54;
    char* pSprite = pThis + 0x3C;
    sub_823D2488(pSprite);
    sub_823D6C10(pThis + 0x188);
    sub_823D6398(pThis + 0x1E0);
    *(unsigned*)(pThis + 0x34) = pOwner;
    *(float*)(pThis + 0x28) = 1.0f;
    *(float*)(pThis + 0x2C) = 1.0f;
    *(float*)(pThis + 0x30) = 1.0f;
    *(float*)(pThis + 0x38) = 0.0f;
    {
        std::wstring sKey(L"skills.bar.image");
        std::wstring sFile(L"skills");
        typedef void (*tLoad)(char*, void*, const std::wstring*);
        tLoad pLoad = *(tLoad*)(*(char**)pSprite + 0xC);
        pLoad(pSprite, sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), &sKey);
    }
    unsigned pOwner2 = *(unsigned*)(pThis + 0x34);
    char* pObserver = (char*)sub_82381650(0xC, 0x33, Glob_820A7698, 0x39);
    if (pObserver)
    {
        *(char**)(pObserver + 4) = pThis;
        *(char**)pObserver = Vtbl_820A7B0C;
        *(void**)(pObserver + 8) = (void*)sub_823DB6C0;
    }
    sub_82400520((char*)pOwner2 + 0x48, &pObserver);
    sub_823DB6C0(pThis);
    return pThis;
}

// ---- retail 823DA0E8 (PROVISIONAL name): timer completion callback; refreshes the cached step/stat thresholds and the four strip colours ----
extern void HUDSkillStart_823DA298(char* pThis, float fValue);

void HUDTimerCallback_823DA0E8(char* pThis)
{
    char* pSub28 = pThis + 0x28;
    (*(void (**)(char*))(*(char**)pSub28 + 8))(pSub28);
    char* pSub60 = pThis + 0x60;
    (*(void (**)(char*))(*(char**)pSub60 + 8))(pSub60);
    HUDSkillStart_823DA298(pThis, 0.0f);
    pThis[0x94] = 0;
    *(int*)(pThis + 0x1158) = sub_823DBC80(*(void**)(pThis + 0x9C));
    *(float*)(pThis + 0x115C) = HUD_cSkill_GetStatA_823DBF08(*(char**)(pThis + 0x9C));
    char* pSkill = *(char**)(pThis + 0x9C);
    *(float*)(pThis + 0x1160) = HUD_cSkill_GetStatB_823DBFB8(pSkill) / HUD_cSkill_GetTableValue_823DC0F8(pSkill);
    float aColour[3];
    float* p;
    p = HUDSkill_GetStripColour_823DA498(aColour, pThis);
    *(float*)(pThis + 0x9F0) = p[0]; *(float*)(pThis + 0x9F4) = p[1]; *(float*)(pThis + 0x9F8) = p[2];
    p = HUDSkill_GetStripColour_823DA498(aColour, pThis);
    *(float*)(pThis + 0xB54) = p[0]; *(float*)(pThis + 0xB58) = p[1]; *(float*)(pThis + 0xB5C) = p[2];
    p = HUDSkill_GetStripColour_823DA498(aColour, pThis);
    *(float*)(pThis + 0xCB8) = p[0]; *(float*)(pThis + 0xCBC) = p[1]; *(float*)(pThis + 0xCC0) = p[2];
    p = HUDSkill_GetStripColour_823DA498(aColour, pThis);
    *(float*)(pThis + 0xE1C) = p[0]; *(float*)(pThis + 0xE20) = p[1]; *(float*)(pThis + 0xE24) = p[2];
}

// ---- retail 823D9E20 (PROVISIONAL name): first-show refresh; recomputes the four strip colours and starts the 1.0s timer (completion 823D9FA8) ----
extern void HUDTimerRestart_823D9FA8(char* pThis);

void HUDSkill_BeginStrip_823D9E20(char* pThis)
{
    if (pThis[0x94] == 0)
    {
        float aColour[3];
        float* p;
        p = HUDSkill_GetStripColour_823DA498(aColour, pThis);
        *(float*)(pThis + 0x9F0) = p[0]; *(float*)(pThis + 0x9F4) = p[1]; *(float*)(pThis + 0x9F8) = p[2];
        p = HUDSkill_GetStripColour_823DA498(aColour, pThis);
        *(float*)(pThis + 0xB54) = p[0]; *(float*)(pThis + 0xB58) = p[1]; *(float*)(pThis + 0xB5C) = p[2];
        p = HUDSkill_GetStripColour_823DA498(aColour, pThis);
        *(float*)(pThis + 0xCB8) = p[0]; *(float*)(pThis + 0xCBC) = p[1]; *(float*)(pThis + 0xCC0) = p[2];
        p = HUDSkill_GetStripColour_823DA498(aColour, pThis);
        *(float*)(pThis + 0xE1C) = p[0]; *(float*)(pThis + 0xE20) = p[1]; *(float*)(pThis + 0xE24) = p[2];
        char* pSub = pThis + 0x60;
        (*(void (**)(char*))(*(char**)pSub + 8))(pSub);
        HUDTimerInit_82405920(pThis + 0x28, (unsigned)pThis, 0, 0, (void (*)())(unsigned)HUDTimerRestart_823D9FA8, 1.0f);
        pThis[0x94] = 1;
    }
}
