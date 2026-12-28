// z:\rtw\depts\prog\libraries\shared\hud\hud_cmanager.h
// Lazy accessor for the 0x18-byte HUD manager singleton (PROVISIONAL name; shares vtable 820A7FA0 with HUD_cSkill).
#include "fundamental/Memory.h"
#include <new>
#include <string>
#include <wchar.h>
#include "commandprocessor/cConsoleCommand.h"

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

// Console-command owner for "hud" (0x40 bytes, vtable 820A81B8; PROVISIONAL name: Burn name unknown).
extern char Vtbl_820A81B8[];
struct XUIFE_ObjectA;
extern XUIFE_ObjectA* XUIFE_SingletonInstance_82405DA8();
extern void sub_8245A110(void* pVector, void* ppValue); // vector<T*>::push_back (retail 8245A110)
void HUD_ConsoleCmd_hud_823FF690(void* pObject, wchar_t* pArgs);
extern const wchar_t g_sHUDName_820A7564[];     // L"hud"
extern const wchar_t g_sHUDHelp_820A7530[];     // L"Enables/disables the HUD"
extern const wchar_t g_sHUDCategory_8208EDC4[]; // L"HUD"

struct HUD_cManagerCmdObj
{
    void* m_pVTable;
    unsigned char m_bUnknown04;
    unsigned m_Unknown08;
    unsigned m_Unknown0C;
    unsigned m_Unknown10;
    unsigned m_Unknown14;
    unsigned m_Unknown18;
    Cmd::cConsoleCommand m_Command; // +0x1C
    unsigned char m_Unknown3C;
};

// retail 823FEC48
HUD_cManagerCmdObj* HUD_cManagerCmdObj_Ctor_823FEC48(HUD_cManagerCmdObj* pThis)
{
    pThis->m_pVTable = Vtbl_820A81B8;
    pThis->m_Unknown0C = 0;
    pThis->m_Unknown10 = 0;
    pThis->m_Unknown14 = 0;
    new (&pThis->m_Command) Cmd::cConsoleCommand();
    pThis->m_Unknown3C = 1;
    pThis->m_bUnknown04 = 0;
    pThis->m_Unknown18 = 0;
    HUD_cManagerCmdObj* pLocal = pThis;
    sub_8245A110((char*)XUIFE_SingletonInstance_82405DA8() + 0xC, &pLocal);
    pThis->m_Command.Add(g_sHUDName_820A7564, HUD_ConsoleCmd_hud_823FF690, pThis, g_sHUDHelp_820A7530,
                         g_sHUDCategory_8208EDC4, false, 0);
    return pThis;
}

extern void sub_821E2BB0(std::wstring* pStr); // retail 821E2BB0 (in-place string normalise, PROVISIONAL)
extern int sub_82AB9DAC(const wchar_t* a, const wchar_t* b);
extern void sub_823216B0(const wchar_t* pText); // retail 823216B0 (console output)
extern const wchar_t g_sEnablingHUD_820A756C[];  // L"Enabling HUD"
extern const wchar_t g_sDisablingHUD_820A7588[]; // L"Disabling HUD"
extern const wchar_t g_sOn_82086C90[];  // L"on"
extern const wchar_t g_sOne_8208F3AC[]; // L"1"
extern const wchar_t g_sOff_82086C98[]; // L"off"
extern const wchar_t g_sZero_8208F3C4[]; // L"0"

// retail 823FF690 ("hud" console command; pObject is the HUD_cManagerCmdObj)
void HUD_ConsoleCmd_hud_823FF690(void* pObject, wchar_t* pArgs)
{
    HUD_cManagerCmdObj* pThis = (HUD_cManagerCmdObj*)pObject;
    std::wstring sArg(pArgs);
    sub_821E2BB0(&sArg);
    bool bEnable;
    if (wcscmp(sArg.c_str(), g_sOn_82086C90) != 0 && sub_82AB9DAC(sArg.c_str(), g_sOne_8208F3AC) != 0)
    {
        if (wcscmp(sArg.c_str(), g_sOff_82086C98) != 0 && sub_82AB9DAC(sArg.c_str(), g_sZero_8208F3C4) != 0)
        {
            bEnable = pThis->m_Unknown3C == 0;
        }
        else
        {
            bEnable = false;
        }
    }
    else
    {
        bEnable = true;
    }
    pThis->m_Unknown3C = bEnable;
    sub_823216B0(bEnable ? g_sEnablingHUD_820A756C : g_sDisablingHUD_820A7588);
}

extern void sub_8260EC98(XUIFE_ObjectA* pSingleton, void* pItem); // retail 8260EC98 (remove from singleton list), declared only
extern void sub_8231FE10(void* pProcessor, void* pCommand);       // retail 8231FE10 (Cmd::cCommandProcessor::RemoveCommand), declared only
extern void sub_821FF1D0(void* pVector);                           // retail 821FF1D0 (vector dtor), declared only
extern void* g_pCommandProcessor_82DE25A4;                         // retail DAT_82DE25A4

// retail 823FF358: HUD_cManagerCmdObj destructor body (PROVISIONAL name).
void HUD_cManagerCmdObj_Dtor_823FF358(HUD_cManagerCmdObj* pThis)
{
    pThis->m_pVTable = Vtbl_820A81B8;
    sub_8260EC98(XUIFE_SingletonInstance_82405DA8(), pThis);
    if (g_pCommandProcessor_82DE25A4 != 0)
        sub_8231FE10(g_pCommandProcessor_82DE25A4, &pThis->m_Command);
    sub_821FF1D0(&pThis->m_Unknown08);
}

// retail 823E2160 (PROVISIONAL name): slot 0 of the "hud" console-command owner vtable 820A81B8 - returns the category name.
const wchar_t* HUD_cManagerCmdObj_RetCategory_823E2160()
{
    return g_sHUDCategory_8208EDC4;
}

// retail 823E5C40 (PROVISIONAL name): clears the manager's visible flag (+0x15) and calls its vtable slot 1
void HUD_cManager_ClearVisible_823E5C40()
{
    char* pMgr = (char*)HUD_cManager_GetInstance();
    if (pMgr[0x15] != 0)
    {
        void (*pFunc)(char*) = *(void (**)(char*))(*(int*)pMgr + 4);
        pMgr[0x15] = 0;
        pFunc(pMgr);
    }
}
