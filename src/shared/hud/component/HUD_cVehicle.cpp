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
