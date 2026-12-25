// z:\rtw\depts\prog\libraries\shared\hud\component\hud_cequipment.cpp
// HUD equipment element. The class is not modeled yet; members are touched through raw offsets.
struct HUD_cManagerObj;
HUD_cManagerObj* HUD_cManager_GetInstance(); // HUD_cManager.cpp

extern float g_f820722DC;   // retail 820722DC (0.0f)
extern float g_f82070D7C;   // retail 82070D7C
extern float g_f82C4335C;   // retail 82C4335C
extern void HUDTimerInit_824060A8(char* pThis, unsigned pOwner, int, int); // HUD_cTimer.cpp

typedef void (*tVSlot)(void*);

// retail 823E35D0 (PROVISIONAL name, caller 823E29C0): resets the equipment HUD element's animation state and hides the HUD manager overlay.
void HUD_cEquipment_Reset_823E35D0(char* pThis)
{
    *(float*)(pThis + 0x94C) = g_f820722DC;
    float fOne = g_f82070D7C;
    float fOld1B0 = *(float*)(pThis + 0x1B0);
    float fVal = g_f82C4335C;
    *(float*)(pThis + 0x124) = fVal;
    *(float*)(pThis + 0x170) = fVal;
    *(float*)(pThis + 0x1AC) = fOne;
    *(float*)(pThis + 0x1B0) = fOld1B0;
    if (*(unsigned char*)(pThis + 0x948) != 0)
    {
        char* pMgr = (char*)HUD_cManager_GetInstance();
        pMgr[0x14] = 0;
        (*(tVSlot**)pMgr)[1](pMgr);
        *(unsigned char*)(pThis + 0x948) = 0;
    }
    void* pSub = pThis + 0x778;
    (*(tVSlot**)pSub)[2](pSub);
    *(unsigned char*)(pThis + 0x7B4) = 0;
    *(unsigned char*)(pThis + 0xC) = 0;
}

// retail 823E3688 (PROVISIONAL name): timer completion callback; resets the sub-object at +0x778 and clears the active flag
void HUDTimerCallback_823E3688(char* pThis)
{
    char* pSub = pThis + 0x778;
    (*(void (**)(char*))(*(char**)pSub + 8))(pSub);
    pThis[0x7B4] = 0;
}

extern char* g_pUnknown82DE3F3C_Hud;   // retail 82DE3F3C (game object with the player list entry at +0x124)
extern void* g_pClass_8306BC78;        // retail 8306BC78 (cWeapon class descriptor)
extern void HUDEquipmentClip_Update(char* pThis, float fClip);          // retail 823E4170 (HUD_cElement.cpp)
extern void HUDTimerInit_82406448(char* pThis, unsigned pOwner, void (*pFunc)());
extern float g_f820722CC[]; // retail 820722CC float pool
void HUDTimerCallback_823E4380(char* pThis, float f); // defined below

// retail 823E42D8 (PROVISIONAL name): ref-counted start of the 0.5s timer at +0xA20 (count at +0xA18)
void HUD_cEquipment_StartTimer_823E42D8(char* pThis)
{
    if (*(int*)(pThis + 0xA18) == 0)
        HUDTimerInit_82406448(pThis + 0xA20, (unsigned)pThis, (void (*)())(unsigned)HUDTimerCallback_823E4380);
    *(int*)(pThis + 0xA18) = *(int*)(pThis + 0xA18) + 1;
}

// retail 823E4338 (PROVISIONAL name): ref-counted timer expiry: when the count at +0xA18 reaches 0, zero the four element values and fire the timer sub-object slot 2
void HUDTimerCallback_823E4338(char* pThis)
{
    if (--*(int*)(pThis + 0xA18) != 0)
        return;
    float fZero = g_f820722CC[0];
    *(float*)(pThis + 0x304) = fZero;
    *(float*)(pThis + 0x6D4) = fZero;
    *(float*)(pThis + 0x780) = fZero;
    *(float*)(pThis + 0x8D0) = fZero;
    char* pSub = pThis + 0xA20;
    (*(void (**)(char*))(*(char**)pSub + 8))(pSub);
}
// retail 823E4380 (PROVISIONAL name): sets the four element values from the timer
void HUDTimerCallback_823E4380(char* pThis, float f)
{
    *(float*)(pThis + 0x304) = f;
    *(float*)(pThis + 0x6D4) = f;
    *(float*)(pThis + 0x780) = f;
    *(float*)(pThis + 0x8D0) = f;
}

// retail 823E4F90 (PROVISIONAL name): the local player's current weapon (player entry +0x1880) when it is a cWeapon, else null
char* HUD_cEquipment_GetCurrentWeapon_823E4F90()
{
    if (g_pUnknown82DE3F3C_Hud == 0)
        return 0;
    char* pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
    if (pEntry == 0 || pEntry == (char*)0x20)
        return 0;
    char* pWeapon = *(char**)(pEntry + 0x1880);
    if (pWeapon == 0)
        return 0;
    char* pSub = pWeapon + 0x34;
    if (((char (*)(char*, void*))(*(char***)pSub)[1])(pSub, g_pClass_8306BC78) == 0)
        return 0;
    return pWeapon;
}

// retail 823E4110 (PROVISIONAL name): pushes the current weapon's clip count (+0x520) into the clip display
void HUD_cEquipment_UpdateClip_823E4110(char* pThis)
{
    char* pWeapon = HUD_cEquipment_GetCurrentWeapon_823E4F90();
    float fClip;
    if (pWeapon == 0)
        fClip = 0.0f;
    else
        fClip = (float)*(unsigned*)(pWeapon + 0x520);
    HUDEquipmentClip_Update(pThis, fClip);
}

// retail 823E5510 (PROVISIONAL name): the current weapon's +0x520 count as a float, 0 without a weapon
float HUD_cEquipment_GetClipCount_823E5510()
{
    char* pWeapon = HUD_cEquipment_GetCurrentWeapon_823E4F90();
    if (pWeapon == 0)
        return 0.0f;
    return (float)*(unsigned*)(pWeapon + 0x520);
}

extern int HUDWeaponNameToIndex(const wchar_t* pName);   // retail 823E5100 (HUD_cElement.cpp)

// retail 823E4F28 (PROVISIONAL name): HUD weapon index of the current weapon's name (std::wstring at +0x210 of its +0x98 prototype); 0x10 when unknown
int HUD_cEquipment_GetWeaponIndex_823E4F28()
{
    char* pWeapon = HUD_cEquipment_GetCurrentWeapon_823E4F90();
    if (pWeapon != 0)
    {
        char* pProto = *(char**)(pWeapon + 0x98);
        const wchar_t* pName;
        if (*(unsigned*)(pProto + 0x224) < 8)
            pName = (const wchar_t*)(pProto + 0x210);
        else
            pName = *(const wchar_t**)(pProto + 0x210);
        if (pName != 0)
            return HUDWeaponNameToIndex(pName);
    }
    return 0x10;
}

// retail 823E5568 (PROVISIONAL name): the current weapon's +0x524 count as a float, 0 without a weapon
float HUD_cEquipment_GetAmmoCount_823E5568()
{
    char* pWeapon = HUD_cEquipment_GetCurrentWeapon_823E4F90();
    if (pWeapon == 0)
        return 0.0f;
    return (float)*(unsigned*)(pWeapon + 0x524);
}

extern void* g_pClass_8306BC4C;        // retail 8306BC4C (secondary-equipment class descriptor)

// retail 823E57C8 (PROVISIONAL name): the local player's secondary equipment (player entry +0x1884) when its class matches, else null
char* HUD_cEquipment_GetSecondary_823E57C8()
{
    if (g_pUnknown82DE3F3C_Hud == 0)
        return 0;
    char* pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
    if (pEntry == 0 || pEntry == (char*)0x20)
        return 0;
    char* pItem = *(char**)(pEntry + 0x1884);
    if (pItem == 0)
        return 0;
    char* pSub = pItem + 0x34;
    if (((char (*)(char*, void*))(*(char***)pSub)[1])(pSub, g_pClass_8306BC4C) == 0)
        return 0;
    return pItem;
}

// retail 823E5770 (PROVISIONAL name): true when the secondary equipment exists and its vtable slot 0x458/4 answers non-zero
unsigned char HUD_cEquipment_SecondaryReady_823E5770()
{
    char* pItem = HUD_cEquipment_GetSecondary_823E57C8();
    if (pItem == 0)
        return 0;
    long long nRet = (*(long long (**)(char*))(*(char**)pItem + 0x458))(pItem);
    return (unsigned char)(-(nRet != 0) & 1);
}

// retail 823E55C0 (PROVISIONAL name): true when the current weapon's clip is below 25% of its capacity (+0x240 of the prototype) and the player flag (+0x232E bit 4) is clear
bool HUD_cEquipment_IsClipLow_823E55C0()
{
    unsigned char bFlag;
    char* pEntry = 0;
    if (g_pUnknown82DE3F3C_Hud == 0 || (pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124)) == 0 || pEntry == (char*)0x20)
        bFlag = 0;
    else
        bFlag = (*(unsigned char*)(pEntry + 0x232E) >> 4) & 1;
    if (bFlag == 0)
    {
        char* pWeapon = HUD_cEquipment_GetCurrentWeapon_823E4F90();
        if (pWeapon != 0)
        {
            unsigned nMax = *(unsigned*)(*(char**)(pWeapon + 0x98) + 0x240);
            if (nMax != 0 && (float)((double)HUD_cEquipment_GetClipCount_823E5510() / (double)nMax) * 100.0 < 25.0)
                return true;
        }
    }
    return false;
}

// retail 823E5698 (PROVISIONAL name): twin of 823E55C0 for the reserve ammo (count +0x524, capacity +0x244)
bool HUD_cEquipment_IsAmmoLow_823E5698()
{
    unsigned char bFlag;
    char* pEntry = 0;
    if (g_pUnknown82DE3F3C_Hud == 0 || (pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124)) == 0 || pEntry == (char*)0x20)
        bFlag = 0;
    else
        bFlag = (*(unsigned char*)(pEntry + 0x232E) >> 4) & 1;
    if (bFlag == 0)
    {
        char* pWeapon = HUD_cEquipment_GetCurrentWeapon_823E4F90();
        if (pWeapon != 0)
        {
            unsigned nMax = *(unsigned*)(*(char**)(pWeapon + 0x98) + 0x244);
            if (nMax != 0 && (float)((double)HUD_cEquipment_GetAmmoCount_823E5568() / (double)nMax) * 100.0 < 25.0)
                return true;
        }
    }
    return false;
}

// retail 823E4480 (PROVISIONAL name): timer callback, fValue is the pulse value fed by the timer
void HUDTimerCallback_823E4480(char* pThis, float fValue)
{
    if (*(int*)(pThis + 0xA18) != 0)
        return;
    if (HUD_cEquipment_IsClipLow_823E55C0())
        *(float*)(pThis + 0x780) = fValue;
    else
        *(float*)(pThis + 0x780) = 1.0f;
    if (HUD_cEquipment_IsAmmoLow_823E5698())
        *(float*)(pThis + 0x304) = fValue;
    else
        *(float*)(pThis + 0x304) = 1.0f;
    if (HUD_cEquipment_IsClipLow_823E55C0() || HUD_cEquipment_IsAmmoLow_823E5698())
        *(float*)(pThis + 0x6D4) = fValue;
    else
        *(float*)(pThis + 0x6D4) = 1.0f;
}

// retail 823E4398 (PROVISIONAL name): starts/stops the low-ammo pulse timer at +0xA50
void HUD_cEquipment_UpdateLowAmmoPulse_823E4398(char* pThis)
{
    if (HUD_cEquipment_GetWeaponIndex_823E4F28() == 0x10)
        return;
    bool bLow = HUD_cEquipment_IsClipLow_823E55C0() || HUD_cEquipment_IsAmmoLow_823E5698();
    if (bLow)
    {
        if (*(char*)(pThis + 0xA54) == 0)
            HUDTimerInit_82406448(pThis + 0xA50, (unsigned)pThis, (void (*)())(unsigned)HUDTimerCallback_823E4480);
    }
    else
    {
        if (*(int*)(pThis + 0xA18) == 0)
        {
            *(float*)(pThis + 0x304) = 1.0f;
            *(float*)(pThis + 0x6D4) = 1.0f;
            *(float*)(pThis + 0x780) = 1.0f;
            *(float*)(pThis + 0x8D0) = 1.0f;
        }
        (*(void (**)(char*))(*(int*)(pThis + 0xA50) + 8))(pThis + 0xA50);
    }
}

extern const wchar_t* sub_82381F28(int nStringId);            // retail 82381F28 (localised string lookup)
extern void* sub_8213BF98(void* pStr, const wchar_t* pSrc);   // retail 8213BF98 (string ctor from literal)
extern const wchar_t g_sz82065E90[];                          // retail 82065E90 (empty string)

// retail 823E4DD0 (PROVISIONAL name): returns the localised name of the current weapon type via sret
void* HUD_cEquipment_GetWeaponTypeName_823E4DD0(void* pOut)
{
    const wchar_t* pName;
    switch (HUD_cEquipment_GetWeaponIndex_823E4F28())
    {
    case 0:  pName = sub_82381F28(0x9C); break;
    case 1:  pName = sub_82381F28(0x9D); break;
    case 2:  pName = sub_82381F28(0x9E); break;
    case 3:
    case 0xE: pName = sub_82381F28(0x9F); break;
    case 4:
    case 0xC: pName = sub_82381F28(0xA0); break;
    case 5:  pName = sub_82381F28(0xA1); break;
    case 6:  pName = sub_82381F28(0xA2); break;
    case 7:  pName = sub_82381F28(0xA3); break;
    case 8:  pName = sub_82381F28(0xA4); break;
    case 9:
    case 0xB:
    case 0xD: pName = sub_82381F28(0xA5); break;
    case 10:
    case 0xF: pName = sub_82381F28(0xA6); break;
    default: pName = g_sz82065E90; break;
    }
    sub_8213BF98(pOut, pName);
    return pOut;
}

// ---- scalar deleting destructor (retail 823E4700) ----
// Evidence: docs/BLOCKED.md "HUD_cEquipment dtor"; same shape as HUD_cEnforcerRating_DeletingDtor_823EF050.
extern int LinearHelper_823D57E0(int);                              // retail 823D57E0
extern void sub_821FF1D0(void* pVector);                            // retail 821FF1D0 (vector dtor)
extern char Vtbl_820A7B4C[];                                        // retail 820A7B4C (HUD element base vtable)

// PROVISIONAL name
char* HUD_cEquipment_DeletingDtor_823E4700(char* pThis, unsigned nFlags)
{
    LinearHelper_823D57E0((int)(pThis + 0x190));
    *(char**)(pThis + 0x2C) = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x2C + 0x18);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 823E3550 (PROVISIONAL name): starts the equipment HUD element's animation: 1.0 at +0x94C, zero at +0x124/+0x170/+0x1AC, then arms the 0.3s timer at +0x778.
void HUD_cEquipment_Start_823E3550(char* pThis)
{
    float fOne = g_f820722CC[0];
    float fZero = g_f820722DC;
    long long nOld = *(long long*)(pThis + 0x1AC);
    *(float*)(pThis + 0x94C) = fOne;
    *(float*)(pThis + 0x124) = fZero;
    *(float*)(pThis + 0x170) = fZero;
    *(float*)(pThis + 0x1AC) = fZero;
    // ORIGINAL BUG: the 64-bit load of +0x1AC/+0x1B0 reads the high word as the "old" value, but the low word (+0x1B0) is stored back, so +0x1B0 is effectively unchanged
    *(int*)(pThis + 0x1B0) = (int)nOld;
    HUDTimerInit_824060A8(pThis + 0x778, (unsigned)pThis, 0, 0);
    *(unsigned char*)(pThis + 0x7B4) = 1;
}
