// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cEnforcerRating.cpp (part; PROVISIONAL layout)
#include <string>

extern char* g_pEnforcerRatingGlobal_82DE27F4; // PROVISIONAL: object with an index at +0x94
extern char* g_pEnforcerRatingGlobal_82DE3F3C; // PROVISIONAL: object with a table at +0x1710 (flag byte at +0x58)

// retail 823EFB38: sets the colour-flash state for one faction (PROVISIONAL signature).
extern void HUD_cEnforcerRating_SetFactionFlash_823EFB38(void* pThis, const std::wstring& sFaction, int nUnknown,
                                                         bool bFlag, float fValue);

// retail 823EFA80: faction "civilian"
void HUD_cEnforcerRating_SetCivilianFlash_823EFA80(void* pThis, int /*nUnused*/, int nUnknown, float fValue)
{
    bool bFlag = false;
    if (g_pEnforcerRatingGlobal_82DE27F4 != 0)
    {
        unsigned nIndex = *(unsigned*)(g_pEnforcerRatingGlobal_82DE27F4 + 0x94);
        if (nIndex != 0)
        {
            bFlag = *(char*)(*(char**)(g_pEnforcerRatingGlobal_82DE3F3C + 0x1710) + nIndex + 0x58) != 0;
        }
    }
    HUD_cEnforcerRating_SetFactionFlash_823EFB38(pThis, std::wstring(L"civilian"), nUnknown, bFlag, fValue);
}

// retail 823EF950: picks the faction name from the type of the object at this+0x28 (type 9 does nothing).
void HUD_cEnforcerRating_SetFactionFlash_823EF950(char* pThis, int /*nUnused*/, int nUnknown, float fValue)
{
    int nType = *(int*)(*(char**)(pThis + 0x28) + 0x28);
    if (nType != 9)
    {
        bool bFlag = false;
        if (g_pEnforcerRatingGlobal_82DE27F4 != 0)
        {
            unsigned nIndex = ((unsigned*)g_pEnforcerRatingGlobal_82DE27F4)[nType + 0x24];
            if (nIndex != 0)
            {
                bFlag = *(char*)(*(char**)(g_pEnforcerRatingGlobal_82DE3F3C + 0x1710) + nIndex + 0x58) != 0;
            }
        }
        const wchar_t* sName;
        switch (nType - 1)
        {
        case 0:
            sName = L"peacekeepers";
            break;
        default:
            sName = L"los_meurtos";
            break;
        case 4:
            sName = L"the_volk";
            break;
        case 5:
            sName = L"shai_gen";
            break;
        }
        HUD_cEnforcerRating_SetFactionFlash_823EFB38(pThis, std::wstring(sName), nUnknown, bFlag, fValue);
    }
}

extern void sub_823D0550(char* pThis, std::wstring* pName, int nA, int nB); // retail 823D0550 (set image file)
extern void sub_823D6D88(char* pThis, int nArg);

// retail 823EF820: selects the icon row of EnforcerRatingIcons.png from the owner's type (type 9 hides the element).
void HUD_cEnforcerRating_UpdateIcon_823EF820(char* pThis)
{
    int nType = *(int*)(*(char**)(pThis + 0x28) + 0x28);
    if (nType == 9)
    {
        pThis[0xC] = 0;
        sub_823D6D88(pThis + 0x870, 1);
        return;
    }
    int nRow = 5;
    if (nType == 4)
        nRow = 6;
    else if (nType == 6)
        nRow = 7;
    else if (nType == 5)
        nRow = 8;
    {
        std::wstring sName(L"EnforcerRatingIcons.png");
        sub_823D0550(pThis + 0x2C, &sName, 0, 0);
    }
    *(unsigned*)(pThis + 0xA8) = 0x40;
    *(float*)(pThis + 0x9C) = (float)((double)nRow * (double)*(unsigned*)(pThis + 0xA8)) / (float)*(unsigned*)(pThis + 0x78);
    *(float*)(pThis + 0xA4) = (float)((double)(nRow + 1) * (double)*(unsigned*)(pThis + 0xA8)) / (float)*(unsigned*)(pThis + 0x78);
    sub_823D6D88(pThis + 0x870, 1);
}

extern char* sub_823CD7B8(char* pObj, unsigned long long a, unsigned long long b); // retail 823CD7B8 (zone lookup by position), declared only

// retail 823F0568: refresh the cached zone faction type at +0x28 and notify the observer at +0x2C (PROVISIONAL name).
void HUD_cEnforcerRating_RefreshZoneType_823F0568(char* pThis)
{
    int nType;
    char* pGlobal = g_pEnforcerRatingGlobal_82DE27F4;
    unsigned uStack34 = 0;
    nType = 9;
    if (pGlobal != 0 && g_pEnforcerRatingGlobal_82DE3F3C != 0)
    {
        char* pObj = *(char**)(g_pEnforcerRatingGlobal_82DE3F3C + 0x20);
        char aPos[16];
        unsigned long long* pPos = ((unsigned long long* (*)(void*, char*))(*(void***)pObj)[0xC / 4])(pObj, aPos);
        char* pZone = sub_823CD7B8(pGlobal, pPos[0], ((unsigned long long)((unsigned*)pPos)[2] << 32) | uStack34);
        if (pZone != 0)
        {
            int nZone = *(int*)(pZone + 100);
            if (nZone > 3 && nZone < 7)
                nType = nZone;
        }
    }
    if (nType != *(int*)(pThis + 0x28))
    {
        *(int*)(pThis + 0x28) = nType;
        void* pObs = *(void**)(pThis + 0x2C);
        ((void (*)(void*))(*(void***)pObs)[4 / 4])(pObs);
    }
}

extern void sub_82382228(wchar_t* pBuf, int nLen, const wchar_t* pFmt, int nValue);          // retail 82382228 (snwprintf-style), declared only
extern const wchar_t* sub_82381F28(int nStringId);                                           // retail 82381F28 (localised string lookup), declared only

// retail 823F0D78: reset the element and build its text "<localised 0xAE><number 5>" at +0x2480 (PROVISIONAL name).
void HUD_cEnforcerRating_ResetText_823F0D78(char* pThis)
{
    *(unsigned*)(pThis + 0x18A0) = 0;
    pThis[0xC] = 0;
    wchar_t aBuf[40];
    sub_82382228(aBuf, 4, L"%d", 5);
    std::wstring sNum(aBuf);
    std::wstring sLabel(sub_82381F28(0xAE));
    *(std::wstring*)(pThis + 0x2480) = sLabel + sNum;
}
