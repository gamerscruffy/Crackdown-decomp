// z:\rtw\depts\prog\libraries\shared\hud\Component/HUD_cTargeting.cpp (part; PROVISIONAL layout)
// Owner evidence: the allocation-assert path string "...hud\Component/HUD_cTargeting.cpp" used by retail 823F1E08.
#include <string>

extern float g_f820722CC;                                  // retail 820722CC
extern float g_f820722DC;                                  // retail 820722DC
extern void* Vtbl_820A786C[];                              // retail 820A786C (HUD_cTargeting vtable)
extern void* Vtbl_820A7890[];                              // retail 820A7890 (child holder vtable)
extern void* Vtbl_820A7768[];
extern void* Vtbl_820A77C0[];
extern void* Vtbl_820A7818[];
extern char Glob_820A6B20[];                               // retail 820A6B20, source path used for the allocations
extern void* HUD_SingletonInstance_823E8D28();
extern void* sub_823F21F8(void* pMem, void* pHud);        // retail 823F21F8 (reticule object ctor, 0x10C0 bytes)
extern void sub_823F30E0(void* pMem, void* pHud);         // retail 823F30E0 (health bar base ctor, 0x1850 bytes)
extern void sub_823F4128(void* pMem, float fValue);       // retail 823F4128
extern void sub_823F3E68(void* pMem, float fValue);       // retail 823F3E68
extern void sub_823D0550(char* pThis, std::wstring* pName, int nA, int nB); // retail 823D0550 (set image file)
extern void sub_82400520(char* pObj, void* pBuffer);      // retail 82400520
extern void* sub_82381650(int nSize, int nTag, const char* pFile, int nLine);

// Replaces the object held by a child holder (the old one is released through virtual slot 0 with flag 1).
static void ReplaceHolder(char* pHolder, void* pNew)
{
    void* pOld = *(void**)(pHolder + 4);
    if (pOld)
    {
        typedef void (*tDelete)(void*, int);
        (*(tDelete*)(*(char**)pOld))(pOld, 1);
        *(void**)(pHolder + 4) = 0;
    }
    *(void**)(pHolder + 4) = pNew;
}

// retail 823F1E08 (PROVISIONAL name): constructs the targeting HUD element and its four child objects.
char* HUD_cTargeting_Construct_823F1E08(char* pThis)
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
    *(void***)pThis = Vtbl_820A786C;
    static const int aHolders[5] = { 0x28, 0x30, 0x38, 0x40, 0x48 };
    for (int i = 0; i < 5; i++)
    {
        *(void***)(pThis + aHolders[i]) = Vtbl_820A7890;
        *(int*)(pThis + aHolders[i] + 4) = 0;
    }

    void* pReticule = sub_82381650(0x10C0, 0x33, Glob_820A6B20, 0x34);
    if (pReticule)
        pReticule = sub_823F21F8(pReticule, HUD_SingletonInstance_823E8D28());
    ReplaceHolder(pThis + 0x28, pReticule);

    char* pBar = (char*)sub_82381650(0x1850, 0x33, Glob_820A6B20, 0x35);
    if (pBar)
    {
        sub_823F30E0(pBar, HUD_SingletonInstance_823E8D28());
        *(void***)pBar = Vtbl_820A7768;
        sub_823F4128(pBar, fZero);
    }
    ReplaceHolder(pThis + 0x30, pBar);

    ReplaceHolder(pThis + 0x48, 0);

    char* pBar2 = (char*)sub_82381650(0x1850, 0x33, Glob_820A6B20, 0x37);
    if (pBar2)
    {
        sub_823F30E0(pBar2, HUD_SingletonInstance_823E8D28());
        pBar2[0xA0C] = 0;
        pBar2[0x8FC] = 0;
        *(void***)pBar2 = Vtbl_820A77C0;
        sub_823F3E68(pBar2, fZero);
    }
    ReplaceHolder(pThis + 0x38, pBar2);

    char* pBar3 = (char*)sub_82381650(0x1850, 0x33, Glob_820A6B20, 0x38);
    if (pBar3)
    {
        sub_823F30E0(pBar3, HUD_SingletonInstance_823E8D28());
        *(void***)pBar3 = Vtbl_820A7818;
        {
            std::wstring sImage(L"Health\\AgentHealth.png");
            sub_823D0550(pBar3 + 0x8F0, &sImage, 0, 0);
        }
        sub_823F4128(pBar3, fZero);
    }
    ReplaceHolder(pThis + 0x40, pBar3);

    void* pChild;
    pChild = *(void**)(pThis + 0x2C); sub_82400520(pVec, &pChild);
    pChild = *(void**)(pThis + 0x34); sub_82400520(pVec, &pChild);
    pChild = *(void**)(pThis + 0x3C); sub_82400520(pVec, &pChild);
    pChild = *(void**)(pThis + 0x44); sub_82400520(pVec, &pChild);
    return pThis;
}

// ---- HUD_cTargeting health-bar element virtuals (vtables 820A7768 / 820A77C0 / 820A7818; owner object at +0x28 of the element; PROVISIONAL names Slot<N>_<ADDR>) ----
// retail 823F3F68: vtable slot 10 - non-zero test of the int at owner+0x38
bool HUD_cTargeting_Slot10_823F3F68(char* pThis)
{
    return *(int*)(*(char**)(pThis + 0x28) + 0x38) != 0;
}

// retail 823F3F80: vtable slot 10 - non-zero test of the int at owner+0xA8
bool HUD_cTargeting_Slot10_823F3F80(char* pThis)
{
    return *(int*)(*(char**)(pThis + 0x28) + 0xA8) != 0;
}

// retail 823F3F98: vtable slot 10 - non-zero test of the int at owner+0xB0
bool HUD_cTargeting_Slot10_823F3F98(char* pThis)
{
    return *(int*)(*(char**)(pThis + 0x28) + 0xB0) != 0;
}

// retail 823F3FB0: vtable slot 11 - copies 12 bytes at owner+0xD8 into the hidden return buffer (r3; `this` is r4)
void HUD_cTargeting_Slot11_823F3FB0(int* pOut, char* pThis)
{
    const int* pSrc = (const int*)(*(char**)(pThis + 0x28) + 0xD8);
    int a = pSrc[0];
    int b = pSrc[1];
    int c = pSrc[2];
    pOut[0] = a;
    pOut[1] = b;
    pOut[2] = c;
}

// retail 823F3FD8: vtable slot 11 - copies 12 bytes at owner+0xE4 into the hidden return buffer (r3; `this` is r4)
void HUD_cTargeting_Slot11_823F3FD8(int* pOut, char* pThis)
{
    const int* pSrc = (const int*)(*(char**)(pThis + 0x28) + 0xE4);
    int a = pSrc[0];
    int b = pSrc[1];
    int c = pSrc[2];
    pOut[0] = a;
    pOut[1] = b;
    pOut[2] = c;
}

// retail 823F4000: vtable slot 11 - copies 12 bytes at owner+0xF0 into the hidden return buffer (r3; `this` is r4)
void HUD_cTargeting_Slot11_823F4000(int* pOut, char* pThis)
{
    const int* pSrc = (const int*)(*(char**)(pThis + 0x28) + 0xF0);
    int a = pSrc[0];
    int b = pSrc[1];
    int c = pSrc[2];
    pOut[0] = a;
    pOut[1] = b;
    pOut[2] = c;
}

// retail 823F4028: vtable slot 13 - float at owner+0x100
float HUD_cTargeting_Slot13_823F4028(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x100);
}

// retail 823F4038: vtable slot 13 - float at owner+0x114
float HUD_cTargeting_Slot13_823F4038(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x114);
}

// retail 823F4048: vtable slot 13 - float at owner+0x128
float HUD_cTargeting_Slot13_823F4048(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x128);
}

// retail 823F4058: vtable slot 14 - float at owner+0x104
float HUD_cTargeting_Slot14_823F4058(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x104);
}

// retail 823F4068: vtable slot 14 - float at owner+0x118
float HUD_cTargeting_Slot14_823F4068(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x118);
}

// retail 823F4078: vtable slot 14 - float at owner+0x12C
float HUD_cTargeting_Slot14_823F4078(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x12C);
}

// retail 823F4088: vtable slot 15 - float at owner+0x10C
float HUD_cTargeting_Slot15_823F4088(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x10C);
}

// retail 823F4098: vtable slot 15 - float at owner+0x120
float HUD_cTargeting_Slot15_823F4098(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x120);
}

// retail 823F40A8: vtable slot 15 - float at owner+0x134
float HUD_cTargeting_Slot15_823F40A8(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x134);
}

// retail 823F40B8: vtable slot 16 - float at owner+0x110
float HUD_cTargeting_Slot16_823F40B8(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x110);
}

// retail 823F40C8: vtable slot 16 - float at owner+0x124
float HUD_cTargeting_Slot16_823F40C8(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x124);
}

// retail 823F40D8: vtable slot 16 - float at owner+0x138
float HUD_cTargeting_Slot16_823F40D8(char* pThis)
{
    return *(float*)(*(char**)(pThis + 0x28) + 0x138);
}

// retail 823F40E8: vtable slot 12 - byte at owner+0x108
unsigned char HUD_cTargeting_Slot12_823F40E8(char* pThis)
{
    return *(unsigned char*)(*(char**)(pThis + 0x28) + 0x108);
}

// retail 823F40F8: vtable slot 12 - byte at owner+0x11C
unsigned char HUD_cTargeting_Slot12_823F40F8(char* pThis)
{
    return *(unsigned char*)(*(char**)(pThis + 0x28) + 0x11C);
}

// retail 823F4108: vtable slot 12 - byte at owner+0x130
unsigned char HUD_cTargeting_Slot12_823F4108(char* pThis)
{
    return *(unsigned char*)(*(char**)(pThis + 0x28) + 0x130);
}

// retail 823F4118: vtable slot 17 - byte at owner+0xAC
unsigned char HUD_cTargeting_Slot17_823F4118(char* pThis)
{
    return *(unsigned char*)(*(char**)(pThis + 0x28) + 0xAC);
}

// retail 823F3E68 (PROVISIONAL name; vtable 820A77C0 slot 9): refreshes the reticule's visibility flags (+0xA0C/+0x8FC) from the owner's pointer at +0xA8 of the object at +0x28 and, when present, recomputes the two scale ratios (+0xA6C/+0xA74 and their copies) from the counts at +0xA80/+0xA48; then calls 823F4128.
extern void sub_823F4128(char* pThis); // retail 823F4128
void HUD_cTargeting_Slot9_823F3E68(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x28);
    char* pTarget = *(char**)(pOwner + 0xA8);
    char bPresent = pTarget != 0;
    if (bPresent)
    {
        pThis[0xA0C] = bPresent;
        pThis[0x8FC] = bPresent;
        unsigned nCount = *(unsigned*)(*(char**)(*(char**)(pOwner + 0xA8) + 0xC68) + 0x20);
        float fOne = g_f820722DC;
        float fCur = (float)nCount;
        float fNext = (float)(nCount + 1);
        float fA = (float)*(unsigned*)(pThis + 0xA80);
        float fB = (float)*(unsigned*)(pThis + 0xA48);
        float fX = fCur * fA / fB;
        float fY = fNext * fA / fB;
        *(float*)(pThis + 0xA6C) = fX;
        *(float*)(pThis + 0xA74) = fY;
        *(float*)(pThis + 0xAF8) = fOne;
        *(float*)(pThis + 0xB30) = fY;
        *(float*)(pThis + 0xB60) = fY;
        *(float*)(pThis + 0xB48) = fX;
        *(float*)(pThis + 0xB78) = fX;
    }
    else
    {
        pThis[0xA0C] = 0;
        pThis[0x8FC] = 0;
    }
    sub_823F4128(pThis);
}

// ---- scalar deleting destructor (PROVISIONAL name; vtable slot 0 of 820A786C) ----
extern void Dtor_82403E00(void* pObj);   // retail 82403E00 (HUD_cElement.cpp)
extern void sub_821FF1D0(void* pVector); // retail 821FF1D0 (cVector dtor)
extern char Vtbl_820A7B4C[];             // retail 820A7B4C (HUD element base vtable)

// retail 823F2160
char* HUD_cTargeting_DeletingDtor_823F2160(char* pThis, unsigned nFlags)
{
    Dtor_82403E00(pThis + 0x48);
    Dtor_82403E00(pThis + 0x40);
    Dtor_82403E00(pThis + 0x38);
    Dtor_82403E00(pThis + 0x30);
    Dtor_82403E00(pThis + 0x28);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}
