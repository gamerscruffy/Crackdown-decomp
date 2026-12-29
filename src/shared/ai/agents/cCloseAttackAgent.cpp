#include <new>
#include "ai/aieventmanager/cCloseAttackFinishedEvent.h"
#include "../cCharacterEntityIF.h"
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
#include "fundamental/cRandGen.h"
#include "character/cCharacterInterface.h"
#include "character/cStrengthSkillProfile.h"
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
extern void cCloseAttackAgent_Finish_8218C300(char* pThis, char bSuccess); // retail 8218C300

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
        cCloseAttackAgent_Finish_8218C300(pThis, bFlag);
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
        cCloseAttackAgent_Finish_8218C300(pThis, 0);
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

extern char* g_pUnknown82DE2674;
extern float g_f820722D0;
extern void cCloseAttackAgent_ChoosePhase_8218BE38(char* pThis);
extern void cCloseAttackAgent_StartAttack_8218C078(char* pThis);
extern void sub_821910A8(char* pThis);
extern void AI_cMoveAgentSub_Slot7_82192018(char* pThis);

static inline char* CloseAttackVehicle(char* pEntity)
{
    char* pHost = *(char**)(pEntity + 0x124);
    return pHost ? pHost - 0x20 : (char*)0;
}

extern float g_f82071A84;
extern float g_f820722DC;                                   // 0.0f

struct CloseAttackPos { XMVECTOR v; };                      // returned through a hidden pointer

// retail 8218C430 - PROVISIONAL name: cCloseAttackAgent: true while the owner's vehicle state has either attack flag set.
bool cCloseAttackAgent_IsVehicleBusy_8218C430(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    return (*(unsigned char*)(CloseAttackVehicle(pEntity) + 0x18C1) & 0x08)
        || (*(unsigned char*)(CloseAttackVehicle(pEntity) + 0x18C1) & 0x20);
}

// retail 8218C750 - PROVISIONAL name: cCloseAttackAgent: squared distance from the owner to its vehicle target.
float cCloseAttackAgent_TargetDistSq_8218C750(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pSelector = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
    typedef char* (*tGetTarget)(char*);
    char* pTarget = (*(tGetTarget**)pSelector)[0x4C / 4](pSelector);
    if (pTarget)
    {
        typedef CloseAttackPos (*tGetPos)(char*);
        CloseAttackPos vSelf = (*(tGetPos**)pEntity)[0xB8 / 4](pEntity);
        CloseAttackPos vTarget = (*(tGetPos**)pTarget)[0xB8 / 4](pTarget);
        XMVECTOR vDistSq = XMVector3LengthSq(XMVectorSubtract(vTarget.v, vSelf.v));
        return vDistSq.x;
    }
    return g_f82071A84;
}

// retail 8218C8E0 - PROVISIONAL name: cCloseAttackAgent: range test for an attack kind (1..4) against the squared target distance.
bool cCloseAttackAgent_InRange_8218C8E0(char* pThis, int nKind, float fTargetRadius, float fOwnerRadius, float fDistSq)
{
    float fRange = g_f82BAB360;
    float fExtra = g_f82BAB360;
    switch (nKind)
    {
    case 1: fRange = *(float*)(pThis + 0x1B4); fExtra = g_f820722DC; break;
    case 2: fRange = *(float*)(pThis + 0x1B8); fExtra = g_f820722DC; break;
    case 3: fRange = *(float*)(pThis + 0x1BC); fExtra = g_f820722DC; break;
    case 4: fRange = *(float*)(pThis + 0x1C0); fExtra = g_f820722DC; break;
    }
    float fReach = fExtra + fRange + fTargetRadius + fOwnerRadius;
    return fDistSq < fReach * fReach;
}

// retail 8218C818 - PROVISIONAL name: cCloseAttackAgent: true when there is no vehicle target or it is within reach of the current attack.
bool cCloseAttackAgent_IsInRange_8218C818(char* pThis)
{
    char* pSelector = *(char**)(CloseAttackVehicle(*(char**)(*(char**)(pThis + 0x58) + 0xC0)) + 0x1420);
    typedef char* (*tGetTarget)(char*);
    char* pTarget = (*(tGetTarget**)pSelector)[0x4C / 4](pSelector);
    if (!pTarget)
        return true;
    typedef float (*tGetRadius)(char*);
    float fTargetRadius = (*(tGetRadius**)pTarget)[0x19C / 4](pTarget);
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    float fOwnerRadius = (*(tGetRadius**)pEntity)[0x1BC / 4](pEntity);
    float fDistSq = cCloseAttackAgent_TargetDistSq_8218C750(pThis);
    return cCloseAttackAgent_InRange_8218C8E0(pThis, *(int*)(pThis + 0xE0), fTargetRadius, fOwnerRadius, fDistSq);
}

static inline bool CloseAttackVehicleBlocked(char* pEntity)
{
    if (*(unsigned char*)(CloseAttackVehicle(pEntity) + 0x18C6) & 1)
        return true;
    if (*(char**)(pEntity + 0x124) && CloseAttackVehicle(pEntity))
    {
        typedef bool (*tTest)(char*);
        char* pVehicle = CloseAttackVehicle(pEntity);
        if ((*(tTest**)pVehicle)[0x430 / 4](pVehicle))
            return true;
    }
    return false;
}

// retail 8218B680 (vtable slot 7) - PROVISIONAL name: cCloseAttackAgent update: times the attack and gives up when the target can no longer be attacked.
void cCloseAttackAgent_Slot7_8218B680(char* pThis)
{
    float fNow = (float)*(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20) * g_f820722D0;
    float fDelta = fNow - *(float*)(pThis + 0x1F4);
    *(float*)(pThis + 0x1F4) = fNow;
    *(float*)(pThis + 0x1F8) = fDelta + *(float*)(pThis + 0x1F8);
    if (pThis[0x1F0])
        return;
    if (CloseAttackVehicleBlocked(*(char**)(*(char**)(pThis + 0x58) + 0xC0))
        || *(float*)(pThis + 0x1F8) > *(float*)(pThis + 0x1FC))
        goto giveUp;
    {
        if (*(int*)(pThis + 0xE0) == 0)
            cCloseAttackAgent_ChoosePhase_8218BE38(pThis);
        bool bInRange = cCloseAttackAgent_IsInRange_8218C818(pThis);
        if (!bInRange && !(*(unsigned char*)(CloseAttackVehicle(*(char**)(*(char**)(pThis + 0x58) + 0xC0)) + 0x18C0) & 0x40))
        {
            sub_821910A8(pThis);
            AI_cMoveAgentSub_Slot7_82192018(pThis);
        }
        if (*(int*)(CloseAttackVehicle(*(char**)(*(char**)(pThis + 0x58) + 0xC0)) + 0x18A0) && !bInRange && !pThis[0x1D9])
            goto giveUp;
        if (!cCloseAttackAgent_IsVehicleBusy_8218C430(pThis) && *(float*)(pThis + 0x1D4) > g_f82BAB360)
        {
            *(float*)(pThis + 0x1D4) -= fDelta;
            return;
        }
        if (!pThis[0x1D9] && !pThis[0x1F0] && bInRange)
        {
            cCloseAttackAgent_StartAttack_8218C078(pThis);
            pThis[0x1D9] = 1;
        }
        return;
    }
giveUp:
    pThis[0x1DA] = 0;
    cCloseAttackAgent_Finish_8218C300(pThis, 0);
}

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

struct CloseAttackQuad { __int64 nLow; __int64 nHigh; };

// retail 8218C218 - PROVISIONAL name: cCloseAttackAgent starts the finishing move: records the target position, copies the attack settings to the owner and plays the full body animation.
void cCloseAttackAgent_StartFinisher_8218C218(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    *(int*)(pThis + 0xE0) = 3;
    typedef char* (*tGetBody)(char*);
    char* pVehicle = CloseAttackVehicle(pEntity);
    char* pBody = (*(tGetBody**)pVehicle)[0x150 / 4](pVehicle);
    __declspec(align(16)) CloseAttackQuad vPos = *(CloseAttackQuad*)(pBody + 0x20);
    *(XMVECTOR*)(pThis + 0x1E0) = *(XMVECTOR*)&vPos;
    *(int*)(pEntity + 0xA68) = *(int*)(pThis + 0x168);
    pEntity[0xA78] = pThis[0x178];
    pEntity[0xA79] = pThis[0x179];
    pEntity[0xA7A] = pThis[0x17A];
    pEntity[0xA7B] = pThis[0x17B];
    pEntity[0xA7C] = pThis[0x17C];
    *(float*)(pEntity + 0xA6C) = *(float*)(pThis + 0x16C);
    *(float*)(pEntity + 0xA70) = *(float*)(pThis + 0x170);
    *(float*)(pEntity + 0xA74) = *(float*)(pThis + 0x174);
    pEntity[0xA7E] = pThis[0x17E];
    ((cCharacterEntityIF*)pEntity)->PlayFullBodyAnimation();
}

static inline void CloseAttackStopAnimation(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    *(int*)(pThis + 0xE0) = 0;
    unsigned char* pByte = (unsigned char*)(CloseAttackVehicle(pEntity) + 0x1430 + 0x4A0);
    *pByte = (*pByte & 0x1F) | 0x20;
    pEntity[0xA81] = 0;
}

// retail 8218C300 - PROVISIONAL name: cCloseAttackAgent finishes the attack: stops the attack animation and posts the close-attack-finished event.
void cCloseAttackAgent_Finish_8218C300(char* pThis, char bSuccess)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    pThis[0x1F0] = 1;
    switch (*(int*)(pThis + 0xE0))
    {
    case 1: CloseAttackStopAnimation(pThis); break;
    case 2: CloseAttackStopAnimation(pThis); break;
    case 3: CloseAttackStopAnimation(pThis); break;
    case 4: CloseAttackStopAnimation(pThis); break;
    }
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
    {
        void* pMemory = sub_82140960(g_AIEventPool_82BACF90, 0x48);
        cCloseAttackFinishedEvent* pEvent = 0;
        if (pMemory)
            pEvent = ::new (pMemory) cCloseAttackFinishedEvent((cScriptHost*)(pEntity ? pEntity + 0x20 : (char*)0), bSuccess);
        sub_82140A40(pMgr, pEvent);
    }
}

extern float g_f82072200;

// retail 8218C5F0 - PROVISIONAL name: cCloseAttackAgent: the point to aim at, ahead of the owner along the vehicle facing, raised by the per-attack height.
CloseAttackPos cCloseAttackAgent_AimPoint_8218C5F0(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pHost = pEntity + 0x20;
    typedef CloseAttackPos (*tGetPos)(char*);
    CloseAttackPos vResult = (*(tGetPos**)pHost)[0xC / 4](pHost);
    typedef char* (*tGetBody)(char*);
    char* pVehicle = CloseAttackVehicle(pEntity);
    char* pBody = (*(tGetBody**)pVehicle)[0x150 / 4](pVehicle);
    __declspec(align(16)) CloseAttackQuad vDir = *(CloseAttackQuad*)(pBody + 0x20);
    float fAhead;
    switch (*(int*)(pThis + 0xE0))
    {
    case 2: fAhead = *(float*)(pThis + 0x1B8); break;
    case 3: fAhead = *(float*)(pThis + 0x1BC); break;
    case 4: fAhead = *(float*)(pThis + 0x1C0); break;
    default: fAhead = *(float*)(pThis + 0x1B4); break;
    }
    vResult.v = XMVectorAdd(vResult.v, XMVectorMultiply(*(XMVECTOR*)&vDir, XMVectorReplicate(fAhead)));
    float fHeight;
    switch (*(int*)(pThis + 0xE0))
    {
    case 1: fHeight = *(float*)(pThis + 0x1C4); break;
    case 2: fHeight = *(float*)(pThis + 0x1C8); break;
    case 3: fHeight = *(float*)(pThis + 0x1CC); break;
    case 4: fHeight = *(float*)(pThis + 0x1D0); break;
    default: fHeight = g_f82072200; break;
    }
    vResult.v.y = vResult.v.y + fHeight;
    return vResult;
}

// Per-attack settings block copied to the owner when an attack starts.
struct CloseAttackSettings
{
    int nAnim;                  // +0x00
    float afParams[3];          // +0x04
    char aFlags[5];             // +0x10
    char pad15;
    char bExtra;                // +0x16
};

static inline void CloseAttackStart(char* pThis, int nKind, int nOffset)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    *(int*)(pThis + 0xE0) = nKind;
    const CloseAttackSettings* pSettings = (const CloseAttackSettings*)(pThis + nOffset);
    *(int*)(pEntity + 0xA68) = pSettings->nAnim;
    pEntity[0xA78] = pSettings->aFlags[0];
    pEntity[0xA79] = pSettings->aFlags[1];
    pEntity[0xA7A] = pSettings->aFlags[2];
    pEntity[0xA7B] = pSettings->aFlags[3];
    pEntity[0xA7C] = pSettings->aFlags[4];
    *(float*)(pEntity + 0xA6C) = pSettings->afParams[0];
    *(float*)(pEntity + 0xA70) = pSettings->afParams[1];
    *(float*)(pEntity + 0xA74) = pSettings->afParams[2];
    pEntity[0xA7E] = pSettings->bExtra;
    ((cCharacterEntityIF*)pEntity)->PlayFullBodyAnimation();
}

// retail 8218C078 - PROVISIONAL name: cCloseAttackAgent starts the current attack kind (1..4).
void cCloseAttackAgent_StartAttack_8218C078(char* pThis)
{
    switch (*(int*)(pThis + 0xE0))
    {
    case 1: CloseAttackStart(pThis, 1, 0x100); break;
    case 2: CloseAttackStart(pThis, 2, 0x134); break;
    case 3: cCloseAttackAgent_StartFinisher_8218C218(pThis); break;
    case 4: CloseAttackStart(pThis, 4, 0x19C); break;
    }
    pThis[0x1F1] = 1;
}

extern void cCloseAttackAgent_Strike_8218BC48(char* pThis);
extern float sub_82189908(float fA, float fB);      // retail 82189908
extern int g_n82E523F0;                             // retail 82E523F0 (class id)
extern float g_f82070C00;

// retail 8218B940 (vtable slot 11) - PROVISIONAL name: cCloseAttack: animation event handler (event 0x7A):
// phase 7 starts the follow-up attack; phase 3 pushes the vehicle being attacked by (+0x1E0 * strength).
void cCloseAttackAgent_Slot11_8218B940(char* pThis, int* pSource, int nEvent, short nPhase)
{
    if (*pSource != 1 || nEvent != 0x7A)
        return;

    if (nPhase == 7 && *(int*)(pThis + 0xE0) != 0)
    {
        *(char*)(pThis + 0x1DB) = 1;
        char* pVehicle = CloseAttackVehicle(*(char**)(*(char**)(pThis + 0x58) + 0xC0));
        char* pDriven = *(char**)(pVehicle + 0x1420);
        typedef char* (*tGetTarget)(void*);
        char* pTarget = (*(tGetTarget**)pDriven)[0x4C / 4](pDriven);
        if (pTarget == 0)
            return;
        float fDistSq = cCloseAttackAgent_TargetDistSq_8218C750(pThis);
        typedef float (*tRadius)(void*);
        float fTargetRadius = (*(tRadius**)pTarget)[0x19C / 4](pTarget);
        char* pOwner = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        float fOwnerRadius = (*(tRadius**)pOwner)[0x1BC / 4](pOwner);
        if (cCloseAttackAgent_InRange_8218C8E0(pThis, *(int*)(pThis + 0xE0), fTargetRadius, fOwnerRadius, fDistSq))
            cCloseAttackAgent_Strike_8218BC48(pThis);
        *(char*)(pThis + 0x1DA) = 1;
        return;
    }

    if (nEvent != 0x7A || nPhase != 3 || *(int*)(pThis + 0xE0) != 3)
        return;

    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pVehicle = CloseAttackVehicle(pEntity);
    char* pSettings = *(char**)(pVehicle + 0x4D4);
    float fStrength = *(float*)(pSettings + 0x308);
    typedef char* (*tGetOther)(void*);
    char* pDriven = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
    if ((*(tGetOther**)pDriven)[0x20 / 4](pDriven))
    {
        pDriven = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
        char* pTyped = (*(tGetOther**)pDriven)[0x20 / 4](pDriven) + 0x34;
        typedef bool (*tIsKindOf)(void*, int);
        if ((*(tIsKindOf**)pTyped)[1](pTyped, g_n82E523F0))
        {
            pDriven = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
            char* pOther = (*(tGetOther**)pDriven)[0x20 / 4](pDriven);
            char* pRef = pOther ? *(char**)(pOther + 0x141C) : 0;
            if (pRef && pRef - 0x20)
            {
                char* pDriver = pRef ? pRef - 0x20 : 0;
                char* pDriverVehicle = CloseAttackVehicle(pDriver);
                if (*(unsigned char*)(pDriverVehicle + 0x18C1) & 0x20)
                {
                    float fHeading = ((cCharacterInterface*)pEntity)->RetHeading();
                    typedef float (*tHeading)(void*);
                    float fOther = (*(tHeading**)pOther)[0x2A0 / 4](pOther);
                    if (sub_82189908(fOther, fHeading) < g_f82070C00)
                        fStrength = *(float*)(pSettings + 0x30C);
                }
            }
        }
    }

    XMVECTOR vPush = XMVectorScale(*(XMVECTOR*)(pThis + 0x1E0), fStrength);
    char* pState = *(char**)(pVehicle + 0x934);
    if (pState != 0 && *(unsigned char*)(pState + 0x524) != 0 && *(unsigned char*)(pState + 0x525) == 0)
        return;
    XMVECTOR* pVelocity = (XMVECTOR*)(pVehicle + 0x540 + 0x210);
    *pVelocity = XMVectorAdd(*pVelocity, vPush);
}

extern bool sub_8218C490(char* pThis);              // retail 8218C490
extern void sub_822DA100(char* pThis, char* pTarget, void* pAttacker, const float* pDirection, float fScale, int nUnknown,
    const unsigned int* pPoint);                    // retail 822DA100
extern int g_n82DEC6BC;                             // retail 82DEC6BC (class id)
extern float Glob_820722CC;

// retail 8218BC48 - PROVISIONAL name: cCloseAttack: inflicts the strength-scaled hand-to-hand damage of the current
// attack phase (+0xE0) on the vehicle's current target.
void cCloseAttackAgent_Strike_8218BC48(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    typedef bool (*tIsKindOf)(void*, int);
    if (!(*(tIsKindOf**)(pEntity + 0x34))[1](pEntity + 0x34, g_n82DEC6BC))
        return;
    char* pDriven = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
    typedef char* (*tGetTarget)(void*);
    char* pTarget = (*(tGetTarget**)pDriven)[0x4C / 4](pDriven);
    if (pTarget == 0)
        return;

    char* pVehicle = CloseAttackVehicle(pEntity);
    CloseAttackPos aim = cCloseAttackAgent_AimPoint_8218C5F0(pThis);
    typedef char* (*tTransform)(void*);
    char* pTransform = (*(tTransform**)pEntity)[0xA0 / 4](pEntity);
    char* pProfile = *(char**)(pVehicle + 0x4D4);
    CloseAttackQuad work = *(CloseAttackQuad*)(pTransform + 0x20);
    int nKind = 0;
    if (*(unsigned char*)(pProfile + 0x379) & 0x20)
        nKind = 2;
    else if (*(int*)(pThis + 0xE0) == 3 && sub_8218C490(pThis))
        nKind = 1;

    int nRow;
    switch (*(int*)(pThis + 0xE0))
    {
    case 3:
        nRow = 4;
        break;
    case 4:
        nRow = 0;
        break;
    default:
        nRow = 2;
        break;
    }
    typedef float (*tValue)(void*);
    float fValue = (*(tValue**)pTarget)[0x16C / 4](pTarget);
    float fDamage = cStrengthSkillProfile::Unknown822C8AF0((const float*)pProfile, fValue, nRow);

    __declspec(align(16)) float afPosition[4];
    __declspec(align(16)) float afAim[4];
    const float* pWork = (const float*)&work;
    const float* pAim = (const float*)&aim;
    afPosition[0] = pWork[0];
    afPosition[1] = pWork[1];
    afPosition[2] = pWork[2];
    afPosition[3] = Glob_820722CC;
    afAim[0] = pAim[0];
    afAim[1] = pAim[1];
    afAim[2] = pAim[2];
    afAim[3] = Glob_820722CC;
    sub_822DA100(CloseAttackVehicle(pEntity) + 0x1430, pTarget, afAim, afPosition, fDamage, nKind,
        reinterpret_cast<const unsigned int*>(0x835D9430));
}

// retail 8218BE38 - PROVISIONAL name: cCloseAttack: picks the attack phase (+0xE0) for the vehicle's current target,
// or finishes unsuccessfully when there is none or the vehicle cannot attack.
void cCloseAttackAgent_ChoosePhase_8218BE38(char* pThis)
{
    typedef char* (*tGet)(void*);
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pDriven = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
    if ((*(tGet**)pDriven)[0x4C / 4](pDriven) != 0)
    {
        pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (!(*(unsigned char*)(CloseAttackVehicle(pEntity) + 0x18C0) & 0x40))
        {
            pDriven = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
            if ((*(tGet**)pDriven)[0x20 / 4](pDriven))
            {
                pDriven = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
                char* pTyped = (*(tGet**)pDriven)[0x20 / 4](pDriven) + 0x34;
                typedef bool (*tIsKindOf)(void*, int);
                if ((*(tIsKindOf**)pTyped)[1](pTyped, g_n82E523F0))
                {
                    pDriven = *(char**)(CloseAttackVehicle(pEntity) + 0x1420);
                    char* pOther = (*(tGet**)pDriven)[0x20 / 4](pDriven);
                    if (pOther)
                    {
                        typedef bool (*tTest)(void*);
                        if ((*(tTest**)pOther)[0x430 / 4](pOther) || !(*(tTest**)pOther)[0xC4 / 4](pOther))
                            *(int*)(pThis + 0xE0) = 4;
                    }
                }
            }
            if (cCloseAttackAgent_IsVehicleBusy_8218C430(pThis)
                && *(int*)(CloseAttackVehicle(*(char**)(*(char**)(pThis + 0x58) + 0xC0)) + 0x18A0) == 0)
            {
                *(int*)(pThis + 0xE0) = 3;
                return;
            }
            cRandGen* pRand = (cRandGen*)(g_pUnknown82DE2368 + 0x23C);
            *(int*)(pThis + 0xE0) = pRand->FRand() > 0.5f ? 1 : 2;
            return;
        }
    }
    *(char*)(pThis + 0x1DA) = 0;
    cCloseAttackAgent_Finish_8218C300(pThis, 0);
}
