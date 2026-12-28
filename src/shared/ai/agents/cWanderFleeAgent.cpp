// cWanderFleeAgent (evidenced by the RetName string "WanderFleeAgent"; agent base unmodelled)
#include "fundamental/Memory.h"

// retail 8219ED18 (no .pdata): RetName virtual of cWanderFleeAgent (PROVISIONAL free-function form)
const char* cWanderFleeAgent_RetName_8219ED18(void* pThis)
{
    return "WanderFleeAgent";
}

extern char* AI_cPedestrianWanderAgent_Construct_82196A90(char* pThis, int nOwner);
extern char Vtbl_8207E230[];
extern char Vtbl_8207B734[];
extern float Glob_820722DC;
extern float g_f82BAB360;
extern int g_aGlueResults_82BAAE84[2]; // retail 82BAAE84 ([0] is the shared default int)

// retail 8219ED28 - PROVISIONAL name: cWanderFleeAgent constructor (vtable 8207E230; cPedestrianWanderAgent base, +0x1A0..+0x1C0 filled with the 82BAAE84 default).
char* AI_cWanderFleeAgent_Construct_8219ED28(char* pThis, int nOwner)
{
    AI_cPedestrianWanderAgent_Construct_82196A90(pThis, nOwner);
    float fZero = Glob_820722DC;
    *(void**)pThis = Vtbl_8207E230;
    *(int*)(pThis + 0x17C) = 0;
    *(void**)(pThis + 0x170) = Vtbl_8207B734;
    *(float*)(pThis + 0x180) = fZero;
    *(float*)(pThis + 0x184) = fZero;
    *(float*)(pThis + 0x188) = fZero;
    pThis[0x190] = 0;
    *(float*)(pThis + 0x194) = fZero;
    *(int*)(pThis + 0x198) = 0;
    pThis[0x19C] = 0;
    for (int nOff = 0x1A0; nOff <= 0x1C0; nOff += 4)
        *(int*)(pThis + nOff) = g_aGlueResults_82BAAE84[0];
    *(int*)(pThis + 0x1C4) = 0;
    *(int*)(pThis + 0x1C8) = 0;
    *(float*)(pThis + 0x1CC) = g_f82BAB360;
    *(float*)(pThis + 0x1D0) = g_f82BAB360;
    *(float*)(pThis + 0x1D4) = g_f82BAB360;
    return pThis;
}

extern void sub_8219F950(char* pThis);
extern void sub_8219F8D8(char* pThis);
extern float sub_8254C568();                              // retail 8254C568 (frame time)
extern float sub_8213EF28(void* pCharIface);              // cCharacterInterface::RetHeading
extern float sub_82186D68(float* pVec);                   // heading (radians) of a direction vector
extern void sub_8218FC80(float f1, float f2, char* pThis, char* pAnim, int a, int b, int c);
extern float g_f8207035C;   // retail 8207035C (180 / pi)
extern float g_f82072F74;   // retail 82072F74 (180.0)
extern float g_f820ED5EC;   // retail 820ED5EC (360.0)
extern float g_f820ED5E4;   // retail 820ED5E4 (-180.0)
extern float g_f82072F60;   // retail 82072F60 (90.0)
extern float g_f820EDB64;   // retail 820EDB64 (-90.0)
extern float g_f8207047C;   // retail 8207047C (0.5)

// retail 8219F9C8 - PROVISIONAL name: per-frame update; builds the direction vector between the agent's character and its flee
// target (+0x17C, mode 1) or stored position (+0x180, mode 2), then while in state 4 counts down +0x1D4 and picks a turn state (2/3)
// from the heading difference, otherwise falls through to the two default state helpers
void AI_cWanderFleeAgent_Update_8219F9C8(char* pThis)
{
    float aDir[4];
    aDir[0] = Glob_820722DC;
    aDir[1] = Glob_820722DC;
    aDir[2] = Glob_820722DC;
    float aSelf[4];
    float aOther[4];
    int nMode = *(int*)(pThis + 0x198);
    bool bHaveDir = false;
    if (nMode == 1 && *(int*)(pThis + 0x17C) != 0 && *(int*)(pThis + 0x17C) - 0x20 != 0)
    {
        int nTarget = *(int*)(pThis + 0x17C);
        char* pTarget = (char*)(nTarget - 0x20);
        void* pChar = *(void**)(*(char**)(pThis + 0x58) + 0xC0);
        float* pSelf = ((float* (*)(void*, float*))(*(void***)pChar)[0xB8 / 4])(pChar, aSelf);
        float* pOther = ((float* (*)(void*, float*))(*(void***)pTarget)[0xB8 / 4])(pTarget, aOther);
        aDir[0] = pOther[0] - pSelf[0];
        aDir[1] = pOther[1] - pSelf[1];
        aDir[2] = pOther[2] - pSelf[2];
        aDir[3] = pOther[3] - pSelf[3];
        bHaveDir = true;
    }
    else if (nMode == 2)
    {
        void* pChar = *(void**)(*(char**)(pThis + 0x58) + 0xC0);
        float* pSelf = ((float* (*)(void*, float*))(*(void***)pChar)[0xB8 / 4])(pChar, aSelf);
        float* pPos = (float*)(pThis + 0x180);
        aDir[0] = pPos[0] - pSelf[0];
        aDir[1] = pPos[1] - pSelf[1];
        aDir[2] = pPos[2] - pSelf[2];
        aDir[3] = pPos[3] - pSelf[3];
        bHaveDir = true;
    }
    if (bHaveDir)
    {
        if (*(int*)(pThis + 0x1C8) != 4)
            return;
        float fTime = *(float*)(pThis + 0x1D4) - sub_8254C568();
        *(float*)(pThis + 0x1D4) = fTime;
        if (fTime > g_f82BAB360)
            return;
        float fSelfHeading = sub_8213EF28(*(void**)(*(char**)(pThis + 0x58) + 0xC0));
        float fDiff = sub_82186D68(aDir) * g_f8207035C - fSelfHeading;
        if (fDiff > g_f82072F74)
            fDiff = fDiff - g_f820ED5EC;
        else if (fDiff < g_f820ED5E4)
            fDiff = fDiff + g_f820ED5EC;
        if (fDiff >= g_f82072F60)
        {
            *(int*)(pThis + 0x1C8) = 3;
            sub_8218FC80(g_f8207047C, g_f8207047C, pThis, pThis + 0x1AC, 0, 0, 1);
            return;
        }
        if (fDiff <= g_f820EDB64)
        {
            *(int*)(pThis + 0x1C8) = 2;
            sub_8218FC80(g_f8207047C, g_f8207047C, pThis, pThis + 0x1B8, 0, 0, 1);
            return;
        }
    }
    sub_8219F950(pThis);
    sub_8219F8D8(pThis);
}

// ---- vtable 8207E230 (cWanderFleeAgent ctor above) slots found by vtable scan; PROVISIONAL names ----
extern void sub_8219FC10(char* pThis);                 // retail 8219FC10
extern void sub_821970B0(char* pThis);                 // retail 821970B0
extern void sub_82197908(char* pThis, int nFlag);      // retail 82197908

// retail 8219F2F0 (PROVISIONAL name; vtable 8207E230 slot 9): runs the base handler, then sets the owner character's
// +0x18D0 bits 3..4 to 01 and clears byte +0xA80 of the owner's controller.
void cWanderFleeAgent_Slot9_8219F2F0(char* pThis)
{
    sub_821970B0(pThis);
    char* pCtl = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pChar = *(char**)(pCtl + 0x124);
    pChar = (pChar == 0) ? 0 : pChar - 0x20;
    pChar[0x18D0] = (char)((pChar[0x18D0] & 0xE7) | 8);
    pCtl[0xA80] = 0;
}

// retail 8219F3C0 (PROVISIONAL name; vtable 8207E230 slot 17): base handler, then (flag == 0) steps the +0x1C4 state:
// 2 -> 1; 3 -> set owner character +0x18D0 bits 3..4 to 01, clear +0xA80 of the controller, state = 1.
void cWanderFleeAgent_Slot17_8219F3C0(char* pThis, char bFlag)
{
    sub_82197908(pThis, bFlag);
    if (bFlag == 0)
    {
        sub_8219F950(pThis);
        if (*(int*)(pThis + 0x1C4) == 2)
            *(int*)(pThis + 0x1C4) = 1;
        if (*(int*)(pThis + 0x1C4) == 3)
        {
            char* pCtl = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
            char* pChar = *(char**)(pCtl + 0x124);
            pChar = (pChar == 0) ? 0 : pChar - 0x20;
            pChar[0x18D0] = (char)((pChar[0x18D0] & 0xE7) | 8);
            pCtl[0xA80] = 0;
            *(int*)(pThis + 0x1C4) = 1;
        }
    }
}

// retail 8219F468 (PROVISIONAL name; vtable 8207E230 slot 7): a pending state 1 with no flee target (+0x17C is 0 or 0x20)
// resets to 0; then runs 8219FC10, the update and the pedestrian-wander update.
extern void AI_cWanderFleeAgent_Update_8219F9C8(char* pThis);
extern void AI_cPedestrianWanderAgent_Update_821973B8(char* pThis);
void cWanderFleeAgent_Slot7_8219F468(char* pThis)
{
    if (*(int*)(pThis + 0x198) == 1 && (*(int*)(pThis + 0x17C) == 0 || *(int*)(pThis + 0x17C) == 0x20))
        *(int*)(pThis + 0x198) = 0;
    sub_8219FC10(pThis);
    AI_cWanderFleeAgent_Update_8219F9C8(pThis);
    AI_cPedestrianWanderAgent_Update_821973B8(pThis);
}

// Inlined "assign a null handle" on the handle at +0x170 (vtable 8207B734: +4 prev, +8 next, +0xC target): unlinks it and clears the target.
extern void AI_cPedestrianWanderAgent_Restart_82197000(char* pThis); // retail 82197000
extern void AI_cPedestrianWanderAgent_Reset_82196F40(char* pThis);   // retail 82196F40
extern float g_f82BAB360;                                            // retail 82BAB360
static void cWanderFleeAgent_ClearHandle(char* pHandle)
{
    if (*(int*)(pHandle + 0xC) != 0)
    {
        char* pPrev = *(char**)(pHandle + 4);
        char* pNext = *(char**)(pHandle + 8);
        *(char**)(pNext + 4) = pPrev;
        *(char**)(pPrev + 8) = pNext;
    }
    *(int*)(pHandle + 0xC) = 0;
}

// retail 8219F110 (PROVISIONAL name; vtable 8207E230 slot 21): resets the base state and clears the wander/flee state flags, handle and timers.
void cWanderFleeAgent_Slot21_8219F110(char* pThis)
{
    AI_cPedestrianWanderAgent_Reset_82196F40(pThis);
    *(int*)(pThis + 0x198) = 0;
    cWanderFleeAgent_ClearHandle(pThis + 0x170);
    pThis[0x190] = 0;
    *(float*)(pThis + 0x194) = g_f82BAB360;
    pThis[0x19C] = 0;
    pThis[0x156] = 0;
    pThis[0x155] = 0;
    pThis[0x157] = 0;
    pThis[0x15B] = 0;
    *(float*)(pThis + 0x1D4) = g_f82BAB360;
    *(int*)(pThis + 0x1C8) = 0;
    *(int*)(pThis + 0x1C4) = 0;
    pThis[0x159] = 1;
}

// retail 8219F210 (PROVISIONAL name; vtable 8207E230 slot 8): restarts the base state and clears the handle, timers and flag.
void cWanderFleeAgent_Slot8_8219F210(char* pThis)
{
    AI_cPedestrianWanderAgent_Restart_82197000(pThis);
    *(int*)(pThis + 0x198) = 0;
    cWanderFleeAgent_ClearHandle(pThis + 0x170);
    *(int*)(pThis + 0x1C8) = 0;
    *(float*)(pThis + 0x1D4) = g_f82BAB360;
    *(int*)(pThis + 0x1C4) = 0;
    pThis[0x15A] = 0;
}

// retail 8219FC10 (PROVISIONAL name): state 3 -> once the owner character's flag (+0x53C bit 3) is set, sets its +0x18D0 bits 3..4 to 01,
// clears the controller's +0xA80 and moves to state 2; state 2 -> once the flag is clear, moves to state 3 and starts the 0x1A0 animation.
void sub_8219FC10(char* pThis)
{
    if (*(int*)(pThis + 0x1C4) == 3)
    {
        char* pCtl = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pChar = *(char**)(pCtl + 0x124);
        pChar = (pChar == 0) ? 0 : pChar - 0x20;
        if ((pChar[0x53C] & 8) != 0)
        {
            pChar = *(char**)(pCtl + 0x124);
            pChar = (pChar == 0) ? 0 : pChar - 0x20;
            pChar[0x18D0] = (char)((pChar[0x18D0] & 0xE7) | 8);
            pCtl[0xA80] = 0;
            *(int*)(pThis + 0x1C4) = 2;
        }
    }
    if (*(int*)(pThis + 0x1C4) == 2)
    {
        char* pCtl = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pChar = *(char**)(pCtl + 0x124);
        pChar = (pChar == 0) ? 0 : pChar - 0x20;
        if ((pChar[0x53C] & 8) == 0)
        {
            *(int*)(pThis + 0x1C4) = 3;
            sub_8218FC80(g_f8207047C, g_f8207047C, pThis, pThis + 0x1A0, 1, 0, 1);
        }
    }
}

extern void sub_82196BF0(void* pThis); // retail 82196BF0
// retail 8219EE10 (PROVISIONAL name): cWanderFleeAgent scalar deleting destructor
void* cWanderFleeAgent_DeletingDtor_8219EE10(char* pThis, unsigned nFlags)
{
    char* pNode = pThis + 0x170;
    *(int*)pNode = (int)Vtbl_8207B734;
    if (*(int*)(pNode + 0xC))
    {
        *(int*)(*(char**)(pNode + 8) + 4) = *(int*)(pNode + 4);
        *(int*)(*(char**)(pNode + 4) + 8) = *(int*)(pNode + 8);
    }
    *(int*)pNode = 0x820E5958;
    sub_82196BF0(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

extern void cPedestrianWanderAgent_Slot3_82196C88(char* pThis);

// retail 8219EEC0: vtable 8207E230 slot 3 (PROVISIONAL name): pedestrian wander checksum plus the flee members.
void cWanderFleeAgent_Slot3_8219EEC0(char* pThis)
{
    cPedestrianWanderAgent_Slot3_82196C88(pThis);
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);

    *pSum = (double)(__int64)*(int*)(pThis + 0x198) + *pSum;
    *pCount = *pCount + 1;
    for (int i = 0x180; i <= 0x188; i += 4)
    {
        *pSum = *(float*)(pThis + i) + *pSum;
        *pCount = *pCount + 1;
    }

    char* pTarget = *(char**)(pThis + 0x17C);
    if (pTarget && pTarget - 0x20)
    {
        pTarget = *(char**)(pThis + 0x17C);
        char* pObj = (pTarget ? pTarget - 0x20 : 0) + 0x18;
        typedef int (*tId)(void*);
        int nId = (*(tId**)pObj)[1](pObj);
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)nId + *pSum;
    }
    else
    {
        short* pMissing = (short*)(pThis + 0x48);
        *pCount = *pCount + 1;
        *pMissing = *pMissing - 1;
        *pSum = (double)(__int64)*pMissing + *pSum;
    }

    double dRest = *(float*)(pThis + 0x1D4) + *(float*)(pThis + 0x1D0);
    dRest += *(float*)(pThis + 0x1CC);
    dRest += (double)(__int64)*(int*)(pThis + 0x1C8);
    dRest += (double)(__int64)*(int*)(pThis + 0x1C4);
    *pCount = *pCount + 5;
    *pSum = dRest + *pSum;

    for (int n = 0x1A0; n <= 0x1B8; n += 0xC)
    {
        *pCount = *pCount + 1;
        int nTriple = *(int*)(pThis + n + 8) + *(int*)(pThis + n + 4) + *(int*)(pThis + n);
        *pSum = (double)(__int64)nTriple + *pSum;
    }
}

extern char* g_pAiMgr82DE2368;       // retail 82DE2368
extern float g_fRandScale820ED814;  // retail 820ED814

// retail 8219F8D8 - PROVISIONAL name: in state 1 switches to state 4 and rolls a random float in [+0x1CC, +0x1D0] into +0x1D4
// using the cAiManager LCG (seed +0x23C, clears +0x240)
void AI_cWanderFleeAgent_PickRandomTime_8219F8D8(char* pThis)
{
    if (*(int*)(pThis + 0x1C8) != 1)
        return;
    float fMin = *(float*)(pThis + 0x1CC);
    float fRange = *(float*)(pThis + 0x1D0) - fMin;
    *(int*)(pThis + 0x1C8) = 4;
    char* pMgr = g_pAiMgr82DE2368;
    *(int*)(pMgr + 0x240) = 0;
    unsigned int nSeed = *(unsigned int*)(pMgr + 0x23C) * 0x41C64E6Du + 0x3039;
    *(unsigned int*)(pMgr + 0x23C) = nSeed;
    unsigned int nRand = (nSeed >> 16) & 0x7FFF;
    *(float*)(pThis + 0x1D4) = ((float)nRand * fRange) * g_fRandScale820ED814 + fMin;
}

// retail 8219F950 - PROVISIONAL name: ends the flee: in states 2/3 sets bits 3..4 of the character flag byte (+0x18D0 via
// brain+0x124) and clears brain+0xA80; states 2/3/4 return to state 1
void AI_cWanderFleeAgent_StopFlee_8219F950(char* pThis)
{
    int nState = *(int*)(pThis + 0x1C8);
    if (nState == 2 || nState == 3) {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pChar = *(char**)(pBrain + 0x124);
        pChar = pChar != 0 ? pChar - 0x20 : 0;
        unsigned char* pFlags = (unsigned char*)(pChar + 0x1430 + 0x4A0);
        *pFlags = (*pFlags & 0xE7) | 8;
        pBrain[0xA80] = 0;
    }
    nState = *(int*)(pThis + 0x1C8);
    if (nState == 2 || nState == 3 || nState == 4)
        *(int*)(pThis + 0x1C8) = 1;
}
