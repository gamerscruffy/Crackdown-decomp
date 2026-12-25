// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Map/XUIFE_S_M_cIslandController.cpp (raw-offset pass; class not modelled)
// Owner evidence: the 0x3D0-byte controller ctor 82639970 carries this file name in its allocation asserts and stores the
// handlers below (82639970 and its callers are the only references); the object is held by ref at +0x88 of cIsland.

#include <string>
#include "fundamental/cLocalisedString.h"
#include "fundamental/cString.h"
extern int g_n82DE27F4;    // retail 82DE27F4
extern char* g_p82DE2678;  // retail 82DE2678 (spawn-point table)
extern int sub_82391440(char* pTable, int nId);
extern std::wstring sub_82391530(char* pTable);
extern std::wstring XUIFE_S_M_cIslandController_GetSupplyPointImage_82638640(int nId);
extern std::wstring XUIFE_S_M_cIslandController_GetSupplyPointText_82638270(int nId);
extern int Linear_8269BA98(int hObj, const wchar_t* pText);
extern int Linear_8269BAF0(int hObj, const wchar_t* pText);
extern void XUIFE_S_M_cIslandController_FillSupplyPointInfo_8263ADF8(char* pThis, void* pSel);
extern char* g_p835AA6C4;  // retail 835AA6C4
extern std::wstring sub_82638B48(int nId, int nFlag, char bDead);  // retail 82638B48 (boss image path)
extern const wchar_t* sub_823CC2D0(int nId);                       // retail 823CC2D0 (boss name)
extern char sub_824F2E38(char* pBoss, int nId);                    // retail 824F2E38 (cBossInfo::IsDead; callers leave the id in r4)
extern int sub_826243F8(int a);              // retail 826243F8
extern int sub_826E04C8(int hObj);           // retail 826E04C8
extern int sub_826DF800(int hObj, int a);    // retail 826DF800
extern int Linear_826FAAF8(int p0, int p1);  // retail 826FAAF8
extern int Linear_8269B820(int p0, int p1);  // retail 8269B820
extern void sub_82640FB8(int hObj);          // retail 82640FB8
extern bool XUIFE_XUI_cElement_HasChild_82692EF8(char* pElement, const std::wstring& rName); // retail 82692EF8
extern void* XUIFE_XUI_cElement_FindChild_82690F68(char* pThis, const std::wstring& rName);

// retail 82638270: PROVISIONAL name; returns the localised description text (string ids 0x140..0x14F) for supply-point id 0..15,
// empty otherwise.
std::wstring XUIFE_S_M_cIslandController_GetSupplyPointText_82638270(int nId)
{
    std::wstring sOut;
    if (nId >= 0 && nId <= 15)
    {
        std::wstring sText(cLocalisedString::GetString(0x140 + nId));
        sOut.append(sText, 0, std::wstring::npos);
    }
    return sOut;
}

// retail 82638640: PROVISIONAL name; returns the supply-point image path for supply-point id 0..15, empty otherwise.
std::wstring XUIFE_S_M_cIslandController_GetSupplyPointImage_82638640(int nId)
{
    std::wstring sOut;
    std::wstring sPath;
    switch (nId)
    {
    case 0: sPath = L"SupplyPoints\\royal_vista.png"; break;
    case 1: sPath = L"SupplyPoints\\Hillside_Housing.png"; break;
    case 2: sPath = L"SupplyPoints\\Social_Security.png"; break;
    case 3: sPath = L"SupplyPoints\\Pacific_City_bank.png"; break;
    case 4: sPath = L"SupplyPoints\\Radio_410_Tower.png"; break;
    case 5: sPath = L"SupplyPoints\\Garcia_Point.png"; break;
    case 6: sPath = L"SupplyPoints\\The_Retreat.png"; break;
    case 7: sPath = L"SupplyPoints\\Hi_Power_Tower.png"; break;
    case 8: sPath = L"SupplyPoints\\Maxims_Arch.png"; break;
    case 9: sPath = L"SupplyPoints\\Storage_Facility.png"; break;
    case 10: sPath = L"SupplyPoints\\Bubble.png"; break;
    case 11: sPath = L"SupplyPoints\\Stripeys_Cafe.png"; break;
    case 12: sPath = L"SupplyPoints\\Comfortitude_LTD.png"; break;
    case 13: sPath = L"SupplyPoints\\The_Block.png"; break;
    case 14: sPath = L"SupplyPoints\\Intellicenter.png"; break;
    case 15: sPath = L"SupplyPoints\\The_keep.png"; break;
    default: return sOut;
    }
    sOut.append(sPath, 0, std::wstring::npos);
    return sOut;
}

// retail 8263AC68: PROVISIONAL name; fills the boss info panel (name label +0x20, image +0x28, caption label +0x24) from the
// selected entry's boss info (entry +4; boss id at +0x20) when the global flags (+0x29C / +0x2C0) are set or the boss is revealed (+0x90).
void XUIFE_S_M_cIslandController_FillBossInfo_8263AC68(char* pThis, char* pSel)
{
    char bShow;
    char* pGlobal = g_p835AA6C4;
    if (pGlobal[0x29C] == 0)
    {
        if (pGlobal[0x2C0] == 0)
            bShow = (*(char**)(pSel + 4))[0x90];
        else
            bShow = 1;
    }
    else
        bShow = 1;
    if (bShow != 0)
    {
        {
            std::wstring sName(sub_823CC2D0(*(int*)(*(char**)(pSel + 4) + 0x20)));
            Linear_8269BA98(*(int*)(*(char**)(pThis + 0x20) + 4), sName.c_str());
        }
        {
            char* pBoss = *(char**)(pSel + 4);
            int nId = *(int*)(pBoss + 0x20);
            Linear_8269BAF0(*(int*)(*(char**)(pThis + 0x28) + 4), sub_82638B48(nId, 1, sub_824F2E38(pBoss, nId)).c_str());
        }
        {
            char* pBoss = *(char**)(pSel + 4);
            int nId = *(int*)(pBoss + 0x20);
            std::wstring sCaption(sub_82638B48(nId, 0, sub_824F2E38(pBoss, nId)).c_str());
            Linear_8269BA98(*(int*)(*(char**)(pThis + 0x24) + 4), sCaption.c_str());
        }
    }
}

// retail 8263ADF8: PROVISIONAL name; fills the supply-point info panel (name label +0x20, image +0x28, description label +0x24)
// from the selected entry (+0x20 = supply-point id) when the spawn-point table (82DE2678) is active.
// 82391440 / 82391530 are methods of the spawn-point table (82DE2678; 82391530 formats "Supply Point %d").
void XUIFE_S_M_cIslandController_FillSupplyPointInfo_8263ADF8(char* pThis, void* pSel)
{
    if (g_n82DE27F4 != 0)
    {
        char* pTable = g_p82DE2678;
        int nId = sub_82391440(pTable, *(int*)((char*)pSel + 0x20));
        {
            std::wstring sName(sub_82391530(pTable).c_str());
            Linear_8269BA98(*(int*)(*(char**)(pThis + 0x20) + 4), sName.c_str());
        }
        Linear_8269BAF0(*(int*)(*(char**)(pThis + 0x28) + 4), XUIFE_S_M_cIslandController_GetSupplyPointImage_82638640(nId).c_str());
        {
            std::wstring sDesc(XUIFE_S_M_cIslandController_GetSupplyPointText_82638270(nId).c_str());
            Linear_8269BA98(*(int*)(*(char**)(pThis + 0x24) + 4), sDesc.c_str());
        }
    }
}

// retail 8263AF70: PROVISIONAL name (Island controller: callers 8263B148/8263B520 lie between its ctor 82639970 and 8263C6F8); finds the "Xui_Button_BossName<n+1>" child under the element at +0x74 (bAlt) or +0x78 (!bAlt).
void* XUIFE_S_M_cIslandController_FindBossNameButton_8263AF70(char* pThis, int nIndex, char bAlt)
{
    std::wstring sName(Fun_Runtime::cString::Format(L"Xui_Button_BossName%d", nIndex + 1).c_str());
    char* pElem = *(char**)(pThis + (bAlt == 0 ? 0x78 : 0x74));
    if (XUIFE_XUI_cElement_HasChild_82692EF8(pElem, sName))
        return XUIFE_XUI_cElement_FindChild_82690F68(pElem, sName);
    return 0;
}

// retail 8263B038: PROVISIONAL name (Island controller, as above); finds the hidden tab button under the element at +0x74 ("Tab2", bAlt) or +0x78 ("Tab1").
void* XUIFE_S_M_cIslandController_FindHiddenTabButton_8263B038(char* pThis, char bAlt)
{
    std::wstring sName(Fun_Runtime::cString::Format(bAlt != 0 ? L"XuiButton_Tab2 Hidden" : L"XuiButton_Tab1 Hidden").c_str());
    char* pElem = *(char**)(pThis + (bAlt != 0 ? 0x74 : 0x78));
    if (!XUIFE_XUI_cElement_HasChild_82692EF8(pElem, sName))
        return 0;
    return XUIFE_XUI_cElement_FindChild_82690F68(pElem, sName);
}

// retail 8263B850: PROVISIONAL name; sets the "direction forward" input flags (+0x370 = 1, +0x3C4 = 0)
int XUIFE_S_M_cIslandController_SetNavForward_8263B850(char* pThis)
{
    pThis[0x370] = 1;
    pThis[0x3C4] = 0;
    return 0;
}

// retail 8263B870: PROVISIONAL name; sets the "direction backward" input flags (+0x370 = 0, +0x3C4 = 1)
int XUIFE_S_M_cIslandController_SetNavBackward_8263B870(char* pThis)
{
    pThis[0x370] = 0;
    pThis[0x3C4] = 1;
    return 0;
}

// retail 8263B928: PROVISIONAL name; steps the supply-point selection (+0xA4, entries of 0x50 bytes at +0xC0) forward/backward
// per the nav flags with wrap-around; copies the selected entry's fields (+0xD0, 16 bytes at +0xE0, +0xF0, +0xF4, +0xF5) to pOut.
char XUIFE_S_M_cIslandController_StepSupplyPointSelection_8263B928(char* pThis, int* pOut)
{
    if (pThis[0xAC] != 0)
    {
        pThis[0xAC] = 0;
        return 0;
    }
    int n;
    if (pThis[0x3C4] == 0 || (n = *(int*)(pThis + 0xA4)) == -1)
    {
        if (pThis[0x370] == 0 || (n = *(int*)(pThis + 0xA4)) == -1)
        {
            if (*(int*)(pThis + 0xB0) == (int)pThis + 0xC0)
                goto done;
            goto wrap;
        }
        if (n == 0)
            n = (((*(int*)(pThis + 0xB0) - ((int)pThis + 0xB0)) - 0x10) / 0x50) - 1;
        else
        {
            n = n - 1;
            if (n == -1)
                goto done;
        }
    }
    else if (n == (((*(int*)(pThis + 0xB0) - ((int)pThis + 0xB0)) - 0x10) / 0x50) - 1)
    {
wrap:
        n = 0;
    }
    else
        n = n + 1;
    *(int*)(pThis + 0xA4) = n;
done:
    if (*(int*)(pThis + 0xA4) == -1)
        return 0;
    {
        char* pEntry = pThis + *(int*)(pThis + 0xA4) * 0x50;
        pOut[0] = *(int*)(pEntry + 0xD0);
        int* pSrc = (int*)(((unsigned)pEntry + 0xE0) & 0xFFFFFFF0);
        int* pDst = (int*)(((unsigned)(pOut + 4)) & 0xFFFFFFF0);
        pDst[0] = pSrc[0];
        pDst[1] = pSrc[1];
        pDst[2] = pSrc[2];
        pDst[3] = pSrc[3];
        pOut[8] = *(int*)(pEntry + 0xF0);
        *(char*)(pOut + 9) = pEntry[0xF4];
        *((char*)pOut + 0x25) = pEntry[0xF5];
    }
    pThis[0xAC] = 1;
    if (sub_826E04C8(*(int*)(*(int*)(pThis + 8) + 4)) != 0)
        sub_826DF800(*(int*)(*(int*)(pThis + *(int*)(pThis + 0xA4) * 0x50 + 0xC0) + 4), 0xFF);
    return 1;
}

// retail 8263BAF0: PROVISIONAL name; steps the boss-list selection (+0xA0, entries of 0x10 bytes at +0x2B0) forward/backward
// per the nav flags with wrap-around; writes the selected entry's first two words to pOut.
char XUIFE_S_M_cIslandController_StepBossSelection_8263BAF0(char* pThis, int* pOut)
{
    if (pThis[0xAD] != 0)
    {
        pThis[0xAD] = 0;
        return 0;
    }
    int n;
    if (pThis[0x3C4] == 0 || (n = *(int*)(pThis + 0xA0)) == -1)
    {
        if (pThis[0x370] == 0 || (n = *(int*)(pThis + 0xA0)) == -1)
        {
            if (*(int*)(pThis + 0x2A0) == (int)pThis + 0x2B0)
                goto done;
            goto wrap;
        }
        if (n == 0)
            n = ((((*(int*)(pThis + 0x2A0) - ((int)pThis + 0x2A0)) - 0x10) >> 4) - 1);
        else
        {
            n = n - 1;
            if (n == -1)
                goto done;
        }
    }
    else if (n == ((((*(int*)(pThis + 0x2A0) - ((int)pThis + 0x2A0)) - 0x10) >> 4) - 1))
    {
wrap:
        n = 0;
    }
    else
        n = n + 1;
    *(int*)(pThis + 0xA0) = n;
done:
    if (*(int*)(pThis + 0xA0) == -1)
        return 0;
    {
        char* pEntry = pThis + *(int*)(pThis + 0xA0) * 0x10;
        pOut[0] = *(int*)(pEntry + 0x2B4);
        pOut[1] = *(int*)(pEntry + 0x2B8);
    }
    pThis[0xAD] = 1;
    if (sub_826E04C8(*(int*)(*(int*)(pThis + 8) + 4)) != 0)
        sub_826DF800(*(int*)(*(int*)(pThis + (*(int*)(pThis + 0xA0) + 0x2B) * 0x10) + 4), 0xFF);
    return 1;
}

// retail 8263BC60: PROVISIONAL name; hides the two child buttons at +0x148 / +0x14C of the element held at +0x1C
void XUIFE_S_M_cIslandController_HideButtons_8263BC60(char* pThis)
{
    if (*(int*)(*(char**)(pThis + 0x1C) + 0x148) != 0)
    {
        int h = *(int*)(*(char**)(pThis + 0x1C) + 0x148);
        if (h != 0)
            sub_82640FB8(h);
    }
    if (*(int*)(*(char**)(pThis + 0x1C) + 0x14C) != 0)
    {
        int h = *(int*)(*(char**)(pThis + 0x1C) + 0x14C);
        if (h != 0)
            sub_82640FB8(h);
    }
}

// retail 8263BCD0: PROVISIONAL name; per-frame handler for mode 1 (supply points): hides the lists, steps the supply-point
// selection and shows the selected element.
int XUIFE_S_M_cIslandController_UpdateSupplyPoints_8263BCD0(char* pThis)
{
    __declspec(align(16)) char sel[0x30];
    if (sub_826243F8(*(int*)(pThis + 0x70)) == 1)
    {
        XUIFE_S_M_cIslandController_HideButtons_8263BC60(pThis);
        for (int* it = *(int**)(*(char**)(pThis + 0x1C) + 0xE4); *(int**)(*(char**)(pThis + 0x1C) + 0xE8) != it; it += 2)
            Linear_826FAAF8(*(int*)(*it + 4), 0);
        for (int* it = *(int**)(*(char**)(pThis + 0x1C) + 0xF4); *(int**)(*(char**)(pThis + 0x1C) + 0xF8) != it; it += 1)
            Linear_826FAAF8(*(int*)(*it + 4), 0);
        for (char* it = *(char**)(*(char**)(pThis + 0x1C) + 0xD4); *(char**)(*(char**)(pThis + 0x1C) + 0xD8) != it; it += 0x30)
            Linear_826FAAF8(*(int*)(*(int*)it + 4), 0);
        *(float*)(sel + 0x10) = 0.0f;
        *(float*)(sel + 0x14) = 0.0f;
        *(float*)(sel + 0x18) = 0.0f;
        if (XUIFE_S_M_cIslandController_StepSupplyPointSelection_8263B928(pThis, (int*)sel) != 0)
        {
            XUIFE_S_M_cIslandController_FillSupplyPointInfo_8263ADF8(pThis, sel);
            Linear_826FAAF8(*(int*)(*(int*)sel + 4), 1);
        }
    }
    return 0;
}

// retail 8263BE88: PROVISIONAL name; per-frame handler for mode 2 (bosses): steps the boss selection, refreshes the info
// panel and shows only the selected element.
int XUIFE_S_M_cIslandController_UpdateBosses_8263BE88(char* pThis)
{
    int sel[2];
    if (sub_826243F8(*(int*)(pThis + 0x70)) == 2 && XUIFE_S_M_cIslandController_StepBossSelection_8263BAF0(pThis, sel) != 0)
    {
        XUIFE_S_M_cIslandController_FillBossInfo_8263AC68(pThis, (char*)sel);
        XUIFE_S_M_cIslandController_HideButtons_8263BC60(pThis);
        for (char* it = *(char**)(*(char**)(pThis + 0x1C) + 0xD4); *(char**)(*(char**)(pThis + 0x1C) + 0xD8) != it; it += 0x30)
            Linear_826FAAF8(*(int*)(*(int*)it + 4), 0);
        for (int* it = *(int**)(*(char**)(pThis + 0x1C) + 0xE4); *(int**)(*(char**)(pThis + 0x1C) + 0xE8) != it; it += 2)
            Linear_826FAAF8(*(int*)(*it + 4), 0);
        for (int* it = *(int**)(*(char**)(pThis + 0x1C) + 0xF4); *(int**)(*(char**)(pThis + 0x1C) + 0xF8) != it; it += 1)
        {
            Linear_8269B820(*(int*)(*it + 4), 1);
            Linear_826FAAF8(*(int*)(*it + 4), 1);
        }
        Linear_826FAAF8(*(int*)(sel[0] + 4), 1);
    }
    return 0;
}
