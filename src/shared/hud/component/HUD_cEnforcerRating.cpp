// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cEnforcerRating.cpp (part; PROVISIONAL layout)
#include <string>
#include "fundamental/Memory.h"
#include "fundamental/cLocalisedString.h"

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

extern void* HUD_SingletonInstance_823CF528();
extern void* sub_823D8168(void* pConfig, const void* pFile);
extern void* sub_82405268(void* pFile, const std::wstring& key);

// retail 823F0118 (PROVISIONAL name): interpolates the "at_maximum" min..max config values by fT into the float at +0x5CC.
void HUD_cEnforcerRating_SetAtMaximumBlend_823F0118(char* pThis, float fT)
{
    float fMin;
    {
        std::wstring sKey(L"enforcer_rating.at_maximum.min");
        std::wstring sFile(L"enforcerrating");
        fMin = *(float*)((char*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), sKey) + 4);
    }
    float fMax;
    {
        std::wstring sKey(L"enforcer_rating.at_maximum.max");
        std::wstring sFile(L"enforcerrating");
        fMax = *(float*)((char*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), sKey) + 4);
    }
    *(float*)(pThis + 0x5CC) = (fMax - fMin) * fT + fMin;
}

// retail 823F0218 (PROVISIONAL name): blends the "colour_flash" min..max config scale by fT (0.2 when the flag at +0x95C is clear),
// then lerps two colour pairs (+0x960/+0x96C and +0x978/+0x984) by it into the flash colours.
void HUD_cEnforcerRating_SetColourFlashBlend_823F0218(char* pThis, float fT)
{
    float fMin;
    {
        std::wstring sKey(L"enforcer_rating.colour_flash.min");
        std::wstring sFile(L"enforcerrating");
        fMin = *(float*)((char*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), sKey) + 4);
    }
    float fMax;
    {
        std::wstring sKey(L"enforcer_rating.colour_flash.max");
        std::wstring sFile(L"enforcerrating");
        fMax = *(float*)((char*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), sKey) + 4);
    }
    if (pThis[0x95C] == 0)
        fT = 0.2f;
    float fScale = (fMax - fMin) * fT + fMin;
    float* pA = (float*)(pThis + 0x960);
    float* pB = (float*)(pThis + 0x96C);
    float fX = pA[0] + (pB[0] - pA[0]) * fScale;
    float fY = pA[1] + (pB[1] - pA[1]) * fScale;
    float fZ = pA[2] + (pB[2] - pA[2]) * fScale;
    *(float*)(pThis + 0x280) = fX;
    *(float*)(pThis + 0x284) = fY;
    *(float*)(pThis + 0x288) = fZ;
    char* pFlash = pThis + 0x720;
    pFlash[0xEC] = 1;
    *(float*)(pFlash + 0xF0) = 0.001f;
    *(float*)(pFlash + 0xF4) = *(float*)(pThis + 0x958);
    *(float*)(pFlash + 0xF8) = fX;
    *(float*)(pFlash + 0xFC) = fY;
    *(float*)(pFlash + 0x100) = fZ;
    *(float*)(pThis + 0x548) = fX;
    *(float*)(pThis + 0x54C) = fY;
    *(float*)(pThis + 0x550) = fZ;
    float* pC = (float*)(pThis + 0x978);
    float* pD = (float*)(pThis + 0x984);
    *(float*)(pThis + 0x3E4) = pC[0] + (pD[0] - pC[0]) * fScale;
    *(float*)(pThis + 0x3E8) = pC[1] + (pD[1] - pC[1]) * fScale;
    *(float*)(pThis + 0x3EC) = pC[2] + (pD[2] - pC[2]) * fScale;
}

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

extern int sub_82382228(wchar_t* pBuf, int nLen, const wchar_t* pFmt, ...);          // retail 82382228 (snwprintf-style), declared only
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

extern float* sub_823D5990(void* pOut, void* pThis, int nWidth);   // text measure, retail 823D5990
extern void sub_823E0F70(void* pThis, const float* pSize);          // retail 823E0F70: set size/position of a sub-element
extern float g_f8207047C;
extern float g_f8207092C;
extern float g_f82072D88;
extern float g_f820722DC;
extern float g_f82072D7C;
extern float g_f820ED59C;
extern float g_f820EE3F4;
extern unsigned short g_u16_82DE4094;

// retail 823F17C0 (PROVISIONAL name): measures the four text rows at +0x2F50/+0x2FFC/+0x30A8/+0x3154 and lays out the panel.
void HUD_cEnforcerRating_LayoutRows_823F17C0(char* pThis)
{
    float aSize[2];
    char* aRow[4] = { pThis + 0x2F50, pThis + 0x2FFC, pThis + 0x30A8, pThis + 0x3154 };
    for (int i = 0; i < 4; i++)
    {
        sub_823D5990(aSize, aRow[i], 0x500);
        aRow[i][0x28] = 1;
        *(float*)(aRow[i] + 0x2C) = aSize[0];
        *(float*)(aRow[i] + 0x30) = aSize[1];
    }
    float aSize0[2];
    float aSize1[2];
    float aSize2[2];
    float aSize3[2];
    sub_823D5990(aSize0, aRow[0], 0x500);
    sub_823D5990(aSize1, aRow[1], 0x500);
    sub_823D5990(aSize2, aRow[2], 0x500);
    sub_823D5990(aSize3, aRow[3], 0x500);
    float fW0 = aSize0[0];
    float fSumB = aSize1[0] + fW0;
    float fSumC = aSize2[0] + fSumB;
    float fY = aSize0[1];
    aSize0[1] = fY;
    aSize0[0] = fSumC;
    sub_823E0F70(pThis + 0xBC0, aSize0);
    float fZero = g_f820722DC;
    float fW = fSumC - g_f8207092C - g_f820ED59C;
    float fH = fY - g_f82072D88 - g_f82072D7C;
    if (fW < fZero)
        fW = fZero;
    if (fH < fZero)
        fH = fZero;
    char* pBox = pThis + 0x1720;
    pBox[0x28] = 1;
    *(float*)(pBox + 0x2C) = fW;
    *(float*)(pBox + 0x30) = fH;
    sub_823E0F70(pThis + 0x60, aSize0);
    sub_823E0F70(pThis + 0x1890, aSize0);
    sub_823E0F70(pThis + 0x23F0, aSize0);
    *(float*)(pThis + 0x2F54) = fZero;
    *(float*)(pThis + 0x2F58) = fZero;
    *(float*)(pThis + 0x3000) = fW0;
    *(float*)(pThis + 0x3004) = fZero;
    *(float*)(pThis + 0x30AC) = fSumB;
    *(float*)(pThis + 0x30B0) = fZero;
    *(float*)(pThis + 0x8) = g_f820EE3F4;
    *(float*)(pThis + 0x4) = (float)(unsigned)g_u16_82DE4094 - fSumC * g_f8207047C;
}

extern char** g_pp82DE40A8;
extern unsigned char g_b82DE2848;
extern float g_f82072200_0;
extern float g_f82072200_CC;
extern float g_f82072200_DC;
extern void HUDTimerCallback_823F1C60();
extern void HUDTimerCallback_823F1C68();
extern void HUDTimerCallback_823F1C70();
extern void HUDTimerCallback_823F1CA8();
extern void HUDTimerInit_824065A8(char* pThis, unsigned pOwner, void (*pFunc0)(), void (*pFunc1)(), void (*pFunc2)(), float f0, float f1);

// retail 823F19B0 (PROVISIONAL name): fills the panel strings from the active zone and starts the 3298 timer.
void HUD_cEnforcerRating_ShowPanel_823F19B0(char* pThis)
{
    float f1;
    float f2;
    void (*pFunc2)();
    if (pThis[0x5C] != 0)
    {
        char* pZone = *(char**)(*(char**)((char*)*g_pp82DE40A8 + 0x6C) + 8);
        ((std::wstring*)(pThis + 0x3200))->assign(*(std::wstring*)(pZone + 0x24), 0, std::wstring::npos);
        {
            std::wstring sTmp(L"0.00%");
            ((std::wstring*)(pThis + 0x3238))->assign(sTmp, 0, std::wstring::npos);
        }
        {
            std::wstring sTmp(cLocalisedString::GetString(0x57E));
            ((std::wstring*)(pThis + 0x3254))->assign(sTmp, 0, std::wstring::npos);
        }
        ((std::wstring*)(pThis + 0x2FE0))->assign(*(std::wstring*)(pThis + 0x3200), 0, std::wstring::npos);
        ((std::wstring*)(pThis + 0x3138))->assign(*(std::wstring*)(pThis + 0x3238), 0, std::wstring::npos);
        *(float*)(pThis + 0x3274) = *(float*)(pZone + 0x40);
        *(float*)(pThis + 0x3270) = g_f82072200_DC;
        g_b82DE2848 = 0;
        HUD_cEnforcerRating_LayoutRows_823F17C0(pThis);
        pThis[0xC] = 1;
        pThis[0x189C] = 1;
        f1 = g_f82072200_DC;
        f2 = g_f82072200_0;
        pFunc2 = HUDTimerCallback_823F1C70;
    }
    else
    {
        f1 = g_f82072200_DC;
        f2 = g_f82072200_CC;
        pFunc2 = HUDTimerCallback_823F1CA8;
    }
    HUDTimerInit_824065A8(pThis + 0x3298, (unsigned)pThis, HUDTimerCallback_823F1C60, HUDTimerCallback_823F1C68, pFunc2, f1, f2);
}

// ---- constructor (retail 823EEE40) ----
extern char Glob_820A6620[]; // retail 820A6620, source path used for the allocations
extern void* Vtbl_820A7974[];
extern void* Vtbl_820A7950[];
extern char* HUDTimedElementInit_823F0478(char* pThis);
extern void* sub_823EF680(void* pMem, char* pTimer);   // retail 823EF680 (400-ish byte rating object ctor), declared only
extern void sub_823EF0C8(void* pMem, char* pTimer);    // retail 823EF0C8 (icon sprite ctor), declared only
extern void sub_823F0660(); // retail 823F0660, callback
extern void sub_824042E8(char* pTarget, int nOwner, void* pCallbackA, void* pContext, void* pCallbackB, int nA, int nB,
                         const std::wstring* pFile, const std::wstring* pKey); // retail 824042E8, declared only
extern void sub_82400520(char* pObj, void* pBuffer);   // retail 82400520, declared only
extern void* sub_82381650(int nSize, int nTag, const char* pFile, int nLine);

// PROVISIONAL name: constructs the enforcer rating HUD component; allocates the rating and the icon sub-objects.
char* HUD_cEnforcerRating_Construct_823EEE40(char* pThis)
{
    char* pTimer = pThis + 0x28;
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    pThis[0x0C] = 1;
    *(int*)(pThis + 0x04) = 0;
    *(int*)(pThis + 0x08) = 0;
    *(void***)pThis = Vtbl_820A7974;
    *(int*)(pThis + 0x10) = 0x3f800000;
    *(int*)(pThis + 0x14) = 0;
    HUDTimedElementInit_823F0478(pTimer);
    {
        std::wstring sKey(L"enforcer_rating");
        std::wstring sFile(L"enforcerrating");
        typedef void (*tLoad)(char*, void*, const std::wstring*);
        tLoad pLoad = *(tLoad*)(*(char**)pThis + 0xC);
        pLoad(pThis, sub_823D8168(HUD_SingletonInstance_823CF528(), &sFile), &sKey);
    }
    void* pMem = sub_82381650(0x990, 0x33, Glob_820A6620, 0x21);
    *(void**)(pThis + 0x68) = pMem ? sub_823EF680(pMem, pTimer) : 0;
    char* pIcon = (char*)sub_82381650(0x990, 0x33, Glob_820A6620, 0x22);
    if (pIcon)
    {
        sub_823EF0C8(pIcon, pTimer);
        *(void***)pIcon = Vtbl_820A7950;
        *(float*)(pIcon + 4) = 1130.0f;
        *(float*)(pIcon + 8) = 40.0f;
        std::wstring sKey(L"enforcer_rating.update");
        std::wstring sFile(L"enforcerrating");
        sub_824042E8(pIcon + 0x870, *(int*)(pIcon + 0x28), (void*)sub_823F0660, pIcon,
                     (void*)HUD_cEnforcerRating_SetCivilianFlash_823EFA80, 0, 0, &sFile, &sKey);
    }
    *(char**)(pThis + 0x6C) = pIcon;
    char aBuffer[16];
    sub_82400520(pThis + 0x18, aBuffer);
    sub_82400520(pThis + 0x18, aBuffer);
    return pThis;
}

// ---- scalar deleting destructor (retail 823EF050) ----
// Evidence: vtable 820A7974 (slot 0) is the one HUD_cEnforcerRating_Construct_823EEE40 installs; members at +0x28 (timed
// element base) and +0x18 (vector) match the ctor.
struct sHUDElementBase;
extern void Dtor_823D8240(void* pObj);                              // retail 823D8240
extern void DtorBodyVT7BD8(unsigned* p);                            // retail 82404800
extern void HUDElementBase_Term_823D6078(sHUDElementBase* pThis);   // retail 823D6078
extern void sub_821FF1D0(void* pVector);                            // retail 821FF1D0 (vector dtor)
extern char Vtbl_820A7B4C[];                                        // retail 820A7B4C (HUD element base vtable)

// PROVISIONAL name
char* HUD_cEnforcerRating_DeletingDtor_823EF050(char* pThis, unsigned nFlags)
{
    char* pTimer = pThis + 0x28;
    Dtor_823D8240(pTimer + 0x2C);
    DtorBodyVT7BD8((unsigned*)(pTimer + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pTimer);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// ---- constructor of the zone-name panel element (retail 823F12E0) ----
// Calls LayoutRows_823F17C0 and installs ShowPanel_823F19B0 as the observer callback, so it is this component's panel element.
extern float g_f820722CC;
extern void* Vtbl_820A7894[];
extern void* Vtbl_820A7BC8[];
extern void* Vtbl_820A7B0C[];
extern char Glob_820A7698[];   // retail 820A7698 "Z:\RTW\Depts\Prog\Libraries\Shared\HUD/Base/HUD_cObserver.h"
extern void sub_823F11D0(char* pTimer);                       // retail 823F11D0 (timed element init)
extern void sub_823E1600(char* pThis, unsigned long long vecSize);
extern void sub_823E1058(char* pThis, unsigned long long vecSize);
extern void sub_823E1AA0(char* pThis, unsigned long long vecSize);
extern void sub_823E16E8(char* pThis, unsigned long long vecSize);
extern void sub_823D5660(char* pThis);                        // retail 823D5660 (font holder ctor)
extern void sub_823D5F98(char* pThis);                        // retail 823D5F98 (HUDElementBase_Init)
extern void sub_823D6978(char* pThis);                        // retail 823D6978
extern void sub_82400520(char* pObj, void* pBuffer);
extern void* sub_82381650(int nSize, int nTag, const char* pFile, int nLine);

// PROVISIONAL name
char* HUD_cEnforcerRating_ConstructPanel_823F12E0(char* pThis)
{
    float fZero = g_f820722DC;
    char* pVec = pThis + 0x18;
    *(int*)(pVec + 4) = 0;
    *(int*)(pVec + 8) = 0;
    *(int*)(pVec + 0xC) = 0;
    pThis[0xC] = 1;
    *(float*)(pThis + 4) = fZero;
    *(float*)(pThis + 8) = fZero;
    *(float*)(pThis + 0x10) = g_f820722CC;
    *(float*)(pThis + 0x14) = fZero;
    *(void***)pThis = Vtbl_820A7894;
    sub_823F11D0(pThis + 0x28);
    float aZero[2];
    aZero[0] = fZero;
    aZero[1] = fZero;
    sub_823E1600(pThis + 0x60, *(unsigned long long*)aZero);
    sub_823E1058(pThis + 0xBC0, *(unsigned long long*)aZero);
    sub_823E1AA0(pThis + 0x1890, *(unsigned long long*)aZero);
    sub_823E16E8(pThis + 0x23F0, *(unsigned long long*)aZero);
    sub_823D5660(pThis + 0x2F50);
    sub_823D5660(pThis + 0x2FFC);
    sub_823D5660(pThis + 0x30A8);
    sub_823D5660(pThis + 0x3154);
    new (pThis + 0x3200) std::wstring(L"");
    new (pThis + 0x321C) std::wstring(L"");
    new (pThis + 0x3238) std::wstring(L"");
    new (pThis + 0x3254) std::wstring();
    *(float*)(pThis + 0x3270) = fZero;
    *(float*)(pThis + 0x3274) = fZero;
    char* pBase = pThis + 0x3278;
    sub_823D5F98(pBase);
    pBase[4] = 0;
    *(void***)pBase = Vtbl_820A7BC8;
    *(int*)(pBase + 0x1C) = 0;
    *(void***)(pBase + 0x18) = (void**)Vtbl_820A7B4C;
    sub_823D6978(pThis + 0x3298);
    sub_823D6978(pThis + 0x32D0);
    char* pObserver = (char*)sub_82381650(0xC, 0x33, Glob_820A7698, 0x39);
    if (pObserver)
    {
        *(void***)pObserver = Vtbl_820A7B0C;
        *(char**)(pObserver + 4) = pThis;
        *(void**)(pObserver + 8) = (void*)HUD_cEnforcerRating_ShowPanel_823F19B0;
    }
    sub_82400520(pThis + 0x4C, &pObserver);
    ((std::wstring*)(pThis + 0x3200))->assign(std::wstring(L"Don Domingo Garcia"), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x321C))->assign(std::wstring(cLocalisedString::GetString(0x57B)), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x3238))->assign(std::wstring(L"100.00%"), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x3254))->assign(std::wstring(cLocalisedString::GetString(0x57E)), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x2FE0))->assign(*(std::wstring*)(pThis + 0x3200), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x308C))->assign(*(std::wstring*)(pThis + 0x321C), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x3138))->assign(*(std::wstring*)(pThis + 0x3238), 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x31E4))->assign(*(std::wstring*)(pThis + 0x3254), 0, std::wstring::npos);
    char* pElem;
    pElem = pThis + 0xBC0; sub_82400520(pVec, &pElem);
    pElem = pThis + 0x60;  sub_82400520(pVec, &pElem);
    pElem = pThis + 0x2F50; sub_82400520(pVec, &pElem);
    pElem = pThis + 0x2FFC; sub_82400520(pVec, &pElem);
    pElem = pThis + 0x30A8; sub_82400520(pVec, &pElem);
    HUD_cEnforcerRating_LayoutRows_823F17C0(pThis);
    *(float*)(pThis + 0x10) = fZero;
    pThis[0xC] = 0;
    return pThis;
}

// ---- retail 823EF680 / 823F0A00 / 823F0AF0 / 823F0E70 (main enforcer-rating element) ----
extern void* Vtbl_820A7950[];
extern void* Vtbl_820A7BEC[];
extern void sub_823D6A58(void* pThis);                                   // retail 823D6A58
extern void sub_823D57E0(void* pThis);                                   // retail 823D57E0
extern void sub_823E0EE0(void* pThis);                                   // retail 823E0EE0
extern void sub_82404190(char* pThis, unsigned pOwner0, int pFn0, unsigned pOwner1, int pFn1, float f0, float f1, std::wstring* pName); // retail 82404190 (todo)
extern void HUDTimerInit_82403E60(char* pThis, unsigned pOwner);
extern float g_f82BA8A8C;
extern float g_f820EE340;
extern char* g_p82DE25C0;
extern unsigned char g_b82DE3FB0;
extern int g_n82D99128;
extern char* g_p82C43554;
extern void HUDTimerCallback_823F0640();
extern int* HUD_DossierUpdateInstance_823F1028();

// retail 823EF680 (PROVISIONAL name): constructor of the main element; installs vtbl 820A7950, size 1056x40, the observer callback
// (UpdateIcon_823EF820) and the faction timer at +0x870.
char* HUD_cEnforcerRating_ConstructMain_823EF680(char* pThis)
{
    sub_823EF0C8(pThis, 0);
    *(void***)pThis = Vtbl_820A7950;
    *(float*)(pThis + 4) = 1056.0f;
    *(float*)(pThis + 8) = 40.0f;
    unsigned pOwner = *(unsigned*)(pThis + 0x28);
    char* pObserver = (char*)sub_82381650(0xC, 0x33, Glob_820A7698, 0x39);
    if (pObserver)
    {
        *(char**)(pObserver + 4) = pThis;
        *(void***)pObserver = Vtbl_820A7B0C;
        *(void**)(pObserver + 8) = (void*)HUD_cEnforcerRating_UpdateIcon_823EF820;
    }
    sub_82400520((char*)pOwner + 0x30, &pObserver);
    HUD_cEnforcerRating_UpdateIcon_823EF820(pThis);
    std::wstring sEvent(L"enforcer_rating.update"); // PROVISIONAL string assignment (retail 820A6684)
    std::wstring sName(L"enforcerrating");           // PROVISIONAL string assignment (retail 820A6600)
    sub_82404190(pThis + 0x870, pOwner, (int)HUDTimerCallback_823F0640, (unsigned)pThis, (int)HUD_cEnforcerRating_SetFactionFlash_823EF950, 0.0f, 0.0f, &sName);
    return pThis;
}

// retail 823F0A00 (PROVISIONAL name): scalar deleting destructor of the main element.
char* HUD_cEnforcerRating_DeletingDtorMain_823F0A00(char* pThis, unsigned nFlags)
{
    sub_823D6A58(pThis + 0x2580);
    *(void***)(pThis + 0x2550) = Vtbl_820A7BEC;
    DtorBodyVT7BD8((unsigned*)(pThis + 0x2574));
    DtorBodyVT7BD8((unsigned*)(pThis + 0x256C));
    HUDElementBase_Term_823D6078((sHUDElementBase*)(pThis + 0x2550));
    sub_823D57E0(pThis + 0x249C);
    sub_823D57E0(pThis + 0x23F0);
    sub_823E0EE0(pThis + 0x1890);
    *(char**)(pThis + 0x1720) = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x1738);
    sub_823E0EE0(pThis + 0xBC0);
    sub_823E0EE0(pThis + 0x60);
    Dtor_823D8240(pThis + 0x4C);
    *(void***)(pThis + 0x28) = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pThis + 0x40));
    HUDElementBase_Term_823D6078((sHUDElementBase*)(pThis + 0x28));
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 823F0AF0 (PROVISIONAL name): toggles the element on/off from the flag at +0x48.
void HUD_cEnforcerRating_Toggle_823F0AF0(char* pThis)
{
    if (pThis[0x48] == 0)
    {
        void* pTimer = pThis + 0x2580;
        void* pBlend = pThis + 0x2550;
        ((void (*)(void*))(*(void***)pTimer)[8 / 4])(pTimer);
        ((void (*)(void*))(*(void***)pBlend)[8 / 4])(pBlend);
        HUD_cEnforcerRating_ResetText_823F0D78(pThis);
        *(char*)(*(char**)(*(char**)((char*)*g_pp82DE40A8 + 0x6C) + 4) + 0x54F0) = 0;
        return;
    }
    int* pState = HUD_DossierUpdateInstance_823F1028();
    if (*pState > 0)
    {
        pState = HUD_DossierUpdateInstance_823F1028();
        *pState = *pState - 1;
    }
    *(char*)(*(char**)(*(char**)((char*)*g_pp82DE40A8 + 0x6C) + 4) + 0x54F0) = 1;
    *(float*)(pThis + 0x2548) = g_f820EE340;
    wchar_t aBuf[40];
    sub_82382228(aBuf, 4, L"%d", 5);
    std::wstring sNum(aBuf);
    std::wstring sLabel(sub_82381F28(0xAE));
    std::wstring sText = sLabel + sNum;
    ((std::wstring*)(pThis + 0x2480))->assign(sText, 0, std::wstring::npos);
    pThis[0xC] = 1;
    void* pBlend = pThis + 0x2550;
    ((void (*)(void*))(*(void***)pBlend)[8 / 4])(pBlend);
    HUDTimerInit_82403E60(pThis + 0x2580, (unsigned)pThis);
}

// retail 823F0E70 (PROVISIONAL name): per-tick update; sets the blend at +0x18A0 from fValue, counts down the timer at +0x2548 and refreshes the text.
void HUD_cEnforcerRating_Update_823F0E70(char* pThis, float fValue)
{
    float fBlend = (float)((double)fValue * (double)g_f82BA8A8C + 0.4000000059604645);
    *(float*)(pThis + 0x18A0) = fBlend;
    unsigned nMs;
    if (g_p82DE25C0[0xD] == 0)
    {
        if (g_b82DE3FB0 == 0)
            nMs = 0x10;
        else
            nMs = (unsigned)g_n82D99128;
    }
    else
        nMs = 0x21;
    float fTimer = *(float*)(pThis + 0x2548) - (float)((double)(float)nMs * 0.001);
    *(float*)(pThis + 0x2548) = fTimer;
    if (fTimer < 0.0f)
        fTimer = 0.0f;
    *(float*)(pThis + 0x2548) = fTimer;
    wchar_t aBuf[40];
    sub_82382228(aBuf, 4, L"%d", 0);
    std::wstring sNum(aBuf);
    std::wstring sLabel(sub_82381F28(0xAE));
    std::wstring sText = sLabel + sNum;
    std::wstring sTmp;
    sTmp.assign(sText, 0, std::wstring::npos);
    ((std::wstring*)(pThis + 0x2480))->assign(sTmp, 0, std::wstring::npos);
    if (0.8999999761581421 <= (double)fBlend)
    {
        char* pObj = g_p82C43554;
        *(float*)(pObj + 0x148) = 1.0f;
        *(unsigned short*)(pObj + 0x14E) = 0;
        *(char*)(pObj + 0x14C) = 1;
    }
}

// ---- scalar deleting destructors of two other HUD elements sharing this file's vtable family (vtable slots 18 / 9) ----
extern char Vtbl_820A79BC[];                 // retail 820A79BC
extern int g_n82D85298;                      // retail 82D85298
extern void sub_823F9060(void* pThis);       // retail 823F9060 (array element destructor)

// retail 823F7B70 (PROVISIONAL name; vtable 820A79BC slot 18): clears the 82D85298 global, tears down the +0x4C helper, the timed element at +0x28 and the vector at +0x18, then frees the block when bit 0 of nFlags is set.
char* HUD_cEnforcerRating_Slot18_823F7B70(char* pThis, unsigned nFlags)
{
    *(char**)pThis = Vtbl_820A79BC;
    g_n82D85298 = 0;
    sub_823D57E0(pThis + 0x4C);
    char* pTimer = pThis + 0x28;
    *(void***)pTimer = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pTimer + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pTimer);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 823FA8F8 (PROVISIONAL name; vtable slot 9): destroys the three 0x20B0-byte sub-elements (last first) and the three helpers at +0x1A0/+0xF4/+0x48, then the same base teardown as above.
char* HUD_cEnforcerRating_Slot9_823FA8F8(char* pThis, unsigned nFlags)
{
    int i = 2;
    char* pElem = pThis + 0x6460;
    do
    {
        pElem -= 0x20B0;
        sub_823F9060(pElem);
        --i;
    } while (i >= 0);
    sub_823D57E0(pThis + 0x1A0);
    sub_823D57E0(pThis + 0xF4);
    sub_823D57E0(pThis + 0x48);
    char* pTimer = pThis + 0x28;
    *(void***)pTimer = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pTimer + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pTimer);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}
