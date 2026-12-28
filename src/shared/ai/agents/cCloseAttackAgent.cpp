// cCloseAttackAgent (evidenced by the RetName string "CloseAttackAgent"; agent base unmodelled)

// retail 8218B160 (no .pdata): RetName virtual of cCloseAttackAgent (PROVISIONAL free-function form)
const char* cCloseAttackAgent_RetName_8218B160(void* pThis)
{
    return "CloseAttackAgent";
}

#include <xtl.h>
#include <xboxmath.h>
#include "fundamental/Vector.h"
#include "animation/cAnimationParams.h"
extern char* AI_cMoveAgentSub1_Construct_82191F60(char* pThis, int nOwner);
extern void sub_82213708(void* pThis);            // retail 82213708 (embedded member init)
extern char Vtbl_8207D6B0[];
extern float g_f82072F40;
extern float g_f82072200;
extern float Glob_820722CC;
extern float Glob_820722DC;
extern float g_f8207288C;
extern float g_f82BAB360;

// retail 8218B170 - PROVISIONAL name: cCloseAttackAgent constructor (vtable 8207D6B0; cMoveAgentSub1 base; four embedded members at +0xE4/+0x118/+0x14C/+0x180, float blocks from 82072F40/82072200).
char* AI_cCloseAttackAgent_Construct_8218B170(char* pThis, int nOwner)
{
    AI_cMoveAgentSub1_Construct_82191F60(pThis, nOwner);
    *(int*)(pThis + 0xE0) = 0;
    *(void**)pThis = Vtbl_8207D6B0;
    sub_82213708(pThis + 0xE4);
    sub_82213708(pThis + 0x118);
    sub_82213708(pThis + 0x14C);
    sub_82213708(pThis + 0x180);
    float f0 = g_f82072F40;
    float f1 = g_f82072200;
    *(float*)(pThis + 0x1B4) = f0;
    *(float*)(pThis + 0x1B8) = f0;
    *(float*)(pThis + 0x1BC) = f0;
    *(float*)(pThis + 0x1C0) = f0;
    *(float*)(pThis + 0x1C4) = f1;
    *(float*)(pThis + 0x1C8) = f1;
    *(float*)(pThis + 0x1CC) = f1;
    *(float*)(pThis + 0x1D0) = f1;
    *(float*)(pThis + 0x1D4) = g_f82BAB360;
    pThis[0x1D8] = 1;
    pThis[0x1D9] = 0;
    pThis[0x1DA] = 0;
    pThis[0x1DB] = 0;
    float fOne = Glob_820722CC;
    float fZero = Glob_820722DC;
    *(float*)(pThis + 0x1E0) = g_vZero8306F480.X();
    *(float*)(pThis + 0x1E4) = g_vZero8306F480.Y();
    *(float*)(pThis + 0x1E8) = g_vZero8306F480.Z();
    *(float*)(pThis + 0x1EC) = fOne;
    pThis[0x1F0] = 0;
    *(float*)(pThis + 0x1F4) = fZero;
    pThis[0x1F1] = 0;
    *(float*)(pThis + 0x1F8) = fZero;
    *(float*)(pThis + 0x1FC) = g_f8207288C;
    return pThis;
}

extern char* g_pUnknown82DE2674; // retail 82DE2674 (cGameManager instance)
extern float g_f820722D0;
extern void AI_cMoveAgent_Reset_82190820(char* pThis);

// retail 8218B588 - PROVISIONAL name: cCloseAttackAgent virtual (slot 9): sets the entity's animation mode field to 1, clears its +0xA81 and tail-calls cMoveAgent reset.
void AI_cCloseAttackAgent_StopAnimAndReset_8218B588(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pHost = *(char**)(pEntity + 0x124);
    unsigned char* pByte = (unsigned char*)((pHost ? pHost - 0x20 : (char*)0) + 0x1430 + 0x4A0);
    *pByte = (*pByte & 0x1F) | 0x20;
    pEntity[0xA81] = 0;
    AI_cMoveAgent_Reset_82190820(pThis);
}

// retail 8218B5C8 - PROVISIONAL name: cCloseAttackAgent virtual (slot 21): resets the attack state block (+0x1B4..+0x1FC) to its constructor defaults; +0x1F4 is a game-manager derived value.
void AI_cCloseAttackAgent_ResetState_8218B5C8(char* pThis)
{
    float fDefault = g_f82BAB360;
    *(float*)(pThis + 0x1B4) = fDefault;
    *(float*)(pThis + 0x1B8) = fDefault;
    *(float*)(pThis + 0x1BC) = fDefault;
    pThis[0x1D8] = 1;
    pThis[0x1D9] = 0;
    pThis[0x1F0] = 0;
    *(float*)(pThis + 0x1C0) = fDefault;
    float f1 = g_f82072200;
    *(float*)(pThis + 0x1C4) = f1;
    *(float*)(pThis + 0x1C8) = f1;
    *(float*)(pThis + 0x1CC) = f1;
    *(float*)(pThis + 0x1D0) = f1;
    *(float*)(pThis + 0x1E0) = g_vZero8306F480.X();
    *(float*)(pThis + 0x1E4) = g_vZero8306F480.Y();
    *(float*)(pThis + 0x1E8) = g_vZero8306F480.Z();
    *(float*)(pThis + 0x1EC) = Glob_820722CC;
    *(int*)(pThis + 0xE0) = 0;
    pThis[0x1F1] = 0;
    *(float*)(pThis + 0x1F8) = Glob_820722DC;
    *(float*)(pThis + 0x1FC) = g_f8207288C;
    int nValue = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
    *(float*)(pThis + 0x1F4) = (float)nValue * g_f820722D0;
}

// ---- vtable 8207D6B0 (cCloseAttackAgent ctor above) slots found by vtable scan; PROVISIONAL names ----
extern void AI_cMoveAgent_Init_82190688(char* pThis);
extern void sub_8218C300(char* pThis, char bFlag); // retail 8218C300

// retail 8218B4F0 (PROVISIONAL name; vtable 8207D6B0 slot 8): base init, then clears the attack flags (+0x1D9/+0x1DB/+0x1F0/
// +0x1F1/+0xE0), sets +0x1DA = 1, +0x1F8 = 0, +0x1FC = 10.0 and +0x1F4 = (game clock at gameManager+0x274 -> +0x20) * 0.001.
void cCloseAttackAgent_Slot8_8218B4F0(char* pThis)
{
    AI_cMoveAgent_Init_82190688(pThis);
    pThis[0x1D9] = 0;
    pThis[0x1DB] = 0;
    pThis[0x1F0] = 0;
    *(int*)(pThis + 0xE0) = 0;
    pThis[0x1F1] = 0;
    pThis[0x1DA] = 1;
    int nClock = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
    *(float*)(pThis + 0x1F8) = 0.0f;
    *(float*)(pThis + 0x1FC) = 10.0f;
    *(float*)(pThis + 0x1F4) = (float)nClock * g_f820722D0;
}

// retail 8218B8C8 (PROVISIONAL name; vtable 8207D6B0 slot 10): on transition (1, 2, nNew) with nNew 3 re-applies the stored
// +0x1DA flag, with nNew 4 or 2 clears it; then calls 8218C300 and sets +0x1DB.
void cCloseAttackAgent_Slot10_8218B8C8(char* pThis, int nA, int nB, int nC)
{
    if (nA == 1 && nB == 2)
    {
        char bFlag;
        if (nC == 3)
            bFlag = pThis[0x1DA];
        else
        {
            if (nC != 4 && nC != 2)
                return;
            bFlag = 0;
            pThis[0x1DA] = 0;
        }
        sub_8218C300(pThis, bFlag);
        pThis[0x1DB] = 1;
    }
}

// retail 8218C970 (PROVISIONAL name; vtable 8207D6B0 slot 17): when bFlag is 0 stores it in +0x1DA and calls 8218C300(this, 0);
// copies +0x134 of the object at +0x68 into +0xAA0 of the controller (+0x58 -> +0xC0), sets +0x9A and calls virtual 0x48.
void cCloseAttackAgent_Slot17_8218C970(char* pThis, char bFlag)
{
    if ((unsigned char)bFlag == 0)
    {
        pThis[0x1DA] = bFlag;
        sub_8218C300(pThis, 0);
    }
    *(int*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xAA0) = *(int*)(*(char**)(pThis + 0x68) + 0x134);
    pThis[0x9A] = 1;
    ((void (*)(char*, char))(*(void***)pThis)[0x48 / 4])(pThis, bFlag);
}

extern char* AI_cMoveAgentSub1_Hash_82191FC0(char* pThis);

// retail 8218B318: vtable 8207D6B0 slot 3 (PROVISIONAL name): state checksum into the running double sum at +0x38, step count at +0x4A.
void cCloseAttackAgent_Slot3_8218B318(char* pThis)
{
    char* p = AI_cMoveAgentSub1_Hash_82191FC0(pThis);
    double* pSum = (double*)(p + 0x38);
    unsigned short* pCount = (unsigned short*)(p + 0x4A);

    double dRest = (double)(__int64)*(unsigned char*)(p + 0x1DA) + (double)(__int64)*(unsigned char*)(p + 0x1D9);
    dRest += *(float*)(p + 0x1D4);
    dRest += *(float*)(p + 0x1D0);
    dRest += *(float*)(p + 0x1CC);
    dRest += *(float*)(p + 0x1C8);
    dRest += *(float*)(p + 0x1C4);
    dRest += *(float*)(p + 0x1C0);
    dRest += *(float*)(p + 0x1BC);
    dRest += *(float*)(p + 0x1B8);
    dRest += *(float*)(p + 0x1B4);
    *pCount = *pCount + 11;
    *pSum = dRest + *pSum;

    for (int i = 0; i < 4; ++i)
    {
        double dParams = reinterpret_cast<cAnimationParams*>(p + 0xE4 + i * 0x34)->RetParamSum();
        *pSum = dParams + *pSum;
        *pCount = *pCount + 1;
    }

    double dTail = (double)(__int64)*(unsigned char*)(p + 0x1F1) + (double)(__int64)*(unsigned char*)(p + 0x1F0);
    dTail += *(float*)(p + 0x1FC);
    dTail += *(float*)(p + 0x1F8);
    dTail += *(float*)(p + 0x1F4);
    *pSum = (double)(__int64)*(unsigned char*)(p + 0x1D8) + *pSum;
    *pSum = *(float*)(p + 0x1E0) + *pSum;
    *pSum = *(float*)(p + 0x1E4) + *pSum;
    *pCount = *pCount + 10;
    *pSum = (dTail + *(float*)(p + 0x1E8)) + *pSum;
}

extern void* sub_82A13D68(); // retail 82A13D68
extern int sub_82178CA8(void* pA, void* pB, void* pC); // retail 82178CA8
extern int sub_8218CBD0(char* pThis, XMFLOAT3* pDir); // retail 8218CBD0
extern "C" void sub_82A13468(int nObj, int nA, int nB); // retail 82A13468
extern void sub_82192660(char* pThis); // retail 82192660
extern char* g_pUnknown82DE2368; // retail 82DE2368

// retail 8218D238 - PROVISIONAL name (vtable 8207D6B0 slot 45): update; while not flagged, checks the weapon and the
// attack target before running the shared agent step
void cCloseAttackAgent_Update_8218D238(char* pThis)
{
    char* pOwner = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    if (*(unsigned char*)(pThis + 0xF0) == 0) {
        char* pLink = *(char**)(pOwner + 0x124);
        char* pChar = pLink != 0 ? pLink - 0x20 : 0;
        void* pWeapon = *(void**)(pChar + 0x1420);
        if ((*(int (**)(void*))(*(char**)pWeapon + 0x1C))(pWeapon) != 0) {
            void* pTimer = sub_82A13D68();
            if ((unsigned char)sub_82178CA8(pTimer, *(void**)(g_pUnknown82DE2368 + 0x218), *(void**)(pOwner + 0x9D4))) {
                XMFLOAT3 vZero(0.0f, 0.0f, 0.0f);
                if ((unsigned char)sub_8218CBD0(pThis, &vZero))
                    (*(void (**)(char*, XMFLOAT3*, int, int))(*(char**)pThis + 0x40))(pThis, &vZero, 0, 0);
                sub_82A13468((int)pTimer, (int)*(void**)(g_pUnknown82DE2368 + 0x218), *(int*)(pOwner + 0x9D4));
            }
        }
    }
    sub_82192660(pThis);
}
