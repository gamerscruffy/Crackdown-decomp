#include <xtl.h>
#include <xboxmath.h>
// z:\rtw\depts\prog\libraries\shared\hud\component\hud_cvehicle.cpp
// HUD vehicle element. The class is not modeled yet; members are touched through raw offsets.
struct HUD_cManagerObj;
HUD_cManagerObj* HUD_cManager_GetInstance(); // HUD_cManager.cpp

extern float g_f820722DC;   // retail 820722DC (0.0f)
extern float g_f82070D7C;   // retail 82070D7C
extern float g_f82C43364;   // retail 82C43364

typedef void (*tVSlot)(void*);

// retail 823E6FE8 (PROVISIONAL name, caller 823E5C90): resets the vehicle HUD element's animation state and hides the HUD manager overlay.
void HUD_cVehicle_Reset_823E6FE8(char* pThis)
{
    *(float*)(pThis + 0xE30) = g_f820722DC;
    float fOne = g_f82070D7C;
    float fOldC8 = *(float*)(pThis + 0xC8);
    float fVal = g_f82C43364;
    *(float*)(pThis + 0x3C) = fVal;
    *(float*)(pThis + 0x88) = fVal;
    *(float*)(pThis + 0xC4) = fOne;
    *(float*)(pThis + 0xC8) = fOldC8;
    if (*(unsigned char*)(pThis + 0x10D0) != 0)
    {
        char* pMgr = (char*)HUD_cManager_GetInstance();
        pMgr[0x14] = 0;
        (*(tVSlot**)pMgr)[1](pMgr);
        *(unsigned char*)(pThis + 0x10D0) = 0;
    }
    void* pSub = pThis + 0xE38;
    (*(tVSlot**)pSub)[2](pSub);
    *(unsigned char*)(pThis + 0xE74) = 0;
    *(unsigned char*)(pThis + 0xC) = 0;
}

// retail 823E70A0 (PROVISIONAL name): calls vtable slot 2 of the sub-object at +0xE38 and clears the flag at +0xE74
void HUD_cVehicle_StopSubObject_823E70A0(char* pThis)
{
    (*(void (**)(char*))(*(int*)(pThis + 0xE38) + 8))(pThis + 0xE38);
    *(char*)(pThis + 0xE74) = 0;
}

extern const float Glob_82C43368;                                    // retail 82C43368
extern void HUDTimerInit_82406730(char* pThis, unsigned pOwner, void (*pFunc)(), void (*pFunc2)(), float fDuration);
// retail 823E7098 (PROVISIONAL name): timer callback, stores the progress value
void HUDTimerCallback_823E7098(char* pThis, float fValue)
{
    *(float*)(pThis + 0xE78) = fValue;
}

// retail 823E6DD0 (PROVISIONAL name): timer callback, fValue is the fade progress 0..1
void HUDTimerCallback_823E6DD0(char* pThis, float fValue)
{
    *(float*)(pThis + 0xE30) = fValue;
    float fBase = Glob_82C43368;
    float fA = (float)((double)fValue - 0.30000001192092896) * 1.4285715f;
    if (fA < 0.0f)
        fA = 0.0f;
    float fB = fValue * 1.4285714626312256f;
    if (1.0f < fB)
        fB = 1.0f;
    float fNeg = -Glob_82C43368;
    *(float*)(pThis + 0x3C) = fNeg * fB + fBase;
    *(float*)(pThis + 0x88) = fNeg * fA + fBase;
    *(float*)(pThis + 0xC4) = fValue * -15.0f + 15.0f;
    (*(void (**)(char*))(*(int*)(pThis + 0xE38) + 8))(pThis + 0xE38);
    *(char*)(pThis + 0xE74) = 0;
}

// retail 823E6F68 (PROVISIONAL name): resets the fade values and starts the timer at +0xE38
void HUD_cVehicle_StartFade_823E6F68(char* pThis)
{
    *(float*)(pThis + 0xE30) = 1.0f;
    *(float*)(pThis + 0x3C) = 0.0f;
    *(float*)(pThis + 0x88) = 0.0f;
    *(float*)(pThis + 0xC4) = 0.0f;
    HUDTimerInit_82406730(pThis + 0xE38, (unsigned)pThis, (void (*)())(unsigned)HUDTimerCallback_823E7098, (void (*)())(unsigned)HUD_cVehicle_StopSubObject_823E70A0, 0.3f);
    *(char*)(pThis + 0xE74) = 1;
}

extern const float Glob_82C43364;                                    // retail 82C43364

// retail 823E6E98 (PROVISIONAL name): mirror of 823E6DD0 with the clamps swapped between +0x3C and +0x88
void HUDTimerCallback_823E6E98(char* pThis, float fValue)
{
    *(float*)(pThis + 0xE30) = fValue;
    float fBase = Glob_82C43364;
    float fA = (float)((double)fValue - 0.30000001192092896) * 1.4285715f;
    if (1.0f < fA)
        fA = 1.0f;
    float fB = fValue * 1.4285714626312256f;
    if (fB < 0.0f)
        fB = 0.0f;
    float fNeg = -Glob_82C43364;
    *(float*)(pThis + 0x3C) = fNeg * fA + Glob_82C43364;
    *(float*)(pThis + 0x88) = fNeg * fB + fBase;
    *(float*)(pThis + 0xC4) = fValue * -15.0f + 15.0f;
    (*(void (**)(char*))(*(int*)(pThis + 0xE38) + 8))(pThis + 0xE38);
    *(char*)(pThis + 0xE74) = 0;
}

extern char* HUD_GetTrackedVehicle_823E87D0();                       // HUD_cElement.cpp
extern const float Glob_82BAE748;                                    // retail 82BAE748

// retail 823E7E10 (PROVISIONAL name): refreshes the revs/fuel-style fill value at +0x170 from the tracked vehicle and sets the colour at +0xF0
void HUD_cVehicle_RefreshFill_823E7E10(char* pThis)
{
    char* pVehicle = HUD_GetTrackedVehicle_823E87D0();
    if (pVehicle != 0)
    {
        float fDiv = *(float*)(pVehicle + 0x198) * *(float*)(pVehicle + 0x194);
        float fFill;
        if (fDiv == 0.0f)
            fFill = Glob_82BAE748;
        else
            fFill = *(float*)(pVehicle + 400) / fDiv;
        *(float*)(pThis + 0x170) = fFill;
    }
    *(unsigned*)(pThis + 0xF0) = 0x3DD0B0F2;
    *(float*)(pThis + 0xF4) = *(float*)(pThis + 0x170) * 0.87060004f + 0.1019f;
    *(char*)(pThis + 0xEC) = 1;
    *(unsigned*)(pThis + 0xF8) = 0x3F800000;
    *(unsigned*)(pThis + 0xFC) = 0;
    *(unsigned*)(pThis + 0x100) = 0;
}

extern void sub_824065A8(char* pTarget, char* pOwner, float (*pGetter)(char*), void (*pUpdate)(), void (*pEnd)(), float f1, float f2, float f3); // retail 824065A8 (fade timer start; the 5th int argument is the end callback here)

// retail 823E6F60 (PROVISIONAL name): fade value getter
float HUDTimerGetter_823E6F60(char* pThis)
{
    return *(float*)(pThis + 0xE30);
}

// retail 823E68F8 (PROVISIONAL name): shows or hides the vehicle HUD element depending on the tracked vehicle and the HUD manager overlay flags
void HUD_cVehicle_UpdateVisibility_823E68F8(char* pThis)
{
    bool bNoOverlay;
    if (HUD_GetTrackedVehicle_823E87D0() == 0)
        bNoOverlay = false;
    else
        bNoOverlay = ((char*)HUD_cManager_GetInstance())[0x15] == 0;
    if (bNoOverlay && *(char*)(pThis + 0x10D0) == 0 && ((char*)HUD_cManager_GetInstance())[0x14] == 0)
    {
        char* pMgr = (char*)HUD_cManager_GetInstance();
        pMgr[0x14] = 1;
        (*(void (**)(char*))(*(int*)pMgr + 4))(pMgr);
        *(char*)(pThis + 0x10D0) = 1;
    }
    if (*(char*)(pThis + 0x10D0) != 0)
    {
        if (HUD_GetTrackedVehicle_823E87D0() == 0)
            bNoOverlay = false;
        else
            bNoOverlay = ((char*)HUD_cManager_GetInstance())[0x15] == 0;
        if (bNoOverlay && ((char*)HUD_cManager_GetInstance())[0x14] != 0)
        {
            *(char*)(pThis + 0xC) = 1;
            sub_824065A8(pThis + 0xDF8, pThis, HUDTimerGetter_823E6F60, (void (*)())(unsigned)HUDTimerCallback_823E6DD0, (void (*)())(unsigned)HUD_cVehicle_StartFade_823E6F68, 1.0f, 2.0f, g_f820722DC);
        }
        else
        {
            sub_824065A8(pThis + 0xDF8, pThis, HUDTimerGetter_823E6F60, (void (*)())(unsigned)HUDTimerCallback_823E6E98, (void (*)())(unsigned)HUD_cVehicle_Reset_823E6FE8, g_f820722DC, 2.0f, g_f820722DC);
        }
    }
}

// ---- scalar deleting destructors of the vehicle HUD sub-element classes (retail 823E73D8 / 823E7968 / 823E7D98) ----
// Evidence: docs/BLOCKED.md HUD_cVehicle dtor chain; same shape as HUD_cEnforcerRating_DeletingDtor_823EF050.
struct sHUDElementBase;
extern void DtorBodyVT7BD8(unsigned* p);                            // retail 82404800
extern void HUDElementBase_Term_823D6078(sHUDElementBase* pThis);   // retail 823D6078
extern void sub_821FF1D0(void* pVector);                            // retail 821FF1D0 (vector dtor)
extern int LinearHelper_823D57E0(int);                              // retail 823D57E0
extern char Vtbl_820A7B4C[];                                        // retail 820A7B4C (HUD element base vtable)
extern char Vtbl_820A7C1C[];                                        // retail 820A7C1C
extern char Vtbl_820A7BC8[];                                        // retail 820A7BC8

// PROVISIONAL name
char* HUD_cVehicle_DeletingDtor_823E73D8(char* pThis, unsigned nFlags)
{
    char* pSub = pThis + 0x370;
    *(char**)pSub = Vtbl_820A7C1C;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x20));
    DtorBodyVT7BD8((unsigned*)(pSub + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    LinearHelper_823D57E0((int)(pThis + 0x2C4));
    *(char**)(pThis + 0x178) = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x178 + 0x18);
    *(char**)(pThis + 0x2C) = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x2C + 0x18);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// PROVISIONAL name
char* HUD_cVehicle_DeletingDtor_823E7968(char* pThis, unsigned nFlags)
{
    char* pSub = pThis + 0x420;
    *(char**)pSub = Vtbl_820A7C1C;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x20));
    DtorBodyVT7BD8((unsigned*)(pSub + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    LinearHelper_823D57E0((int)(pThis + 0x370));
    LinearHelper_823D57E0((int)(pThis + 0x2C4));
    *(char**)(pThis + 0x178) = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x178 + 0x18);
    *(char**)(pThis + 0x2C) = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x2C + 0x18);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// PROVISIONAL name
char* HUD_cVehicle_DeletingDtor_823E7D98(char* pThis, unsigned nFlags)
{
    char* pSub = pThis + 0x150;
    *(char**)pSub = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// ---- retail 823E7A18 / 823E8148 ----
extern const wchar_t* sub_82381F28(int nStringId);                       // cLocalisedString::GetString
extern void* sub_82382308(void* pOut, const wchar_t* pFormat, ...); // cString::Format (variadic, returns the buffer)
extern void sub_8213C1C0(char* pDst, void* pSrc, int nPos, int nLen);    // basic_string::assign
extern void sub_82380BC0(void* pBlock, void* pData, int nFlag);          // cMemoryBlock::cMemoryBlock(void*)
extern void sub_82380C78(void* pBlock);                                  // cMemoryBlock::Deallocate

// retail 823E7A18 (PROVISIONAL name): speed-style segmented gauge. Enables up to four coloured segments (stride 0x18 from +0x118)
// from fValue / vehicle max, then sets the "%d" text at +0x354.
void HUD_cVehicle_UpdateSegments_823E7A18(char* pThis, float fValue)
{
    char* pVehicle = HUD_GetTrackedVehicle_823E87D0();
    float fMax = pVehicle ? *(float*)(*(char**)(pVehicle + 0x11E0) + 0x8C) : 1.0f;
    float fRatio = fValue / fMax;

    static const unsigned aCount[4] = { 3, 1, 1, 1 };
    float aColour[12] = {
        0.06f, 0.8f, 0.04f,
        0.98f, 0.98f, 0.05f,
        0.99f, 0.68f, 0.0f,
        0.91f, 0.04f, 0.0f
    };

    unsigned nFirst = 1;
    for (unsigned i = 0; i < 4; ++i)
    {
        unsigned nStart = nFirst;
        nFirst += aCount[i];
        float fLo = ((float)nStart - 0.5f) * 0.1254902f;
        float fHi = ((float)(nFirst - 1) + 0.5f) * 0.1254902f;
        char* pSeg = pThis + 0x2C + i * 0x18;
        if (fRatio < fLo)
        {
            *(char*)(pThis + 0x118 + i * 0x18) = 0;
        }
        else
        {
            if (fLo < 0.0f)
                fLo = 0.0f;
            if (fRatio < fHi)
                fHi = fRatio;
            *(float*)(pSeg + 0xF0) = fLo;
            *(char*)(pSeg + 0xEC) = 1;
            if (fLo < 0.001f)
                *(float*)(pSeg + 0xF0) = 0.001f;
            *(float*)(pSeg + 0xF4) = fHi;
            *(float*)(pSeg + 0xF8) = aColour[i * 3];
            *(float*)(pSeg + 0xFC) = aColour[i * 3 + 1];
            *(float*)(pSeg + 0x100) = aColour[i * 3 + 2];
        }
    }

    int nShown = (int)fValue;
    char aStr[0x20];
    sub_82382308(aStr, sub_82381F28(0xA9), nShown);
    sub_8213C1C0(pThis + 0x354, aStr, 0, -1);
    if (*(unsigned*)(aStr + 0x18) >= 8 && *(void**)(aStr + 4) != 0)
    {
        char aBlock[0x10];
        sub_82380BC0(aBlock, *(void**)(aStr + 4), 0);
        sub_82380C78(aBlock);
    }
}

extern void HUD_cElement_SetBand_823D2538(char* pThis, int n, float fLo, float fHi, const float* pVec);   // HUD_cElement.cpp
extern char HUD_GetVehicleSubLevel_823E8960();
extern bool HUD_GetVehicleSubFlag_823E89D0();
extern void* HUD_cGlobalConfig_GetInstance();

// retail 823E8148 (PROVISIONAL name): picks a gauge colour band from the vehicle sub-object level/flag and applies it to the element at +0x3C
void HUD_cVehicle_UpdateSubBand_823E8148(char* pThis)
{
    if (HUD_GetVehicleSubLevel_823E8960() == 0)
    {
        *(char*)(pThis + 0x48) = 0;
        return;
    }
    *(char*)(pThis + 0x48) = 1;
    float fCentre = 0.0784313753247261f;
    if (HUD_GetVehicleSubFlag_823E89D0())
    {
        fCentre = 0.3137255012989044f;
    }
    else
    {
        switch (HUD_GetVehicleSubLevel_823E8960())
        {
        case 2: fCentre = 0.3921568691730499f; break;
        case 3: fCentre = 0.1568627506494522f; break;
        case 4: fCentre = 0.4705882668495178f; break;
        case 5: fCentre = 0.2352941334247589f; break;
        case 6: fCentre = 0.5490196347236633f; break;
        }
    }
    HUD_cGlobalConfig_GetInstance();
    float aVec[3] = { 0.21960784494876862f, 0.21960784494876862f, 0.6078431606292725f };
    HUD_cElement_SetBand_823D2538(pThis + 0x3C, 0, fCentre - 0.03921568766236305f, fCentre + 0.03921568766236305f, aVec);
}

// ---- retail 823E5C88 / 823E6CD0 / 823E6D38 / 823E6DA8 (PROVISIONAL names): vehicle HUD gauge timer at +0x1010 ----
// Evidence: 823E5C88 getter is referenced by the HUD_cVehicle element init 823E5C90; 823E6A50 passes 823E5C88/823E6AB8/823E6CD0/823E6D38 to HUDTimerInit_824065A8.
extern void sub_823E6AB8(char* pThis, float fValue); // retail 823E6AB8 (todo)

float HUDTimerGetter_823E5C88(char* pThis)
{
    return *(float*)(pThis + 0x1008);
}

// retail 823E6DA8: timer callback, writes fValue * 0.5 + 0.5 to six slots (stride 0x164 from +0xF8)
void HUDTimerCallback_823E6DA8(char* pThis, float fValue)
{
    float fNew = fValue * 0.5f + 0.5f;
    *(float*)(pThis + 0xF8) = fNew;
    *(float*)(pThis + 0x25C) = fNew;
    *(float*)(pThis + 0x3C0) = fNew;
    *(float*)(pThis + 0x524) = fNew;
    *(float*)(pThis + 0x688) = fNew;
    *(float*)(pThis + 0x7EC) = fNew;
}

// retail 823E6CD0: applies 1.0 through 823E6AB8 and starts the 0.5s timer at +0x1010 unless the flag at +0x1014 is set
void HUD_cVehicle_StartGaugeTimer_823E6CD0(char* pThis)
{
    sub_823E6AB8(pThis, 1.0f);
    if (*(char*)(pThis + 0x1014) == 0)
        HUDTimerInit_82406730(pThis + 0x1010, (unsigned)pThis, (void (*)())(unsigned)HUDTimerCallback_823E6DA8, 0, 0.5f);
}

// retail 823E6D38: applies 0.0 through 823E6AB8, calls timer slot 2 on +0x1010 and resets the six gauge slots to 1.0
void HUD_cVehicle_StopGaugeTimer_823E6D38(char* pThis)
{
    sub_823E6AB8(pThis, 0.0f);
    (*(void (**)(char*))(*(int*)(pThis + 0x1010) + 8))(pThis + 0x1010);
    *(float*)(pThis + 0xF8) = 1.0f;
    *(float*)(pThis + 0x25C) = 1.0f;
    *(float*)(pThis + 0x3C0) = 1.0f;
    *(float*)(pThis + 0x524) = 1.0f;
    *(float*)(pThis + 0x688) = 1.0f;
    *(float*)(pThis + 0x7EC) = 1.0f;
}

// retail 823E6AB8 - PROVISIONAL name: blends the two bar colours by fValue (0..1) and writes them to the
// alternating element colours (stride 0x164 from +0x1D8).
void HUD_cVehicle_SetBarColours_823E6AB8(char* pThis, float fValue)
{
    *(float*)(pThis + 0x1008) = fValue;
    HUD_cGlobalConfig_GetInstance();
    XMVECTOR vHighA = XMVectorSet(0.21960784f, 0.21960784f, 0.60784316f, 0.0f);
    XMVECTOR vHighB = XMVectorSet(0.70980394f, 0.16078432f, 0.16078432f, 0.0f);
    HUD_cGlobalConfig_GetInstance();
    XMVECTOR vLowA = XMVectorSet(0.43137255f, 0.72941178f, 1.0f, 0.0f);
    XMVECTOR vLowB = XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
    float fRest = 1.0f - fValue;
    XMVECTOR vFirst = vHighA * XMVectorReplicate(fRest) + vHighB * XMVectorReplicate(fValue);
    XMVECTOR vSecond = vLowA * XMVectorReplicate(fRest) + vLowB * XMVectorReplicate(fValue);
    XMFLOAT3* pFirst = (XMFLOAT3*)(pThis + 0x1D8);
    XMFLOAT3* pSecond = (XMFLOAT3*)(pThis + 0x4A0);
    XMStoreFloat3(pFirst, vFirst);
    XMStoreFloat3((XMFLOAT3*)(pThis + 0x33C), vFirst);
    XMStoreFloat3(pSecond, vSecond);
    XMStoreFloat3((XMFLOAT3*)(pThis + 0x604), vSecond);
    XMStoreFloat3((XMFLOAT3*)(pThis + 0x768), vFirst);
    XMStoreFloat3((XMFLOAT3*)(pThis + 0x8CC), vSecond);
}
