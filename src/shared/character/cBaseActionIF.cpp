#include <xtl.h>
#include <xboxmath.h>
#include <math.h>
#include <string.h>
// cBaseActionIF (z:\rtw\depts\prog\libraries\shared\character\cBaseActionIF.h) - raw-offset functional pass.
// this+0x10 = owning character interface; character+0x104 = character object. Asserts (L"Character") compiled out.

#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "character/cActionMsg.h"
#include "fundamental/Vector.h"
#include "hud/cHud.h"
#include "ai/cSpatialQuery.h"

using namespace Fun_Runtime;
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern char* g_p82DE3EA0; // retail 82DE3EA0

// retail 822DEE38: non-zero when the character can take input (this+0x10 = owning character interface, so a cBaseActionIF member).
char sub_822DEE38(void* pThis)
{
    typedef char (*tQuery)(void*);
    char* p = (char*)pThis;
    char* pObj = *(char**)(*(char**)(p + 0x10) + 0x104);
    if (!*(int*)(pObj + 0xC4))
        return 1;
    int nMode = *(int*)(g_p82DE3EA0 + 0x14);
    if ((nMode == 2 || nMode == 3) && !(*(int*)(p + 0x20) & 0x20000000))
        return (*(tQuery**)pObj)[0xE4 / 4](pObj) != 0;
    char* pSub = pObj + 0x18;
    return (*(tQuery**)pSub)[0x8 / 4](pSub) != 0;
}

extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller


// retail 822DF360 - PROVISIONAL name: true unless the character is flagged and moving laterally slower than threshold
bool AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    char* pObj = *(char**)(pChar + 0x104);
    if ((pObj[0x53C] & 0x40) == 0 || (pChar[0x495] & 4) != 0)
        return true;
    char* pVec = ((char*(*)(void*))VSLOT(*(void**)(pChar + 0x104), 0xBC))(*(void**)(pChar + 0x104));
    float f = *(float*)(pVec + 4);
    if (f < 0.0f)
        f = -f;
    return 0.26f < f;
}

// retail 822DF3F0 - PROVISIONAL name: true when 822DEE38 holds and the character vector at +0x1360 has squared length > 0.0001
bool AI_cBaseActionIF_HasInput_822DF3F0(char* pThis)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (sub_822DEE38(pThis) != 0)
    {
        const Vec3* pV = (const Vec3*)(((unsigned)pObj + 0x1360) & 0xFFFFFFF0);
        __vector4 vDot = XMVector3Dot(pV->m_Vector, pV->m_Vector);
        if (0.0001f < vDot.x)
            return true;
    }
    return false;
}

// retail 822DF460 - PROVISIONAL name: while the body's +0x530 exceeds 0.0001, probes along its vector scaled by
// fDist and reports a hit.
extern bool cCharacterMotion_ProbeHit_822BB748(char* p, float* pA, float* pB, char* pHitOut, char* pFilter);
extern float g_v8306F4A0[4];   // retail 8306F4A0

char sub_822DF460(char* pThis, float fDist)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(float*)(pBody + 0x530) <= 0.0001f)
        return 0;

    char* pSub = pBody + 0x20;
    __declspec(align(16)) float vFrom[4];
    ((void (*)(float*, char*))(*(void***)pSub)[0xC / 4])(vFrom, pSub);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    const float* pDir = ((const float* (*)(char*))(*(void***)pBody)[0xBC / 4])(pBody);

    __declspec(align(16)) float vSum[4];
    vSum[0] = vFrom[0] + pDir[0] * fDist;
    vSum[1] = vFrom[1] + pDir[1] * fDist;
    vSum[2] = vFrom[2] + pDir[2] * fDist;
    vSum[3] = vFrom[3] + pDir[3] * fDist;
    float vTo[4];
    memcpy(vTo, vSum, sizeof(vTo));

    __declspec(align(16)) float aHit[16];
    aHit[4] = 0.0f;
    aHit[5] = 0.0f;
    aHit[6] = 0.0f;
    aHit[8] = 0.0f;
    aHit[9] = 0.0f;
    aHit[10] = 0.0f;
    if (!cCharacterMotion_ProbeHit_822BB748(*(char**)(*(char**)(pThis + 0x10) + 0x104), vFrom, vTo, (char*)aHit, 0))
        return 0;
    float fDot = aHit[4] * g_v8306F4A0[0] + aHit[5] * g_v8306F4A0[1] + aHit[6] * g_v8306F4A0[2];
    // ORIGINAL BUG: the two tests cover every value, so any hit is accepted.
    return fDot < 0.2f || fDot > -0.2f;
}

// retail 822DF5F8 - PROVISIONAL name: below a height of -0.0001, casts a segment down and up from the body and
// reports whether it hits a surface whose normal points up by more than 0.1.
extern float Glob_82BAE734[];
extern float g_v8306F4A0[4];   // retail 8306F4A0
extern int TtcRayCast_CastSegment_82494600(const float* pFrom, const float* pTo, int nIgnore, int* pOut, int nOwner,
    int nUnused, int nArg9);

char sub_822DF5F8(char* pThis, float fDist)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    const float* pPos = ((const float* (*)(char*))(*(void***)pBody)[0xBC / 4])(pBody);
    __declspec(align(16)) float vOffset[4];
    vOffset[0] = pPos[0];
    vOffset[2] = pPos[2];
    vOffset[1] = pPos[1];
    vOffset[3] = 1.0f;
    if (vOffset[1] >= -0.0001f)
        return 0;

    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    vOffset[0] = Glob_82BAE734[4];
    vOffset[2] = Glob_82BAE734[4];
    char* pSub = pBody + 0x20;
    __declspec(align(16)) float vFrom[4];
    ((void (*)(float*, char*))(*(void***)pSub)[0xC / 4])(vFrom, pSub);

    __declspec(align(16)) float vSum[4];
    vSum[0] = vFrom[0] + vOffset[0] * fDist;
    vSum[1] = vFrom[1] + vOffset[1] * fDist;
    vSum[2] = vFrom[2] + vOffset[2] * fDist;
    vSum[3] = vFrom[3] + vOffset[3] * fDist;
    float vTo[4];
    memcpy(vTo, vSum, sizeof(vTo));

    __declspec(align(16)) int aHit[16];
    float* pNormal = (float*)(aHit + 4);
    pNormal[0] = 0.0f;
    pNormal[1] = 0.0f;
    pNormal[2] = 0.0f;
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int nOwner = ((int (*)(char*))(*(void***)pBody)[0x1A0 / 4])(pBody);
    if ((char)TtcRayCast_CastSegment_82494600(vFrom, vTo, 0x217AFF57, aHit, nOwner, 0, 0) == 0)
        return 0;
    return pNormal[0] * g_v8306F4A0[0] + pNormal[1] * g_v8306F4A0[1] + pNormal[2] * g_v8306F4A0[2] > 0.1f;
}


// retail 822E14F0 - PROVISIONAL name: sets flag +0x6E and issues virtual 0x434 with (virtual 0x2C0 << 16 | this+0x24)
void AI_cBaseActionIF_Issue_822E14F0(char* pThis)
{
    pThis[0x6E] = 1;
    void* pObj = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    int nHi = ((int(*)(void*))VSLOT(pObj, 0x2C0))(pObj);
    ((void(*)(void*, unsigned, int))VSLOT(pObj, 0x434))(pObj, (nHi << 16) | *(unsigned*)(pThis + 0x24), 1);
}

extern void sub_822DEFD0(char* pThis); // retail 822DEFD0 (declared only)
extern void sub_822E1D20(char* pThis);                              // retail 822E1D20, declared only
extern void sub_822BA470(char* pBody);                              // retail 822BA470, declared only
extern void sub_822E1A28(char* pThis, int nArg1, int nArg2);        // retail 822E1A28, declared only

// retail 822E17B8 - PROVISIONAL name: dispatches the status byte (+0xA) of a message: 0xA runs 822E1A28 if the body flag +0xBB bit 0 is set, 0xB runs 822BA470 if the body has +0x934, 0xC runs 822E1D20; 0xA is cleared afterwards
void AI_cBaseActionIF_HandleStatusMsg_822E17B8(char* pThis, char* pMsg)
{
    unsigned char nStatus = *(unsigned char*)(pMsg + 0xA);
    if (nStatus == 0xA)
    {
        if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1)
            sub_822E1A28(pThis, 0, 0);
        *(unsigned char*)(pMsg + 0xA) = 0;
    }
    else if (nStatus == 0xB)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (*(int*)(pBody + 0x934) != 0)
            sub_822BA470(pBody);
        *(unsigned char*)(pMsg + 0xA) = 0;
    }
    else if (nStatus == 0xC)
    {
        sub_822E1D20(pThis);
        *(unsigned char*)(pMsg + 0xA) = 0;
    }
}

extern void sub_82257E20(int nA, int nB, float fA, int nC);   // retail 82257E20 (plays a UI sound/effect)

// retail 822E1E88 - PROVISIONAL name: plays effect 0x21 with the value when the body's +0x234B byte is < 3 and the value exceeds 0x18; clears *pOut when it exceeds 0x18
void AI_cBaseActionIF_CheckValue_822E1E88(char* pThis, int* pOut, int nUnused, short nValue)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(unsigned char*)(pBody + 0x234B) < 3)
    {
        if (nValue > 0x18)
        {
            sub_82257E20(*(int*)(pBody + 0x184), 0x21, (float)nValue, 0);
            *pOut = 0;
        }
    }
    else if (nValue > 0x18)
    {
        *pOut = 0;
    }
}


extern void cActionManager_DispatchMsg_822D68A8(char* pThis, sActionMsg* pMsg);
extern const char Glob_82089DF0[];   // retail 82089DF0 (message type)
extern const float Glob_820722DC;


extern bool AI_cBaseActionIF_SendKind8_822ECDE0(char* pThis);



// retail 822F7E20 - PROVISIONAL name: clear flag +0x40 and issue virtual 0x434 with (virtual 0x2C0 & 0xFFFF) << 16 | (character flag bit7 ? 2 : 1)
void AI_cBaseActionIF_IssueStance_822F7E20(char* pThis)
{
    pThis[0x40] = 0;
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    unsigned char bFlags = (unsigned char)pObj[0x234D];
    unsigned nHi = ((unsigned(*)(void*))VSLOT(pObj, 0x2C0))(pObj);
    void* pObj2 = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(void*, unsigned, int))VSLOT(pObj2, 0x434))(pObj2, ((nHi & 0xFFFF) << 16) | (unsigned)(((bFlags & 0x80) == 0 ^ 1) + 1), 1);
}


extern void cActionManager_SendMessage_822D67C0(char* pThis, sActionMsg* pMsg, int nKind);
extern const char Glob_8208B0FC[];
extern const float Glob_8206F394;

// retail 82311070 - PROVISIONAL name: send a kind-5 message (sub 7, status 4); when it succeeds, set the owner body's float at +0x598 via virtual 0x448
char AI_cBaseActionIF_SendKind5Body_82311070(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    if (msg.m_bStatus == 0)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pTarget = ((char*(*)(void*))VSLOT(pBody, 0x448))(pBody);
        *(float*)(pTarget + 0x598) = Glob_8206F394;
        return 1;
    }
    return 0;
}

extern char Glob_82E52AA5[];   // retail 82E52AA5 (state marker)


extern char sub_822DF1F8(char* pThis, int nArg); // retail 822DF1F8 (declared only)

// retail 82311288 - PROVISIONAL name: true when the owner may start this action given body/character flags and the requested kind (+0x14: 3 or 4)
char AI_cBaseActionIF_CanStart_82311288(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(*(char**)(pChar + 0x104) + 0x53C) & 0x40) == 0 || (*(unsigned char*)(pChar + 0x49A) & 0x10) == 0)
        return 0;
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        return sub_822DF1F8(pThis, 1);
    char bResult = sub_822DEE38(pThis) != 0;
    pChar = *(char**)(pThis + 0x10);
    bool bOk = true;
    if ((*(unsigned char*)(pChar + 0x496) & 2) != 0 || (*(unsigned char*)(pChar + 0x497) & 0x80) != 0 ||
        (*(unsigned char*)(pChar + 0x496) & 0x10) != 0)
        bOk = false;
    if (!bOk)
        bResult = 0;
    unsigned char bBit;
    if (*(int*)(pThis + 0x14) == 3)
        bBit = *(unsigned char*)(pChar + 0x49D) & 0x80;
    else
    {
        if (*(int*)(pThis + 0x14) != 4)
            return bResult;
        bBit = *(unsigned char*)(pChar + 0x49C) & 1;
    }
    if (bBit == 0)
        bResult = 0;
    return bResult;
}

extern char sub_822B2DA0(char* pThis, int nArg); // retail 822B2DA0 (declared only)

// retail 823113A0 - PROVISIONAL name: true when active and the body's sub-object (+0x540) check passes, unless idle in state 82E52AA5 with +0x24 clear
char AI_cBaseActionIF_IsActiveNotIdle_823113A0(char* pThis)
{
    if (((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0 ||
        sub_822B2DA0(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x540, 0) == 0)
        return 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA5 || pThis[0x24] != 0)
        return 1;
    return 0;
}

extern char sub_82311730(char* pThis); // retail 82311730 (declared only)
extern char sub_82311828(char* pThis); // retail 82311828 (declared only)
extern char sub_82311920(char* pThis); // retail 82311920 (declared only)
extern const char Glob_82089DA8[];

// retail 823114C8 - PROVISIONAL name: per-frame pending-request dispatch (short at +0x1A selects 1..4), then fire and clear the callback at +0x1C
void AI_cBaseActionIF_UpdateRequest_823114C8(char* pThis)
{
    char bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bDone = sub_82311730(pThis);
        break;
    case 2:
        bDone = sub_82311828(pThis);
        break;
    case 3:
        bDone = sub_82311920(pThis);
        break;
    case 4:
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 2;
        msg.m_bStatus = 1;
        msg.m_n0C = 1;
        msg.m_b10 = 0;
        msg.m_f14 = Glob_820722DC;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        bDone = 0;
        break;
    }
    default:
        goto lblCallback;
    }
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
lblCallback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 82311658 - PROVISIONAL name: on a status-5 message, if virtual 0x60 succeeds run 82311730 and clear the status
void AI_cBaseActionIF_HandleStatus5Msg_82311658(char* pThis, char* pMsg)
{
    if ((unsigned char)pMsg[0xA] == 5 && ((char(*)(void*))VSLOT(pThis, 0x60))(pThis) != 0)
    {
        sub_82311730(pThis);
        pMsg[0xA] = 0;
    }
}

// retail 823116C8 - PROVISIONAL name: on key event (state 1, code 0x17, value -1) set request 4, call virtual 0x1C and consume the event
void AI_cBaseActionIF_HandleKeyEvent_823116C8(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent == 1 && nCode == 0x17 && nValue == -1)
    {
        void* pFn = (*(void***)pThis)[0x1C / 4];
        *(short*)(pThis + 0x1A) = 4;
        ((void(*)(void*))pFn)(pThis);
        *pEvent = 0;
    }
}

// retail 82311A60 - PROVISIONAL name: choose the pending request from input state and the body's stick magnitudes (3 when input present, else 4)
void AI_cBaseActionIF_SelectRequest_82311A60(char* pThis)
{
    char bInput = AI_cBaseActionIF_HasInput_822DF3F0(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    short nReq;
    if (bInput == 0)
    {
        if (fabsf(*(float*)(pBody + 0x1048)) <= 0.001f)
            return;
        nReq = 4;
    }
    else
    {
        if (*(float*)(pBody + 0x530) <= 0.26f && fabsf(*(float*)(pBody + 0x1048)) <= 0.001f)
            return;
        nReq = 3;
    }
    *(short*)(pThis + 0x1A) = nReq;
}


// retail 82311C88 - PROVISIONAL name: fold the action's request fields into the owner body's running checksum (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_AccumulateChecksum_82311C88(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    #define ACCUM(expr) { char* pB = *(char**)(pOwner + 0x104); *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1; *(double*)(pB + 0x78) = (double)(expr) + *(double*)(pB + 0x78); }
    ACCUM(*(unsigned char*)(pThis + 0x58));
    ACCUM(*(unsigned char*)(pThis + 0x59));
    ACCUM(*(int*)(pThis + 0x40));
    ACCUM(*(unsigned char*)(pThis + 0x50));
    ACCUM(*(unsigned char*)(pThis + 0x52));
    ACCUM(*(unsigned char*)(pThis + 0x53));
    ACCUM(*(unsigned char*)(pThis + 0x54));
    ACCUM(*(float*)(pThis + 0x44));
    ACCUM(*(float*)(pThis + 0x48));
    ACCUM(*(float*)(pThis + 0x4C));
    #undef ACCUM
    sub_822DEFD0(pThis);
}


// retail 82312B40 - PROVISIONAL name: if the body accepts (virtual 0xC4) and the owner's flags allow it, call 822DF1F8(nArg) unless bSkip and the owner is in a skip state
void AI_cBaseActionIF_TryStart_82312B40(char* pThis, int nArg, char bSkip)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (((char(*)(void*))VSLOT(pBody, 0xC4))(pBody) == 0)
        return;
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x49A) & 2) == 0)
        return;
    unsigned char bFlags = *(unsigned char*)(pOwner + 0x496);
    if ((bFlags & 2) != 0 || (bFlags & 1) != 0 || (bFlags & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x497) & 0x80) != 0)
        return;
    if (bSkip != 0)
    {
        bool bState = false;
        if ((*(unsigned char*)(pOwner + 0x493) & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x492) & 0x20) != 0)
            bState = true;
        if (bState)
            return;
    }
    sub_822DF1F8(pThis, nArg);
}

// retail 82312CF8 - PROVISIONAL name: fold the action's request fields into the owner body's running checksum (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_AccumulateChecksum_82312CF8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    #define ACCUM(expr) { char* pB = *(char**)(pOwner + 0x104); *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1; *(double*)(pB + 0x78) = (double)(expr) + *(double*)(pB + 0x78); }
    ACCUM(*(unsigned char*)(pThis + 0x58));
    ACCUM(*(int*)(pThis + 0x40));
    ACCUM(*(unsigned char*)(pThis + 0x50));
    ACCUM(*(unsigned char*)(pThis + 0x52));
    ACCUM(*(unsigned char*)(pThis + 0x53));
    ACCUM(*(unsigned char*)(pThis + 0x54));
    ACCUM(*(float*)(pThis + 0x44));
    ACCUM(*(float*)(pThis + 0x48));
    ACCUM(*(float*)(pThis + 0x4C));
    #undef ACCUM
    sub_822DEFD0(pThis);
}


// retail 82313878 - PROVISIONAL name: like 82312B40 but requires the idle-state bit (0x49A bit0) and refuses when the owner is in a skip state
char AI_cBaseActionIF_TryStartIdle_82313878(char* pThis, int nArg)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bState = false;
    if ((*(unsigned char*)(pOwner + 0x493) & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x492) & 0x20) != 0)
        bState = true;
    if (bState)
        return 0;
    char* pBody = *(char**)(pOwner + 0x104);
    if (((char(*)(void*))VSLOT(pBody, 0xC4))(pBody) == 0)
        return 0;
    pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x49A) & 1) == 0)
        return 0;
    unsigned char bFlags = *(unsigned char*)(pOwner + 0x496);
    if ((bFlags & 2) != 0 || (bFlags & 1) != 0 || (bFlags & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x497) & 0x80) != 0)
        return 0;
    return sub_822DF1F8(pThis, nArg);
}

// retail 823147D8 - PROVISIONAL name: on a kind-1 message, if virtual 0x60 succeeds (or message flag 0x40 is set) request state 1, call virtual 0x1C and consume the message
void AI_cBaseActionIF_HandleKind1Msg_823147D8(char* pThis, char* pMsg)
{
    if (*(int*)(pMsg + 0xC) == 1)
    {
        char bOk = ((char(*)(void*))VSLOT(pThis, 0x60))(pThis);
        if (bOk != 0 || (*(unsigned char*)(pMsg + 0xB) & 0x40) != 0)
        {
            void* pFn = (*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 1;
            ((void(*)(void*))pFn)(pThis);
            *(int*)(pMsg + 0xC) = 0;
            pMsg[0xA] = 0;
        }
    }
}

extern char Glob_82E52AAB[];   // retail 82E52AAB (state marker)
extern void AI_cStateMachine2_Update2AB_82314C28(char* pThis); // retail 82314C28 (state handler)
extern void AI_cStateMachine2_Begin2D_82314BA8(char* pThis);

extern char sub_82314998(char* pThis); // retail 82314998 (declared only)
extern char AI_cBaseActionIF_SendKind5Hud_82314A98(char* pThis);
extern char AI_cStateMachine2_Enter82E52AAB_823148F8(char* pThis);

// retail 82314568 - PROVISIONAL name: per-frame pending-request dispatch for the 82E52AAB state family (1..5), then fire and clear the callback at +0x1C
void AI_cBaseActionIF_UpdateRequest2_82314568(char* pThis)
{
    char bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        float fLimit = *(float*)(pBody + 0x534);
        float fValue = ((float(*)(void*))VSLOT(pBody, 0x4A0))(pBody);
        if (fLimit <= fValue)
            bDone = AI_cStateMachine2_Enter82E52AAB_823148F8(pThis);
        else
            bDone = sub_82314998(pThis);
        break;
    }
    case 2:
        bDone = AI_cStateMachine2_Enter82E52AAB_823148F8(pThis);
        break;
    case 3:
        bDone = sub_82314998(pThis);
        break;
    case 4:
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pTarget = ((char*(*)(void*))VSLOT(pBody, 0x448))(pBody);
        *(float*)(pTarget + 0xA30) = 0.4f;
        *(unsigned char*)(pTarget + 0xA4C) |= 0x40;
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 2;
        msg.m_bStatus = 1;
        msg.m_n0C = 1;
        msg.m_b10 = 0;
        msg.m_f14 = Glob_820722DC;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        bDone = 0;
        break;
    }
    case 5:
        bDone = AI_cBaseActionIF_SendKind5Hud_82314A98(pThis);
        break;
    default:
        goto lblCallback;
    }
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
lblCallback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}


// retail 82314870 - PROVISIONAL name: on key event (state 1, code 0x2E, value -1) switch to the 82E52AAB state and consume the event
void AI_cBaseActionIF_HandleKeyEvent2E_82314870(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent == 1 && nCode == 0x2E && nValue == -1)
    {
        if (*(char**)(pThis + 4) != Glob_82E52AAB)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52AAB;
            *(void**)(pThis + 8) = (void*)AI_cStateMachine2_Update2AB_82314C28;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cStateMachine2_Begin2D_82314BA8(pThis);
        }
        *pEvent = 0;
    }
}

extern void cActionManager_ReleaseHandlersA_822DB7E8(char* pChar);
extern void sub_822D9730(char* pThis);   // retail 822D9730, declared only

// retail 823148F8 - PROVISIONAL name: enters the 82E52AAB state: releases the owner's handlers (unless bit 30 of +0x20), runs 822D9730 on the owner, and when the state changes installs the 82314C28 handler and runs 82314BA8. Returns 1.
char AI_cStateMachine2_Enter82E52AAB_823148F8(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AAB)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AAB;
        *(void**)(pThis + 8) = (void*)AI_cStateMachine2_Update2AB_82314C28;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        AI_cStateMachine2_Begin2D_82314BA8(pThis);
    }
    return 1;
}

// retail 82314BA8 - PROVISIONAL name: when the owner's flag bit 2 (+0x490) is set, sets the body's 0x448 object's float +0xA30 to 0.4f and bit 6 of +0xA4C; then owner+0x49E = 0x2D, owner+0x114 = +0x18
void AI_cStateMachine2_Begin2D_82314BA8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x490) & 4) != 0)
    {
        char* pBody = *(char**)(pOwner + 0x104);
        char* pObj = ((char*(*)(void*))VSLOT(pBody, 0x448))(pBody);
        *(unsigned int*)(pObj + 0xA30) = 0x3ECCCCCD;
        *(unsigned char*)(pObj + 0xA4C) |= 0x40;
    }
    unsigned short nId = *(unsigned short*)(pThis + 0x18);
    pOwner = *(char**)(pThis + 0x10);
    *(unsigned char*)(pOwner + 0x49E) = 0x2D;
    *(unsigned short*)(pOwner + 0x114) = nId;
}


extern cHud* g_pHud_82DE40A8;       // retail 82DE40A8 (PROVISIONAL name)
extern char* g_pUnknown82DE3F3C;

// retail 82314A98 - PROVISIONAL name: send a kind-5 message (sub 7, status 4) and, when the owner body is the linked one (82DE3F3C+0x124-0x20), post HUD message 0x3C; true when the message was accepted
char AI_cBaseActionIF_SendKind5Hud_82314A98(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    if (pBody == pLinked)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x3C;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return msg.m_bStatus == 0;
}


// Stack message dispatched through sub_822D67C0 (layout from the two senders below).

extern int sub_8248C698(void* pArg, int nHandle, int nA, int nB, int nC);

extern const char Glob_82089D9C[];
extern float g_afUnknown82BAE734[];
extern void sub_822ECED0(char* pThis, float* pA, float* pB, float* pC, char* pD); // retail 822ECED0, declared only

// retail 822ECDE0 - PROVISIONAL name: builds a kind-8 move message from sub_822ECED0 outputs, true when it reports status 0
// (kind-8 message layout differs from sActionMsg: 0x20 bytes with three floats at +0x0C)
bool AI_cBaseActionIF_SendKind8_822ECDE0(char* pThis)
{
    struct sMsg8
    {
        const void* m_pType;
        unsigned m_n04;
        unsigned char m_b08, m_b09, m_bStatus, m_b0B;
        float m_f0C, m_f10, m_f14;
        unsigned char m_b18, m_b19, m_b1A;
        unsigned m_n1C;
    } msg;
    char bD = 0;
    float fA = g_afUnknown82BAE734[4];
    float fB = g_afUnknown82BAE734[5];
    float fC = fA;
    sub_822ECED0(pThis, &fC, &fA, &fB, &bD);
    msg.m_pType = Glob_82089D9C;
    msg.m_n04 = 0;
    msg.m_b08 = 3;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_f0C = fB;
    msg.m_f10 = fC;
    msg.m_f14 = fA;
    msg.m_b18 = bD;
    msg.m_b19 = *(unsigned char*)(pThis + 0x50);
    msg.m_b1A = 0;
    msg.m_n1C = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), (sActionMsg*)&msg, 8);
    return msg.m_bStatus == 0;
}

// retail 822FA7C8 - PROVISIONAL name: queries the owner body (+0x104) with a 0x30-byte 0xFF-filled request buffer; true when
// the query returns 0
bool AI_cBaseActionIF_QueryBody_822FA7C8(char* pThis)
{
    char aRequest[0x30];
    char aScratch[0x10];
    char aOut[0x10];
    memset(aRequest, 0xFF, 0x30);
    memset(aScratch, 0xFF, 0x10);
    void* pOwner = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    void* pSub = *(void**)((char*)pOwner + 0x20);
    ((void (*)(void*, void*))(*(void***)pSub)[0xC / 4])(pSub, aOut);
    int nHandle = ((int (*)(void*))(*(void***)pOwner)[0x1A0 / 4])(pOwner);
    return (char)sub_8248C698(aRequest, *(int*)(pThis + 0x30), 0x28701, nHandle, 0) == 0;
}

// retail 82300AD8 - PROVISIONAL name: send kind-5 message, true when it reports status 0
bool AI_cBaseActionIF_SendKind5_82300AD8(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    return msg.m_bStatus == 0;
}

extern bool AI_cBaseActionIF_SendKind2_82315518(char* pThis);

// retail 82315430 - PROVISIONAL name: raises the character's flag 0x20 (after a vtbl+0x4C0 call when the owner reports vtbl+0x4E4),
// then sends kind 2 when the +0x121 bit 2 is clear and the +0x530 value is <= 0.26, otherwise kind 5
void AI_cBaseActionIF_SendKind2Or5_82315430(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    void** pOwnerVtbl = *(void***)(*(char**)(pChar + 0x104));
    if (((char (*)(void*))pOwnerVtbl[0x4E4 / 4])(*(void**)(pChar + 0x104)) != 0)
    {
        void* pOwner = *(void**)(*(char**)(pThis + 0x10) + 0x104);
        ((void (*)(void*, int, int))(*(void***)pOwner)[0x4C0 / 4])(pOwner, 1, 1);
    }
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x20;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 2) == 0
        && *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) <= 0.26f)
    {
        AI_cBaseActionIF_SendKind2_82315518(pThis);
        return;
    }
    AI_cBaseActionIF_SendKind5_82300AD8(pThis);
}

// retail 82315518 - PROVISIONAL name: send kind-2 message, true when it reports status 0
bool AI_cBaseActionIF_SendKind2_82315518(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_f14 = Glob_820722DC;
    msg.m_n0C = 1;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    msg.m_b08 = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    return msg.m_bStatus == 0;
}


extern const char Glob_82089DCC[];   // retail 82089DCC (message type)






// retail 822DF1F8 - PROVISIONAL name: input gate; true when 822DEE38 holds and the owner is not flagged (+0x20 bit 0x40000000), with the mode at +0x14 (3/4) additionally requiring owner bits +0x49D 0x80 / +0x49C 0x01
char AI_cBaseActionIF_CanTrigger_822DF1F8(char* pThis, unsigned char bArg)
{
    char bResult = 0;
    if (sub_822DEE38(pThis) != 0 && ((*(unsigned*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        bResult = 1;
    }
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char b496 = *(unsigned char*)(pOwner + 0x496);
    bool bBlocked = (b496 & 2) != 0 || (*(unsigned char*)(pOwner + 0x497) & 0x80) != 0 || (b496 & 0x10) != 0;
    if (bBlocked && bArg != 0)
    {
        bResult = 0;
    }
    int nMode = *(int*)(pThis + 0x14);
    if (nMode == 3)
    {
        if ((*(unsigned char*)(pOwner + 0x49D) & 0x80) == 0)
            return 0;
    }
    else if (nMode == 4)
    {
        if ((*(unsigned char*)(pOwner + 0x49C) & 1) == 0)
            return 0;
    }
    return bResult;
}


struct sActionMsgExt : sActionMsg
{
    unsigned char m_b18;        // +0x18
    unsigned char m_b19;        // +0x19
    unsigned char m_b1A;        // +0x1A
    unsigned m_n1C;             // +0x1C
};





// retail functions called from here whose owner classes are not yet evidenced (declared only).


// retail 82313608 - PROVISIONAL name: clears +0x59, restores the cached float +0x4C into the body's 0x448 object when +0x54, pings body+0x141C with virtual 0x118(1, 3, 4) when +0x5A, and when bArg dispatches a kind 8, 9 or 1 message depending on the owner flags; always returns 1
char AI_cBaseActionIF_Release2_82313608(char* pThis, unsigned char bArg)
{
    pThis[0x59] = 0;
    if (pThis[0x54])
    {
        float fVal = *(float*)(pThis + 0x4C);
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB) + 0xC0;
        *(float*)(pObj + 0x974) = fVal;
        pObj[0x98C] |= 0x20;
    }
    if (pThis[0x5A])
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pPtr = *(char**)(pBody + 0x141C);
        if (pPtr && (pPtr - 0x20) != 0)
        {
            char* pTarget = (pPtr != 0) ? pPtr - 0x20 : 0;
            ((void(*)(char*, int, int, int))(*(void***)pTarget)[0x118 / 4])(pTarget, 1, 3, 4);
        }
    }
    if (bArg)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        sActionMsg msg;
        if (*(unsigned char*)(pOwner + 0x120) & 0x80)
        {
            msg.m_pType = Glob_82089DF0;
            msg.m_n04 = 0;
            msg.m_b10 = 0;
            msg.m_n0C = 0;
            msg.m_b0B = (msg.m_b0B & 0x1F) | 0x40;
            msg.m_b08 = 8;
            msg.m_b09 = 2;
            msg.m_bStatus = 1;
            cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
            return 1;
        }
        if (*(int*)(pOwner + 0x1A4) != 0 && (*(unsigned char*)(pOwner + 0x121) & 0x20))
        {
            msg.m_pType = Glob_82089DCC;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_n0C = 0;
            msg.m_b0B = (msg.m_b0B & 0x1F) | 0x40;
            msg.m_b08 = 9;
            msg.m_bStatus = 1;
            cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
            return 1;
        }
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 1;
        msg.m_bStatus = 1;
        cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
    }
    return 1;
}


extern const char Glob_82089DC0[];

// retail 82304D60 - PROVISIONAL name: send kind-0x12 message (status 1, b08 6, n0C 5)
void AI_cBaseActionIF_SendKind12A_82304D60(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DC0;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 6;
    msg.m_n0C = 5;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 0x12);
}

// retail 82304DC8 - PROVISIONAL name: send kind-0x12 message (status 1, b08 6, n0C 6)
void AI_cBaseActionIF_SendKind12B_82304DC8(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DC0;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 6;
    msg.m_n0C = 6;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 0x12);
}

extern int sub_822C8BC8(int n);
extern int g_n8307107C;

// retail 823051C8 - PROVISIONAL name: when the owner's +0x234D bit 7 is set, stores global + sub_822C8BC8(owner+0x4D4) into character+0x128
void AI_cBaseActionIF_UpdateTimestamp_823051C8(char* pThis)
{
    char* pOwner = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(unsigned char*)(pOwner + 0x234D) & 0x80) != 0)
    {
        int n = sub_822C8BC8(*(int*)(pOwner + 0x4D4));
        *(int*)(*(char**)(pThis + 0x10) + 0x128) = g_n8307107C + n;
    }
}

// retail 82304CE0 - PROVISIONAL name: send kind-0x11 message (n0C = 10 + (bFlag != 0), b0B bit 7 set)
void AI_cBaseActionIF_SendKind11_82304CE0(char* pThis, unsigned char bFlag)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DC0;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b08 = 6;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    msg.m_n0C = (bFlag != 0) + 10;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 0x11);
}

extern const float g_fMax_82072F70;
extern const float g_fMin_820709BC;

// retail 82304E30 - PROVISIONAL name: stores clamp(this+0x44 / -owner->vtbl[0x350](), min, max) into this+0x70,
// then character+0x49E = 0x5C and character+0x114 = this+0x18
void AI_cBaseActionIF_ApplyClampedRatio_82304E30(char* pThis)
{
    float fNum = *(float*)(pThis + 0x44);
    void* pOwner = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    float fDen = ((float (*)(void*))(*(void***)pOwner)[0x350 / 4])(pOwner);
    float fRatio = fNum / -fDen;
    const float* pMax = &g_fMax_82072F70;
    const float* pMin = &g_fMin_820709BC;
    const float* pRes;
    if (fRatio > *pMax)
        pRes = pMax;
    else if (fRatio < *pMin)
        pRes = pMin;
    else
        pRes = &fRatio;
    *(float*)(pThis + 0x70) = *pRes;
    char* pChar = *(char**)(pThis + 0x10);
    *(unsigned char*)(pChar + 0x49E) = 0x5C;
    *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
}

struct sBlob16_82305A98 { long long a, b; };
extern void sub_822BAF90(void* pOwner, sBlob16_82305A98* pVal);
extern float g_f820722DC;

// retail 82305920: once only (this+0x24 == 0); when character+0x125 is 1 or 2 takes the owner's vtbl+0x150 vec, negates xyz, sets w = g_f820722DC
// and forwards it to 822BAF90; always sets this+0x24 = 1
void sub_82305920(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x24) != 0)
        return;
    char* pChar = *(char**)(pThis + 0x10);
    unsigned char nMode = *(unsigned char*)(pChar + 0x125);
    if (nMode == 1 || nMode == 2)
    {
        void* pOwner = *(void**)(pChar + 0x104);
        float* p = ((float* (*)(void*))(*(void***)pOwner)[0x150 / 4])(pOwner);
        float v[4];
        *(sBlob16_82305A98*)v = *(sBlob16_82305A98*)p;
        float fOne = g_f820722DC;
        float n[4];
        n[3] = fOne;
        n[0] = -v[0];
        n[1] = -v[1];
        n[2] = -v[2];
        sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), (sBlob16_82305A98*)n);
    }
    *(unsigned char*)(pThis + 0x24) = 1;
}

// retail 82305BB0 - PROVISIONAL name: picks animation code 0x78/0x79 from owner state, stores it at character+0x49E, then calls 82305920
void AI_cBaseActionIF_SelectAnim_82305BB0(char* pThis)
{
    void* pOwner = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    float fLimit = ((float (*)(void*))(*(void***)pOwner)[0x48C / 4])(pOwner);
    bool bOver = *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > fLimit;
    unsigned char nCode = 0x78;
    if (bOver || AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(pThis))
    {
        void* pOwner2 = *(void**)(*(char**)(pThis + 0x10) + 0x104);
        if (((char (*)(void*))(*(void***)pOwner2)[0x430 / 4])(pOwner2) == 0)
            nCode = 0x79;
    }
    char* pChar = *(char**)(pThis + 0x10);
    *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    *(unsigned char*)(pChar + 0x49E) = nCode;
    sub_82305920(pThis);
}

// retail 82305A98 - PROVISIONAL name: when this+0x24 is set and character+0x125 is 1 or 2, forwards the owner's vtbl+0x150 16-byte value to 822BAF90; always clears this+0x24
void AI_cBaseActionIF_ApplyOwnerVec_82305A98(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x24) != 0)
    {
        char* pChar = *(char**)(pThis + 0x10);
        unsigned char nMode = *(unsigned char*)(pChar + 0x125);
        if (nMode == 1)
        {
            void* pOwner = *(void**)(pChar + 0x104);
            sBlob16_82305A98* p = ((sBlob16_82305A98* (*)(void*))(*(void***)pOwner)[0x150 / 4])(pOwner);
            sBlob16_82305A98 v = *p;
            sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), &v);
        }
        else if (nMode == 2)
        {
            void* pOwner = *(void**)(pChar + 0x104);
            sBlob16_82305A98* p = ((sBlob16_82305A98* (*)(void*))(*(void***)pOwner)[0x150 / 4])(pOwner);
            sBlob16_82305A98 v = *p;
            sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), &v);
        }
        *(unsigned char*)(pThis + 0x24) = 0;
    }
}

// retail 82305818 - PROVISIONAL name: handles event kinds 0x75..0x79 (when pMsg[0] == 1 and nArg == -1) by setting this+0x1A to a state
// (0x75/0x76 -> 4, 0x77/0x79 -> 2 or 6, 0x78 -> 5 or 6 by character-owner +0x53C bit 6), calling vtbl+0x1C and clearing pMsg[0]
void AI_cBaseActionIF_HandleEvent_82305818(char* pThis, int* pMsg, int nKind, short nArg)
{
    if (pMsg[0] != 1)
        return;
    unsigned nIdx = nKind - 0x75;
    if (nIdx > 4)
        return;
    short nState;
    switch (nIdx)
    {
    case 0:
    case 1:
        if (nArg != -1)
            return;
        nState = 4;
        break;
    case 3:
        if (nArg != -1)
            return;
        nState = 5;
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40) == 0)
            nState = 6;
        break;
    default:
        if (nArg != -1)
            return;
        nState = 2;
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40) == 0)
            nState = 6;
        break;
    }
    *(short*)(pThis + 0x1A) = nState;
    ((void (*)(char*))(*(void***)pThis)[0x1C / 4])(pThis);
    pMsg[0] = 0;
}

extern char Glob_82E52A22[];
extern void cActionManager_TrySendBodyRequest_822DBD88(char* pThis, char* pTarget, int nArg1, int nArg2);

// retail 822DF2D8 - PROVISIONAL name: optionally switches to the 82E52A22 state (slots +8/+0xC = 82299000), then forwards to cActionManager_TrySendBodyRequest
void AI_cBaseActionIF_TrySendBodyRequest_822DF2D8(char* pThis, char* pTarget, int nArg1, int nArg2, bool bSwitchState)
{
    if (bSwitchState && *(char**)(pThis + 4) != Glob_82E52A22)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A22;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
    }
    cActionManager_TrySendBodyRequest_822DBD88(*(char**)(pThis + 0x10), pTarget, nArg1, nArg2);
}

extern char Glob_82E52A21[];
extern void cActionManager_ReleaseHandlersA_822DB7E8(char* pChar);
extern void cActionManager_ReleaseHandlersB_822DB8B8(char* pChar);

// retail 822DFD78 - PROVISIONAL name: exit handler of the 82E52A21 state; registers this at character+0xF4 (mode 3) or +0xF8 (mode 4), then sets flag 0x40000000
void AI_cBaseActionIF_StateExit2A21_822DFD78(char* pThis)
{
    int nMode = *(int*)(pThis + 0x14);
    if (nMode == 3)
    {
        char* pChar = *(char**)(pThis + 0x10);
        cActionManager_ReleaseHandlersA_822DB7E8(pChar);
        *(char**)(pChar + 0xF4) = pThis;
    }
    else if (nMode == 4)
    {
        char* pChar = *(char**)(pThis + 0x10);
        cActionManager_ReleaseHandlersB_822DB8B8(pChar);
        *(char**)(pChar + 0xF8) = pThis;
    }
    *(unsigned*)(pThis + 0x20) |= 0x40000000;
}

// retail 822DF0F8 - PROVISIONAL name: when flag 0x40000000 is set, switches to the 82E52A21 state (exit handler 822DFD78), clears the flag and calls vtbl+0x4C; otherwise clears +0x1A
void AI_cBaseActionIF_EnterState2A21_822DF0F8(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) & 0x40000000) != 0)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A21)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A21;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)AI_cBaseActionIF_StateExit2A21_822DFD78;
            *(unsigned*)(pThis + 0x20) &= ~0x40000000u;
        }
        ((void(*)(char*))(*(void***)pThis)[0x4C / 4])(pThis);
    }
    else
    {
        *(short*)(pThis + 0x1A) = 0;
    }
}

// retail 822DEF40 - PROVISIONAL name: switches to the 82E52A21 state (exit handler 822DFD78), clears flag 0x40000000 and calls vtbl+0x4C
void AI_cBaseActionIF_EnterState2A21B_822DEF40(char* pThis)
{
    if (*(char**)(pThis + 4) != Glob_82E52A21)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A21;
        *(void**)(pThis + 0xC) = (void*)AI_cBaseActionIF_StateExit2A21_822DFD78;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(unsigned*)(pThis + 0x20) &= ~0x40000000u;
    }
    ((void(*)(char*))(*(void***)pThis)[0x4C / 4])(pThis);
}

extern const float Glob_82071FE0;

// retail 823119F8 - PROVISIONAL name: sets state (+0x1A) to 2 when there is no input, or to 3 when the owner's +0x530 is below (owner+0x4D0)->+0x128
void AI_cBaseActionIF_SelectStateByInput_823119F8(char* pThis)
{
    short nState;
    if (!AI_cBaseActionIF_HasInput_822DF3F0(pThis))
    {
        nState = 2;
    }
    else
    {
        char* pOwner = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (!(*(float*)(pOwner + 0x530) < *(float*)(*(char**)(pOwner + 0x4D0) + 0x128)))
            return;
        nState = 3;
    }
    *(short*)(pThis + 0x1A) = nState;
}

// retail 822FAF28 - PROVISIONAL name: when moving/unflagged or the body query reports, stores 82071FE0 at +0x28, clears +0x34 and sets state (+0x1A) to 3
void AI_cBaseActionIF_EnterState3IfBusy_822FAF28(char* pThis)
{
    if (AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(pThis) || AI_cBaseActionIF_QueryBody_822FA7C8(pThis))
    {
        *(float*)(pThis + 0x28) = Glob_82071FE0;
        *(int*)(pThis + 0x34) = 0;
        *(short*)(pThis + 0x1A) = 3;
    }
}

extern char Glob_82E52AA9[];

// retail 82312548 - PROVISIONAL name: (re)starts the action: releases the owner's handlers unless bit 30 of +0x20 is set,
// and when +0x58 is set clears bit 1 of owner+0x120 and dispatches a type-8208B0FC message (b08 1, status 1); then stamps
// owner+0x49E = 0x7A and owner+0x114 = +0x18, sets +0x59/+0x5A, clears +0x5C, and switches to the 82E52AA9 state. Returns 1.
char sub_82312548(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char*)(pThis + 0x58) != 0)
    {
        sActionMsg msg;
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xFD;
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 1;
        msg.m_bStatus = 1;
        cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    }
    char* pOwner = *(char**)(pThis + 0x10);
    *(unsigned char*)(pOwner + 0x49E) = 0x7A;
    *(unsigned short*)(pOwner + 0x114) = *(unsigned short*)(pThis + 0x18);
    *(unsigned char*)(pThis + 0x59) = 1;
    *(unsigned char*)(pThis + 0x5A) = 1;
    *(unsigned char*)(pThis + 0x5C) = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA9)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AA9;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
    }
    return 1;
}
extern char Glob_82E52AAA[];

// retail 82313550 - PROVISIONAL name: sibling of 82312548 using ReleaseHandlersB: releases the owner's handlers unless bit 30
// of +0x20 is set, stamps owner+0x49F = 0x1B and owner+0x116 = +0x18, switches to the 82E52AAA state, sets +0x58/+0x59,
// clears +0x5B. Returns 1.
char sub_82313550(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    char* pOwner = *(char**)(pThis + 0x10);
    *(unsigned char*)(pOwner + 0x49F) = 0x1B;
    *(unsigned short*)(pOwner + 0x116) = *(unsigned short*)(pThis + 0x18);
    if (*(char**)(pThis + 4) != Glob_82E52AAA)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AAA;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
    }
    *(unsigned char*)(pThis + 0x58) = 1;
    *(unsigned char*)(pThis + 0x59) = 1;
    *(unsigned char*)(pThis + 0x5B) = 0;
    return 1;
}

// retail 82312F30 - PROVISIONAL name: per-frame update in state 1 (runs 82313550) or 2 (runs 82313608(this,1), then 822DF0F8);
// a non-zero result resets the state (+0x1A) to 0. Then fires and clears the callback at +0x1C.
void sub_82312F30(char* pThis)
{
    short nState = *(short*)(pThis + 0x1A);
    if (nState == 1)
    {
        if (sub_82313550(pThis) != 0)
            *(short*)(pThis + 0x1A) = 0;
    }
    else if (nState == 2 && AI_cBaseActionIF_Release2_82313608(pThis, 1) != 0)
    {
        *(short*)(pThis + 0x1A) = 0;
        AI_cBaseActionIF_EnterState2A21_822DF0F8(pThis);
    }
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)(void))*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 823134C8 - PROVISIONAL name: runs 82313550, then copies the parameter block fields (+0x1C, +0x20..0x28, +0x2C..0x30, +0x32) from pParams into +0x40..+0x56
void sub_823134C8(char* pThis, char* pParams)
{
    sub_82313550(pThis);
    *(int*)(pThis + 0x40) = *(int*)(pParams + 0x1C);
    *(unsigned char*)(pThis + 0x50) = *(unsigned char*)(pParams + 0x2C);
    *(unsigned char*)(pThis + 0x51) = *(unsigned char*)(pParams + 0x2D);
    *(unsigned char*)(pThis + 0x52) = *(unsigned char*)(pParams + 0x2E);
    *(unsigned char*)(pThis + 0x53) = *(unsigned char*)(pParams + 0x2F);
    *(unsigned char*)(pThis + 0x54) = *(unsigned char*)(pParams + 0x30);
    *(float*)(pThis + 0x44) = *(float*)(pParams + 0x20);
    *(float*)(pThis + 0x48) = *(float*)(pParams + 0x24);
    *(float*)(pThis + 0x4C) = *(float*)(pParams + 0x28);
    *(unsigned char*)(pThis + 0x56) = *(unsigned char*)(pParams + 0x32);
}

// retail 823130E8 - PROVISIONAL name: message handler. Kind 4: when virtual 0x54(1) accepts (or bit 30 of +0x20 is set) runs 823134C8 with the
// message's parameter block (msg+0x10). Kind 5: when bit 30 of +0x20 is set runs 82313608(this, 1). Handled messages get status (msg+0xA) cleared.
void sub_823130E8(char* pThis, char* pMsg)
{
    typedef char (*tAccept)(void*, int);
    int nKind = *(int*)(pMsg + 0xC);
    if (nKind == 4)
    {
        char bOk = (*(tAccept**)pThis)[0x54 / 4](pThis, 1);
        if (bOk == 0 && ((*(unsigned int*)(pThis + 0x20) >> 30) & 1) == 0)
            return;
        sub_823134C8(pThis, *(char**)(pMsg + 0x10));
    }
    else
    {
        if (nKind != 5)
            return;
        if (((*(unsigned int*)(pThis + 0x20) >> 30) & 1) != 0)
            AI_cBaseActionIF_Release2_82313608(pThis, 1);
    }
    *(unsigned char*)(pMsg + 0xA) = 0;
}

// True when the action's owner body (+0x10 -> +0x104) is the one linked at 82DE3F3C+0x124-0x20 (the local player's).
static bool CBaseActionIF_OwnerIsLinked(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLinked = 0;
    if (g_pUnknown82DE3F3C != 0 && *(int*)(g_pUnknown82DE3F3C + 0x124) != 0)
        pLinked = *(char**)(g_pUnknown82DE3F3C + 0x124) - 0x20;
    return pBody == pLinked;
}

extern char Glob_82E52AA7[];
extern char Glob_82E52AA8[];

// retail 82311730 - PROVISIONAL name: enters the 82E52AA7 state (owner+0x49E = 0x14, owner+0x114 = +0x18, update slot = 823119F8) after releasing the owner's handlers (unless bit 30 of +0x20); posts HUD message 0x2E when the owner is the linked body. Returns 1.
char sub_82311730(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AA7)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA7;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_SelectStateByInput_823119F8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x14;
        *(unsigned short*)(pOwner + 0x114) = nId;
    }
    if (CBaseActionIF_OwnerIsLinked(pThis))
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x2E;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return 1;
}

// retail 82311828 - PROVISIONAL name: as 82311730 for the 82E52AA8 state (owner+0x49E = 0x17, update slot = 82311A60, HUD message 0x2F). Returns 1.
char sub_82311828(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AA8)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA8;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_SelectRequest_82311A60;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x17;
        *(unsigned short*)(pOwner + 0x114) = nId;
    }
    if (CBaseActionIF_OwnerIsLinked(pThis))
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x2F;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return 1;
}

// retail 82311920 - PROVISIONAL name: sends a kind-7 message (status 4) to the owner, posts HUD message 0x2F when the owner is the linked body. Returns 0.
char sub_82311920(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    if (CBaseActionIF_OwnerIsLinked(pThis))
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x2F;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return 0;
}

extern char Glob_82E52AAD[];
extern void sub_82314D28(char* pThis);   // retail 82314D28 (82E52AAD state handler)

// retail 82314998 - PROVISIONAL name: enters the 82E52AAD state (owner+0x49E = 0x2F, owner+0x114 = +0x18, update slot = 82314D28) after releasing the owner's handlers and running 822D9730; posts HUD message 0x3B when the owner is the linked body. Returns 1.
char sub_82314998(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AAD)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AAD;
        *(void**)(pThis + 8) = (void*)sub_82314D28;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x2F;
        *(unsigned short*)(pOwner + 0x114) = nId;
    }
    if (CBaseActionIF_OwnerIsLinked(pThis))
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x3B;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return 1;
}

extern char sub_822CB7F0(char* pCtrl);                      // retail 822CB7F0 (declared only)
extern void sub_822A8FA0(char* pThis, int nArg1, int nArg2); // retail 822A8FA0 (cCharacterController.cpp)
extern void sub_822CB9A0(char* pCtrl, void* pOut, int nArg); // retail 822CB9A0 (declared only)
extern unsigned int g_n82D7AF4C;                             // retail 82D7AF4C

// retail 822E1D20 - PROVISIONAL name: when the body's controller (+0x934) is active (+0x524 set, +0x525 clear): sets owner+0x125 to 3 or 4 from 822CB7F0, runs 822A8FA0 on body+0x540, flags the controller (+0x52D = 1), runs 822CB9A0 and copies 82D7AF4C into controller+0x8B8
void sub_822E1D20(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pCtrl = *(char**)(*(char**)(pOwner + 0x104) + 0x934);
    if (pCtrl == 0)
        return;
    if (*(char*)(pCtrl + 0x524) == 0 || *(char*)(pCtrl + 0x525) != 0)
        return;
    pOwner[0x125] = sub_822CB7F0(pCtrl) != 0 ? 3 : 4;
    sub_822A8FA0(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x540, 1, 0);
    *(char*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x934) + 0x52D) = 1;
    float aOut[4]; // ORIGINAL BUG: passed to 822CB9A0 uninitialised (retail stack slot)
    sub_822CB9A0(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x934), aOut, 1);
    *(unsigned int*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x934) + 0x8B8) = g_n82D7AF4C;
}

extern bool sub_824D9A00(void* pThis, unsigned char nArg); // retail 824D9A00 (cVehicle.cpp)
extern bool sub_824D9CE0(void* pThis, unsigned char nArg); // retail 824D9CE0 (cVehicle.cpp)
extern void sub_824D9FB0(void* pThis, unsigned char nArg); // retail 824D9FB0 (cVehicle.cpp)

// retail 822E6FE0: with the owner's object at +0x19C, runs 824D9FB0 on the owner's entry (+0x12E) when 824D9A00 or 824D9CE0 accepts it.
void sub_822E6FE0(char* pThis)
{
    void* pObj = *(void**)(*(char**)(pThis + 0x10) + 0x19C);
    if (pObj)
    {
        if (sub_824D9A00(pObj, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E)) ||
            sub_824D9CE0(pObj, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E)))
            sub_824D9FB0(pObj, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E));
    }
}

// retail 822E7768 - PROVISIONAL name: runs 822E6FE0, calls virtual 0x5C(owner+0x19C, 0x2C, owner+0x12E), pings the linked body (body+0x141C - 0x20) with virtual 0x118(4, 0x11, 3), sets bit 2 of owner+0x121 and marks +0x5E
void sub_822E7768(char* pThis)
{
    typedef void (*tVirt5C)(void*, int, int, int);
    typedef void (*tVirt118)(void*, int, int, int);
    sub_822E6FE0(pThis);
    char* pOwner = *(char**)(pThis + 0x10);
    (*(tVirt5C**)pThis)[0x5C / 4](pThis, *(int*)(pOwner + 0x19C), 0x2C, *(unsigned char*)(pOwner + 0x12E));
    int nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (nLink != 0 && nLink != 0x20)
    {
        char* pLinked = (char*)(nLink - 0x20);
        (*(tVirt118**)pLinked)[0x118 / 4](pLinked, 4, 0x11, 3);
    }
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) |= 4;
    *(unsigned char*)(pThis + 0x5E) = 1;
}

extern char sub_82312640(char* pThis, int nArg);   // retail 82312640, declared only

// retail 823124D0 - PROVISIONAL name: runs 82312548, then stores bFlag at +0x58 and copies the parameter block fields (+0x1C, +0x20..0x28, +0x2C..0x30, +0x32) from pParams into +0x40..+0x56
void AI_cBaseActionIF_SetupFromParams_823124D0(char* pThis, char* pParams, unsigned char bFlag)
{
    sub_82312548(pThis);
    *(unsigned char*)(pThis + 0x58) = bFlag;
    *(int*)(pThis + 0x40) = *(int*)(pParams + 0x1C);
    *(unsigned char*)(pThis + 0x50) = *(unsigned char*)(pParams + 0x2C);
    *(unsigned char*)(pThis + 0x51) = *(unsigned char*)(pParams + 0x2D);
    *(unsigned char*)(pThis + 0x52) = *(unsigned char*)(pParams + 0x2E);
    *(unsigned char*)(pThis + 0x53) = *(unsigned char*)(pParams + 0x2F);
    *(unsigned char*)(pThis + 0x54) = *(unsigned char*)(pParams + 0x30);
    *(float*)(pThis + 0x44) = *(float*)(pParams + 0x20);
    *(float*)(pThis + 0x48) = *(float*)(pParams + 0x24);
    *(float*)(pThis + 0x4C) = *(float*)(pParams + 0x28);
    *(unsigned char*)(pThis + 0x56) = *(unsigned char*)(pParams + 0x32);
}

// retail 82311EF0 - PROVISIONAL name: in state 1 runs 82312548, in state 2 runs 82312640(this, 1); when it reports non-zero resets the state (+0x1A) to 0
void AI_cBaseActionIF_UpdateState12_82311EF0(char* pThis)
{
    short nState = *(short*)(pThis + 0x1A);
    char bDone;
    if (nState == 1)
        bDone = sub_82312548(pThis);
    else if (nState == 2)
        bDone = sub_82312640(pThis, 1);
    else
        return;
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
}

extern const float Glob_820722DC;

// retail 822FADB8 - PROVISIONAL name: dispatches a type-82089DCC message (b08 9, status 5, b0B bit 7 set, float 820722DC at +0xC); always returns true
bool AI_cBaseActionIF_DispatchMsg9_822FADB8(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DCC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b08 = 9;
    msg.m_bStatus = 5;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    *(float*)&msg.m_n0C = Glob_820722DC;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return true;
}

// retail 822FE988 - PROVISIONAL name: dispatches a type-8208B0FC message (b08 1, status 1); true when it reports status 0
bool AI_cBaseActionIF_DispatchMsg1_822FE988(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 1;
    msg.m_bStatus = 1;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return msg.m_bStatus == 0;
}

extern const char Glob_82089DF0[];

// retail 8230B670 - PROVISIONAL name: dispatches a type-82089DF0 message (b08 8, b09 5, status 0xB, b0B bit 6 set, float 820722DC at +0xC); always returns true
bool AI_cBaseActionIF_DispatchMsg8_8230B670(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b10 = 0;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x40;
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_b08 = 8;
    msg.m_b09 = 5;
    msg.m_bStatus = 0xB;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return true;
}

extern const char Glob_82089DA8[];

// retail 822FCD20 - PROVISIONAL name: sends a kind-2 type-82089DA8 message (b08 2, status 1, n0C 1, f14 820722DC); always returns true
bool AI_cBaseActionIF_SendKind2Msg_822FCD20(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_bStatus = 1;
    msg.m_n0C = 1;
    msg.m_f14 = Glob_820722DC;
    msg.m_b08 = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    return true;
}

void AI_cBaseActionIF_Release_822E75D0(char* pThis);   // retail 822E75D0, declared only
extern void sub_822E7768(char* pThis);   // retail 822E7768, declared only

// retail 8230BE10 - PROVISIONAL name: when flag 0x40000000 is set and character+0x120 has bit 4 set, calls vtbl+0x70; then EnterState2A21
void AI_cBaseActionIF_UpdateWithEnter2A21_8230BE10(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) & 0x40000000) != 0
        && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x10) == 0x10)
    {
        ((void(*)(char*))(*(void***)pThis)[0x70 / 4])(pThis);
    }
    AI_cBaseActionIF_EnterState2A21_822DF0F8(pThis);
}

// retail 822E3320 - PROVISIONAL name: when flag 0x40000000 is set, runs 822E75D0 (if +0x5D is clear) and 822E7768 (if +0x5E is clear); then EnterState2A21
void AI_cBaseActionIF_UpdateWithEnter2A21B_822E3320(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) & 0x40000000) != 0)
    {
        if (*(unsigned char*)(pThis + 0x5D) == 0)
            AI_cBaseActionIF_Release_822E75D0(pThis);
        if (*(unsigned char*)(pThis + 0x5E) == 0)
            sub_822E7768(pThis);
    }
    AI_cBaseActionIF_EnterState2A21_822DF0F8(pThis);
}

// retail 822DF1E8 - PROVISIONAL name: clears the state (+0x1A) and the field at +0x1C
void AI_cBaseActionIF_ClearStateFields_822DF1E8(char* pThis)
{
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822E1798 - PROVISIONAL name: runs 822BA470 on the character object when its +0x934 field is non-zero
void AI_cBaseActionIF_CallBodyIfSet_822E1798(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(int*)(pBody + 0x934) == 0)
        return;
    sub_822BA470(pBody);
}

extern void sub_82304A98(char* pThis, unsigned char bArg1, int nArg2, int nArg3); // retail 82304A98, declared only

// retail 82304EE0 - PROVISIONAL name: calls 82304A98(this, 1, 1, 0)
void AI_cBaseActionIF_CallDefault_82304EE0(char* pThis)
{
    sub_82304A98(pThis, 1, 1, 0);
}

// retail 82305140 - PROVISIONAL name: stores 0x62 at owner +0x49E and copies the halfword at +0x18 to owner +0x114
void AI_cBaseActionIF_StoreOwnerCode_82305140(char* pThis)
{
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    char* pOwner = *(char**)(pThis + 0x10);
    *(unsigned char*)(pOwner + 0x49E) = 0x62;
    *(unsigned short*)(pOwner + 0x114) = nVal;
}

// retail 82305158 - PROVISIONAL name: sets state 4 unless the body flag 0x80 (+0x234D) is set or owner bit 1 (+0x121) is clear
void AI_cBaseActionIF_EnterState4IfFlag_82305158(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x234D) & 0x80) != 0)
        return;
    if ((*(unsigned char*)(pOwner + 0x121) & 2) == 0)
        return;
    *(short*)(pThis + 0x1A) = 4;
}

// retail 82305190 - PROVISIONAL name: sets state 3 unless the body flag 0x80 (+0x234D) is set or owner bit 1 (+0x121) is clear
void AI_cBaseActionIF_EnterState3IfFlag_82305190(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x234D) & 0x80) != 0)
        return;
    if ((*(unsigned char*)(pOwner + 0x121) & 2) == 0)
        return;
    *(short*)(pThis + 0x1A) = 3;
}

// retail 82305B60 - PROVISIONAL name: clears +0x24, the state (+0x1A) and the field at +0x1C
void AI_cBaseActionIF_ClearStateFields2_82305B60(char* pThis)
{
    *(unsigned char*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 82305B78 - PROVISIONAL name: copies owner fields +0x126 (sign-extended), +0x125, +0x124, +0x12C into an output record (+0xC, +0xA, +0xB, +0x14)
void AI_cBaseActionIF_FillOwnerRecord_82305B78(char* pThis, char* pOut)
{
    *(int*)(pOut + 0xC) = *(short*)(*(char**)(pThis + 0x10) + 0x126);
    *(unsigned char*)(pOut + 0xA) = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x125);
    *(unsigned char*)(pOut + 0xB) = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x124);
    *(unsigned short*)(pOut + 0x14) = *(unsigned short*)(*(char**)(pThis + 0x10) + 0x12C);
}

extern float g_f82071E28; // retail 82071E28

// retail 82311448 - PROVISIONAL name: sets state 4 when the body float at +0x530 exceeds g_f82071E28
void AI_cBaseActionIF_EnterState4IfAbove_82311448(char* pThis)
{
    if (*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > g_f82071E28)
        *(short*)(pThis + 0x1A) = 4;
}

// retail 82311470 - PROVISIONAL name: sets state 6 when the body float at +0x530 exceeds g_f82071E28
void AI_cBaseActionIF_EnterState6IfAbove_82311470(char* pThis)
{
    if (*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > g_f82071E28)
        *(short*)(pThis + 0x1A) = 6;
}

// retail 82313858 - PROVISIONAL name: points the output record (+4) at this+0x24, copies byte +0x58 to out +9 and clears it
void AI_cBaseActionIF_TakeFlag58_82313858(char* pThis, char* pOut)
{
    unsigned char b = *(unsigned char*)(pThis + 0x58);
    *(char**)(pOut + 4) = pThis + 0x24;
    *(unsigned char*)(pOut + 9) = b;
    *(unsigned char*)(pThis + 0x58) = 0;
}

// retail 82314B70 - PROVISIONAL name: when body byte +0x370 is set and owner bit 8 (+0x49A) is set, tail-calls CanTrigger(this, 1); otherwise 0
char AI_cBaseActionIF_CanTriggerIfArmed_82314B70(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x370) == 0)
        return 0;
    if ((*(unsigned char*)(pOwner + 0x49A) & 8) == 0)
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

extern char Glob_82E52AA7[]; // retail 82E52AA7 (state marker)
extern char Glob_82E52AA8[]; // retail 82E52AA8 (state marker)
extern float g_f82071FE0;    // retail 82071FE0
extern float g_f82BADF60;    // retail 82BADF60

// retail 82304FB0 - PROVISIONAL name: calls 82304A98(this, a, a, b) where a = (+0x86 set and body flag 0x40 at +0x53C clear) and b = (body flag 0x40 set or body +0x370 set)
void AI_cBaseActionIF_CallFromBodyFlags_82304FB0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    unsigned char bA;
    if (*(unsigned char*)(pThis + 0x86) != 0 && (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40) == 0)
        bA = 1;
    else
        bA = 0;
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int nB;
    if ((*(unsigned char*)(pBody + 0x53C) & 0x40) != 0 || *(unsigned char*)(pBody + 0x370) != 0)
        nB = 1;
    else
        nB = 0;
    sub_82304A98(pThis, bA, bA, nB);
}

// retail 823050D8 - PROVISIONAL name: calls 82304A98(this, a, 1, b) where a = (+0x86 set and body flag 0x40 at +0x53C clear) and b = (body flag 0x40 set or body +0x370 set)
void AI_cBaseActionIF_CallFromBodyFlags2_823050D8(char* pThis)
{
    unsigned char bA;
    if (*(unsigned char*)(pThis + 0x86) != 0 && (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40) == 0)
        bA = 1;
    else
        bA = 0;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int nB;
    if ((*(unsigned char*)(pBody + 0x53C) & 0x40) != 0 || *(unsigned char*)(pBody + 0x370) != 0)
        nB = 1;
    else
        nB = 0;
    sub_82304A98(pThis, bA, 1, nB);
}

// retail 823115F8 - PROVISIONAL name: sets bit 0x8 of the output byte +1 in state 82E52AA7, or bit 0x4 in state 82E52AA8
void AI_cBaseActionIF_FlagOutputByState_823115F8(char* pThis, char* pOut)
{
    char* pState = *(char**)(pThis + 4);
    if (pState == Glob_82E52AA7)
    {
        *(unsigned char*)(pOut + 1) |= 8;
        return;
    }
    if (pState == Glob_82E52AA8)
        *(unsigned char*)(pOut + 1) |= 4;
}

// retail 823137F8 - PROVISIONAL name: resets the request fields (+0x40..+0x59 flags and floats) and the state (+0x1A/+0x1C)
void AI_cBaseActionIF_ResetRequestFields_823137F8(char* pThis)
{
    float fA = g_f82071FE0;
    *(unsigned char*)(pThis + 0x58) = 0;
    *(unsigned char*)(pThis + 0x59) = 0;
    *(unsigned char*)(pThis + 0x5A) = 0;
    *(unsigned char*)(pThis + 0x5B) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(float*)(pThis + 0x44) = g_f82BADF60;
    *(unsigned char*)(pThis + 0x50) = 0;
    *(float*)(pThis + 0x48) = fA;
    *(unsigned char*)(pThis + 0x51) = 0;
    *(float*)(pThis + 0x4C) = fA;
    *(unsigned char*)(pThis + 0x52) = 0;
    *(unsigned char*)(pThis + 0x53) = 0;
    *(unsigned char*)(pThis + 0x54) = 0;
    *(unsigned char*)(pThis + 0x55) = 0;
    *(unsigned char*)(pThis + 0x56) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 82314780 - PROVISIONAL name: when body flag 0x40 (+0x53C) is set and +0x370 is clear picks state 5 (float +0x530 above 82071E28) or 4, then tail-calls virtual slot 0x50
void AI_cBaseActionIF_PickStateThenSlot50_82314780(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(unsigned char*)(pBody + 0x53C) & 0x40) != 0 && *(unsigned char*)(pBody + 0x370) == 0)
    {
        short nState = 5;
        if (!(*(float*)(pBody + 0x530) > g_f82071E28))
            nState = 4;
        *(short*)(pThis + 0x1A) = nState;
    }
    ((void (*)(char*))VSLOT(pThis, 0x50))(pThis);
}

extern char Glob_82E52A5E[];  // retail 82E52A5E (state marker)
extern char Glob_82E52A5F[];  // retail 82E52A5F (state marker)
extern char Glob_82E52A79[];  // retail 82E52A79 (state marker)
extern char Glob_82E52A7A[];  // retail 82E52A7A (state marker)
extern char Glob_82E52AA6[];  // retail 82E52AA6 (state marker)
extern void sub_822FAE50();   // retail 822FAE50 (state exit handler)

// retail 822FAAD8 - PROVISIONAL name: when the owner's +0x1A4 is set, releases handlers (B, unless bit 30 of +0x20) and enters the 82E52A5E state (update/exit = 82299000); owner+0x49F = 0x12. Returns whether it was set.
char AI_cBaseActionIF_Enter2A5E_822FAAD8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x1A4) == 0)
        return 0;
    if ((*(unsigned*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersB_822DB8B8(pOwner);
    if (*(char**)(pThis + 4) != Glob_82E52A5E)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A5E;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x49F) = 0x12;
        *(unsigned short*)(*(char**)(pThis + 0x10) + 0x116) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

// retail 822FAB90 - PROVISIONAL name: as 822FAAD8 for the 82E52A5F state: sets +0x24 = 1 and +0x34 = 1, +0x38 = g_f82071FE0, exit handler 822FAE50; owner+0x49F = 0x13
char AI_cBaseActionIF_Enter2A5F_822FAB90(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x1A4) == 0)
        return 0;
    if ((*(unsigned*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersB_822DB8B8(pOwner);
    *(unsigned char*)(pThis + 0x24) = 1;
    if (*(char**)(pThis + 4) != Glob_82E52A5F)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A5F;
        *(int*)(pThis + 0x34) = 1;
        *(float*)(pThis + 0x38) = g_f82071FE0;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_822FAE50;
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x49F) = 0x13;
        *(unsigned short*)(*(char**)(pThis + 0x10) + 0x116) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

// retail 82311138 - PROVISIONAL name: releases handlers (A, unless bit 30 of +0x20), clears +0x24 and enters the 82E52AA5 state (update 82311448, exit 82299000); owner+0x49E = 0x19. Returns 1.
char AI_cBaseActionIF_Enter2AA5_82311138(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    *(unsigned char*)(pThis + 0x24) = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA5)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AA5;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_EnterState4IfAbove_82311448;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x49E) = 0x19;
        *(unsigned short*)(*(char**)(pThis + 0x10) + 0x114) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

// retail 823111E0 - PROVISIONAL name: as 82311138 for the 82E52AA6 state (update 82311470); owner+0x49E = 0x1A
char AI_cBaseActionIF_Enter2AA6_823111E0(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    *(unsigned char*)(pThis + 0x24) = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA6)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AA6;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_EnterState6IfAbove_82311470;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x49E) = 0x1A;
        *(unsigned short*)(*(char**)(pThis + 0x10) + 0x114) = *(unsigned short*)(pThis + 0x18);
    }
    return 1;
}

// retail 82305568 - PROVISIONAL name: fills the request record: byte +7 |= 0x80; +6 |= 4 unless the state is 82E52A79/82E52A7A; +4 |= 1 and masks the flag bytes +8..+0xC (+8 gets bit 7)
void AI_cBaseActionIF_FillRequestFlags_82305568(char* pThis, unsigned char* pOut)
{
    pOut[7] |= 0x80;
    if (*(char**)(pThis + 4) != Glob_82E52A79 && *(char**)(pThis + 4) != Glob_82E52A7A)
        pOut[6] |= 4;
    unsigned char b8 = pOut[8];
    unsigned char b9 = pOut[9];
    unsigned char bA = pOut[0xA];
    unsigned char bB = pOut[0xB];
    unsigned char bC = pOut[0xC];
    pOut[4] |= 1;
    b8 &= 0x3B;
    b9 &= 0xEE;
    bA &= 0xE3;
    bB &= 0xDF;
    b8 |= 0x80;
    pOut[9] = b9;
    pOut[0xA] = bA;
    pOut[0xB] = bB;
    pOut[8] = b8;
    pOut[0xC] = bC & 0xBE;
}

// retail 82314700 - PROVISIONAL name: fills the request record flag bytes (+1 |= 0x40, +8 |= 0x80, clears bits in +9/+A/+B/+C; when body+0x370 is set also clears +8 bit 5 and +9 bit 4) and sets owner+0x120 bit 3
void AI_cBaseActionIF_FillRequestFlags2_82314700(char* pThis, unsigned char* pOut)
{
    unsigned char b8 = pOut[8];
    unsigned char bC = pOut[0xC];
    unsigned char b9 = pOut[9] & 0xFE;
    unsigned char bB = pOut[0xB];
    b8 |= 0x80;
    pOut[9] = b9;
    pOut[8] = b8;
    pOut[1] |= 0x40;
    pOut[0xB] = bB & 0x3F;
    pOut[0xA] &= 0xCF;
    pOut[0xC] = bC & 0xBF;
    if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370) != 0)
    {
        pOut[8] = b8 & 0xDF;
        pOut[9] = b9 & 0xEF;
    }
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 8;
}

// retail 8230FBE0 - PROVISIONAL name: clears the pending-request state (short +0x1A, callback +0x1C, flags +0x24/+0x28/+0x2C..+0x2E).
void AI_cBaseActionIF_ClearPending_8230FBE0(char* pThis)
{
    *(unsigned char*)(pThis + 0x2E) = 0;
    *(unsigned char*)(pThis + 0x2C) = 0;
    *(int*)(pThis + 0x28) = 0;
    *(unsigned char*)(pThis + 0x2D) = 0;
    *(unsigned char*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 8230FC18 - PROVISIONAL name: if the owner body has a sub-object (+0x470) and is not flagged (+0x493 bit 0x20), runs the input gate 822DF1F8(1).
char AI_cBaseActionIF_TryGate_8230FC18(char* pThis)
{
    char* pBody = *(char**)(pThis + 0x10);
    if (*(int*)(pBody + 0x470) == 0 || (*(unsigned char*)(pBody + 0x493) & 0x20) != 0)
        return 0;
    return sub_822DF1F8(pThis, 1);
}

// retail 8230F320 - PROVISIONAL name: requests action kind 4 (short +0x1A) with flags at +0x24/+0x2C when the owner body state allows it, then calls virtual 0x1C.
void AI_cBaseActionIF_RequestKind4_8230F320(char* pThis, char bFlagA, char bFlagB)
{
    char* pBody = *(char**)(pThis + 0x10);
    unsigned char b = *(unsigned char*)(pBody + 0x49B);
    if ((b & 0x40) == 0 || (b & 2) == 0 || (b & 0x20) == 0)
    {
        if ((*(unsigned char*)(pBody + 0x121) & 0x40) == 0)
            return;
        if (bFlagA == 0)
            return;
    }
    *(char*)(pThis + 0x24) = bFlagA;
    char bVal = 0;
    if (bFlagB != 0 || (*(unsigned char*)(pBody + 0x495) & 0x80) != 0)
        bVal = 1;
    *(char*)(pThis + 0x2C) = bVal;
    *(short*)(pThis + 0x1A) = 4;
    typedef void (*VFn)(char*);
    (*(VFn*)(*(char**)pThis + 0x1C))(pThis);
}

// retail 8230F3B0 - PROVISIONAL name: same as AI_cBaseActionIF_RequestKind4_8230F320 but requests kind 7.
void AI_cBaseActionIF_RequestKind7_8230F3B0(char* pThis, char bFlagA, char bFlagB)
{
    char* pBody = *(char**)(pThis + 0x10);
    unsigned char b = *(unsigned char*)(pBody + 0x49B);
    if ((b & 0x40) == 0 || (b & 2) == 0 || (b & 0x20) == 0)
    {
        if ((*(unsigned char*)(pBody + 0x121) & 0x40) == 0)
            return;
        if (bFlagA == 0)
            return;
    }
    *(char*)(pThis + 0x24) = bFlagA;
    char bVal = 0;
    if (bFlagB != 0 || (*(unsigned char*)(pBody + 0x495) & 0x80) != 0)
        bVal = 1;
    *(char*)(pThis + 0x2C) = bVal;
    *(short*)(pThis + 0x1A) = 7;
    typedef void (*VFn)(char*);
    (*(VFn*)(*(char**)pThis + 0x1C))(pThis);
}

// retail 8230F548 - PROVISIONAL name: picks the current/next inventory item (+0x1C0 of the body), flags the body sub-object (+0x470, virtual 0x424 arg 2),
// selects the item's slot (+0x98) and flags the item (virtual 0x424 arg 3); sets +0x2E and returns 1.
extern char* sub_823578E8(char* pInventory);
extern char* sub_82357B10(char* pInventory);
extern void sub_82357890(char* pInventory, int nSlot);

int AI_cBaseActionIF_SelectItem_8230F548(char* pThis)
{
    typedef void (*VFn)(char*, int);
    char* pBody = *(char**)(pThis + 0x10);
    char* pItem = sub_823578E8(pBody + 0x1C0);
    if (pItem != 0 || (pItem = sub_82357B10(pBody + 0x1C0)) != 0)
    {
        char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        (*(VFn*)(*(char**)pSub + 0x424))(pSub, 2);
        sub_82357890(pBody + 0x1C0, *(int*)(pItem + 0x98));
        (*(VFn*)(*(char**)pItem + 0x424))(pItem, 3);
    }
    *(unsigned char*)(pThis + 0x2E) = 1;
    return 1;
}

extern char Glob_82E52A9F[];   // retail 82E52A9F (state marker)
extern char Glob_82E52AA0[];   // retail 82E52AA0 (state marker)
extern void cActionManager_ReleaseHandlersB_822DB8B8(char* pThis);

// retail 8230F440 - PROVISIONAL name: enters the 82E52A9F state: releases the owner's handlers, sets the body's flags (+0x120: |0x80, &~0x10, &~0x20), arms the body sub-object (+0x470, virtual 0x424 arg 3), stores the current item's virtual 0x420 result at +0x28 and installs the state. Returns 1.
int AI_cBaseActionIF_Enter82E52A9F_8230F440(char* pThis)
{
    typedef void (*VFn)(char*, int);
    typedef int (*VGet)(char*);
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    *(unsigned char*)(pThis + 0x2E) = 0;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xEF;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xDF;
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    (*(VFn*)(*(char**)pSub + 0x424))(pSub, 3);
    char* pItem = sub_823578E8(*(char**)(pThis + 0x10) + 0x1C0);
    *(int*)(pThis + 0x28) = (*(VGet*)(*(char**)pItem + 0x420))(pItem);
    if (*(char**)(pThis + 4) != Glob_82E52A9F)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        short nVal = *(short*)(pThis + 0x18);
        char* pBody = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A9F;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pBody + 0x49F) = 6;
        *(short*)(pBody + 0x116) = nVal;
    }
    return 1;
}

// retail 8230F768 - PROVISIONAL name: enters the 82E52AA0 state; like 8230F440 but arms the body sub-object itself (virtual 0x420 result stored at +0x28) and sets the body mode (+0x49F) to 8. Returns 1.
int AI_cBaseActionIF_Enter82E52AA0_8230F768(char* pThis)
{
    typedef void (*VFn)(char*, int);
    typedef int (*VGet)(char*);
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xEF;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xDF;
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    (*(VFn*)(*(char**)pSub + 0x424))(pSub, 3);
    *(int*)(pThis + 0x28) = (*(VGet*)(*(char**)pSub + 0x420))(pSub);
    if (*(char**)(pThis + 4) != Glob_82E52AA0)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        short nVal = *(short*)(pThis + 0x18);
        char* pBody = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA0;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pBody + 0x49F) = 8;
        *(short*)(pBody + 0x116) = nVal;
    }
    return 1;
}

// retail 8230F860 - PROVISIONAL name: pings the linked body (body+0x141C - 0x20) with virtual 0x118(2, 7, 3); when +0x2C is set clears the body 0x448 object's float +0xA34 and sets bit 0x20 of +0xA4C; then calls virtual 0x6C.
char AI_cBaseActionIF_FinishKind7_8230F860(char* pThis)
{
    typedef void (*tPing)(void*, int, int, int);
    int nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (nLink != 0 && nLink != 0x20)
    {
        nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        char* pLinked = (char*)(nLink - 0x20);
        if (nLink == 0)
            pLinked = 0;
        (*(tPing**)pLinked)[0x118 / 4](pLinked, 2, 7, 3);
    }
    if (*(unsigned char*)(pThis + 0x2C) != 0)
    {
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB);
        *(int*)(pObj + 0xA34) = 0;
        *(unsigned char*)(pObj + 0xA4C) |= 0x20;
    }
    return ((char(*)(char*))(*(void***)pThis)[0x6C / 4])(pThis);
}

extern char Glob_82E52AA1[];   // retail 82E52AA1 (state marker)

// retail 8230F930 - PROVISIONAL name: enters the 82E52AA1 state; like 8230F768 but sets +0x2D, clears body flag 0x80 (+0x120), sets 4, arms the sub-object with arg 2 and sets the body mode (+0x49F) to 7. Returns 1.
int AI_cBaseActionIF_Enter82E52AA1_8230F930(char* pThis)
{
    typedef void (*VFn)(char*, int);
    typedef int (*VGet)(char*);
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    *(unsigned char*)(pThis + 0x2D) = 1;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0x7F;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xEF;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xDF;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 4;
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    (*(VFn*)(*(char**)pSub + 0x424))(pSub, 2);
    *(int*)(pThis + 0x28) = (*(VGet*)(*(char**)pSub + 0x420))(pSub);
    if (*(char**)(pThis + 4) != Glob_82E52AA1)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        short nVal = *(short*)(pThis + 0x18);
        char* pBody = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA1;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pBody + 0x49F) = 7;
        *(short*)(pBody + 0x116) = nVal;
    }
    return 1;
}

extern int Glob_8306BC78;    // retail 8306BC78 (class id)
extern int Glob_82BA8A8C;    // retail 82BA8A8C
extern char cActionManager_IsHeldItemUsable_822D8F00(char* pThis, int nArg);

// retail 8230F600 - PROVISIONAL name: when bSkip is 0 runs virtual 0x68 if the held sub-object (+0x470, class 8306BC78) is usable, else virtual 0x60; then pings the linked body with virtual 0x118(2, 10, 3) and, when +0x2C is set, clears the 0x448 object's float +0xA34 and sets bit 0x20 of +0xA4C. Returns the virtual result.
int AI_cBaseActionIF_UseHeld_8230F600(char* pThis, char bSkip)
{
    typedef int (*tVirt)(char*);
    typedef void (*tPing)(void*, int, int, int);
    char* pSubItem = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    int nHeld;
    if (pSubItem == 0 || ((char(*)(void*, int))(*(void***)(pSubItem + 0x34))[1])(pSubItem + 0x34, Glob_8306BC78) == 0)
        nHeld = 0;
    else
        nHeld = (int)*(char**)(*(char**)(pThis + 0x10) + 0x470);
    int nRet = 0;
    if (bSkip == 0)
    {
        tVirt pFn;
        if (nHeld == 0 || cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10), 0) == 0)
            pFn = (tVirt)(*(void***)pThis)[0x60 / 4];
        else
            pFn = (tVirt)(*(void***)pThis)[0x68 / 4];
        nRet = pFn(pThis);
    }
    int nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (nLink != 0 && nLink != 0x20)
    {
        nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        char* pLinked = (char*)(nLink - 0x20);
        if (nLink == 0)
            pLinked = 0;
        (*(tPing**)pLinked)[0x118 / 4](pLinked, 2, 10, 3);
    }
    if (*(unsigned char*)(pThis + 0x2C) != 0)
    {
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB);
        *(int*)(pObj + 0xA34) = 0;
        *(unsigned char*)(pObj + 0xA4C) |= 0x20;
    }
    return nRet;
}

// retail 8230FA40 - PROVISIONAL name: sets +0x2D, runs virtual 0x68 when the held sub-object (+0x470, class 8306BC78) is usable else virtual 0x60 (and sets the 0x448 object's float +0xA34 to 82BA8A8C, bit 0x20 of +0xA4C); then like 8230F600 pings the linked body with virtual 0x118(2, 8, 3) and, when +0x2C is set, clears the float. Returns the virtual result.
int AI_cBaseActionIF_UseHeld2_8230FA40(char* pThis)
{
    typedef int (*tVirt)(char*);
    typedef void (*tPing)(void*, int, int, int);
    char* pSubItem = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    int nHeld;
    if (pSubItem == 0 || ((char(*)(void*, int))(*(void***)(pSubItem + 0x34))[1])(pSubItem + 0x34, Glob_8306BC78) == 0)
        nHeld = 0;
    else
        nHeld = (int)*(char**)(*(char**)(pThis + 0x10) + 0x470);
    *(unsigned char*)(pThis + 0x2D) = 1;
    int nRet;
    if (nHeld == 0 || cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10), 0) == 0)
    {
        nRet = ((tVirt)(*(void***)pThis)[0x60 / 4])(pThis);
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB);
        *(int*)(pObj + 0xA34) = Glob_82BA8A8C;
        *(unsigned char*)(pObj + 0xA4C) |= 0x20;
    }
    else
        nRet = ((tVirt)(*(void***)pThis)[0x68 / 4])(pThis);
    int nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (nLink != 0 && nLink != 0x20)
    {
        nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        char* pLinked = (char*)(nLink - 0x20);
        if (nLink == 0)
            pLinked = 0;
        (*(tPing**)pLinked)[0x118 / 4](pLinked, 2, 8, 3);
    }
    if (*(unsigned char*)(pThis + 0x2C) != 0)
    {
        char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB)[0x448 / 4])(pB);
        *(int*)(pObj + 0xA34) = 0;
        *(unsigned char*)(pObj + 0xA4C) |= 0x20;
    }
    return nRet;
}

// retail 8230EE88 - PROVISIONAL name: dispatches a queued event (kind at +0xA: 0xB..0xE) to virtual 0x78/0x7C/0x80 (arg = event +0x10, bit 0x20 of +0xB), gated by virtual 0x84 / event bit 0x40 and the owner's +0x120 flags; consumes the event (kind = 0) when dispatched.
void AI_cBaseActionIF_DispatchEvent_8230EE88(char* pThis, char* pEvent)
{
    typedef void (*tDispatch)(char*, unsigned char, unsigned char);
    typedef char (*tCheck)(char*);
    void* pFn;
    switch (*(unsigned char*)(pEvent + 10))
    {
    case 0xB:
        if (((tCheck)(*(void***)pThis)[0x84 / 4])(pThis) == 0 && (*(unsigned char*)(pEvent + 0xB) & 0x40) == 0)
            return;
        if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x80) == 0 && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x10) == 0)
            return;
        if (sub_823578E8(*(char**)(pThis + 0x10) + 0x1C0) == *(char**)(*(char**)(pThis + 0x10) + 0x470))
            return;
        pFn = (*(void***)pThis)[0x78 / 4];
        break;
    case 0xC:
        if (((*(unsigned int*)(pThis + 0x20) >> 30) & 1) == 0)
        {
            if (((tCheck)(*(void***)pThis)[0x84 / 4])(pThis) == 0 && (*(unsigned char*)(pEvent + 0xB) & 0x40) == 0 &&
                (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x494) & 0x40) == 0)
                return;
            if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x80) == 0 && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x10) == 0)
                return;
            if (sub_823578E8(*(char**)(pThis + 0x10) + 0x1C0) == *(char**)(*(char**)(pThis + 0x10) + 0x470))
                return;
            pFn = (*(void***)pThis)[0x78 / 4];
        }
        else
        {
            if (*(unsigned char*)(pThis + 0x2E) == 0)
                AI_cBaseActionIF_SelectItem_8230F548(pThis);
            AI_cBaseActionIF_UseHeld_8230F600(pThis, 1);
            pFn = (*(void***)pThis)[0x78 / 4];
        }
        break;
    case 0xD:
        if (((tCheck)(*(void***)pThis)[0x84 / 4])(pThis) == 0 && (*(unsigned char*)(pEvent + 0xB) & 0x40) == 0)
            return;
        if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x80) == 0)
            return;
        pFn = (*(void***)pThis)[0x7C / 4];
        break;
    case 0xE:
        if (((tCheck)(*(void***)pThis)[0x84 / 4])(pThis) == 0 && (*(unsigned char*)(pEvent + 0xB) & 0x40) == 0)
            return;
        if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x80) != 0)
            return;
        pFn = (*(void***)pThis)[0x80 / 4];
        break;
    default:
        return;
    }
    ((tDispatch)pFn)(pThis, *(unsigned char*)(pEvent + 0x10), (*(unsigned char*)(pEvent + 0xB) >> 5) & 1);
    *(unsigned char*)(pEvent + 10) = 0;
}

// retail 8230EA00 - PROVISIONAL name: accumulate per-state score (1..4 by marker 82E52A21/A9F/AA0/AA1) and request fields into the owner body's running stats
void AI_cBaseActionIF_AccumulateStats_8230EA00(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pB = *(char**)(pOwner + 0x104);
    char* pState = *(char**)(pThis + 4);
    double dAdd = 0.0;
    if (pState == Glob_82E52A21) dAdd = 1.0;
    else if (pState == Glob_82E52A9F) dAdd = 2.0;
    else if (pState == Glob_82E52AA0) dAdd = 3.0;
    else if (pState == Glob_82E52AA1) dAdd = 4.0;
    if (dAdd != 0.0)
    {
        char* pS = pB + 0x40;
        *(double*)(pS + 0x38) = *(double*)(pS + 0x38) + dAdd;
        *(short*)(pS + 0x4A) = *(short*)(pB + 0x8A) + 1;
    }
    #define ACCUM(expr) { char* pB2 = *(char**)(pOwner + 0x104); *(short*)(pB2 + 0x8A) = *(short*)(pB2 + 0x8A) + 1; *(double*)(pB2 + 0x78) = (double)(expr) + *(double*)(pB2 + 0x78); }
    ACCUM(*(int*)(pThis + 0x28));
    ACCUM(*(unsigned char*)(pThis + 0x24));
    #undef ACCUM
    sub_822DEFD0(pThis);
}

// retail 8230EB98 - PROVISIONAL name: per-frame pending-request dispatch (short at +0x1A selects 1..12) for the 82E52A9F/AA0/AA1 state family, then fire and clear the callback at +0x1C
void AI_cBaseActionIF_ProcessRequest_8230EB98(char* pThis)
{
    typedef char (*tVirt)(char*);
    char bDone = 0;
    char* pBody;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0 && *(char*)(pThis + 0x2C) == 0)
        {
            bDone = (char)AI_cBaseActionIF_Enter82E52A9F_8230F440(pThis);
            break;
        }
        AI_cBaseActionIF_Enter82E52A9F_8230F440(pThis);
        AI_cBaseActionIF_SelectItem_8230F548(pThis);
        AI_cBaseActionIF_UseHeld_8230F600(pThis, 0);
        bDone = 1;
        break;
    case 2:
        bDone = (char)AI_cBaseActionIF_SelectItem_8230F548(pThis);
        break;
    case 3:
        bDone = (char)AI_cBaseActionIF_UseHeld_8230F600(pThis, 0);
        break;
    case 4:
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0 && *(char*)(pThis + 0x2C) == 0)
        {
            bDone = (char)AI_cBaseActionIF_Enter82E52AA0_8230F768(pThis);
            break;
        }
        AI_cBaseActionIF_Enter82E52AA0_8230F768(pThis);
        pBody = *(char**)(pThis + 0x10);
        *(unsigned char*)(pBody + 0x120) &= 0x7F;
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        ((void(*)(char*, int))(*(void***)pBody)[0x424 / 4])(pBody, 2);
        AI_cBaseActionIF_FinishKind7_8230F860(pThis);
        bDone = 1;
        break;
    case 5:
        pBody = *(char**)(pThis + 0x10);
        *(unsigned char*)(pBody + 0x120) &= 0x7F;
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        ((void(*)(char*, int))(*(void***)pBody)[0x424 / 4])(pBody, 2);
        bDone = 1;
        break;
    case 6:
        bDone = (char)AI_cBaseActionIF_FinishKind7_8230F860(pThis);
        break;
    case 7:
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0 && *(char*)(pThis + 0x2C) == 0)
        {
            bDone = (char)AI_cBaseActionIF_Enter82E52AA1_8230F930(pThis);
            break;
        }
        AI_cBaseActionIF_Enter82E52AA1_8230F930(pThis);
        pBody = *(char**)(pThis + 0x10);
        *(unsigned char*)(pBody + 0x120) |= 0x80;
        *(unsigned char*)(pThis + 0x2D) = 1;
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        ((void(*)(char*, int))(*(void***)pBody)[0x424 / 4])(pBody, 3);
        AI_cBaseActionIF_UseHeld2_8230FA40(pThis);
        bDone = 1;
        break;
    case 8:
        pBody = *(char**)(pThis + 0x10);
        *(unsigned char*)(pBody + 0x120) |= 0x80;
        *(unsigned char*)(pThis + 0x2D) = 1;
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        ((void(*)(char*, int))(*(void***)pBody)[0x424 / 4])(pBody, 3);
        bDone = 1;
        break;
    case 9:
        bDone = (char)AI_cBaseActionIF_UseHeld2_8230FA40(pThis);
        break;
    case 10:
        bDone = ((tVirt)(*(void***)pThis)[0x60 / 4])(pThis);
        break;
    case 0xB:
        bDone = ((tVirt)(*(void***)pThis)[0x68 / 4])(pThis);
        break;
    case 0xC:
        bDone = ((tVirt)(*(void***)pThis)[0x6C / 4])(pThis);
        break;
    default:
        goto lblCallback;
    }
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
lblCallback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 8230FF98 - PROVISIONAL name: fills the output state block pOut (flags at +3/+4/+9/+0xA/+0xB); the body mode (+0x49F: 0xE/0xF/0x10) adds extra +4 bits, and mode 0x10 with +0x32 clear narrows the +9 mask.
void AI_cBaseActionIF_FillOutput_8230FF98(char* pThis, unsigned char* pOut)
{
    unsigned char b9 = pOut[9];
    unsigned char b4 = pOut[4];
    pOut[9] = b9 & 0x3E;
    pOut[4] = b4 | 2;
    pOut[3] |= 0x20;
    pOut[0xB] &= 0xDF;
    pOut[0xA] &= 0xDB;
    char nMode = *(char*)(*(char**)(pThis + 0x10) + 0x49F);
    if (nMode == 0xE)
        b4 |= 0x12;
    else if (nMode == 0xF)
        b4 |= 0xA;
    else
    {
        if (nMode != 0x10)
            goto lblNext;
        b4 |= 6;
    }
    pOut[4] = b4;
lblNext:
    if (*(char*)(pThis + 0x32) != 0)
        return;
    if (*(char*)(*(char**)(pThis + 0x10) + 0x49F) == 0x10)
        pOut[9] = b9 & 0x3A;
}

extern int Glob_8306BC4C;    // retail 8306BC4C (class id)

// retail 8230FD98 - PROVISIONAL name: when flag 0x40000000 (+0x20) is set: unless +0x32, arms the body's second sub-object (+0x474, class 8306BC4C) with virtual 0x424(2); clears body flag 0x40 (+0x120) and sets 0x10 when the first sub-object (+0x470) exists and 0x80 is clear. Then runs 822DF0F8.
void AI_cBaseActionIF_PreEnter_8230FD98(char* pThis)
{
    if (((*(unsigned int*)(pThis + 0x20) >> 30) & 1) != 0)
    {
        char* pBody = *(char**)(pThis + 0x10);
        if (*(char*)(pThis + 0x32) == 0)
        {
            char* pSub = 0;
            if (*(int*)(pBody + 0x474) != 0)
            {
                char* pIface = *(char**)(pBody + 0x474) + 0x34;
                if (((char(*)(void*, int))(*(void***)pIface)[1])(pIface, Glob_8306BC4C) != 0)
                    pSub = *(char**)(*(char**)(pThis + 0x10) + 0x474);
            }
            if (pSub != 0)
                ((void(*)(char*, int))(*(void***)pSub)[0x424 / 4])(pSub, 2);
            pBody = *(char**)(pThis + 0x10);
        }
        *(unsigned char*)(pBody + 0x120) &= 0xBF;
        pBody = *(char**)(pThis + 0x10);
        if (*(int*)(pBody + 0x470) != 0 && (*(unsigned char*)(pBody + 0x120) & 0x80) == 0)
            *(unsigned char*)(pBody + 0x120) |= 0x10;
    }
    AI_cBaseActionIF_EnterState2A21_822DF0F8(pThis);
}

extern char sub_823102E8(char* pThis);   // retail 823102E8, declared only
extern char sub_82310458(char* pThis);   // retail 82310458, declared only
extern char sub_82310880(char* pThis);   // retail 82310880, declared only

// retail 8230FE88 - PROVISIONAL name: per-frame pending-request dispatch (short at +0x1A selects 1..5) via 823102E8 / 82310458 / 82310880 or virtual 0x60 / 0x6C, then fire and clear the callback at +0x1C
void AI_cBaseActionIF_ProcessRequest_8230FE88(char* pThis)
{
    typedef char (*tVirt)(char*);
    char bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0)
        {
            bDone = sub_823102E8(pThis);
            break;
        }
        sub_823102E8(pThis);
        sub_82310458(pThis);
        sub_82310880(pThis);
        goto lblClear;
    case 2:
        bDone = sub_82310458(pThis);
        break;
    case 3:
        bDone = sub_82310880(pThis);
        break;
    case 4:
        bDone = ((tVirt)(*(void***)pThis)[0x60 / 4])(pThis);
        break;
    case 5:
        bDone = ((tVirt)(*(void***)pThis)[0x6C / 4])(pThis);
        break;
    default:
        goto lblCallback;
    }
    if (bDone != 0)
    {
lblClear:
        *(short*)(pThis + 0x1A) = 0;
    }
lblCallback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 8230E7C0 - PROVISIONAL name: clears the pending-request state (short +0x1A, callback +0x1C, flags +0x24/+0x28/+0x29).
void AI_cBaseActionIF_ClearPending_8230E7C0(char* pThis)
{
    *(unsigned char*)(pThis + 0x28) = 0;
    *(unsigned char*)(pThis + 0x29) = 0;
    *(unsigned char*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 8230E280 - PROVISIONAL name: fills the output state block pOut (flags at +3/+4/+9/+0xA/+0xB).
void AI_cBaseActionIF_FillOutput_8230E280(char* pThis, unsigned char* pOut)
{
    pOut[3] |= 0x20;
    pOut[4] |= 0x40;
    pOut[9] &= 0x3E;
    pOut[0xB] &= 0xDF;
    pOut[0xA] &= 0xDB;
}

// retail 8230E2C0 - PROVISIONAL name: on a queued event of kind 4 (+0xA), when virtual 0x54(1) accepts, dispatches virtual 0x78 (arg = bit 0x20 of +0xB) and consumes the event.
void AI_cBaseActionIF_DispatchEvent_8230E2C0(char* pThis, char* pEvent)
{
    if (*(char*)(pEvent + 10) == 4)
    {
        if (((char(*)(char*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1) != 0)
        {
            ((void(*)(char*, int))(*(void***)pThis)[0x78 / 4])(pThis, (*(unsigned char*)(pEvent + 0xB) >> 5) & 1);
            *(char*)(pEvent + 10) = 0;
        }
    }
}

// retail 8230E458 - PROVISIONAL name: when bFlag is 0 and the owner body bit 0x40 of +0x495 is clear, requests kind 3 (short +0x1A, +0x29 = 1) and calls virtual 0x1C; otherwise calls virtuals 0x7C, 0x80 and 0x84.
void AI_cBaseActionIF_RequestKind3_8230E458(char* pThis, char bFlag)
{
    typedef void (*VFn)(char*);
    VFn pFn;
    if (bFlag == 0 && (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x495) & 0x40) == 0)
    {
        pFn = (VFn)(*(void***)pThis)[0x1C / 4];
        *(short*)(pThis + 0x1A) = 3;
        *(unsigned char*)(pThis + 0x29) = 1;
    }
    else
    {
        ((VFn)(*(void***)pThis)[0x7C / 4])(pThis);
        ((VFn)(*(void***)pThis)[0x80 / 4])(pThis);
        pFn = (VFn)(*(void***)pThis)[0x84 / 4];
    }
    pFn(pThis);
}

// retail 8230E5F8 - PROVISIONAL name: sets +0x28; when the body's held sub-object (+0x470) is of class 8306BC78 runs its virtuals 0x4E8 and 0x4EC. Returns 1.
int AI_cBaseActionIF_PrimeHeld_8230E5F8(char* pThis)
{
    typedef void (*VFn)(char*);
    *(unsigned char*)(pThis + 0x28) = 1;
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    char* pSub;
    if (pHeld == 0 || ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC78) == 0)
        pSub = 0;
    else
        pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pSub != 0)
    {
        ((VFn)(*(void***)pSub)[0x4E8 / 4])(pSub);
        ((VFn)(*(void***)pSub)[0x4EC / 4])(pSub);
    }
    return 1;
}

// retail 8230E040 - PROVISIONAL name: when flag 0x40000000 (+0x20) is set, +0x28 is clear and body flag 8 (+0x120) is set, primes the held sub-object (+0x470, class 8306BC78) via virtuals 0x4E8/0x4EC; then runs 8230BE10.
void AI_cBaseActionIF_PrimeThenUpdate_8230E040(char* pThis)
{
    typedef void (*VFn)(char*);
    if (((*(unsigned int*)(pThis + 0x20) >> 30) & 1) != 0 && *(char*)(pThis + 0x28) == 0)
    {
        if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 8) != 0)
        {
            char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            char* pSub;
            if (pHeld == 0 || ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC78) == 0)
                pSub = 0;
            else
                pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            if (pSub != 0)
            {
                ((VFn)(*(void***)pSub)[0x4E8 / 4])(pSub);
                ((VFn)(*(void***)pSub)[0x4EC / 4])(pSub);
            }
        }
    }
    AI_cBaseActionIF_UpdateWithEnter2A21_8230BE10(pThis);
}

// retail 8230E120 - PROVISIONAL name: when body bit 0x40 of +0x49B is set, dispatches the pending request (short +0x1A 1..5) through virtuals 0x60/0x64/0x7C/0x80/0x84; then fires and clears the callback at +0x1C
void AI_cBaseActionIF_ProcessRequest_8230E120(char* pThis)
{
    typedef char (*tVirt)(char*);
    tVirt pFn;
    char bDone;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49B) & 0x40) == 0)
        goto lblCallback;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        pFn = (tVirt)(*(void***)pThis)[0x60 / 4];
        break;
    case 2:
        bDone = ((char(*)(char*, int))(*(void***)pThis)[0x64 / 4])(pThis, 1);
        *(unsigned short*)(pThis + 0x1A) = (unsigned short)(bDone == 0);
        goto lblCallback;
    case 3:
        pFn = (tVirt)(*(void***)pThis)[0x7C / 4];
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0)
            break;
        pFn(pThis);
        ((tVirt)(*(void***)pThis)[0x80 / 4])(pThis);
        ((tVirt)(*(void***)pThis)[0x84 / 4])(pThis);
        goto lblClear;
    case 4:
        pFn = (tVirt)(*(void***)pThis)[0x80 / 4];
        break;
    case 5:
        pFn = (tVirt)(*(void***)pThis)[0x84 / 4];
        break;
    default:
        goto lblCallback;
    }
    bDone = pFn(pThis);
    if (bDone != 0)
    {
lblClear:
        *(short*)(pThis + 0x1A) = 0;
    }
lblCallback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 8230E348 - PROVISIONAL name: on a key event (state 2, code 0xC..0xD) maps the value (5 -> kind 4, -1 -> kind 5, each followed by virtual 0x1C; 2 -> +0x29 and a linked-body ping 0x118(2, 0xC, 3); 10 -> body+0x1B4 = 3) and consumes the event
void AI_cBaseActionIF_HandleKeyEvent_8230E348(char* pThis, int* pEvent, int nCode, short nValue)
{
    typedef void (*VFn)(char*);
    typedef void (*tPing)(void*, int, int, int);
    if (*pEvent == 2 && nCode > 0xB && nCode < 0xE)
    {
        if (nValue == 5)
        {
            VFn pFn = (VFn)(*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 4;
            pFn(pThis);
        }
        else if (nValue == -1)
        {
            VFn pFn = (VFn)(*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 5;
            pFn(pThis);
        }
        else if (nValue == 2)
        {
            *(unsigned char*)(pThis + 0x29) = 1;
            int nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
            if (nLink != 0 && nLink != 0x20)
            {
                nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
                char* pLinked = (char*)(nLink - 0x20);
                if (nLink == 0)
                    pLinked = 0;
                (*(tPing**)pLinked)[0x118 / 4](pLinked, 2, 0xC, 3);
            }
        }
        else if (nValue == 10)
        {
            *(int*)(*(char**)(pThis + 0x10) + 0x1B4) = 3;
        }
        *pEvent = 0;
    }
}

extern char Glob_82E52A9E[];   // retail 82E52A9E (state marker)

// retail 8230E4F8 - PROVISIONAL name: enters the 82E52A9E state: clears +0x28, releases the owner's handlers, sets body flag 0x80 (+0x120), arms the sub-object (+0x470, virtual 0x424(3), 0x42C) and installs the state with body mode (+0x49F) 0xC (0xD when bit 4 or 2 of body+0x104+0x929 is set). Returns 1.
int AI_cBaseActionIF_Enter82E52A9E_8230E4F8(char* pThis)
{
    typedef void (*VFn)(char*, int);
    typedef void (*VFn0)(char*);
    *(unsigned char*)(pThis + 0x28) = 0;
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    (*(VFn*)(*(char**)pSub + 0x424))(pSub, 3);
    (*(VFn0*)(*(char**)pSub + 0x42C))(pSub);
    if (*(char**)(pThis + 4) != Glob_82E52A9E)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pBody = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A9E;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        unsigned char b = *(unsigned char*)(*(char**)(pBody + 0x104) + 0x929);
        unsigned char nMode = 0xC;
        if ((b & 4) != 0 || (b & 2) != 0)
            nMode = 0xD;
        *(short*)(pBody + 0x116) = *(short*)(pThis + 0x18);
        *(unsigned char*)(pBody + 0x49F) = nMode;
    }
    return 1;
}

// retail 8230E6A8 - PROVISIONAL name: runs virtual 0x60 when the owner is not flagged (+0x121 bit 1) and its component (+0x104+0x1420, virtual 8) says no, or body+0x104+0x929 bit 2 is set; otherwise virtual 0x64(1). Unless +0x29 is set, pings the linked body with virtual 0x118(2, 0xC, 3). Returns the virtual result.
int AI_cBaseActionIF_RunPrimary_8230E6A8(char* pThis)
{
    typedef int (*tVirt)(char*);
    typedef void (*tPing)(void*, int, int, int);
    int nRet;
    char* pBody = *(char**)(pThis + 0x10);
    char* pComp = *(char**)(*(char**)(pBody + 0x104) + 0x1420);
    if (((*(unsigned char*)(pBody + 0x121) & 1) == 0 && ((char(*)(char*))(*(void***)pComp)[8 / 4])(pComp) == 0) ||
        (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x929) & 2) != 0)
        nRet = ((tVirt)(*(void***)pThis)[0x60 / 4])(pThis);
    else
        nRet = ((int(*)(char*, int))(*(void***)pThis)[0x64 / 4])(pThis, 1);
    if (*(char*)(pThis + 0x29) == 0)
    {
        int nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        if (nLink != 0 && nLink != 0x20)
        {
            nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
            char* pLinked = (char*)(nLink - 0x20);
            if (nLink == 0)
                pLinked = 0;
            (*(tPing**)pLinked)[0x118 / 4](pLinked, 2, 0xC, 3);
        }
    }
    return nRet;
}

// retail 8230C2F8 - PROVISIONAL name: copies the held sub-object's (+0x470, or +0x474 when
// flag 0x40 is set instead of 0x80) values into pParams.
void AI_cBaseActionIF_FillHeldParams_8230C2F8(char* pThis, char* pParams)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char nFlags = *(unsigned char*)(*(char**)(pOwner + 0x104) + 0x1550);
    if (nFlags & 0x80)
    {
        void* pHeld = *(void**)(pOwner + 0x470);
        *(int*)(pParams + 0x1C) = (*(int (***)(void*))pHeld)[0x420 / 4](pHeld);
        *(unsigned char*)(pParams + 0x3C) = (*(unsigned char (***)(void*))pHeld)[0x440 / 4](pHeld);
        *(unsigned char*)(pParams + 0x3D) = (*(unsigned char (***)(void*))pHeld)[0x444 / 4](pHeld);
        *(unsigned char*)(pParams + 0x3E) = (*(unsigned char (***)(void*))pHeld)[0x448 / 4](pHeld);
    }
    else if (nFlags & 0x40)
    {
        void* pHeld = *(void**)(pOwner + 0x474);
        *(int*)(pParams + 0x1C) = (*(int (***)(void*))pHeld)[0x420 / 4](pHeld);
    }
}

// retail 8230E7E0 - PROVISIONAL name: stores the held sub-object's (+0x470, class 8306BC78) virtual 0x50C result into pParams+0x20, clamps it to 1e-4 when below, then runs 8230C2F8.
void AI_cBaseActionIF_SetupHeldParams_8230E7E0(char* pThis, char* pParams)
{
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    char* pSub;
    if (pHeld == 0 || ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC78) == 0)
        pSub = 0;
    else
        pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pSub != 0)
        *(float*)(pParams + 0x20) = ((float(*)(char*))(*(void***)pSub)[0x50C / 4])(pSub);
    if (*(float*)(pParams + 0x20) < 0.0001f)
        *(unsigned int*)(pParams + 0x20) = 0x38D1B717;
    AI_cBaseActionIF_FillHeldParams_8230C2F8(pThis, pParams);
}

// retail 8230E8A0 - PROVISIONAL name: when the held sub-object (+0x470, class 8306BC78, virtual 0x4F0 true) is not of class 8306BC4C and the owner body flags allow it (+0x49B/+0x493/+0x121/+0x120), runs the input gate 822DF1F8(1)
void AI_cBaseActionIF_TryGateHeld_8230E8A0(char* pThis, unsigned char bForce)
{
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    char* pSub = pHeld;
    if (pHeld == 0 || ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC78) == 0)
        pSub = 0;
    if (pHeld != 0 && pSub != 0 && ((char(*)(char*))(*(void***)pSub)[0x4F0 / 4])(pSub) != 0)
    {
        char* pBody = *(char**)(pThis + 0x10);
        unsigned char b = *(unsigned char*)(pBody + 0x49B);
        if ((b & 0x40) != 0 &&
            ((b & 0x20) != 0 || bForce != 0 || (*(unsigned char*)(pBody + 0x493) & 4) != 0) &&
            (b & 8) != 0 && (*(unsigned char*)(pBody + 0x121) & 0x20) == 0 &&
            (*(unsigned char*)(pBody + 0x120) & 0x80) != 0 &&
            ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC4C) == 0)
        {
            unsigned char b2 = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x493);
            if ((b2 & 0x20) == 0 || bForce != 0 || (b2 & 4) != 0)
            {
                AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
                return;
            }
        }
    }
}

extern int Glob_82BAE744;
// retail 82310950 - PROVISIONAL name: reset the pending request state (+0x1A/+0x1C cleared, +0x24/+0x30..33 cleared, +0x28 = default, +0x2C cleared)
void AI_cBaseActionIF_ResetRequest_82310950(char* pThis)
{
    *(int*)(pThis + 0x2C) = 0;
    *(char*)(pThis + 0x30) = 0;
    *(char*)(pThis + 0x31) = 0;
    *(char*)(pThis + 0x32) = 0;
    *(char*)(pThis + 0x33) = 0;
    *(int*)(pThis + 0x28) = Glob_82BAE744;
    *(char*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 82310D58 - PROVISIONAL name: sets the flag byte at +0x38 of the passed block
void AI_cBaseActionIF_SetFlag_82310D58(char* pThis, char* pBlock)
{
    *(char*)(pBlock + 0x38) = 1;
}

// retail 82310AB8 - PROVISIONAL name: update slot; promotes owner stage 0x0F to 0x10 (copying +0x18 to owner+0x116) or requests state 3 when flags +0x30/+0x32 and owner+0x121 bit 0 are set
void AI_cBaseActionIF_UpdateStage_82310AB8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(char*)(pOwner + 0x49F) == 0x0F && *(char*)(pThis + 0x33) == 0)
    {
        short s = *(short*)(pThis + 0x18);
        *(char*)(pOwner + 0x49F) = 0x10;
        *(short*)(pOwner + 0x116) = s;
        return;
    }
    if (*(char*)(pThis + 0x30) == 0) return;
    if (*(char*)(pThis + 0x32) == 0) return;
    if ((*(unsigned char*)(pOwner + 0x121) & 1) == 0) return;
    *(short*)(pThis + 0x1A) = 3;
}

// retail 82310B20 - PROVISIONAL name: base-slot call (822DEFD0 returns this), then fold the request byte at +0x24 into the owner body's running stats
void AI_cBaseActionIF_AccumulateByte_82310B20(char* pThis)
{
    char* pSelf = ((char*(*)(char*))sub_822DEFD0)(pThis);
    unsigned char b = *(unsigned char*)(pSelf + 0x24);
    char* pS = *(char**)(*(char**)(pSelf + 0x10) + 0x104) + 0x40;
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)b + *(double*)(pS + 0x38);
}

// retail 82310CC0 - PROVISIONAL name: fill the output flag bytes (state 82E52AA6: bit0 only when +0x24 clear, [1]|=2; otherwise [0]|=1 and [1]|=1 in 82E52AA5); always clears bit 7 of [10]
void AI_cBaseActionIF_FillOutput_82310CC0(char* pThis, unsigned char* pOut)
{
    char* pState = *(char**)(pThis + 4);
    if (pState == Glob_82E52AA6)
    {
        if (*(char*)(pThis + 0x24) == 0)
            pOut[0] = pOut[0] | 1;
        pOut[1] = pOut[1] | 2;
        pOut[10] = pOut[10] & 0x7F;
        return;
    }
    pOut[0] = pOut[0] | 1;
    if (pState == Glob_82E52AA5)
        pOut[1] = pOut[1] | 1;
    pOut[10] = pOut[10] & 0x7F;
}

// retail 82310EA0 - PROVISIONAL name: on key event (state 1) code 0x19/0x1A with value -1 sets request 3/5 and calls virtual 0x1C; value 2 sets the flag at +0x24
void AI_cBaseActionIF_HandleKeyEvent_82310EA0(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent != 1) return;
    if (nCode == 0x19)
    {
        if (nValue != 2)
        {
            if (nValue == -1)
            {
                void* pFn = (*(void***)pThis)[0x1C / 4];
                *(short*)(pThis + 0x1A) = 3;
                ((void(*)(void*))pFn)(pThis);
            }
            return;
        }
    }
    else
    {
        if (nCode != 0x1A) return;
        if (nValue != 2)
        {
            if (nValue == -1)
            {
                void* pFn = (*(void***)pThis)[0x1C / 4];
                *(short*)(pThis + 0x1A) = 5;
                ((void(*)(void*))pFn)(pThis);
            }
            return;
        }
    }
    *(char*)(pThis + 0x24) = 1;
}

extern char Glob_82E52AA3[];   // retail 82E52AA3 (state marker)
// retail 82310F20 - PROVISIONAL name: enters the 82E52AA3 state (owner+0x49E = 0x18, owner+0x114 = +0x18, update slot = 82311448) after releasing the owner's handlers (unless bit 30 of +0x20); clears +0x24. Returns 1.
char AI_cBaseActionIF_EnterState82E52AA3_82310F20(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    *(char*)(pThis + 0x24) = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA3)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA3;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_EnterState4IfAbove_82311448;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x18;
        *(unsigned short*)(pOwner + 0x114) = nId;
    }
    return 1;
}

// retail 82311498 - PROVISIONAL name: sets state 3 when the body float at +0x530 is below g_f82071E28
void AI_cBaseActionIF_EnterState3IfBelow_82311498(char* pThis)
{
    if (*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) < g_f82071E28)
        *(short*)(pThis + 0x1A) = 3;
}

extern char Glob_82E52AA4[];   // retail 82E52AA4 (state marker)
// retail 82310FC8 - PROVISIONAL name: as 82310F20 for the 82E52AA4 state (owner+0x49E = 0x1B, update slot = 82311498). Returns 1.
char AI_cBaseActionIF_EnterState82E52AA4_82310FC8(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    *(char*)(pThis + 0x24) = 0;
    if (*(char**)(pThis + 4) != Glob_82E52AA4)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AA4;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_EnterState3IfBelow_82311498;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x1B;
        *(unsigned short*)(pOwner + 0x114) = nId;
    }
    return 1;
}

// retail 82310B78 - PROVISIONAL name: per-frame pending-request dispatch (short at +0x1A selects 1..6) for the 82E52AA3/AA4/AA5/AA6 family, then fire and clear the callback at +0x1C
void AI_cBaseActionIF_UpdateRequest_82310B78(char* pThis)
{
    char bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bDone = AI_cBaseActionIF_Enter2AA5_82311138(pThis);
        break;
    case 2:
        bDone = AI_cBaseActionIF_Enter2AA6_823111E0(pThis);
        break;
    case 3:
        bDone = AI_cBaseActionIF_EnterState82E52AA3_82310F20(pThis);
        break;
    case 4:
        bDone = AI_cBaseActionIF_EnterState82E52AA4_82310FC8(pThis);
        break;
    case 5:
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 2;
        msg.m_bStatus = 1;
        msg.m_n0C = 1;
        msg.m_b10 = 0;
        msg.m_f14 = Glob_820722DC;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        bDone = (msg.m_bStatus == 0);
        break;
    }
    case 6:
        bDone = AI_cBaseActionIF_SendKind5Body_82311070(pThis);
        break;
    default:
        goto lblCallback;
    }
    if (bDone != 0)
        *(short*)(pThis + 0x1A) = 0;
lblCallback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 82310D68 - PROVISIONAL name: handle input event type (+0xA = 6/7/8): when the matching virtual (0x60, or 0x64 for 8) allows it, enter the action chosen by the body float at +0x530 vs g_f82071E28, then consume the event
void AI_cBaseActionIF_HandleInputEvent_82310D68(char* pThis, char* pEvent)
{
    char cType = *(char*)(pEvent + 0xA);
    float fVal;
    if (cType == 6)
    {
        if (((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis) == 0) return;
        fVal = *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530);
        if (fVal > g_f82071E28)
            AI_cBaseActionIF_EnterState82E52AA4_82310FC8(pThis);
        else
            AI_cBaseActionIF_Enter2AA5_82311138(pThis);
    }
    else if (cType == 7)
    {
        if (((char(*)(char*))(*(void***)pThis)[0x60 / 4])(pThis) == 0) return;
        fVal = *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530);
        if (fVal > g_f82071E28)
            AI_cBaseActionIF_EnterState82E52AA4_82310FC8(pThis);
        else
            AI_cBaseActionIF_EnterState82E52AA3_82310F20(pThis);
    }
    else if (cType == 8)
    {
        if (((char(*)(char*))(*(void***)pThis)[0x64 / 4])(pThis) == 0) return;
        fVal = *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530);
        if (fVal > g_f82071E28)
            AI_cBaseActionIF_SendKind5Body_82311070(pThis);
        else
            AI_cBaseActionIF_Enter2AA6_823111E0(pThis);
    }
    else
        return;
    *(char*)(pEvent + 0xA) = 0;
}

// retail 82310880 - PROVISIONAL name: when the held sub-object (+0x470) exists calls its virtual 0x424(3), sets bit 7 of owner+0x120 and calls virtual 0x60, otherwise calls virtual 0x6C; then pings the linked body (body+0x141C - 0x20) with virtual 0x118(2, 0xD, 3). Returns 1.
char sub_82310880(char* pThis)
{
    typedef void (*tPing)(void*, int, int, int);
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    void* pFn;
    if (pHeld == 0)
    {
        pFn = (*(void***)pThis)[0x6C / 4];
    }
    else
    {
        ((void(*)(char*, int))(*(void***)pHeld)[0x424 / 4])(pHeld, 3);
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
        pFn = (*(void***)pThis)[0x60 / 4];
    }
    ((void(*)(char*))pFn)(pThis);
    int nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (nLink != 0 && nLink != 0x20)
    {
        nLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        char* pLinked = (char*)(nLink - 0x20);
        if (nLink == 0)
            pLinked = 0;
        (*(tPing**)pLinked)[0x118 / 4](pLinked, 2, 0xD, 3);
    }
    return 1;
}

// retail 823109D8 - PROVISIONAL name: true when the owner's sub-object (+0x474, class 8306BC4C) and body flags (+0x49B bits 6/5/2, +0x121 bit 5 clear) allow it, running the input gate 822DF1F8(1); returns 1 directly when bit 30 of +0x20 and bArg are set
char AI_cBaseActionIF_CanUseHeld_823109D8(char* pThis, char bArg)
{
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x474);
    if (pObj != 0 && ((char(*)(void*, int))(*(void***)(pObj + 0x34))[1])(pObj + 0x34, Glob_8306BC4C) != 0)
    {
        unsigned char bFlags = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x49B);
        if ((bFlags & 0x40) != 0)
        {
            if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) != 0 && bArg != 0)
                return 1;
            if ((bFlags & 0x20) != 0 && (bFlags & 4) != 0 &&
                (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x20) == 0)
                return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
        }
    }
    return 0;
}

// retail 82310038 - PROVISIONAL name: handle input event type (+0xA = 7..10): on accept stores the event value (+0xC) into +0x28 (7, 9), clears flags +0x32/+0x33, requests state 1 via virtual 0x1C and consumes the event; 10 requests state 3
void AI_cBaseActionIF_HandleInputEvent_82310038(char* pThis, char* pEvent)
{
    switch (*(unsigned char*)(pEvent + 0xA))
    {
    case 7:
        if (((char(*)(char*, char))(*(void***)pThis)[0x54 / 4])(pThis, *(char*)(pThis + 0x30)) != 0)
        {
            *(int*)(pThis + 0x28) = *(int*)(pEvent + 0xC);
            void* pFn = (*(void***)pThis)[0x1C / 4];
            *(char*)(pThis + 0x32) = 0;
            *(char*)(pThis + 0x33) = 0;
            *(short*)(pThis + 0x1A) = 1;
            ((void(*)(char*))pFn)(pThis);
            *(char*)(pEvent + 0xA) = 0;
            return;
        }
        break;
    case 8:
        if (((char(*)(char*, char))(*(void***)pThis)[0x54 / 4])(pThis, *(char*)(pThis + 0x30)) != 0)
        {
            void* pFn = (*(void***)pThis)[0x1C / 4];
            *(char*)(pThis + 0x32) = 0;
            *(short*)(pThis + 0x1A) = 1;
            ((void(*)(char*))pFn)(pThis);
            *(char*)(pEvent + 0xA) = 0;
            return;
        }
        break;
    case 9:
        if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) != 0 && *(char*)(pThis + 0x33) != 0)
        {
            *(int*)(pThis + 0x28) = *(int*)(pEvent + 0xC);
            void* pFn = (*(void***)pThis)[0x1C / 4];
            *(char*)(pThis + 0x32) = 0;
            *(char*)(pThis + 0x33) = 0;
            *(short*)(pThis + 0x1A) = 1;
            ((void(*)(char*))pFn)(pThis);
            *(char*)(pEvent + 0xA) = 0;
            return;
        }
        break;
    case 10:
        if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) != 0 && *(char*)(pThis + 0x30) != 0 && *(char*)(pThis + 0x32) != 0)
        {
            if (*(short*)(pThis + 0x1A) != 3)
            {
                void* pFn = (*(void***)pThis)[0x1C / 4];
                *(short*)(pThis + 0x1A) = 3;
                ((void(*)(char*))pFn)(pThis);
            }
            *(char*)(pEvent + 0xA) = 0;
        }
    }
}

// retail 823101F0 - PROVISIONAL name: on key event (state 2) code 0xE/-1 sets owner stage (+0x49F = 0x0F, or 0x10 when +0x33 clear; owner+0x116 = +0x18); code 0x10 value 2 sets +0x30, value 1/-1 requests state 2/3 via virtual 0x1C; consumes the event
void AI_cBaseActionIF_HandleKeyEvent_823101F0(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent != 2) return;
    if (nCode == 0xE)
    {
        if (nValue != -1) return;
        char cFlag = *(char*)(pThis + 0x33);
        unsigned char bStage = 0xF;
        char* pOwner = *(char**)(pThis + 0x10);
        *(short*)(pOwner + 0x116) = *(short*)(pThis + 0x18);
        if (cFlag == 0)
            bStage = 0x10;
        *(unsigned char*)(pOwner + 0x49F) = bStage;
    }
    else
    {
        if (nCode != 0x10) return;
        if (nValue == 2)
        {
            *(char*)(pThis + 0x30) = 1;
            *pEvent = 0;
            return;
        }
        if (nValue == 1)
        {
            void* pFn = (*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 2;
            ((void(*)(char*))pFn)(pThis);
        }
        else
        {
            if (nValue != -1) return;
            void* pFn = (*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 3;
            ((void(*)(char*))pFn)(pThis);
        }
    }
    *pEvent = 0;
}

extern char Glob_82E52AA2[];   // retail 82E52AA2 (state marker)
// retail 823102E8 - PROVISIONAL name: releases the owner's handlers (B), sets bit 6 of owner+0x120, switches the held sub-objects (+0x470 virtual 0x424(2) clearing bit 7; +0x474 virtual 0x424(3)), caches its virtual 0x420 result in +0x2C and enters the 82E52AA2 state (owner+0x49F = 0xE, owner+0x1B4 = 5, +0x31 = 1, update slot = 82310AB8); pings the linked body with virtual 0x118(2, 0xD, 1). Returns 1.
char sub_823102E8(char* pThis)
{
    typedef void (*tPing)(void*, int, int, int);
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x40;
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pHeld != 0)
    {
        ((void(*)(char*, int))(*(void***)pHeld)[0x424 / 4])(pHeld, 2);
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0x7F;
    }
    char* pObj = *(char**)(*(char**)(pThis + 0x10) + 0x474);
    ((void(*)(char*, int))(*(void***)pObj)[0x424 / 4])(pObj, 3);
    *(int*)(pThis + 0x2C) = ((int(*)(char*))(*(void***)pObj)[0x420 / 4])(pObj);
    if (*(char**)(pThis + 4) != Glob_82E52AA2)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        *(char**)(pThis + 4) = Glob_82E52AA2;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateStage_82310AB8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49F) = 0xE;
        *(unsigned short*)(pOwner + 0x116) = nId;
        *(int*)(*(char**)(pThis + 0x10) + 0x1B4) = 5;
        *(char*)(pThis + 0x31) = 1;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int nLink = *(int*)(pBody + 0x141C);
    if (nLink != 0 && nLink != 0x20)
    {
        nLink = *(int*)(pBody + 0x141C);
        char* pLinked = (char*)(nLink - 0x20);
        if (nLink == 0)
            pLinked = 0;
        (*(tPing**)pLinked)[0x118 / 4](pLinked, 2, 0xD, 1);
    }
    return 1;
}

// retail 82311F58 - PROVISIONAL name: fill the output flag bytes from the request flags (+0x52/+0x56/+0x58) and the owner's state bits (+0x121 bit 5 with +0x1A4, +0x120 bits 6/7)
void AI_cBaseActionIF_FillOutput_82311F58(char* pThis, unsigned char* pOut)
{
    pOut[0] = pOut[0] | 0x40;
    if (*(char*)(pThis + 0x56) == 0)
        pOut[8] = pOut[8] & 0xBF;
    if (*(char*)(pThis + 0x52) != 0)
        pOut[0xC] = pOut[0xC] & 0xFB;
    if (*(char*)(pThis + 0x58) == 0)
        return;
    pOut[0xC] = pOut[0xC] & 0xFE;
    pOut[0xD] = pOut[0xD] & 0xDF;
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x121) & 0x20) != 0 && *(int*)(pOwner + 0x1A4) != 0)
    {
        pOut[2] = pOut[2] | 0x20;
        pOut[3] = pOut[3] | 0x40;
        pOut[9] = pOut[9] & 0xFE;
        pOut[6] = pOut[6] & 0x7F;
        pOut[0xB] = pOut[0xB] & 0x9F;
        pOut[10] = pOut[10] & 0xFB;
        return;
    }
    if ((*(unsigned char*)(pOwner + 0x120) & 0x80) == 0 && (*(unsigned char*)(pOwner + 0x120) & 0x40) == 0)
        return;
    pOut[9] = pOut[9] & 0xFE;
    pOut[6] = pOut[6] & 0x7F;
    pOut[0xB] = pOut[0xB] & 0xDF;
    pOut[10] = pOut[10] & 0xFB;
}

// retail 82312078 - PROVISIONAL name: update slot; when bit 30 of +0x20 is set, owner+0x49A bit 1 is clear and +0x5A is set, sets +0x5B and requests state 2 via virtual 0x1C
void AI_cBaseActionIF_UpdateRequest2_82312078(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0) return;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49A) & 2) != 0) return;
    if (*(char*)(pThis + 0x5A) == 0) return;
    void* pFn = (*(void***)pThis)[0x1C / 4];
    *(char*)(pThis + 0x5B) = 1;
    *(short*)(pThis + 0x1A) = 2;
    ((void(*)(char*))pFn)(pThis);
}

// retail 823120D0 - PROVISIONAL name: handle input event with kind (+0xC) 1/2/3: runs 823124D0 with the event's params (+0x10) after the virtual 0x60 check, or 82312640(1) for kind 3; consumes the event
void AI_cBaseActionIF_HandleInputEvent_823120D0(char* pThis, char* pEvent)
{
    int nKind = *(int*)(pEvent + 0xC);
    unsigned char bFlag;
    if (nKind == 1)
    {
        char cRes = ((char(*)(char*, int, int))(*(void***)pThis)[0x60 / 4])(pThis, 1, 0);
        if (cRes == 0 && (*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
            return;
        bFlag = 0;
    }
    else
    {
        if (nKind != 2)
        {
            if (nKind != 3) return;
            if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) != 0)
                sub_82312640(pThis, 1);
            goto lblConsume;
        }
        char cRes = ((char(*)(char*, int, int))(*(void***)pThis)[0x60 / 4])(pThis, 1, 1);
        if (cRes == 0)
        {
            if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
                return;
            if (*(char*)(pThis + 0x5C) == 0 && *(int*)(*(char**)(pEvent + 0x10) + 0x1C) == *(int*)(pThis + 0x40))
                goto lblConsume;
        }
        bFlag = 1;
    }
    AI_cBaseActionIF_SetupFromParams_823124D0(pThis, *(char**)(pEvent + 0x10), bFlag);
lblConsume:
    *(char*)(pEvent + 0xA) = 0;
}

// retail 82312498 - PROVISIONAL name: when the passed block's +0x78 is not 2, +0x5A is set and +0x52 clear, sets +0x5B and requests state 2
void AI_cBaseActionIF_RequestState2_82312498(char* pThis, char* pBlock)
{
    if (*(int*)(pBlock + 0x78) == 2) return;
    if (*(char*)(pThis + 0x5A) == 0) return;
    if (*(char*)(pThis + 0x52) == 0)
    {
        *(char*)(pThis + 0x5B) = 1;
        *(short*)(pThis + 0x1A) = 2;
    }
}

extern int Glob_82BADF60;   // retail 82BADF60
// retail 82312AB8 - PROVISIONAL name: reset the request fields (+0x40..+0x5C), +0x48/+0x4C = 0.25f, +0x44 = default, clear pending state (+0x1A/+0x1C)
void AI_cBaseActionIF_ResetRequest_82312AB8(char* pThis)
{
    *(char*)(pThis + 0x58) = 0;
    *(char*)(pThis + 0x59) = 0;
    *(char*)(pThis + 0x5A) = 0;
    *(char*)(pThis + 0x5B) = 0;
    *(char*)(pThis + 0x5C) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = Glob_82BADF60;
    *(char*)(pThis + 0x50) = 0;
    *(int*)(pThis + 0x48) = 0x3E800000;
    *(char*)(pThis + 0x51) = 0;
    *(int*)(pThis + 0x4C) = 0x3E800000;
    *(char*)(pThis + 0x52) = 0;
    *(char*)(pThis + 0x53) = 0;
    *(char*)(pThis + 0x54) = 0;
    *(char*)(pThis + 0x55) = 0;
    *(char*)(pThis + 0x56) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 82312B20 - PROVISIONAL name: points the output record (+0) at this+0x24, copies byte +0x59 to out +8 and clears it
void AI_cBaseActionIF_TakeFlag59_82312B20(char* pThis, char** pOut)
{
    char c = *(char*)(pThis + 0x59);
    pOut[0] = pThis + 0x24;
    *(char*)(pOut + 2) = c;
    *(char*)(pThis + 0x59) = 0;
}

// retail 82312FD0 - PROVISIONAL name: fill the output flag bytes (as 82311F58 without the +0x56/+0x58 tests; [0] |= 0x20)
void AI_cBaseActionIF_FillOutput_82312FD0(char* pThis, unsigned char* pOut)
{
    pOut[0] = pOut[0] | 0x20;
    if (*(char*)(pThis + 0x52) != 0)
        pOut[0xC] = pOut[0xC] & 0xFB;
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x121) & 0x20) != 0 && *(int*)(pOwner + 0x1A4) != 0)
    {
        pOut[2] = pOut[2] | 0x20;
        pOut[3] = pOut[3] | 0x40;
        pOut[9] = pOut[9] & 0xFE;
        pOut[6] = pOut[6] & 0x7F;
        pOut[0xB] = pOut[0xB] & 0x9F;
        pOut[10] = pOut[10] & 0xFB;
        return;
    }
    if ((*(unsigned char*)(pOwner + 0x120) & 0x80) == 0 && (*(unsigned char*)(pOwner + 0x120) & 0x40) == 0)
        return;
    pOut[9] = pOut[9] & 0xFE;
    pOut[6] = pOut[6] & 0x7F;
    pOut[0xB] = pOut[0xB] & 0xDF;
    pOut[10] = pOut[10] & 0xFB;
}

// retail 823130B0 - PROVISIONAL name: when owner+0x49A bit 0 is clear and +0x59 is set, sets +0x5A and runs Release2(1)
void AI_cBaseActionIF_TryRelease_823130B0(char* pThis)
{
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49A) & 1) != 0) return;
    if (*(char*)(pThis + 0x59) == 0) return;
    *(char*)(pThis + 0x5A) = 1;
    AI_cBaseActionIF_Release2_82313608(pThis, 1);
}

// retail 82313450 - PROVISIONAL name: when the block's +0x78 is not 2, +0x59 set and +0x52 clear sets +0x5A and requests state 2; also requests state 2 when the owner body's virtual 0xC4 returns false
void AI_cBaseActionIF_RequestState2B_82313450(char* pThis, char* pBlock)
{
    if (*(int*)(pBlock + 0x78) != 2 && *(char*)(pThis + 0x59) != 0 && *(char*)(pThis + 0x52) == 0)
    {
        *(char*)(pThis + 0x5A) = 1;
        *(short*)(pThis + 0x1A) = 2;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (((char(*)(char*))(*(void***)pBody)[0xC4 / 4])(pBody) == 0)
    {
        *(char*)(pThis + 0x5A) = 1;
        *(short*)(pThis + 0x1A) = 2;
    }
}

// retail 82314E50 - PROVISIONAL name: fill the output flag bytes (clears [0xC] bit 0, [5] |= 0x30, masks bits in [8]/[9]/[0xA]/[0xB])
void AI_cBaseActionIF_FillOutput_82314E50(char* pThis, unsigned char* pOut)
{
    pOut[0xC] = pOut[0xC] & 0xFE;
    pOut[5] = pOut[5] | 0x30;
    pOut[10] = pOut[10] & 199;
    pOut[9] = pOut[9] & 0xCB;
    pOut[8] = pOut[8] & 199;
    pOut[0xB] = pOut[0xB] & 0xBF;
}

// retail 82314EA0 - PROVISIONAL name: on key event (state 1) with code 0x30..0x31 and value -1 or 2 requests state 2 via virtual 0x1C and consumes the event
void AI_cBaseActionIF_HandleKeyEvent_82314EA0(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent == 1 && nCode > 0x2F && nCode < 0x32 && (nValue == -1 || nValue == 2))
    {
        void* pFn = (*(void***)pThis)[0x1C / 4];
        *(short*)(pThis + 0x1A) = 2;
        ((void(*)(char*))pFn)(pThis);
        *pEvent = 0;
    }
}

extern char Glob_82E52AAC[];   // retail 82E52AAC (state marker)
// retail 82314C28 - PROVISIONAL name: update slot of the 82E52AAB state: when the body float (+0x534) exceeds its virtual 0x4A0 result and body+0x929 bit 2 is clear, enters the 82E52AAD state (owner+0x49E = 0x2F, update slot = 82314D28) and sets the 0x448 object's float +0xA30 = 0.5f with bit 6 of +0xA4C
void AI_cStateMachine2_Update2AB_82314C28(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fCur = *(float*)(pBody + 0x534);
    float fMax = ((float(*)(char*))(*(void***)pBody)[0x4A0 / 4])(pBody);
    if (fMax < fCur && (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x929) & 4) == 0)
    {
        if (*(char**)(pThis + 4) != Glob_82E52AAD)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52AAD;
            *(void**)(pThis + 8) = (void*)sub_82314D28;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0x2F;
            *(unsigned short*)(pOwner + 0x114) = nId;
        }
        char* pB2 = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pObj = ((char*(*)(char*))(*(void***)pB2)[0x448 / 4])(pB2);
        *(int*)(pObj + 0xA30) = 0x3F000000;
        *(unsigned char*)(pObj + 0xA4C) |= 0x40;
    }
}

// retail 82314D28 - PROVISIONAL name: update slot of the 82E52AAD state: when the body float (+0x534) is below its virtual 0x4A0 result or body+0x929 bit 2 is set, enters the 82E52AAC state (owner+0x49E = 0x2E, update slot = 82314C28)
void sub_82314D28(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fCur = *(float*)(pBody + 0x534);
    float fMax = ((float(*)(char*))(*(void***)pBody)[0x4A0 / 4])(pBody);
    if ((fCur < fMax || (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x929) & 4) != 0)
        && *(char**)(pThis + 4) != Glob_82E52AAC)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52AAC;
        *(void**)(pThis + 8) = (void*)AI_cStateMachine2_Update2AB_82314C28;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x2E;
        *(unsigned short*)(pOwner + 0x114) = nId;
    }
}

extern char Glob_82E52AAE[];   // retail 82E52AAE (state marker)
// retail 82315100 - PROVISIONAL name: sets owner+0x114 = +0x18 and owner+0x49E to 0x30 when the body float (+0x534) is at or below its virtual 0x4A0 result, else 0x31
void sub_82315100(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fCur = *(float*)(pBody + 0x534);
    float fMax = ((float(*)(char*))(*(void***)pBody)[0x4A0 / 4])(pBody);
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char bStage = 0x31;
    *(unsigned short*)(pOwner + 0x114) = *(unsigned short*)(pThis + 0x18);
    if (fCur <= fMax)
        bStage = 0x30;
    *(unsigned char*)(pOwner + 0x49E) = bStage;
}

// retail 82314F18 - PROVISIONAL name: enters the 82E52AAE state (handlers = 82299000, +0x50 = 1, runs 82315100, request state 2) after releasing the owner's handlers; posts HUD messages 0x3A and 0x3C when the owner is the linked body. Returns 1.
char AI_cBaseActionIF_Enter82E52AAE_82314F18(char* pThis)
{
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    *(char*)(pThis + 0x50) = 1;
    if (*(char**)(pThis + 4) != Glob_82E52AAE)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AAE;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        sub_82315100(pThis);
    }
    *(short*)(pThis + 0x1A) = 2;
    if (CBaseActionIF_OwnerIsLinked(pThis))
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x3A;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
        sHudMessage hudMsg2;
        hudMsg2.nID = 0x3C;
        hudMsg2.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg2);
    }
    return 1;
}

// retail 82315018 - PROVISIONAL name: returns the float at +0x1A0 of the body's config block (body+0x4D0)
float AI_cBaseActionIF_GetBodyParam0_82315018(char* pThis)
{
    return *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x1A0);
}

// retail 82315030 - PROVISIONAL name: returns the float at +0x1A4 of the body's config block (body+0x4D0)
float AI_cBaseActionIF_GetBodyParam1_82315030(char* pThis)
{
    return *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x1A4);
}

// retail 82315048 - PROVISIONAL name: returns the float at +0x1A8 of the body's config block (body+0x4D0)
float AI_cBaseActionIF_GetBodyParam2_82315048(char* pThis)
{
    return *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x1A8);
}

// retail 82315060 - PROVISIONAL name: returns the float at +0x1AC of the body's config block (body+0x4D0)
float AI_cBaseActionIF_GetBodyParam3_82315060(char* pThis)
{
    return *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x1AC);
}

// retail 82315078 - PROVISIONAL name: returns the float at +0x1B0 of the body's config block (body+0x4D0)
float AI_cBaseActionIF_GetBodyParam4_82315078(char* pThis)
{
    return *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x1B0);
}

// retail 82315090 - PROVISIONAL name: returns the float at +0x1B4 of the body's config block (body+0x4D0)
float AI_cBaseActionIF_GetBodyParam5_82315090(char* pThis)
{
    return *(float*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x4D0) + 0x1B4);
}

// retail 823150A8 - PROVISIONAL name: runs the input gate 822DF1F8(1) when owner flags (+0x495 bit 2 clear, +0x499 bit 5, +0x491 bit 6) allow it and the body count (+0x538) is above 1; otherwise 0
char AI_cBaseActionIF_CanTriggerFlags_823150A8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x495) & 4) == 0 && (*(unsigned char*)(pOwner + 0x499) & 0x20) != 0 &&
        (*(unsigned char*)(pOwner + 0x491) & 0x40) != 0 && *(int*)(*(char**)(pOwner + 0x104) + 0x538) > 1)
        return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
    return 0;
}

// retail 823151C8 - PROVISIONAL name: per-frame pending-request dispatch (short at +0x1A selects 1..3: Kind2Or5 / Kind2 / Kind5), then fire and clear the callback at +0x1C
void AI_cBaseActionIF_UpdateRequest_823151C8(char* pThis)
{
    short sReq = *(short*)(pThis + 0x1A);
    if (sReq == 1)
    {
        AI_cBaseActionIF_SendKind2Or5_82315430(pThis);
    }
    else if (sReq == 2)
    {
        if (AI_cBaseActionIF_SendKind2_82315518(pThis))
            *(short*)(pThis + 0x1A) = 0;
    }
    else if (sReq == 3 && AI_cBaseActionIF_SendKind5_82300AD8(pThis))
    {
        *(short*)(pThis + 0x1A) = 0;
    }
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 82315270 - PROVISIONAL name: fill the output flag bytes ([7] |= 0x60; when +0x24 is clear masks bits in [8]..[0xC])
void AI_cBaseActionIF_FillOutput_82315270(char* pThis, unsigned char* pOut)
{
    pOut[7] = pOut[7] | 0x60;
    if (*(char*)(pThis + 0x24) == 0)
    {
        pOut[0xB] = pOut[0xB] & 0x3F;
        pOut[8] = pOut[8] & 0xDB;
        pOut[10] = pOut[10] & 199;
        pOut[9] = pOut[9] & 0xEE;
        pOut[0xC] = pOut[0xC] & 0xBF;
    }
}

// retail 82315700 - PROVISIONAL name: update slot; when +0x24 is set and owner+0x121 bit 1 is set and the body float (+0x530) is above g_f82071E28 requests state 1
void AI_cBaseActionIF_UpdateRequest1_82315700(char* pThis)
{
    if (*(char*)(pThis + 0x24) == 0) return;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 2) == 0) return;
    if (g_f82071E28 < *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530))
        *(short*)(pThis + 0x1A) = 1;
}

// retail 82315758 - PROVISIONAL name: reset an action message (+4 = 0, +9 = 0, status +0xA = 1, +0xB &= 0x1F)
void AI_cBaseActionIF_InitMsg_82315758(sActionMsg* pMsg)
{
    pMsg->m_b09 = 0;
    pMsg->m_n04 = 0;
    pMsg->m_bStatus = 1;
    pMsg->m_b0B &= 0x1F;
}

// retail 82315780 - PROVISIONAL name: fold an action message's bytes (+0xA, bit 7 of +0xB, +8) into a running checksum block (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_ChecksumMsg_82315780(char* pMsg, char* pStats)
{
    unsigned char b = *(unsigned char*)(pMsg + 10);
    *(short*)(pStats + 0x8A) = *(short*)(pStats + 0x8A) + 1;
    double d = (double)b + *(double*)(pStats + 0x78);
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 0xB);
    short n = *(short*)(pStats + 0x8A);
    *(short*)(pStats + 0x8A) = n + 1;
    d = (double)(b >> 7) + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 8);
    *(short*)(pStats + 0x8A) = n + 2;
    *(double*)(pStats + 0x78) = (double)b + d;
}

extern unsigned int Glob_8306F480[4];   // retail 8306F480 (16-byte constant vector)
// retail 82315860 - PROVISIONAL name: reset an action message (+4 = 0, +9 = 0, +0xA = 1, +0xB &= 0x1F, +0x10 = vector 8306F480 (16-aligned), +0x20 = -1, +0x24 = 0)
void AI_cBaseActionIF_InitMsg2_82315860(char* pMsg)
{
    unsigned int v3 = Glob_8306F480[3];
    unsigned int v2 = Glob_8306F480[2];
    unsigned int v1 = Glob_8306F480[1];
    unsigned int* pVec = (unsigned int*)((unsigned int)(pMsg + 0x10) & 0xFFFFFFF0);
    pVec[0] = Glob_8306F480[0];
    pVec[1] = v1;
    pVec[2] = v2;
    pVec[3] = v3;
    *(unsigned int*)(pMsg + 0x20) = 0xFFFFFFFF;
    *(char*)(pMsg + 10) = 1;
    *(int*)(pMsg + 0x24) = 0;
    *(char*)(pMsg + 9) = 0;
    *(int*)(pMsg + 4) = 0;
    *(unsigned char*)(pMsg + 0xB) = *(unsigned char*)(pMsg + 0xB) & 0x1F;
}

// retail 823158A8 - PROVISIONAL name: fold an action message (bytes +0xA, bit 7 of +0xB, +8; floats +0x10/+0x14/+0x18; int +0x20) into a running checksum block (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_ChecksumMsg2_823158A8(char* pMsg, char* pStats)
{
    unsigned char b = *(unsigned char*)(pMsg + 10);
    *(short*)(pStats + 0x8A) = *(short*)(pStats + 0x8A) + 1;
    double d = (double)b + *(double*)(pStats + 0x78);
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 0xB);
    short n = *(short*)(pStats + 0x8A);
    *(short*)(pStats + 0x8A) = n + 1;
    d = (double)(b >> 7) + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 8);
    *(short*)(pStats + 0x8A) = n + 2;
    *(double*)(pStats + 0x78) = (double)b + d;
    float f = *(float*)(pMsg + 0x10);
    *(short*)(pStats + 0x8A) = n + 3;
    d = (double)f + *(double*)(pStats + 0x78);
    *(double*)(pStats + 0x78) = d;
    f = *(float*)(pMsg + 0x14);
    *(short*)(pStats + 0x8A) = n + 4;
    d = (double)f + d;
    *(double*)(pStats + 0x78) = d;
    f = *(float*)(pMsg + 0x18);
    *(short*)(pStats + 0x8A) = n + 5;
    d = (double)f + d;
    *(double*)(pStats + 0x78) = d;
    int i = *(int*)(pMsg + 0x20);
    *(short*)(pStats + 0x8A) = n + 6;
    *(double*)(pStats + 0x78) = (double)(long long)i + d;
}

extern float Glob_82BAE734[];   // retail 82BAE734 (float constant block; [4] = 82BAE744, [5] = 82BAE748)
// retail 823159A0 - PROVISIONAL name: reset an action message (+0xC = 82BAE748, +0x10/+0x14 = 82BAE744, +0x18..+0x1C cleared, +4 = 0, +9 = 0, +0xA = 1, +0xB &= 0x1F)
void AI_cBaseActionIF_InitMsg3_823159A0(char* pMsg)
{
    float f5 = Glob_82BAE734[5];
    *(float*)(pMsg + 0xC) = f5;
    float f4 = Glob_82BAE734[4];
    *(float*)(pMsg + 0x10) = f4;
    float f4b = Glob_82BAE734[4];
    *(char*)(pMsg + 0x19) = 0;
    *(char*)(pMsg + 0x18) = 0;
    *(char*)(pMsg + 0x1A) = 0;
    *(float*)(pMsg + 0x14) = f4b;
    *(int*)(pMsg + 0x1C) = 0;
    *(char*)(pMsg + 9) = 0;
    *(int*)(pMsg + 4) = 0;
    *(char*)(pMsg + 0xA) = 1;
    *(unsigned char*)(pMsg + 0xB) = *(unsigned char*)(pMsg + 0xB) & 0x1F;
}

// retail 823159F8 - PROVISIONAL name: fold an action message (floats +0x10/+0x14; bytes +0x19/+0x18/+0x1A; int +0x1C; bytes +0xA, bit 7 of +0xB, +8) into a running checksum block (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_ChecksumMsg3_823159F8(char* pMsg, char* pStats)
{
    short n = *(short*)(pStats + 0x8A);
    *(double*)(pStats + 0x78) = (double)*(float*)(pMsg + 0x10) + *(double*)(pStats + 0x78);
    *(short*)(pStats + 0x8A) = n + 1;
    double d = (double)*(float*)(pMsg + 0x14) + *(double*)(pStats + 0x78);
    *(double*)(pStats + 0x78) = d;
    *(short*)(pStats + 0x8A) = n + 2;
    unsigned char b = *(unsigned char*)(pMsg + 0x19);
    n = *(short*)(pStats + 0x8A);
    *(short*)(pStats + 0x8A) = n + 1;
    d = (double)b + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 0x18);
    *(short*)(pStats + 0x8A) = n + 2;
    d = (double)b + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 0x1A);
    *(short*)(pStats + 0x8A) = n + 3;
    *(double*)(pStats + 0x78) = (double)b + d;
    int i = *(int*)(pMsg + 0x1C);
    *(short*)(pStats + 0x8A) = n + 4;
    d = (double)(long long)i + *(double*)(pStats + 0x78);
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 10);
    *(short*)(pStats + 0x8A) = n + 5;
    d = (double)b + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 0xB);
    *(short*)(pStats + 0x8A) = n + 6;
    d = (double)(b >> 7) + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 8);
    *(short*)(pStats + 0x8A) = n + 7;
    *(double*)(pStats + 0x78) = (double)b + d;
}

// retail 82315B48 - PROVISIONAL name: reset an action message (+0xC = 0, +0xA = 1, +9 = 0, +4 = 0, +0xB &= 0x1F)
void AI_cBaseActionIF_InitMsg4_82315B48(char* pMsg)
{
    *(int*)(pMsg + 0xC) = 0;
    *(char*)(pMsg + 10) = 1;
    *(char*)(pMsg + 9) = 0;
    *(int*)(pMsg + 4) = 0;
    *(unsigned char*)(pMsg + 0xB) = *(unsigned char*)(pMsg + 0xB) & 0x1F;
}

// retail 82315B78 - PROVISIONAL name: fold an action message (float +0xC, byte +0xA, bit 7 of +0xB, byte +8) into a running checksum block (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_ChecksumMsg4_82315B78(char* pMsg, char* pStats)
{
    char* pS = pStats + 0x40;
    float f = *(float*)(pMsg + 0xC);
    *(double*)(pS + 0x38) = (double)f + *(double*)(pS + 0x38);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    unsigned char b = *(unsigned char*)(pMsg + 0xA);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)b + *(double*)(pS + 0x38);
    b = *(unsigned char*)(pMsg + 0xB);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)(b >> 7) + *(double*)(pS + 0x38);
    b = *(unsigned char*)(pMsg + 8);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)b + *(double*)(pS + 0x38);
}

// retail 82315C10 - PROVISIONAL name: reset an action message (+0xC = 0, +9 = 0, +4 = 0, +0xA = 1, +0xB &= 0x1F)
void AI_cBaseActionIF_InitMsg5_82315C10(char* pMsg)
{
    *(int*)(pMsg + 0xC) = 0;
    *(char*)(pMsg + 9) = 0;
    *(int*)(pMsg + 4) = 0;
    *(char*)(pMsg + 10) = 1;
    *(unsigned char*)(pMsg + 0xB) = *(unsigned char*)(pMsg + 0xB) & 0x1F;
}

// retail 82315C38 - PROVISIONAL name: fold an action message (byte +0xA, bit 7 of +0xB, byte +8, int +0xC) into a running checksum block (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_ChecksumMsg5_82315C38(char* pMsg, char* pStats)
{
    char* pS = pStats + 0x40;
    unsigned char b = *(unsigned char*)(pMsg + 0xA);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)b + *(double*)(pS + 0x38);
    b = *(unsigned char*)(pMsg + 0xB);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)(b >> 7) + *(double*)(pS + 0x38);
    b = *(unsigned char*)(pMsg + 8);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)b + *(double*)(pS + 0x38);
    int i = *(int*)(pMsg + 0xC);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)(long long)i + *(double*)(pS + 0x38);
}

// retail 82315CE0 - PROVISIONAL name: reset an action message (+0x14 = 820722DC, +0xA = 1, +0xC = 0, +0x10 = 0, +9 = 0, +4 = 0, +0xB &= 0x1F)
void AI_cBaseActionIF_InitMsg6_82315CE0(sActionMsg* pMsg)
{
    pMsg->m_f14 = Glob_820722DC;
    pMsg->m_bStatus = 1;
    pMsg->m_n0C = 0;
    pMsg->m_b10 = 0;
    pMsg->m_b09 = 0;
    pMsg->m_n04 = 0;
    pMsg->m_b0B &= 0x1F;
}

// retail 82315D18 - PROVISIONAL name: fold an action message (byte +0xA, bit 7 of +0xB, byte +8, int +0xC, byte +0x10, float +0x14) into a running checksum block (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_ChecksumMsg6_82315D18(char* pMsg, char* pStats)
{
    char* pS = pStats + 0x40;
    unsigned char b = *(unsigned char*)(pMsg + 0xA);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)b + *(double*)(pS + 0x38);
    b = *(unsigned char*)(pMsg + 0xB);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)(b >> 7) + *(double*)(pS + 0x38);
    b = *(unsigned char*)(pMsg + 8);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)b + *(double*)(pS + 0x38);
    int i = *(int*)(pMsg + 0xC);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)(long long)i + *(double*)(pS + 0x38);
    b = *(unsigned char*)(pMsg + 0x10);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)b + *(double*)(pS + 0x38);
    float f = *(float*)(pMsg + 0x14);
    *(short*)(pS + 0x4A) = *(short*)(pS + 0x4A) + 1;
    *(double*)(pS + 0x38) = (double)f + *(double*)(pS + 0x38);
}

// retail 82315E00 - PROVISIONAL name: reset an action message (+0xC = 820722DC, +0xA = 1, +0x10 = 0, +9 = 0, +4 = 0, +0xB &= 0x1F)
void AI_cBaseActionIF_InitMsg7_82315E00(char* pMsg)
{
    *(float*)(pMsg + 0xC) = Glob_820722DC;
    *(char*)(pMsg + 10) = 1;
    *(char*)(pMsg + 0x10) = 0;
    *(char*)(pMsg + 9) = 0;
    *(int*)(pMsg + 4) = 0;
    *(unsigned char*)(pMsg + 0xB) = *(unsigned char*)(pMsg + 0xB) & 0x1F;
}

// retail 82315E38 - PROVISIONAL name: fold an action message (float +0xC, byte +0x10, bit 5 of +0xB, byte +0xA, bit 7 of +0xB, byte +8) into a running checksum block (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_ChecksumMsg7_82315E38(char* pMsg, char* pStats)
{
    double d = (double)*(float*)(pMsg + 0xC) + *(double*)(pStats + 0x78);
    *(double*)(pStats + 0x78) = d;
    *(short*)(pStats + 0x8A) = *(short*)(pStats + 0x8A) + 1;
    unsigned char b = *(unsigned char*)(pMsg + 0x10);
    *(short*)(pStats + 0x8A) = *(short*)(pStats + 0x8A) + 1;
    d = (double)b + d;
    *(double*)(pStats + 0x78) = d;
    short n = *(short*)(pStats + 0x8A);
    b = *(unsigned char*)(pMsg + 0xB);
    *(short*)(pStats + 0x8A) = n + 1;
    d = (double)(b >> 5 & 1) + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 10);
    *(short*)(pStats + 0x8A) = n + 2;
    d = (double)b + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 0xB);
    *(short*)(pStats + 0x8A) = n + 3;
    d = (double)(b >> 7) + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 8);
    *(short*)(pStats + 0x8A) = n + 4;
    *(double*)(pStats + 0x78) = (double)b + d;
}

// retail 82315F20 - PROVISIONAL name: reset an action message (+0xC = 0, +0x10 = 0, +9 = 0, +4 = 0, +0xA = 1, +0xB &= 0x1F)
void AI_cBaseActionIF_InitMsg8_82315F20(char* pMsg)
{
    *(int*)(pMsg + 0xC) = 0;
    *(int*)(pMsg + 0x10) = 0;
    *(char*)(pMsg + 9) = 0;
    *(int*)(pMsg + 4) = 0;
    *(char*)(pMsg + 10) = 1;
    *(unsigned char*)(pMsg + 0xB) = *(unsigned char*)(pMsg + 0xB) & 0x1F;
}

// retail 82315F50 - PROVISIONAL name: fold an action message (int +0xC, byte +0xA, bit 7 of +0xB, byte +8) into a running checksum block (double at +0x78, count at +0x8A)
void AI_cBaseActionIF_ChecksumMsg8_82315F50(char* pMsg, char* pStats)
{
    int i = *(int*)(pMsg + 0xC);
    *(short*)(pStats + 0x8A) = *(short*)(pStats + 0x8A) + 1;
    double d = (double)(long long)i + *(double*)(pStats + 0x78);
    *(double*)(pStats + 0x78) = d;
    unsigned char b = *(unsigned char*)(pMsg + 10);
    short n = *(short*)(pStats + 0x8A);
    *(short*)(pStats + 0x8A) = n + 1;
    d = (double)b + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 0xB);
    *(short*)(pStats + 0x8A) = n + 2;
    d = (double)(b >> 7) + d;
    *(double*)(pStats + 0x78) = d;
    b = *(unsigned char*)(pMsg + 8);
    *(short*)(pStats + 0x8A) = n + 3;
    *(double*)(pStats + 0x78) = (double)b + d;
}

// retail 82315FF8 - PROVISIONAL name: fold an action record's fields (int +0x6C, byte +0x68, floats +0x5C/+0x60/+0x58/+0x64) into its own running checksum (double at +0x38, count at +0x4A)
void AI_cBaseActionIF_ChecksumSelf_82315FF8(char* pRec)
{
    int i = *(int*)(pRec + 0x6C);
    *(short*)(pRec + 0x4A) = *(short*)(pRec + 0x4A) + 1;
    *(double*)(pRec + 0x38) = (double)(long long)i + *(double*)(pRec + 0x38);
    unsigned char b = *(unsigned char*)(pRec + 0x68);
    *(short*)(pRec + 0x4A) = *(short*)(pRec + 0x4A) + 1;
    *(double*)(pRec + 0x38) = (double)b + *(double*)(pRec + 0x38);
    *(short*)(pRec + 0x4A) = *(short*)(pRec + 0x4A) + 1;
    *(double*)(pRec + 0x38) = (double)*(float*)(pRec + 0x5C) + *(double*)(pRec + 0x38);
    *(short*)(pRec + 0x4A) = *(short*)(pRec + 0x4A) + 1;
    *(double*)(pRec + 0x38) = (double)*(float*)(pRec + 0x60) + *(double*)(pRec + 0x38);
    *(short*)(pRec + 0x4A) = *(short*)(pRec + 0x4A) + 1;
    *(double*)(pRec + 0x38) = (double)*(float*)(pRec + 0x58) + *(double*)(pRec + 0x38);
    *(short*)(pRec + 0x4A) = *(short*)(pRec + 0x4A) + 1;
    *(double*)(pRec + 0x38) = (double)*(float*)(pRec + 0x64) + *(double*)(pRec + 0x38);
}

// retail 8230B208 - PROVISIONAL name: sets pending request 1 and calls virtual 0x1C (tail call)
void AI_cBaseActionIF_Request1_8230B208(char* pThis)
{
    void* pFn = (*(void***)pThis)[0x1C / 4];
    *(short*)(pThis + 0x1A) = 1;
    ((void(*)(void*))pFn)(pThis);
}

// retail 8230B220 - PROVISIONAL name: sets pending request 2 and calls virtual 0x1C (tail call)
void AI_cBaseActionIF_Request2_8230B220(char* pThis)
{
    void* pFn = (*(void***)pThis)[0x1C / 4];
    *(short*)(pThis + 0x1A) = 2;
    ((void(*)(void*))pFn)(pThis);
}

extern void sub_8230A5C0(char* pThis, int nArg);   // retail 8230A5C0 

// retail 8230A6B8 - PROVISIONAL name: when owner flags +0x493 or +0x492 have bit 5 set, requests 1; then tail-calls 8230A5C0(this, 0xB)
void AI_cBaseActionIF_CheckOwnerFlags_8230A6B8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bSet;
    if ((*(unsigned char*)(pOwner + 0x493) & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x492) & 0x20) != 0)
        bSet = true;
    else
        bSet = false;
    if (bSet)
        *(short*)(pThis + 0x1A) = 1;
    sub_8230A5C0(pThis, 0xB);
}

extern float sub_82185E90(float fA, float fB);        // retail 82185E90
extern float sub_8221A848(void* pObj, int nArg);      // retail 8221A848
extern void sub_822BB0D8(void* pObj, float fAngle);   // retail 822BB0D8
extern float Glob_82BAAEB4;                           // retail 82BAAEB4
extern float Glob_82BAAE94;                           // retail 82BAAE94

// retail 8230A5C0 - PROVISIONAL name: sets the body's angle (wrapped blend of this+0x28/+0x24 when the vcall 0x448 record's byte +0xB0 equals nId, else the body's float +0x1044), then calls virtual 0x170
void sub_8230A5C0(char* pThis, int nId)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pRec = ((char*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody);
    float fAngle;
    if ((int)*(unsigned char*)(pRec + 0xB0) == nId)
    {
        char* pRec2 = ((char*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody);
        float fBase = *(float*)(pThis + 0x28);
        float fDiff = sub_82185E90(fBase, *(float*)(pThis + 0x24));
        float fScale = sub_8221A848(pRec2 + 0xC0, 0);
        fAngle = fDiff * fScale + fBase;
        if (fAngle < Glob_82BAAE94) fAngle = Glob_82BAAEB4 + fAngle;
        if (Glob_82BAAEB4 < fAngle) fAngle = fAngle - Glob_82BAAEB4;
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    }
    else
    {
        fAngle = ((float*)pBody)[0x411];
    }
    sub_822BB0D8(pBody, fAngle);
    char* pBody2 = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void(*)(void*))(*(void***)pBody2)[0x170 / 4])(pBody2);
}

// retail 8230A700 - PROVISIONAL name: requests 1 when owner flags +0x493 or +0x492 have bit 5 set
void AI_cBaseActionIF_CheckOwnerFlagsOnly_8230A700(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bSet;
    if ((*(unsigned char*)(pOwner + 0x493) & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x492) & 0x20) != 0)
        bSet = true;
    else
        bSet = false;
    if (bSet)
        *(short*)(pThis + 0x1A) = 1;
}

// retail 8230A748 - PROVISIONAL name: as 8230A6B8 but tail-calls 8230A5C0(this, 0xE)
void AI_cBaseActionIF_CheckOwnerFlags_8230A748(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bSet;
    if ((*(unsigned char*)(pOwner + 0x493) & 0x20) != 0 || (*(unsigned char*)(pOwner + 0x492) & 0x20) != 0)
        bSet = true;
    else
        bSet = false;
    if (bSet)
        *(short*)(pThis + 0x1A) = 1;
    sub_8230A5C0(pThis, 0xE);
}

// retail 8230A578 - PROVISIONAL name: resets this+0x24/+0x28 (float Glob_82BAE734[4]), +0x2C (raw word of Glob_82BAE734[0]), clears +0x30/+0x31, pending request and callback
void AI_cBaseActionIF_ResetAngles_8230A578(char* pThis)
{
    *(float*)(pThis + 0x24) = Glob_82BAE734[4];
    *(float*)(pThis + 0x28) = Glob_82BAE734[4];
    *(int*)(pThis + 0x2C) = *(int*)&Glob_82BAE734[0];
    *(char*)(pThis + 0x30) = 0;
    *(char*)(pThis + 0x31) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 8230A038 - PROVISIONAL name: handles message n0C 2/3 (when virtual 0x54(1) or b10 set): request 2/4, stores f14 at +0x24 and the body's virtual 0x2A0 float at +0x28, calls virtual 0x1C and consumes the message
void AI_cBaseActionIF_HandleMsg_8230A038(char* pThis, char* pMsg)
{
    short nRequest;
    if (*(int*)(pMsg + 0xC) == 2)
    {
        char bOk = ((char(*)(void*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1);
        if (bOk == 0 && *(char*)(pMsg + 0x10) == 0) return;
        nRequest = 2;
    }
    else
    {
        if (*(int*)(pMsg + 0xC) != 3) return;
        char bOk = ((char(*)(void*, int))(*(void***)pThis)[0x54 / 4])(pThis, 1);
        if (bOk == 0 && *(char*)(pMsg + 0x10) == 0) return;
        nRequest = 4;
    }
    int nVal = *(int*)(pMsg + 0x14);
    *(short*)(pThis + 0x1A) = nRequest;
    *(int*)(pThis + 0x24) = nVal;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(float*)(pThis + 0x28) = ((float(*)(void*))(*(void***)pBody)[0x2A0 / 4])(pBody);
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *(char*)(pMsg + 0xA) = 0;
    *(int*)(pMsg + 0xC) = 0;
}

// retail 8230A130 - PROVISIONAL name: on key event (state 1) codes 0xB/0xC/0xD/0xE with value -1 request 3/1/5/6 via virtual 0x1C; code 0xE value 2 sets +0x31; consumes the event
void AI_cBaseActionIF_HandleKeyEvent_8230A130(char* pThis, int* pEvent, int nCode, short nValue)
{
    short nRequest;
    if (*pEvent != 1) return;
    switch (nCode)
    {
    case 0xB:
        if (nValue != -1) return;
        nRequest = 3;
        break;
    case 0xC:
        if (nValue != -1) return;
        nRequest = 1;
        break;
    case 0xD:
        if (nValue != -1) return;
        nRequest = 5;
        break;
    case 0xE:
        if (nValue == 2)
        {
            *(char*)(pThis + 0x31) = 1;
            *pEvent = 0;
            return;
        }
        if (nValue != -1) return;
        nRequest = 6;
        break;
    default:
        return;
    }
    *(short*)(pThis + 0x1A) = nRequest;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvent = 0;
}

extern char Glob_82E52A92[];   // retail 82E52A92 (state marker)

// retail 8230A230 - PROVISIONAL name: unless +0x20 bit 30, releases handlers and calls body virtual 0x170; stores 1 or 2 (angle diff <= Glob_82BAE744) at +0x2C and enters state 82E52A92 (stage byte 0xB)
int AI_cBaseActionIF_EnterState82E52A92_8230A230(char* pThis)
{
    if (((*(unsigned int*)(pThis + 0x20) >> 0x1E) & 1) == 0)
    {
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        char* pBody0 = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        ((void(*)(void*))(*(void***)pBody0)[0x170 / 4])(pBody0);
    }
    float fDiff = sub_82185E90(*(float*)(pThis + 0x28), *(float*)(pThis + 0x24));
    int nVal = 1;
    if (fDiff <= *(float*)&Glob_82BAE744)
        nVal = 2;
    *(int*)(pThis + 0x2C) = nVal;
    if (*(char**)(pThis + 4) != Glob_82E52A92)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        short nId = *(short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A92;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CheckOwnerFlags_8230A6B8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0xB;
        *(short*)(pOwner + 0x114) = nId;
    }
    return 1;
}

extern char Glob_82E52A95[];   // retail 82E52A95 (state marker)

// retail 8230A318 - PROVISIONAL name: as 8230A230 without the body virtual 0x170 call; enters state 82E52A95 (stage byte 0xD, update 8230A700)
int AI_cBaseActionIF_EnterState82E52A95_8230A318(char* pThis)
{
    if (((*(unsigned int*)(pThis + 0x20) >> 0x1E) & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    float fDiff = sub_82185E90(*(float*)(pThis + 0x28), *(float*)(pThis + 0x24));
    int nVal = 1;
    if (fDiff <= *(float*)&Glob_82BAE744)
        nVal = 2;
    *(int*)(pThis + 0x2C) = nVal;
    if (*(char**)(pThis + 4) != Glob_82E52A95)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        short nId = *(short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A95;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CheckOwnerFlagsOnly_8230A700;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0xD;
        *(short*)(pOwner + 0x114) = nId;
    }
    return 1;
}

extern char Glob_82E52A21[];   // retail 82E52A21 (state marker)
extern char Glob_82E52A96[];   // retail 82E52A96 (state marker)
extern char Glob_82E52A97[];   // retail 82E52A97 (state marker)
extern char Glob_82E52A98[];   // retail 82E52A98 (state marker)
extern char Glob_82E52A99[];   // retail 82E52A99 (state marker)

// retail 8230A790 - PROVISIONAL name: folds the state index (1..5 by marker 82E52A21/96/97/98/99) into the body's +0x40 block checksum, then bytes +0x2D/+0x2E, float +0x28 and byte +0x24 into the body checksum (+0x78/+0x8A), then base call
void AI_cBaseActionIF_ChecksumState_8230A790(char* pThis)
{
    char* pMarker = *(char**)(pThis + 4);
    char* pBody;
    char* pBlock;
    short nCount;
    double dAdd;
    if (pMarker == Glob_82E52A21)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        pBlock = pBody + 0x40;
        nCount = *(short*)(pBody + 0x8A) + 1;
        dAdd = 1.0;
    }
    else if (pMarker == Glob_82E52A96)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        pBlock = pBody + 0x40;
        nCount = *(short*)(pBody + 0x8A) + 1;
        dAdd = 2.0;
    }
    else if (pMarker == Glob_82E52A97)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        pBlock = pBody + 0x40;
        nCount = *(short*)(pBody + 0x8A) + 1;
        dAdd = 3.0;
    }
    else if (pMarker == Glob_82E52A98)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        pBlock = pBody + 0x40;
        nCount = *(short*)(pBody + 0x8A) + 1;
        dAdd = 4.0;
    }
    else if (pMarker == Glob_82E52A99)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        pBlock = pBody + 0x40;
        nCount = *(short*)(pBody + 0x8A) + 1;
        dAdd = 5.0;
    }
    else
    {
        goto tail;
    }
    *(short*)(pBlock + 0x4A) = nCount;
    *(double*)(pBlock + 0x38) = *(double*)(pBlock + 0x38) + dAdd;
tail:
    unsigned char b1 = *(unsigned char*)(pThis + 0x2D);
    char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b1 + *(double*)(pB + 0x78);
    unsigned char b2 = *(unsigned char*)(pThis + 0x2E);
    pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b2 + *(double*)(pB + 0x78);
    pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(double*)(pB + 0x78) = (double)*(float*)(pThis + 0x28) + *(double*)(pB + 0x78);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    unsigned char b3 = *(unsigned char*)(pThis + 0x24);
    pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b3 + *(double*)(pB + 0x78);
    sub_822DEFD0(pThis);
}

// retail 8230A9B0 - PROVISIONAL name: when owner byte +0x49B bit 6 is set dispatches the pending request (1..5, 9, 10, 0xB) to virtual handlers (0x80/0x84/0x98/0x9C/0x88/0x60/0x68/0x6C), clearing it on success; then fires and clears the callback at +0x1C
void AI_cBaseActionIF_DispatchRequest_8230A9B0(char* pThis)
{
    typedef char (*FnC)(char*);
    void** vt = *(void***)pThis;
    FnC pFn;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49B) & 0x40) == 0) goto done;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        pFn = (FnC)vt[0x80 / 4];
        break;
    case 2:
        pFn = (FnC)vt[0x84 / 4];
        if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xBB) & 1) != 0) break;
        pFn(pThis);
        ((FnC)(*(void***)pThis)[0x98 / 4])(pThis);
        ((FnC)(*(void***)pThis)[0x9C / 4])(pThis);
        goto clear;
    case 3:
        pFn = (FnC)vt[0x98 / 4];
        break;
    case 4:
        pFn = (FnC)vt[0x9C / 4];
        break;
    case 5:
        pFn = (FnC)vt[0x88 / 4];
        break;
    default:
        goto done;
    case 9:
    {
        char c = ((FnC)vt[0x60 / 4])(pThis);
        if (c == 0) goto done;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pRec = ((char*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody);
        *(int*)(pRec + 0xA34) = Glob_82BA8A8C;
        *(unsigned char*)(pRec + 0xA4C) |= 0x20;
        goto clear;
    }
    case 10:
    {
        char c = ((FnC)vt[0x68 / 4])(pThis);
        *(unsigned short*)(pThis + 0x1A) = (-(unsigned short)(c != 0) & 0xFFF7) + 9;
        goto done;
    }
    case 0xB:
        pFn = (FnC)vt[0x6C / 4];
    }
    if (pFn(pThis) != 0)
    {
clear:
        *(short*)(pThis + 0x1A) = 0;
    }
done:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)(void))*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 8230AB98 - PROVISIONAL name: fills the output block flags from the state marker (82E52A96 sets +4 bit 7; 97/99 set +3 bits 2|5 and clear +0xB bit 5; 98 sets +3 bit 1), clears +9/+0xA bits when the owner is flagged (+0x121 bit 0) or body's linked object virtual 0xC reports true, copies owner +0x121 bit 0 into +3 bit 0
void AI_cBaseActionIF_FillOutput_8230AB98(char* pThis, char* pOut)
{
    char* pMarker = *(char**)(pThis + 4);
    if (pMarker == Glob_82E52A96)
    {
        *(unsigned char*)(pOut + 4) = *(unsigned char*)(pOut + 4) | 0x80;
    }
    else
    {
        unsigned char b;
        if (pMarker == Glob_82E52A97)
        {
            b = *(unsigned char*)(pOut + 3) | 0x24;
            *(unsigned char*)(pOut + 0xB) = *(unsigned char*)(pOut + 0xB) & 0xDF;
        }
        else if (pMarker == Glob_82E52A99)
        {
            b = *(unsigned char*)(pOut + 3) | 0x24;
            *(unsigned char*)(pOut + 0xB) = *(unsigned char*)(pOut + 0xB) & 0xDF;
        }
        else
        {
            if (pMarker != Glob_82E52A98) goto tail;
            b = *(unsigned char*)(pOut + 3) | 2;
        }
        *(unsigned char*)(pOut + 3) = b;
    }
tail:
    char* pOwner = *(char**)(pThis + 0x10);
    char* pLinked;
    if ((*(unsigned char*)(pOwner + 0x121) & 1) != 0 ||
        (pLinked = *(char**)(*(char**)(pOwner + 0x104) + 0x1420),
         ((char(*)(void*))(*(void***)pLinked)[0xC / 4])(pLinked) != 0))
    {
        *(unsigned char*)(pOut + 9) = *(unsigned char*)(pOut + 9) & 0x3E;
        *(unsigned char*)(pOut + 10) = *(unsigned char*)(pOut + 10) & 0xDB;
    }
    *(unsigned char*)(pOut + 3) = (*(unsigned char*)(pOut + 3) & 0xFE) | (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 1);
}

// retail 8230AE90 - PROVISIONAL name: handles message status 2/3 via virtual 0xA0(0/1, b0B bit 6): status 2 failure stores Glob_82BAE744 at +0x28, success calls virtual 0x78 (status 3: 0x7C) and consumes the message
void AI_cBaseActionIF_HandleStatusMsg_8230AE90(char* pThis, char* pMsg)
{
    typedef char (*FnA0)(char*, int, int);
    if (*(char*)(pMsg + 10) == 2)
    {
        char c = ((FnA0)(*(void***)pThis)[0xA0 / 4])(pThis, 0, (*(unsigned char*)(pMsg + 0xB) >> 6) & 1);
        if (c == 0)
        {
            *(int*)(pThis + 0x28) = Glob_82BAE744;
        }
        else
        {
            ((void(*)(void*))(*(void***)pThis)[0x78 / 4])(pThis);
            *(char*)(pMsg + 10) = 0;
        }
    }
    else if (*(char*)(pMsg + 10) == 3)
    {
        char c = ((FnA0)(*(void***)pThis)[0xA0 / 4])(pThis, 1, (*(unsigned char*)(pMsg + 0xB) >> 6) & 1);
        if (c != 0)
        {
            ((void(*)(void*))(*(void***)pThis)[0x7C / 4])(pThis);
            *(char*)(pMsg + 10) = 0;
        }
    }
}

extern float Glob_82D7AFAC;   // retail 82D7AFAC

// retail 8230BDD8 - PROVISIONAL name: unless this+0x28 <= Glob_82D7AFAC and owner byte +0x49C bit 6 is set, requests 9
void AI_cBaseActionIF_UpdateRequest9_8230BDD8(char* pThis)
{
    if (*(float*)(pThis + 0x28) <= Glob_82D7AFAC &&
        (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49C) & 0x40) != 0)
        return;
    *(short*)(pThis + 0x1A) = 9;
}

extern void cActionManager_ReleaseHandlersB_822DB8B8(char* pChar);

// retail 8230B238 - PROVISIONAL name: releases handlers B, calls the owner sub-object's virtual 0x424(3), mirrors (its +0x4B0 == 3) into owner +0x120 bit 7, enters state 82E52A96 (stage byte 5 at +0x49F, update 8230BDD8)
int AI_cBaseActionIF_EnterState82E52A96_8230B238(char* pThis)
{
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    ((void(*)(void*, int))(*(void***)pSub)[0x424 / 4])(pSub, 3);
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) =
        ((*(int*)(pSub + 0x4B0) == 3) << 7) | (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x7F);
    if (*(char**)(pThis + 4) != Glob_82E52A96)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pOwner = *(char**)(pThis + 0x10);
        short nId = *(short*)(pThis + 0x18);
        *(char**)(pThis + 4) = Glob_82E52A96;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateRequest9_8230BDD8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49F) = 5;
        *(short*)(pOwner + 0x116) = nId;
        *(int*)(pThis + 0x28) = Glob_82BAE744;
    }
    return 1;
}

// retail 8230B6E8 - PROVISIONAL name: in state 82E52A96, advances this+0x28 by the time step unless the body's linked object (+0x1420) virtual 0xC reports true, in which case it is reset to Glob_82BAE744
void AI_cBaseActionIF_Tick_8230B6E8(float fDt, char* pThis)
{
    if (*(char**)(pThis + 4) == Glob_82E52A96)
    {
        char* pLinked = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x1420);
        char c = ((char(*)(void*))(*(void***)pLinked)[0xC / 4])(pLinked);
        float f;
        if (c == 0)
            f = *(float*)(pThis + 0x28) + fDt;
        else
            f = *(float*)&Glob_82BAE744;
        *(float*)(pThis + 0x28) = f;
    }
}

extern const char Glob_82089DD8[];   // retail 82089DD8

// retail 8230B888 - PROVISIONAL name: send kind-0x14 message (status 1, b08 0xE, n0C 2, b0B |= 0x80); returns true when the status was cleared by the receiver
char AI_cBaseActionIF_SendKind14_8230B888(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DD8;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    msg.m_b08 = 0xE;
    msg.m_n0C = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 0x14);
    return msg.m_bStatus == 0;
}

// retail 8230BB10 - PROVISIONAL name: clears bytes +0x2C/+0x2D/+0x2E/+0x24, stores Glob_82BAE744 at +0x28, clears pending request and callback
void AI_cBaseActionIF_ResetState_8230BB10(char* pThis)
{
    *(char*)(pThis + 0x2C) = 0;
    *(char*)(pThis + 0x2D) = 0;
    *(char*)(pThis + 0x2E) = 0;
    *(int*)(pThis + 0x28) = Glob_82BAE744;
    *(char*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 8230BB40 - PROVISIONAL name: when the held sub-object (+0x470, class 8306BC78) exists, stores its virtual 0x4D0 float at pParams+0x24 and copies byte +0x2D to pParams+0x40; clears +0x2D then runs 8230C2F8
void AI_cBaseActionIF_SetupHeldParams_8230BB40(char* pThis, char* pParams)
{
    char* pSubItem = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    char* pHeld;
    if (pSubItem == 0 || ((char(*)(void*, int))(*(void***)(pSubItem + 0x34))[1])(pSubItem + 0x34, Glob_8306BC78) == 0)
        pHeld = 0;
    else
        pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pHeld != 0)
    {
        *(float*)(pParams + 0x24) = ((float(*)(void*))(*(void***)pHeld)[0x4D0 / 4])(pHeld);
        *(char*)(pParams + 0x40) = *(char*)(pThis + 0x2D);
    }
    *(char*)(pThis + 0x2D) = 0;
    AI_cBaseActionIF_FillHeldParams_8230C2F8(pThis, pParams);
}

// retail 8230BFF8 - PROVISIONAL name: clears owner +0x120 bit 2 then tail-calls virtual 0x50
void AI_cBaseActionIF_ClearOwnerBit2_8230BFF8(char* pThis)
{
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xFB;
    ((void(*)(void*))(*(void***)pThis)[0x50 / 4])(pThis);
}

extern const char Glob_82089DF0[];   // retail 82089DF0

// retail 8230C110 - PROVISIONAL name: dispatch a message (b08 8, b09 3, status 2, b0B = 0x80 | (bFlag << 6 & 0x40), float at +0xC = Glob_820722DC, b10 0); returns true when the receiver cleared the status
char AI_cBaseActionIF_DispatchKind8_8230C110(char* pThis, int bFlag)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b09 = 3;
    msg.m_bStatus = 2;
    msg.m_b08 = 8;
    msg.m_b0B = (unsigned char)(0x3F80 | ((bFlag << 6) & 0x40)) | (msg.m_b0B & 0x1F);
    *(float*)&msg.m_n0C = Glob_820722DC;
    msg.m_b10 = 0;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return msg.m_bStatus == 0;
}

// retail 8230C1A0 - PROVISIONAL name: dispatch a message (b08 8, b09 4, status 4, b0B |= 0x80, float at +0xC = Glob_820722DC, b10 0); returns true when the receiver cleared the status
char AI_cBaseActionIF_DispatchKind8B_8230C1A0(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b10 = 0;
    msg.m_b08 = 8;
    msg.m_b09 = 4;
    msg.m_bStatus = 4;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
    *(float*)&msg.m_n0C = Glob_820722DC;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    return msg.m_bStatus == 0;
}

// retail 8230C220 - PROVISIONAL name: calls virtual 0x424(2) on the owner's two held sub-objects (+0x470, +0x474) and mirrors (their +0x4B0 == 3) into owner +0x120 bits 7 and 6
void AI_cBaseActionIF_SyncHeldFlags_8230C220(char* pThis)
{
    char* pA = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x474);
    if (pA != 0)
    {
        ((void(*)(void*, int))(*(void***)pA)[0x424 / 4])(pA, 2);
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) =
            ((*(int*)(pA + 0x4B0) == 3) << 7) | (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x7F);
    }
    if (pB != 0)
    {
        ((void(*)(void*, int))(*(void***)pB)[0x424 / 4])(pB, 2);
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) =
            ((*(int*)(pB + 0x4B0) == 3) << 6) | (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0xBF);
    }
}

// retail 8230C3D8 - PROVISIONAL name: true when body byte +0x929 bit 2 is set, owner +0x495 bit 2 is clear and not (owner +0x492 bit 7 set and bit 6 clear)
int AI_cBaseActionIF_CanAct_8230C3D8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bBlocked;
    if ((*(unsigned char*)(pOwner + 0x492) & 0x80) == 0 ||
        (bBlocked = true, (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x492) & 0x40) != 0))
        bBlocked = false;
    int nRet;
    if (((*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x929) >> 2) & 1) == 0 ||
        ((*(unsigned char*)(pOwner + 0x495) >> 2) & 1) != 0 ||
        (nRet = 1, bBlocked))
        nRet = 0;
    return nRet;
}

extern const float Glob_82070DD0;   // retail 82070DD0 (0.3f)

// retail 8230CB40 - PROVISIONAL name: stores Glob_82070DD0 at +0x28, clears bytes +0x2C/+0x24, pending request and callback
void AI_cBaseActionIF_ResetState_8230CB40(char* pThis)
{
    *(float*)(pThis + 0x28) = Glob_82070DD0;
    *(char*)(pThis + 0x2C) = 0;
    *(char*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 8230D060 - PROVISIONAL name: when owner byte +0x49B bit 0 is set returns 822DF1F8(this, 1), else 0
char AI_cBaseActionIF_CanTriggerIfFlag_8230D060(char* pThis)
{
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49B) & 1) == 0)
        return 0;
    return sub_822DF1F8(pThis, 1);
}

// retail 8230D2E8 - PROVISIONAL name: fills the output block flags (+3 |= 0x30, +9 &= 0x3E, +0xB &= 0xDF, +0xA &= 0xDB)
void AI_cBaseActionIF_FillOutput_8230D2E8(char* pThis, char* pOut)
{
    *(unsigned char*)(pOut + 3) |= 0x30;
    *(unsigned char*)(pOut + 9) &= 0x3E;
    *(unsigned char*)(pOut + 0xB) &= 0xDF;
    *(unsigned char*)(pOut + 10) &= 0xDB;
}

// retail 8230CAC8 - PROVISIONAL name: true when +0x2C is set, owner +0x49B bit 5 and +0x49C bit 6 are set and the body's linked object (+0x1420) virtual 0xC reports true
int AI_cBaseActionIF_CheckLinked_8230CAC8(char* pThis)
{
    if (*(char*)(pThis + 0x2C) == 0) return 0;
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x49B) & 0x20) == 0) return 0;
    if ((*(unsigned char*)(pOwner + 0x49C) & 0x40) == 0) return 0;
    char* pLinked = *(char**)(*(char**)(pOwner + 0x104) + 0x1420);
    if (((char(*)(void*))(*(void***)pLinked)[0xC / 4])(pLinked) == 0) return 0;
    return 1;
}

// retail 8230CB68 - PROVISIONAL name: false when the owner holds neither +0x470 nor +0x474, or when bForce is clear and (owner +0x49B bit 6 clear or +0x121 bit 5 set); otherwise 1 when bSkip, else 822DF1F8(this, 1)
char AI_cBaseActionIF_CanUseHeld_8230CB68(char* pThis, char bForce, char bSkip)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(int*)(pOwner + 0x470) == 0 && *(int*)(pOwner + 0x474) == 0) ||
        (bForce == 0 &&
         ((*(unsigned char*)(pOwner + 0x49B) & 0x40) == 0 || (*(unsigned char*)(pOwner + 0x121) & 0x20) != 0)))
        return 0;
    if (bSkip == 0)
        return sub_822DF1F8(pThis, 1);
    return 1;
}

// retail 8230CFF0 - PROVISIONAL name: pings the body's linked object (body+0x141C - 0x20) with virtual 0x118(2, 0xE, 3); always returns 1
int AI_cBaseActionIF_PingLinked_8230CFF0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPtr = *(char**)(pBody + 0x141C);
    if (pPtr && (pPtr - 0x20) != 0)
    {
        char* pTarget = (pPtr != 0) ? pPtr - 0x20 : 0;
        ((void(*)(char*, int, int, int))(*(void***)pTarget)[0x118 / 4])(pTarget, 2, 0xE, 3);
    }
    return 1;
}

// retail 8230D088 - PROVISIONAL name: folds ushort +0x28 and byte +0x24 into the body checksum (+0x78/+0x8A), then base call 822DEFD0
void AI_cBaseActionIF_Checksum_8230D088(char* pThis)
{
    unsigned short u = *(unsigned short*)(pThis + 0x28);
    char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)u + *(double*)(pB + 0x78);
    unsigned char b = *(unsigned char*)(pThis + 0x24);
    pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b + *(double*)(pB + 0x78);
    sub_822DEFD0(pThis);
}

// retail 8230D110 - PROVISIONAL name: when flag 0x40000000 (+0x20) is set and short +0x2A is non-zero and owner +0x120 bit 6 is set, calls virtual 0x424(2) on +0x474 and 0x424(3) on +0x470 (setting bit 7), clearing bit 6; then runs 8230BE10
void AI_cBaseActionIF_UpdateHeldFlags_8230D110(char* pThis)
{
    if (((*(unsigned int*)(pThis + 0x20) >> 0x1E) & 1) != 0 && *(short*)(pThis + 0x2A) != 0)
    {
        if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x40) != 0)
        {
            char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x474);
            if (pB != 0)
                ((void(*)(void*, int))(*(void***)pB)[0x424 / 4])(pB, 2);
            *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xBF;
            char* pA = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            if (pA != 0)
            {
                ((void(*)(void*, int))(*(void***)pA)[0x424 / 4])(pA, 3);
                *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
            }
        }
    }
    AI_cBaseActionIF_UpdateWithEnter2A21_8230BE10(pThis);
}

extern char Glob_82E52A9D[];   // retail 82E52A9D (state marker)
extern void sub_8230D490(char* pThis, int nArg);   // retail 8230D490, declared only

// retail 8230D320 - PROVISIONAL name: on message status 5 accepted by virtual 0x78(n04): releases handlers B, runs 8230D490(n04), enters state 82E52A9D (stage byte 2 at +0x49F) and consumes the message
void AI_cBaseActionIF_HandleStatus5_8230D320(char* pThis, char* pMsg)
{
    if (*(char*)(pMsg + 10) == 5 &&
        ((char(*)(char*, int))(*(void***)pThis)[0x78 / 4])(pThis, *(int*)(pMsg + 4)) != 0)
    {
        int nArg = *(int*)(pMsg + 4);
        cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
        sub_8230D490(pThis, nArg);
        if (*(char**)(pThis + 4) != Glob_82E52A9D)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            short nId = *(short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A9D;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49F) = 2;
            *(short*)(pOwner + 0x116) = nId;
        }
        *(char*)(pMsg + 10) = 0;
    }
}

// retail 8230D3E0 - PROVISIONAL name: on key event (state 2) code 2: value 0 (owner +0x1AC non-zero) requests 4 then 5, value -1 requests 3, each through virtual 0x1C; consumes the event
void AI_cBaseActionIF_HandleKeyEvent_8230D3E0(char* pThis, int* pEvent, int nCode, short nValue)
{
    short nRequest;
    if (*pEvent != 2) return;
    if (nCode != 2) return;
    if (nValue == 0)
    {
        if (*(int*)(*(char**)(pThis + 0x10) + 0x1AC) == 0) goto consume;
        void* pFn = (*(void***)pThis)[0x1C / 4];
        *(short*)(pThis + 0x1A) = 4;
        ((void(*)(void*))pFn)(pThis);
        nRequest = 5;
    }
    else
    {
        if (nValue != -1) return;
        nRequest = 3;
    }
    *(short*)(pThis + 0x1A) = nRequest;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
consume:
    *pEvent = 0;
}

extern const float Glob_82070428;   // retail 82070428 (1e-4)
extern const float Glob_8207047C;   // retail 8207047C (0.5f)

// retail 8230CCB8 - PROVISIONAL name: when +0x28 >= 1e-4 and the held item is usable requests 4; otherwise requests 1 or 2 (by virtual 0x7C) and stores 0.5 / sets bit 5 in the body's 0x448 record (+0xA34 / +0xA4C)
void AI_cBaseActionIF_UpdateRequest_8230CCB8(char* pThis)
{
    if (*(float*)(pThis + 0x28) >= Glob_82070428)
    {
        if (cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10), 0) != 0)
            *(short*)(pThis + 0x1A) = 4;
    }
    else
    {
        char c = ((char(*)(void*))(*(void***)pThis)[0x7C / 4])(pThis);
        short nRequest = 1;
        if (c == 0) nRequest = 2;
        *(short*)(pThis + 0x1A) = nRequest;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pRec = ((char*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody);
        *(float*)(pRec + 0xA34) = Glob_8207047C;
        *(unsigned char*)(pRec + 0xA4C) |= 0x20;
    }
}

extern char sub_823577A0(void* pSub, void* pObj);   // retail 823577A0 (cEquipmentInventory::Unknown823577A0)
extern void sub_82399B58(char* pThis, char* pOwner);   // cNonGameBase::SetOwner, retail 82399B58

// retail 8230DDA8 - PROVISIONAL name: clears shorts +0x28/+0x2A; when the owner holds an attached object (+0x1AC) that the inventory (+0x1C0) does not hold, detaches it (virtual 0x21C(0), SetOwner(0)); clears the slot, byte +0x24, pending request and callback
void AI_cBaseActionIF_ClearAttached_8230DDA8(char* pThis)
{
    char* pBase = *(char**)(pThis + 0x10) + 0x120;
    *(short*)(pThis + 0x2A) = 0;
    *(short*)(pThis + 0x28) = 0;
    if (*(char**)(pBase + 0x8C) != 0)
    {
        if (sub_823577A0(pBase + 0xA0, *(char**)(pBase + 0x8C)) == 0)
        {
            char* pObj = *(char**)(pBase + 0x8C);
            ((void(*)(void*, int))(*(void***)pObj)[0x21C / 4])(pObj, 0);
            sub_82399B58(*(char**)(pBase + 0x8C), 0);
        }
        *(int*)(pBase + 0x8C) = 0;
    }
    *(char*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 8230DF80 - PROVISIONAL name: folds bytes +0x28, +0x29 and +0x24 into the body checksum (+0x78/+0x8A), then base call 822DEFD0
void AI_cBaseActionIF_Checksum_8230DF80(char* pThis)
{
    unsigned char b1 = *(unsigned char*)(pThis + 0x28);
    char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b1 + *(double*)(pB + 0x78);
    unsigned char b2 = *(unsigned char*)(pThis + 0x29);
    pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b2 + *(double*)(pB + 0x78);
    unsigned char b3 = *(unsigned char*)(pThis + 0x24);
    pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b3 + *(double*)(pB + 0x78);
    sub_822DEFD0(pThis);
}

extern char sub_8230D9C0(char* pThis);   // retail 8230D9C0, declared only
char AI_cBaseActionIF_ReleaseAttached_8230D858(char* pThis);
char AI_cBaseActionIF_EquipAttached_8230D6F0(char* pThis);

// retail 8230D1D8 - PROVISIONAL name: when owner byte +0x49B bit 6 is set dispatches the pending request (2: virtual 0x60, 3: 8230D9C0, 4: 8230D858, 5: 8230D6F0 -> request 1 or 3, 6: virtual 0x6C), clearing it on success; then fires and clears the callback at +0x1C
void AI_cBaseActionIF_DispatchRequest_8230D1D8(char* pThis)
{
    typedef char (*FnC)(char*);
    char c;
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49B) & 0x40) == 0) goto done;
    switch (*(short*)(pThis + 0x1A))
    {
    case 2:
        c = ((FnC)(*(void***)pThis)[0x60 / 4])(pThis);
        break;
    case 3:
        c = sub_8230D9C0(pThis);
        break;
    case 4:
        AI_cBaseActionIF_ReleaseAttached_8230D858(pThis);
        goto clear;
    case 5:
        c = AI_cBaseActionIF_EquipAttached_8230D6F0(pThis);
        *(unsigned short*)(pThis + 0x1A) = (-(unsigned short)(c != 0) & 0xFFFD) + 3;
        goto done;
    case 6:
        c = ((FnC)(*(void***)pThis)[0x6C / 4])(pThis);
        break;
    default:
        goto done;
    }
    if (c != 0)
    {
clear:
        *(short*)(pThis + 0x1A) = 0;
    }
done:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)(void))*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

extern void sub_823566A8(char* pInv, char* pItem);   // retail 823566A8, declared only

// retail 8230D6F0 - PROVISIONAL name: equips the owner's attached item (+0x1AC) into a held slot: no item -> slot +0x470 (virtual 0x424(3), SetOwner(body), +0x120 |= 0x80) and returns 0; item class byte at (item+0x98)+0x234 == 1 -> slot +0x470 (bit 0x80), == 2 -> slot +0x474 (bit 0x40) after 823566A8(+0x1C0, item); then bumps short +0x2A and returns 1
char AI_cBaseActionIF_EquipAttached_8230D6F0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pItem = *(char**)(pOwner + 0x1AC);
    char* pSlot;
    unsigned char bFlags;
    if (pItem == 0)
    {
        pSlot = *(char**)(pOwner + 0x470);
        ((void(*)(void*, int))(*(void***)pSlot)[0x424 / 4])(pSlot, 3);
        sub_82399B58(pSlot, *(char**)(*(char**)(pThis + 0x10) + 0x104));
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
        return 0;
    }
    int nKind = *(int*)(*(char**)(pItem + 0x98) + 0x234);
    if (nKind == 1)
    {
        pSlot = *(char**)(pOwner + 0x470);
        if (pSlot != 0)
            ((void(*)(void*, int))(*(void***)pSlot)[0x424 / 4])(pSlot, 2);
        sub_823566A8(*(char**)(pThis + 0x10) + 0x1C0, pItem);
        pSlot = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        ((void(*)(void*, int))(*(void***)pSlot)[0x424 / 4])(pSlot, 3);
        sub_82399B58(pSlot, *(char**)(*(char**)(pThis + 0x10) + 0x104));
        pOwner = *(char**)(pThis + 0x10);
        bFlags = *(unsigned char*)(pOwner + 0x120) | 0x80;
    }
    else
    {
        if (nKind != 2) goto tail;
        sub_823566A8(pOwner + 0x1C0, pItem);
        pSlot = *(char**)(*(char**)(pThis + 0x10) + 0x474);
        ((void(*)(void*, int))(*(void***)pSlot)[0x424 / 4])(pSlot, 3);
        sub_82399B58(pSlot, *(char**)(*(char**)(pThis + 0x10) + 0x104));
        pOwner = *(char**)(pThis + 0x10);
        bFlags = *(unsigned char*)(pOwner + 0x120) | 0x40;
    }
    *(unsigned char*)(pOwner + 0x120) = bFlags;
tail:
    *(short*)(pThis + 0x2A) = *(short*)(pThis + 0x2A) + 1;
    return 1;
}

extern char* sub_82357DD0(char* pInv, void* pKey);          // retail 82357DD0 (cEquipmentInventory::Unknown82357DD0), declared only
extern void sub_82356F38(char* pInv, char* pItem);          // retail 82356F38 (cEquipmentInventory::Unknown82356F38), declared only
extern void sub_822DA590(char* pThis, char* pItem);         // retail 822DA590
// retail 8230DB88 - PROVISIONAL name: drops an item: removes it from the inventory (+0x1C0), virtual 0x424(1),
// SetOwner(0), then places it one unit ahead/right/up of the owner's frame and throws it along that offset
void AI_cBaseActionIF_DropItem_8230DB88(char* pThis, char* pItem)
{
    if (pItem == 0)
        return;

    sub_82356F38(*(char**)(pThis + 0x10) + 0x1C0, pItem);
    (*(void (**)(char*, int))(*(char**)pItem + 0x424))(pItem, 1);
    sub_82399B58(pItem, 0);

    __declspec(align(16)) float afTemp[4];
    afTemp[0] = ((float*)Glob_8306F480)[0];
    afTemp[1] = ((float*)Glob_8306F480)[1];
    afTemp[2] = ((float*)Glob_8306F480)[2];
    afTemp[3] = 1.0f;
    sub_822DA590(*(char**)(pThis + 0x10), pItem);

#define OWNER_BODY (*(char**)(*(char**)(pThis + 0x10) + 0x104))
#define BODY_FRAME(pBody) ((*(char* (**)(char*))(*(char**)(pBody) + 0x150))(pBody))
    char* pBody = OWNER_BODY;
    XMVECTOR vAt = *(XMVECTOR*)(BODY_FRAME(pBody) + 0x20);
    pBody = OWNER_BODY;
    XMVECTOR vSum = XMVectorAdd(vAt, *(XMVECTOR*)BODY_FRAME(pBody));
    pBody = OWNER_BODY;
    XMVECTOR vOffset = XMVectorAdd(vSum, *(XMVECTOR*)(BODY_FRAME(pBody) + 0x10));
    XMVECTOR vDir = XMVector3Normalize(vOffset);

    float fSpeed = (*(float (**)(char*))(*(char**)pItem + 0x16C))(pItem) * 4.0f;
    XMVECTOR vThrow = XMVectorMultiply(vDir, XMVectorReplicate(fSpeed));

    pBody = OWNER_BODY;
    XMVECTOR* pPos = (*(XMVECTOR* (**)(char*))(*(char**)pBody + 0xBC))(pBody);
    XMVECTOR vPos = XMVectorAdd(vThrow, *pPos);
    (*(void (**)(char*, XMVECTOR*))(*(char**)pItem + 0x18C))(pItem, &vPos);
#undef BODY_FRAME
#undef OWNER_BODY
}

// retail 8230D858 - PROVISIONAL name: for the owner's attached item (+0x1AC): finds its slot in the inventory (+0x1C0) or falls back to held slot +0x470 (class 1, when owner short +0x47C equals word +0x1E0) / +0x474 (class 2); hands it to 8230DB88 or, when body byte +0x929 bit 2 is set, removes it from the inventory, virtual 0x424(1), SetOwner(0) and virtual 0xAC(item virtual 0x150); clears owner +0x120 bits 7/6 and bumps short +0x2A. Returns 1 (0 when nothing is attached)
char AI_cBaseActionIF_ReleaseAttached_8230D858(char* pThis)
{
    char* pItem = *(char**)(*(char**)(pThis + 0x10) + 0x1AC);
    if (pItem == 0)
        return 0;
    char* pSlot = sub_82357DD0(*(char**)(pThis + 0x10) + 0x1C0, *(void**)(pItem + 0x98));
    if (pSlot == 0)
    {
        if (*(int*)(*(char**)(pItem + 0x98) + 0x234) == 1)
        {
            char* pOwner = *(char**)(pThis + 0x10);
            if ((unsigned int)*(unsigned short*)(pOwner + 0x47C) != *(unsigned int*)(pOwner + 0x1E0)) goto tail;
            pSlot = *(char**)(pOwner + 0x470);
        }
        else
        {
            if (*(int*)(*(char**)(pItem + 0x98) + 0x234) != 2) goto tail;
            pSlot = *(char**)(*(char**)(pThis + 0x10) + 0x474);
        }
        if (pSlot == 0) goto tail;
    }
    if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x929) & 4) == 0)
    {
        AI_cBaseActionIF_DropItem_8230DB88(pThis, pSlot);
    }
    else
    {
        int nVal = ((int(*)(void*))(*(void***)pItem)[0x150 / 4])(pItem);
        if (pSlot != 0)
        {
            sub_82356F38(*(char**)(pThis + 0x10) + 0x1C0, pSlot);
            ((void(*)(void*, int))(*(void***)pSlot)[0x424 / 4])(pSlot, 1);
            sub_82399B58(pSlot, 0);
            ((void(*)(void*, int))(*(void***)pSlot)[0xAC / 4])(pSlot, nVal);
        }
    }
tail:
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0x7F;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xBF;
    *(short*)(pThis + 0x2A) = *(short*)(pThis + 0x2A) + 1;
    return 1;
}

extern int Glob_8306BBFC;   // retail 8306BBFC (class id)

// retail 8230DE38 - PROVISIONAL name: true (via 822DF1F8(this, 1)) when pItem is of class 8306BBFC, virtual 0x450 is false, virtual 0x47C(0) is true, its +0x4B0 == 1, virtual 0x214 is false, and the owner flags (+0x49B bits 6/5, +0x49C bit 7, +0x121 bits 5/6 clear, +0x49A bit 5) allow it
char AI_cBaseActionIF_CanUseItem_8230DE38(char* pThis, char* pItem)
{
    if (pItem != 0 &&
        ((char(*)(void*, int))(*(void***)(pItem + 0x34))[1])(pItem + 0x34, Glob_8306BBFC) != 0 &&
        ((char(*)(void*))(*(void***)pItem)[0x450 / 4])(pItem) == 0 &&
        ((char(*)(void*, int))(*(void***)pItem)[0x47C / 4])(pItem, 0) != 0 && *(int*)(pItem + 0x4B0) == 1 &&
        ((char(*)(void*))(*(void***)pItem)[0x214 / 4])(pItem) == 0)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if ((*(unsigned char*)(pOwner + 0x49B) & 0x40) != 0 && (*(unsigned char*)(pOwner + 0x49B) & 0x20) != 0 &&
            (*(unsigned char*)(pOwner + 0x49C) & 0x80) != 0 &&
            (*(unsigned char*)(pOwner + 0x121) & 0x20) == 0 && (*(unsigned char*)(pOwner + 0x121) & 0x40) == 0 &&
            (*(unsigned char*)(pOwner + 0x49A) & 0x20) != 0)
        {
            return sub_822DF1F8(pThis, 1);
        }
    }
    return 0;
}

// retail 8230C638 - PROVISIONAL name: fills the output block flags: when body byte +0x929 has bit 2 or bit 1 set, clears +0xB bit 4 (bit 1 only) and sets +5 bit 7; always sets +3 bit 3
void AI_cBaseActionIF_FillOutput_8230C638(char* pThis, char* pOut)
{
    unsigned char b = *(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x929);
    if ((b & 4) != 0 || (b & 2) != 0)
    {
        if ((b & 2) != 0)
            *(unsigned char*)(pOut + 0xB) &= 0xEF;
        *(unsigned char*)(pOut + 5) |= 0x80;
    }
    *(unsigned char*)(pOut + 3) |= 8;
}

// retail 8230C890 - PROVISIONAL name: calls virtual 0x60, then clears owner +0x120 bits 4 and 5
void AI_cBaseActionIF_ExitState_8230C890(char* pThis)
{
    ((void(*)(void*))(*(void***)pThis)[0x60 / 4])(pThis);
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xEF;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xDF;
}

// retail 8230C800 - PROVISIONAL name: on message status 1: when virtual 0x80(b10, 0) succeeds or b0B bit 6 is set, calls virtual 0x78 and consumes the message
void AI_cBaseActionIF_HandleStatus1_8230C800(char* pThis, char* pMsg)
{
    if (*(char*)(pMsg + 10) == 1)
    {
        char c = ((char(*)(void*, unsigned char, int))(*(void***)pThis)[0x80 / 4])(pThis, *(unsigned char*)(pMsg + 0x10), 0);
        if (c != 0 || (*(unsigned char*)(pMsg + 0xB) & 0x40) != 0)
        {
            ((void(*)(void*))(*(void***)pThis)[0x78 / 4])(pThis);
            *(char*)(pMsg + 10) = 0;
        }
    }
}

extern char Glob_82E52A9B[];   // retail 82E52A9B (state marker)

// retail 8230CBD8 - PROVISIONAL name: when 8230C3D8 allows, enters state 82E52A9B (stage byte 4 at +0x49F, update 8230CCB8); otherwise requests 1 (virtual 0x7C true) or 4 (held item usable)
void AI_cBaseActionIF_UpdateOrEnter_8230CBD8(char* pThis)
{
    char c = (char)AI_cBaseActionIF_CanAct_8230C3D8(pThis);
    if (c == 0)
    {
        short nRequest;
        c = ((char(*)(void*))(*(void***)pThis)[0x7C / 4])(pThis);
        if (c == 0)
        {
            c = cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10), 0);
            if (c == 0) return;
            nRequest = 4;
        }
        else
        {
            nRequest = 1;
        }
        *(short*)(pThis + 0x1A) = nRequest;
    }
    else if (*(char**)(pThis + 4) != Glob_82E52A9B)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        short nId = *(short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A9B;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateRequest_8230CCB8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49F) = 4;
        *(short*)(pOwner + 0x116) = nId;
    }
}

extern char Glob_82E52A9A[];   // retail 82E52A9A (state marker)

// retail 8230C450 - PROVISIONAL name: folds 1.0 (state 82E52A21) or 2.0 (state 82E52A9A) into the body checksum (+0x78/+0x8A), then bytes +0x2C and +0x24, then base call 822DEFD0
void AI_cBaseActionIF_ChecksumState_8230C450(char* pThis)
{
    char* pB;
    short nCount;
    double dAdd;
    if (*(char**)(pThis + 4) == Glob_82E52A21)
    {
        pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        nCount = *(short*)(pB + 0x8A);
        dAdd = 1.0;
    }
    else
    {
        if (*(char**)(pThis + 4) != Glob_82E52A9A) goto tail;
        pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        nCount = *(short*)(pB + 0x8A);
        dAdd = 2.0;
    }
    *(short*)(pB + 0x8A) = nCount + 1;
    *(double*)(pB + 0x78) = *(double*)(pB + 0x78) + dAdd;
tail:
    unsigned char b1 = *(unsigned char*)(pThis + 0x2C);
    pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b1 + *(double*)(pB + 0x78);
    unsigned char b2 = *(unsigned char*)(pThis + 0x24);
    pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b2 + *(double*)(pB + 0x78);
    sub_822DEFD0(pThis);
}

// retail 8230C560 - PROVISIONAL name: when owner byte +0x49B bit 6 is set dispatches the pending request (1: virtual 0x64(0), 2: virtual 0x60 must succeed, 4: virtual 0x68) and clears it; then fires and clears the callback at +0x1C
void AI_cBaseActionIF_DispatchRequest_8230C560(char* pThis)
{
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49B) & 0x40) == 0) goto done;
    short nReq = *(short*)(pThis + 0x1A);
    if (nReq == 1)
    {
        ((void(*)(void*, int))(*(void***)pThis)[0x64 / 4])(pThis, 0);
    }
    else if (nReq == 2)
    {
        char c = ((char(*)(void*))(*(void***)pThis)[0x60 / 4])(pThis);
        if (c == 0) goto done;
    }
    else
    {
        if (nReq != 4) goto done;
        ((void(*)(void*))(*(void***)pThis)[0x68 / 4])(pThis);
    }
    *(short*)(pThis + 0x1A) = 0;
done:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)(void))*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

extern const float Glob_82070DD0;   // retail 82070DD0 (0.3f)

// retail 8230C690 - PROVISIONAL name: per-frame update: when 8230C3D8 allows stores 0.3f at +0x28; otherwise when the owner is blocked (+0x492 bit 7, +0x495 bit 2 or +0x496 bit 5) zeroes +0x28, enters state 82E52A9A (stage byte 3, update 8230CBD8) and sets 0.0 / bit 5 in the body's 0x448 record; else in state 82E52A9B counts +0x28 down by the time step; finally clears owner +0x120 bit 2 and calls virtual 0x50
void AI_cBaseActionIF_Update_8230C690(char* pThis, float fDt)
{
    float fVal;
    if ((char)AI_cBaseActionIF_CanAct_8230C3D8(pThis) == 0)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        bool bBlocked;
        if ((*(unsigned char*)(pOwner + 0x492) & 0x80) != 0 || (*(unsigned char*)(pOwner + 0x495) & 4) != 0 ||
            (bBlocked = false, (*(unsigned char*)(pOwner + 0x496) & 0x20) != 0))
            bBlocked = true;
        if (bBlocked)
        {
            double dZero = 0.0;
            *(int*)(pThis + 0x28) = 0;
            if (*(char**)(pThis + 4) != Glob_82E52A9A)
            {
                ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
                short nId = *(short*)(pThis + 0x18);
                char* pOwner2 = *(char**)(pThis + 0x10);
                *(char**)(pThis + 4) = Glob_82E52A9A;
                *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateOrEnter_8230CBD8;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                *(unsigned char*)(pOwner2 + 0x49F) = 3;
                *(short*)(pOwner2 + 0x116) = nId;
            }
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            char* pRec = ((char*(*)(void*))(*(void***)pBody)[0x448 / 4])(pBody);
            *(float*)(pRec + 0xA34) = (float)dZero;
            *(unsigned char*)(pRec + 0xA4C) |= 0x20;
            goto tail;
        }
        if (*(char**)(pThis + 4) != Glob_82E52A9B) goto tail;
        fVal = (float)((double)*(float*)(pThis + 0x28) - fDt);
    }
    else
    {
        fVal = Glob_82070DD0;
    }
    *(float*)(pThis + 0x28) = fVal;
tail:
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xFB;
    ((void(*)(void*))(*(void***)pThis)[0x50 / 4])(pThis);
}

// retail 8230CD80 - PROVISIONAL name: status-6 handler: pings the linked body (0x118 with 2,0xE,1), then if virtual 0x84 or msg flag 0x40 is set calls virtual 0x78 and clears the status
void AI_cBaseActionIF_HandleStatus6_8230CD80(char* pThis, char* pMsg)
{
    if (*(char*)(pMsg + 10) == 6)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        int iLink = *(int*)(pBody + 0x141C);
        if (iLink != 0 && iLink != 0x20)
        {
            iLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
            char* pLinked = (char*)(iLink - 0x20);
            if (iLink == 0) pLinked = 0;
            ((void(*)(void*, int, int, int))(*(void***)pLinked)[0x118 / 4])(pLinked, 2, 0xE, 1);
        }
        char c = ((char(*)(void*))(*(void***)pThis)[0x84 / 4])(pThis);
        if (c != 0 || (*(unsigned char*)(pMsg + 0xB) & 0x40) != 0)
        {
            ((void(*)(void*))(*(void***)pThis)[0x78 / 4])(pThis);
            *(char*)(pMsg + 10) = 0;
        }
    }
}

// retail 8230D9C0 - PROVISIONAL name: finishes an equip/swap: pings the linked body (0x118 with 2,4,2|3 by attached item), moves the held slots (virtual 0x424), bumps +0x2A, calls virtual 0x60 or 0x6C, and releases the attached item at owner+0x1AC
int AI_cBaseActionIF_FinishEquip_8230D9C0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    int iLink = *(int*)(pBody + 0x141C);
    int nArg;
    if (*(int*)(pOwner + 0x1AC) == 0) nArg = 2; else nArg = 3;
    if (iLink != 0 && iLink != 0x20)
    {
        char* pLinked = (char*)(*(int*)(pBody + 0x141C) - 0x20);
        if (*(int*)(pBody + 0x141C) == 0) pLinked = 0;
        ((void(*)(void*, int, int, int))(*(void***)pLinked)[0x118 / 4])(pLinked, 2, 4, nArg);
    }
    if ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x40) != 0)
    {
        char* pSlot = *(char**)(*(char**)(pThis + 0x10) + 0x474);
        if (pSlot != 0)
            ((void(*)(void*, int))(*(void***)pSlot)[0x424 / 4])(pSlot, 2);
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xBF;
        pSlot = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        if (pSlot != 0)
        {
            ((void(*)(void*, int))(*(void***)pSlot)[0x424 / 4])(pSlot, 3);
            *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x80;
        }
    }
    *(short*)(pThis + 0x2A) = (short)(*(short*)(pThis + 0x2A) + 1);
    int (*pfn)(void*);
    if (*(int*)(*(char**)(pThis + 0x10) + 0x470) == 0)
        pfn = (int(*)(void*))(*(void***)pThis)[0x6C / 4];
    else
        pfn = (int(*)(void*))(*(void***)pThis)[0x60 / 4];
    int iRet = pfn(pThis);
    char* pOwn = *(char**)(pThis + 0x10);
    if (*(int*)(pOwn + 0x1AC) != 0)
    {
        if (sub_823577A0(pOwn + 0x1C0, *(char**)(pOwn + 0x1AC)) == 0)
        {
            char* pItem = *(char**)(pOwn + 0x1AC);
            ((void(*)(void*, int))(*(void***)pItem)[0x21C / 4])(pItem, 0);
            sub_82399B58(*(char**)(pOwn + 0x1AC), 0);
        }
        *(int*)(pOwn + 0x1AC) = 0;
    }
    return iRet;
}

extern void sub_822DB8B8(char* pOwner);                  // cActionManager_ReleaseHandlersB, retail 822DB8B8
extern char sub_822D8F00(char* pOwner, int n);           // cActionManager_IsHeldItemUsable, retail 822D8F00

// retail 8230C8E8 - PROVISIONAL name: re-syncs held slots after a swap (virtual 0x424), sets +0x2C when the held item fails the class check, picks state 82E52A9A or 82E52A9B (via CanAct), and raises request 4 when the held item is usable; returns !usable
bool AI_cBaseActionIF_ResyncHeld_8230C8E8(char* pThis)
{
    sub_822DB8B8(*(char**)(pThis + 0x10));
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pHeld == 0)
    {
        pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x474);
        if (pHeld != 0)
            ((void(*)(void*, int))(*(void***)pHeld)[0x424 / 4])(pHeld, 2);
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0x7F;
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xBF;
    }
    else
    {
        ((void(*)(void*, int))(*(void***)pHeld)[0x424 / 4])(pHeld, 3);
        int nClass = Glob_8306BC4C;
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) =
            (unsigned char)(((*(int*)(pHeld + 0x4B0) == 3) << 7) | (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 0x7F));
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) &= 0xBF;
        char c = ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, nClass);
        *(bool*)(pThis + 0x2C) = (c == 0);
        if ((char)AI_cBaseActionIF_CanAct_8230C3D8(pThis) == 0)
        {
            if (*(char**)(pThis + 4) != Glob_82E52A9A)
            {
                ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
                short nId = *(short*)(pThis + 0x18);
                char* pOwner = *(char**)(pThis + 0x10);
                *(char**)(pThis + 4) = Glob_82E52A9A;
                *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateOrEnter_8230CBD8;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                *(unsigned char*)(pOwner + 0x49F) = 3;
                *(short*)(pOwner + 0x116) = nId;
            }
        }
        else if (*(char**)(pThis + 4) != Glob_82E52A9B)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            short nId = *(short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A9B;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateRequest_8230CCB8;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49F) = 4;
            *(short*)(pOwner + 0x116) = nId;
        }
    }
    char cUse = sub_822D8F00(*(char**)(pThis + 0x10), 0);
    if (cUse != 0)
        *(short*)(pThis + 0x1A) = 4;
    return cUse == 0;
}

// retail 8230BA40 - PROVISIONAL name: enters state 82E52A98 (stage byte 0xB, no update handler) when the held item at owner+0x470 passes the 8306BC78 class check; always returns 1
int AI_cBaseActionIF_EnterState82E52A98_8230BA40(char* pThis)
{
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    if (pHeld != 0 &&
        ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC78) != 0 &&
        *(int*)(*(char**)(pThis + 0x10) + 0x470) != 0 &&
        *(char**)(pThis + 4) != Glob_82E52A98)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        short nId = *(short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A98;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49F) = 0xB;
        *(short*)(pOwner + 0x116) = nId;
    }
    return 1;
}

// retail 8230B908 - PROVISIONAL name: dispatches virtual 0x88/0x84/0x68/0x90 depending on held-item usability and owner flags (+0x121 bit 0, body+0x929 bit 1), then pings the linked body (0x118 with 2,0xB,3)
int AI_cBaseActionIF_DispatchUse_8230B908(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x470) != 0)
    {
        char* pSub = (char*)(*(int*)(pOwner + 0x470) + 0x34);
        ((char(*)(void*, int))(*(void***)pSub)[1])(pSub, Glob_8306BC78);
    }
    char cUse = sub_822D8F00(*(char**)(pThis + 0x10), 0);
    pOwner = *(char**)(pThis + 0x10);
    int (*pfn)(void*);
    if (cUse == 0)
    {
        if ((*(unsigned char*)(pOwner + 0x121) & 1) == 0)
            pfn = (int(*)(void*))(*(void***)pThis)[0x88 / 4];
        else
            pfn = (int(*)(void*))(*(void***)pThis)[0x84 / 4];
    }
    else if ((*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x929) & 2) == 0 || (*(unsigned char*)(pOwner + 0x121) & 1) == 0)
        pfn = (int(*)(void*))(*(void***)pThis)[0x68 / 4];
    else
        pfn = (int(*)(void*))(*(void***)pThis)[0x90 / 4];
    int iRet = pfn(pThis);
    int iLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
    if (iLink != 0 && iLink != 0x20)
    {
        iLink = *(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        char* pLinked = (char*)(iLink - 0x20);
        if (iLink == 0) pLinked = 0;
        ((void(*)(void*, int, int, int))(*(void***)pLinked)[0x118 / 4])(pLinked, 2, 0xB, 3);
    }
    return iRet;
}

// retail 8230AF80 - PROVISIONAL name: key-event handler (same signature as 8230A130): maps events 5/9/10/11 to +0x1B4 selection and raises requests 1/3/4 via virtual 0x1C; consumes the event (*pEvent = 0)
void AI_cBaseActionIF_HandleKeyEvent_8230AF80(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent != 2) return;
    char* pOwner = *(char**)(pThis + 0x10);
    switch (nCode - 5)
    {
    case 0:
        if (nValue == 10) *(int*)(pOwner + 0x1B4) = 0;
        *pEvent = 0;
        return;
    default:
        return;
    case 4:
        if (nValue != 4)
        {
            if (nValue == -3)
            {
                if ((*(unsigned char*)(pOwner + 0x121) & 1) == 0) goto request4;
            }
            else if (nValue == 10)
                *(int*)(pOwner + 0x1B4) = 1;
            *pEvent = 0;
            return;
        }
        {
            char* pHeld;
            if (*(int*)(pOwner + 0x470) == 0 ||
                (pHeld = (char*)(*(int*)(pOwner + 0x470) + 0x34),
                 ((char(*)(void*, int))(*(void***)pHeld)[1])(pHeld, Glob_8306BC78) == 0))
                pHeld = 0;
            else
                pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            char cUse = sub_822D8F00(*(char**)(pThis + 0x10), 0);
            if (cUse == 0 &&
                ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 1) != 0 || *(char*)(pThis + 0x2E) == 0) &&
                (pHeld == 0 || ((char(*)(void*))(*(void***)pHeld)[0x4F8 / 4])(pHeld) == 0))
            {
                void (*pfn)(void*) = (void(*)(void*))(*(void***)pThis)[0x1C / 4];
                *(short*)(pThis + 0x1A) = 3;
                pfn(pThis);
                *pEvent = 0;
                return;
            }
        }
    request4:
        {
            void (*pfn)(void*) = (void(*)(void*))(*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 4;
            pfn(pThis);
            *pEvent = 0;
            return;
        }
    case 5:
        if ((nValue == 4 || nValue == -3 || nValue == -2 || nValue == -1) &&
            (*(unsigned char*)(pOwner + 0x121) & 1) == 0)
        {
            void (*pfn)(void*) = (void(*)(void*))(*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 4;
            pfn(pThis);
            *pEvent = 0;
            return;
        }
        break;
    case 6:
        if (nValue == -1)
        {
            void (*pfn)(void*) = (void(*)(void*))(*(void***)pThis)[0x1C / 4];
            *(short*)(pThis + 0x1A) = 1;
            pfn(pThis);
            *pEvent = 0;
            return;
        }
        if (nValue == 10) *(int*)(pOwner + 0x1B4) = 2;
    }
    *pEvent = 0;
}

// retail 8230F0D8 - PROVISIONAL name: key-event handler: codes 6/7/8 with value -1/2 -> request 3/9/6, value 0 -> request 2/8/5 (virtual 0x1C), consumes the event
void AI_cBaseActionIF_HandleKeyEvent_8230F0D8(char* pThis, int* pEvent, int nCode, short nValue)
{
    short nReq;
    if (*pEvent != 2) return;
    if (nCode == 6)
    {
        if (nValue == -1 || nValue == 2) nReq = 3;
        else { if (nValue != 0) return; nReq = 2; }
    }
    else if (nCode == 7)
    {
        if (nValue == -1 || nValue == 2) nReq = 9;
        else { if (nValue != 0) return; nReq = 8; }
    }
    else
    {
        if (nCode != 8) return;
        if (nValue == -1 || nValue == 2) nReq = 6;
        else { if (nValue != 0) return; nReq = 5; }
    }
    *(short*)(pThis + 0x1A) = nReq;
    ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    *pEvent = 0;
}

// retail 8230F1C0 - PROVISIONAL name: item-cycle request: when owner flags block (+0x49B bits 6/1/5, +0x494 bit 6, +0x121 bit 6 with bExtra) stores the flags at +0x24/+0x2C and raises request 1; otherwise swaps the held slot with the next inventory item (823578E8 / 82357B10) via virtual 0x424
void AI_cBaseActionIF_CycleItem_8230F1C0(char* pThis, bool bFlag, bool bForce)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char b = *(unsigned char*)(pOwner + 0x49B);
    if ((((b & 0x40) == 0 || (b & 2) == 0 || (b & 0x20) == 0) &&
         (*(unsigned char*)(pOwner + 0x494) & 0x40) == 0) &&
        ((*(unsigned char*)(pOwner + 0x121) & 0x40) == 0 || !bFlag))
    {
        char* pItem = sub_823578E8(pOwner + 0x1C0);
        if (pItem != 0 || (pItem = sub_82357B10(*(char**)(pThis + 0x10) + 0x1C0)) != 0)
        {
            char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            char cFlags = *(char*)(*(char**)(pThis + 0x10) + 0x120);
            ((void(*)(void*, int))(*(void***)pHeld)[0x424 / 4])(pHeld, 2);
            sub_82357890(*(char**)(pThis + 0x10) + 0x1C0, *(int*)(pItem + 0x98));
            if (cFlags < 0)
            {
                ((void(*)(void*, int))(*(void***)pItem)[0x424 / 4])(pItem, 3);
                return;
            }
            ((void(*)(void*, int))(*(void***)pItem)[0x424 / 4])(pItem, 2);
        }
    }
    else
    {
        *(char*)(pThis + 0x24) = (char)bFlag;
        char c;
        if (bForce || (c = 0, (*(unsigned char*)(pOwner + 0x495) & 0x80) != 0)) c = 1;
        *(char*)(pThis + 0x2C) = c;
        *(short*)(pThis + 0x1A) = 1;
        ((void(*)(void*))(*(void***)pThis)[0x1C / 4])(pThis);
    }
}

// retail 8230FC48 - PROVISIONAL name: folds byte +0x24 into the body checksum (+0x78/+0x8A), calls base 822DEFD0 (which returns this), then folds float +0x28 and bytes +0x30..+0x33
void AI_cBaseActionIF_Checksum_8230FC48(char* pThis)
{
    unsigned char b0 = *(unsigned char*)(pThis + 0x24);
    char* pB = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    *(double*)(pB + 0x78) = (double)b0 + *(double*)(pB + 0x78);
    char* pSelf = ((char*(*)(char*))sub_822DEFD0)(pThis);
    pB = *(char**)(*(char**)(pSelf + 0x10) + 0x104);
    *(double*)(pB + 0x78) = (double)*(float*)(pSelf + 0x28) + *(double*)(pB + 0x78);
    *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
    for (int i = 0x30; i <= 0x33; i++)
    {
        unsigned char b = *(unsigned char*)(pSelf + i);
        pB = *(char**)(*(char**)(pSelf + 0x10) + 0x104);
        *(short*)(pB + 0x8A) = *(short*)(pB + 0x8A) + 1;
        *(double*)(pB + 0x78) = (double)b + *(double*)(pB + 0x78);
    }
}

// retail 82315370 - PROVISIONAL name: key-event handler for code 0x9B (event state 1): -1 sends kind 2/5, 2 sets +0x24, 0xD calls body virtual 0x4C0(1,1)
void AI_cBaseActionIF_HandleKeyEvent_82315370(char* pThis, int* pEvent, int nCode, short nValue)
{
    if (*pEvent == 1 && nCode == 0x9B)
    {
        if (nValue == -1)
        {
            AI_cBaseActionIF_SendKind2Or5_82315430(pThis);
            *pEvent = 0;
        }
        else
        {
            if (nValue == 2)
            {
                *(char*)(pThis + 0x24) = 1;
                *pEvent = 0;
                return;
            }
            if (nValue == 0xD)
            {
                char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
                ((void(*)(void*, int, int))(*(void***)pBody)[0x4C0 / 4])(pBody, 1, 1);
                return;
            }
        }
    }
}

// retail 823155A0 - PROVISIONAL name: gate: owner +0x49C bit 1, body +0x53C bit 6, owner flags clear (+0x495 bit 3, +0x121 bit 4, +0x496 bits 5/1/0) and body virtual 0xC4 true -> CanTrigger(1); else 0
int AI_cBaseActionIF_CanTriggerGated_823155A0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x49C) & 2) != 0)
    {
        if ((*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x53C) & 0x40) != 0 &&
            (*(unsigned char*)(pOwner + 0x495) & 8) == 0 &&
            (*(unsigned char*)(pOwner + 0x121) & 0x10) == 0)
        {
            unsigned char b = *(unsigned char*)(pOwner + 0x496);
            if ((b & 0x20) == 0 && (b & 2) == 0 && (b & 1) == 0)
            {
                char* pBody = *(char**)(pOwner + 0x104);
                if (((char(*)(void*))(*(void***)pBody)[0xC4 / 4])(pBody) != 0)
                    return sub_822DF1F8(pThis, 1);
            }
        }
    }
    return 0;
}

// retail 8230BE78 - PROVISIONAL name: first time (owner +0x49B bit 6 and +0x120 bit 2 clear) calls virtual 0x70, sets +0x120 bit 4
// and dispatches message 1; with +0x49B bit 6 set calls virtual 0x60 when the owner's flags allow it
void AI_cBaseActionIF_UpdateOrFinish_8230BE78(char* pThis, float fDelta)
{
    char* pOwner = *(char**)(pThis + 0x10);
    int bStarted = (((unsigned char*)pOwner)[0x49B] >> 6) & 1;
    if (!bStarted && !(pOwner[0x120] & 4)) {
        ((void(*)(char*))VSLOT(pThis, 0x70))(pThis);
        (*(char**)(pThis + 0x10))[0x120] |= 0x10;
        sActionMsg msg;
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 1;
        msg.m_bStatus = 1;
        cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
        return;
    }
    if (!(pOwner[0x493] & 8) && bStarted) {
        char* pChar = *(char**)(pOwner + 0x104);
        bool bAllow = false;
        if (pChar[0x929] & 4) {
            bAllow = true;
            if ((pOwner[0x494] & 0x40) || (pOwner[0x494] & 4) || (pOwner[0x120] & 0x40)) {
                bAllow = false;
            } else if (pChar[0x929] & 2) {
                if (pOwner[0x493] & 0x10) {
                    bAllow = false;
                }
            } else if ((pOwner[0x121] & 1) || (pOwner[0x493] & 4)) {
                bAllow = false;
            }
        }
        if (bAllow || (pOwner[0x494] & 1)) {
            ((void(*)(char*))VSLOT(pThis, 0x60))(pThis);
        }
    }
}

// retail 8230ACF0 - PROVISIONAL name: when the held item (+0x470, class 8306BC78) accepts a use point from virtual 0x494, sets
// +0x2C and (owner +0x121 bit 0 clear) notifies the character at +0x141C; always finishes with 8230BE78
void AI_cBaseActionIF_UpdateUseHeld_8230ACF0(char* pThis, float fDelta)
{
    ((void(*)(char*))VSLOT(pThis, 0x94))(pThis);
    char* pOwner = *(char**)(pThis + 0x10);
    if (!((*(char**)(pOwner + 0x104))[0x234D] & 0x80) && *(char**)(pThis + 4) != Glob_82E52A96) {
        char* pHeld = *(char**)(pOwner + 0x470);
        char* pItem;
        if (pHeld != 0 && ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC78) != 0) {
            pItem = *(char**)(*(char**)(pThis + 0x10) + 0x470);
        } else {
            pItem = 0;
        }
        float afA[3];
        float afB[3];
        float afC[3];
        afA[0] = afA[1] = afA[2] = Glob_820722DC;
        afB[0] = afB[1] = afB[2] = Glob_820722DC;
        afC[0] = afC[1] = afC[2] = Glob_820722DC;
        if (pItem != 0 &&
            ((int(*)(void*, void*, float*, float*, float*, int))VSLOT(pItem, 0x494))(
                pItem, *(void**)(*(char**)(pThis + 0x10) + 0x104), afA, afB, afC, 0)) {
            pThis[0x2C] = 1;
            pOwner = *(char**)(pThis + 0x10);
            if (!(pOwner[0x121] & 1)) {
                *(short*)(pThis + 0x1A) = 1;
                char* pChar = *(char**)(pOwner + 0x104);
                char* pUser = *(char**)(pChar + 0x141C);
                if (pUser != 0 && pUser - 0x20 != 0) {
                    pUser = *(char**)(pChar + 0x141C);
                    pUser = pUser ? pUser - 0x20 : 0;
                    ((void(*)(void*, int, int, int))VSLOT(pUser, 0x118))(pUser, 2, 0xB, 3);
                }
            }
        }
    }
    AI_cBaseActionIF_UpdateOrFinish_8230BE78(pThis, fDelta);
}

// retail 8230BBF8 - PROVISIONAL name: whether the held item (+0x470) may be used; bFull also checks its virtual 0x494 use point
// and the pending state markers
char AI_cBaseActionIF_CanUseItem_8230BBF8(char* pThis, unsigned char bFull, unsigned char bForce)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pHeld = *(char**)(pOwner + 0x470);
    if (pHeld == 0 || !(pOwner[0x49B] & 0x40) || (!(pOwner[0x49B] & 0x20) && !bForce) || !(pOwner[0x49B] & 0x10) ||
        (pOwner[0x121] & 0x20) || !(pOwner[0x120] & 0x80) ||
        ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC4C) != 0) {
        return 0;
    }
    if (bFull) {
        if (!((*(char**)(*(char**)(pThis + 0x10) + 0x104))[0x234D] & 0x80)) {
            char* pItem = ((char(*)(void*, int))(*(void***)(pHeld + 0x34))[1])(pHeld + 0x34, Glob_8306BC78) != 0 ? pHeld : 0;
            float afA[3];
            float afB[3];
            float afC[3];
            afA[0] = afA[1] = afA[2] = Glob_820722DC;
            afB[0] = afB[1] = afB[2] = Glob_820722DC;
            afC[0] = afC[1] = afC[2] = Glob_820722DC;
            if (pItem != 0 &&
                ((int(*)(void*, void*, float*, float*, float*, int))VSLOT(pItem, 0x494))(
                    pItem, *(void**)(*(char**)(pThis + 0x10) + 0x104), afA, afB, afC, 0)) {
                return 0;
            }
        }
        if (cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10), 0)) {
            return 0;
        }
        char* pMarker = *(char**)(pThis + 4);
        if (pMarker == Glob_82E52A96 || pMarker == Glob_82E52A98) {
            return 1;
        }
    }
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

// retail 8230A3E8 - PROVISIONAL name: sends a kind-5 message (sub 7, status 4); while the owner's +0x530 is below
// 0.52 it nudges the owner along its heading, and records whether the message was accepted at +0x30
bool AI_cBaseActionIF_SendKind5Nudge_8230A3E8(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_8208B0FC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 7;
    msg.m_bStatus = 4;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);

    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    const float fLimit = 0.52f;
    if (*(float*)(pBody + 0x530) < fLimit)
    {
        Fun_Runtime::Vec3 vHeading = Fun_Runtime::HeadingFromAngle(*(float*)(pBody + 0x1040));
        char* pOwner = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        (*(void (**)(char*))(*(char**)pOwner + 0x170))(pOwner);
        Fun_Runtime::Vec3 vMove;
        vMove = vHeading * fLimit;
        pOwner = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        (*(void (**)(char*, Fun_Runtime::Vec3*))(*(char**)pOwner + 0x174))(pOwner, &vMove);
    }

    if (*(int*)(pThis + 0x2C) == 1)
    {
        char* pOwner = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pState = (*(char* (**)(char*))(*(char**)pOwner + 0x448))(pOwner);
        *(float*)(pState + 0xA2C) = 0.5f;
    }

    bool bAccepted = msg.m_bStatus == 0;
    *(bool*)(pThis + 0x30) = bAccepted;
    return bAccepted;
}

// AI_cBaseActionIF virtuals of table 8208BE28 (VMX). All names PROVISIONAL.
extern float g_af83198300[];                   // retail 83198300 (effect scale table)
extern float g_aVec_8306F480[4];               // retail 8306F480 (zero vector constant)
extern char* g_pUnknown82DE23D4;               // retail 82DE23D4 (holds the effect bone indices)
struct sActionIFPosSource                      // the sub-object at +0x20 of the character object
{
    virtual void V00(); virtual void V04(); virtual void V08();
    virtual Fun_Runtime::Vec3 GetPosition() const; // +0xC
};

// retail 822E1E08: resets the accumulated impulse
void AI_cBaseActionIF_ResetImpulse_822E1E08(char* pThis)
{
    *(int*)(pThis + 0x24) = 0;
    const __vector4 vZero = *(const __vector4*)g_aVec_8306F480;
    *(__vector4*)(pThis + 0x40) = vZero;
    *(__vector4*)(pThis + 0x30) = vZero;
    *(short*)(pThis + 0x50) = 0;
    pThis[0x54] = 1;
    *(short*)(pThis + 0x52) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822E1908: accumulates an impulse event; a new run starts when more than 10 ticks have passed
void AI_cBaseActionIF_AccumulateImpulse_822E1908(char* pThis, char* pEvent)
{
    unsigned nStart = *(unsigned*)(pThis + 0x24);
    unsigned nNow = (unsigned)g_n8307107C;
    float fScale = *(float*)(pEvent + 0x5C);
    if (nStart != 0 && nNow <= nStart + 10)
    {
        *(__vector4*)(pThis + 0x30) = XMVectorAdd(*(__vector4*)(pThis + 0x30), XMVectorScale(*(__vector4*)(pEvent + 0x20), fScale));
        *(__vector4*)(pThis + 0x40) = XMVectorAdd(*(__vector4*)(pThis + 0x40), *(__vector4*)(pEvent + 0x10));
        ++*(unsigned short*)(pThis + 0x52);
    }
    else
    {
        *(unsigned*)(pThis + 0x24) = nNow;
        *(__vector4*)(pThis + 0x30) = XMVectorScale(*(__vector4*)(pEvent + 0x20), fScale);
        *(__vector4*)(pThis + 0x40) = *(__vector4*)(pEvent + 0x10);
        *(short*)(pThis + 0x52) = 1;
        *(short*)(pThis + 0x50) = (short)*(int*)(pEvent + 0x70);
    }
    int nType = *(int*)(pEvent + 0x80);
    if (nType == 7 || nType == 5)
        pThis[0x54] = 0;
    if (*(int*)(pEvent + 0x80) == 3 && *(int*)(pEvent + 0x78) == 2 && *(float*)(pEvent + 0x5C) > 2.0f)
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x122) |= 0x20;
}

static void ActionIFScaledIdentity(float* m, float fX, float fY, float fZ)
{
    m[0] = fX; m[1] = 0.0f; m[2] = 0.0f;
    m[4] = 0.0f; m[5] = fY; m[6] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[10] = fZ;
}

static void ActionIFSpawnAtBodyOffset(char* pThis, int nEffectId, float fScale, int nOffset)
{
    const float* pPos = (const float*)(*(char**)(*(char**)(pThis + 0x10) + 0x50) + nOffset);
    __declspec(align(16)) float m[16];
    ActionIFScaledIdentity(m, fScale, fScale, fScale);
    m[12] = pPos[0]; m[13] = pPos[1]; m[14] = pPos[2];
    VFX::cParticleEffectManager::ms_pInstance->SpawnParticleEffect(nEffectId, (const Fun_Runtime::Mtx*)m, 0, 0,
        g_af83198300[0xB8 / 4], true);
}

// retail 822E2F88
void AI_cBaseActionIF_SpawnEffectA_822E2F88(char* pThis, int nEffectId, float fScale)
{
    ActionIFSpawnAtBodyOffset(pThis, nEffectId, fScale, 0x2A0);
}

// retail 822E3090
void AI_cBaseActionIF_SpawnEffectB_822E3090(char* pThis, int nEffectId, float fScale)
{
    ActionIFSpawnAtBodyOffset(pThis, nEffectId, fScale, 0x2B0);
}

// retail 822E3198: spawns the effect at the character's position, scaled per axis
void AI_cBaseActionIF_SpawnEffectScaled_822E3198(char* pThis, int nEffectId, const Fun_Runtime::Vec3* pScale)
{
    sActionIFPosSource* pSource = (sActionIFPosSource*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x20);
    Fun_Runtime::Vec3 vecPos = pSource->GetPosition();
    __declspec(align(16)) float m[16];
    ActionIFScaledIdentity(m, pScale->X(), pScale->Y(), pScale->Z());
    m[12] = vecPos.X(); m[13] = vecPos.Y(); m[14] = vecPos.Z();
    VFX::cParticleEffectManager::ms_pInstance->SpawnParticleEffect(nEffectId, (const Fun_Runtime::Mtx*)m, 0, 0,
        g_af83198300[0xC0 / 4], true);
}

// shared body of 822E2CA8 / 822E2E18: the effect goes to the x/z of the bone (or body) and the y of the character
static void ActionIFSpawnAtBone(char* pThis, int nEffectId, int nBoneIndexOffset, bool bFlag)
{
    float afPos[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    void* pOwner = *(void**)(*(char**)(pThis + 0x10) + 0x104);
    char* pRender = ((char*(*)(void*))VSLOT(pOwner, 0x448))(pOwner);
    if (*(unsigned char*)(*(char**)(pRender + 0x10) + 0xBB) & 1)
    {
        int nBone = *(int*)(g_pUnknown82DE23D4 + nBoneIndexOffset);
        const float* b = (const float*)(*(char**)(pRender + 0xC8) + nBone * 64 + 0x30);
        const float* w = (const float*)(pRender + 0x60);
        for (int i = 0; i < 3; i++)
            afPos[i] = b[0] * w[i] + w[12 + i] + b[1] * w[4 + i] + b[2] * w[8 + i];
    }
    else
    {
        void* pBody = *(void**)(pRender + 0x10);
        const float* p = (const float*)(((char*(*)(void*))VSLOT(pBody, 0x150))(pBody) + 0x30);
        for (int i = 0; i < 3; i++)
            afPos[i] = p[i];
    }
    sActionIFPosSource* pSource = (sActionIFPosSource*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x20);
    Fun_Runtime::Vec3 vecOwnerPos = pSource->GetPosition();
    __declspec(align(16)) float m[16];
    ActionIFScaledIdentity(m, 1.0f, 1.0f, 1.0f);
    m[12] = afPos[0]; m[13] = vecOwnerPos.Y(); m[14] = afPos[2];
    VFX::cParticleEffectManager::ms_pInstance->SpawnParticleEffect(nEffectId, (const Fun_Runtime::Mtx*)m, 0, 0,
        g_af83198300[0xC8 / 4], bFlag);
}

// retail 822E2CA8
void AI_cBaseActionIF_SpawnEffectAtBoneA_822E2CA8(char* pThis, int nEffectId)
{
    ActionIFSpawnAtBone(pThis, nEffectId, 0x124, false);
}

// retail 822E2E18
void AI_cBaseActionIF_SpawnEffectAtBoneB_822E2E18(char* pThis, int nEffectId)
{
    ActionIFSpawnAtBone(pThis, nEffectId, 0x128, true);
}

// AI_cBaseActionIF virtuals of table 8208C2A8 / 8208D278. All names PROVISIONAL.
extern float g_fTbl_82BAE734[];                // retail 82BAE734 (tuning values)
extern unsigned g_uUnknown82E508A4;            // retail 82E508A4 (random seed, followed by a cleared dword)
extern int g_nUnknown82E508A8;                 // retail 82E508A8
extern int g_n8309E218;                        // retail 8309E218 (class descriptor)
extern unsigned char sub_8234E1D0(char* pEvent, char* pOwner); // retail 8234E1D0, declared only

// retail 822E1570: resets the action's vectors and flags
void AI_cBaseActionIF_Reset_822E1570(char* pThis)
{
    const __vector4 vZero = *(const __vector4*)g_aVec_8306F480;
    *(__vector4*)(pThis + 0x30) = vZero;
    *(float*)(pThis + 0x60) = g_fTbl_82BAE734[4];
    *(float*)(pThis + 0x64) = g_fTbl_82BAE734[4];
    *(float*)(pThis + 0x68) = g_fTbl_82BAE734[4];
    *(__vector4*)(pThis + 0x40) = vZero;
    *(__vector4*)(pThis + 0x50) = vZero;
    *(int*)(pThis + 0x24) = -1;
    pThis[0x6C] = 0;
    pThis[0x6D] = 0;
    pThis[0x6E] = 1;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 82303438: folds one hit event into the running totals
void AI_cBaseActionIF_AccumulateHit_82303438(char* pThis, char* pEvent)
{
    if (!sub_822DEE38(pThis))
        return;
    if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x1551) & 0x10)
        return;
    int nPriority = *(int*)(pEvent + 0x78);
    if (*(int*)(pThis + 0x2C) < nPriority)
        *(int*)(pThis + 0x2C) = nPriority;
    pThis[0x84] = pEvent[0x74];
    *(__vector4*)(pThis + 0x50) = XMVectorAdd(*(__vector4*)(pThis + 0x50), *(__vector4*)(pEvent + 0x10));
    *(__vector4*)(pThis + 0x60) = XMVectorAdd(*(__vector4*)(pThis + 0x60), *(__vector4*)(pEvent + 0x20));
    *(float*)(pThis + 0x74) = *(float*)(pEvent + 0x5C) + *(float*)(pThis + 0x74);
    *(float*)(pThis + 0x78) = *(float*)(pThis + 0x78) + 1.0f;
    char* pOwner = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(unsigned char*)(pOwner + 0x234D) & 0x80)
        pThis[0x8E] = sub_8234E1D0(pEvent, pOwner);
    *(int*)(pThis + 0x30) = *(int*)(pEvent + 0x80);
    pThis[0x8A] = pEvent[0x88];
    char* pSource = *(char**)(pEvent + 0x64);
    if (pSource != 0 && ((char (*)(void*, int))(*(void***)(pSource + 0x34))[1])(pSource + 0x34, g_n8309E218) != 0)
        pThis[0x85] = 1;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 1;
}

// retail 82303588: clears the totals (unless a hit is pending) and draws a new random id
void AI_cBaseActionIF_ResetHits_82303588(char* pThis)
{
    if (!(*(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) & 1))
    {
        const __vector4 vZero = *(const __vector4*)g_aVec_8306F480;
        *(int*)(pThis + 0x2C) = 0;
        *(__vector4*)(pThis + 0x50) = vZero;
        *(__vector4*)(pThis + 0x60) = vZero;
        *(__vector4*)(pThis + 0x40) = vZero;
        pThis[0x86] = 1;
        *(float*)(pThis + 0x74) = g_fTbl_82BAE734[4];
        pThis[0x87] = 0;
        *(float*)(pThis + 0x78) = 0.0f;
        pThis[0x88] = 0;
        pThis[0x89] = 0;
        pThis[0x85] = 0;
        *(int*)(pThis + 0x7C) = 4;
        *(int*)(pThis + 0x80) = 0;
        *(int*)(pThis + 0x30) = 0;
        pThis[0x8E] = 0;
    }
    *(int*)(pThis + 0x24) = 0;
    *(int*)(pThis + 0x28) = 0;
    g_uUnknown82E508A4 = g_uUnknown82E508A4 * 0x41C64E6D + 0x3039;
    g_nUnknown82E508A8 = 0;
    *(unsigned short*)(pThis + 0x8C) = (unsigned char)(g_uUnknown82E508A4 >> 16);
    *(float*)(pThis + 0x70) = g_fTbl_82BAE734[5];
    pThis[0x8A] = 0;
    pThis[0x84] = -1;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

extern char Glob_82E52AAF[];
extern void sub_82315700(void* pThis);      // retail 82315700, address only (update handler)
extern void sub_82315678(char* pThis);      // retail 82315678

extern void sub_822D9D30(char* pThis, const float* pA, const float* pB, float fValue); // retail 822D9D30, declared only

// retail 823121F0 - PROVISIONAL name (vtable 8208BF88 slot 14): the counterpart of 82313198 for message 1, key 0x7A.
void AI_cBaseActionIF_HandleKey7A_823121F0(char* pThis, int* pMsg, int nKey, short nArg)
{
    if (*pMsg != 1 || nKey != 0x7A)
        return;
    switch (nArg)
    {
    case -2:
    {
        char* p = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        if (p != 0 && p - 0x20 != 0)
        {
            char* pObj = p ? p - 0x20 : 0;
            ((void (*)(void*, int, int, int))VSLOT(pObj, 0x118))(pObj, 1, 2, 5);
        }
        break;
    }
    case -1:
    {
        pThis[0x5C] = 1;
        char* p = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        if (p != 0 && p - 0x20 != 0)
        {
            char* pObj = p ? p - 0x20 : 0;
            ((void (*)(void*, int, int, int))VSLOT(pObj, 0x118))(pObj, 1, 2, 3);
        }
        break;
    }
    case 1:
        sub_822D9D30(*(char**)(pThis + 0x10), (const float*)Glob_8306F480, (const float*)Glob_8306F480, g_afUnknown82BAE734[4]);
        sub_822D9730(*(char**)(pThis + 0x10));
        break;
    case 4:
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if (*(unsigned char*)(pOwner + 0x120) & 0x80)
        {
            char* pSubItem = *(char**)(pOwner + 0x470);
            char* pHeld;
            if (pSubItem != 0 && (((char (*)(void*, int))(*(void***)(pSubItem + 0x34))[1])(pSubItem + 0x34, Glob_8306BC78) & 0xFF))
                pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            else
                pHeld = 0;
            if (pHeld != 0 && !(cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10), 0) & 0xFF))
            {
                ((void (*)(void*))VSLOT(pHeld, 0x428))(pHeld);
                ((void (*)(void*))VSLOT(pHeld, 0x490))(pHeld);
            }
        }
        break;
    }
    case 5:
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if (*(unsigned char*)(pOwner + 0x120) & 0x80)
        {
            char* pSubItem = *(char**)(pOwner + 0x470);
            char* pHeld;
            if (pSubItem != 0 && (((char (*)(void*, int))(*(void***)(pSubItem + 0x34))[1])(pSubItem + 0x34, Glob_8306BC78) & 0xFF))
                pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            else
                pHeld = 0;
            if (pHeld != 0)
            {
                ((void (*)(void*))VSLOT(pHeld, 0x4E8))(pHeld);
                ((void (*)(void*))VSLOT(pHeld, 0x4EC))(pHeld);
            }
        }
        break;
    }
    default:
        return;
    }
    *pMsg = 0;
}

// retail 82313198 - PROVISIONAL name (vtable 8208BFF0 slot 14): while flag 0x40000000 is set, message 2 with key 0x1B runs the
// request nArg on the owner's body or held item and consumes the message.
void AI_cBaseActionIF_HandleKey1B_82313198(char* pThis, int* pMsg, int nKey, short nArg)
{
    if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
        return;
    if (*pMsg != 2 || nKey != 0x1B)
        return;
    switch (nArg)
    {
    case -2:
    {
        char* p = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        if (p != 0 && p - 0x20 != 0)
        {
            char* pObj = p ? p - 0x20 : 0;
            ((void (*)(void*, int, int, int))VSLOT(pObj, 0x118))(pObj, 1, 3, 5);
        }
        break;
    }
    case -1:
    {
        pThis[0x5B] = 1;
        char* p = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x141C);
        if (p != 0 && p - 0x20 != 0)
        {
            char* pObj = p ? p - 0x20 : 0;
            ((void (*)(void*, int, int, int))VSLOT(pObj, 0x118))(pObj, 1, 3, 3);
        }
        break;
    }
    case 1:
        sub_822D9D30(*(char**)(pThis + 0x10), (const float*)Glob_8306F480, (const float*)Glob_8306F480, g_afUnknown82BAE734[4]);
        sub_822D9730(*(char**)(pThis + 0x10));
        break;
    case 4:
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if (*(unsigned char*)(pOwner + 0x120) & 0x80)
        {
            char* pSubItem = *(char**)(pOwner + 0x470);
            char* pHeld;
            if (pSubItem != 0 && (((char (*)(void*, int))(*(void***)(pSubItem + 0x34))[1])(pSubItem + 0x34, Glob_8306BC78) & 0xFF))
                pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            else
                pHeld = 0;
            if (pHeld != 0 && !(cActionManager_IsHeldItemUsable_822D8F00(*(char**)(pThis + 0x10), 0) & 0xFF))
            {
                ((void (*)(void*))VSLOT(pHeld, 0x428))(pHeld);
                ((void (*)(void*))VSLOT(pHeld, 0x490))(pHeld);
            }
        }
        break;
    }
    case 5:
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if (*(unsigned char*)(pOwner + 0x120) & 0x80)
        {
            char* pSubItem = *(char**)(pOwner + 0x470);
            char* pHeld;
            if (pSubItem != 0 && (((char (*)(void*, int))(*(void***)(pSubItem + 0x34))[1])(pSubItem + 0x34, Glob_8306BC78) & 0xFF))
                pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
            else
                pHeld = 0;
            if (pHeld != 0)
            {
                ((void (*)(void*))VSLOT(pHeld, 0x4E8))(pHeld);
                ((void (*)(void*))VSLOT(pHeld, 0x4EC))(pHeld);
            }
        }
        break;
    }
    default:
        return;
    }
    *pMsg = 0;
}

// retail 823152C8 (PROVISIONAL name; vtable 8208D338 slot 13): on key event 9 enters the 82E52AAF state when the
// virtual +0x60 test passes, and consumes the event.
void AI_cBaseActionIF_HandleKey9_823152C8(char* pThis, char* pEvent)
{
    if (*(unsigned char*)(pEvent + 0xA) != 9)
        return;
    if (!(((char (*)(void*))VSLOT(pThis, 0x60))(pThis) & 0xFF))
        return;
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52AAF)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52AAF;
        *(void**)(pThis + 8) = (void*)sub_82315700;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        sub_82315678(pThis);
    }
    *(unsigned char*)(pEvent + 0xA) = 0;
}

extern int g_nUnknown8306BC78;              // retail 8306BC78 (class id)

// retail 8230B780 (PROVISIONAL name; vtable 8208C800 slot 38): when the owner's object (+0x470) is of the class
// 8306BC78, runs its virtuals +0x428 and +0x490, flags the action and posts HUD message 0x3D for the linked body.
char AI_cBaseActionIF_UseObject_8230B780(char* pThis)
{
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    char* pObj = 0;
    if (pHeld)
    {
        void* pSub = pHeld + 0x34;
        if (((char (*)(void*, int))(*(void***)pSub)[4 / 4])(pSub, g_nUnknown8306BC78) != 0)
            pObj = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    }
    if (pObj)
    {
        ((void (*)(void*))VSLOT(pObj, 0x428))(pObj);
        ((void (*)(void*))VSLOT(pObj, 0x490))(pObj);
        *(unsigned char*)(pThis + 0x2E) = 1;
        if (CBaseActionIF_OwnerIsLinked(pThis))
        {
            sHudMessage hudMsg;
            hudMsg.nID = 0x3D;
            hudMsg.nParam = 0;
            g_pHud_82DE40A8->PostMessage(hudMsg);
        }
    }
    return 1;
}

// Partial view of cEquipmentInventory (full layout in cCharacterInterface.h).
class cEquipmentInventory
{
public:
    char* Unknown823578E8(); // retail 823578E8: the next usable item after the current one
};

// retail 8230B318 - PROVISIONAL name (vtable 8208C800 slot 33): swaps to another usable item when the held one is spent,
// else enters the reload state; posts HUD message 0x66 when the clip is already full.
char AI_cBaseActionIF_Reload_8230B318(char* pThis)
{
    if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
        cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    pThis[0x2D] = 1;
    pThis[0x2E] = 0;
    char* pSubItem = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    char* pHeld;
    if (pSubItem != 0 && (((char (*)(void*, int))(*(void***)(pSubItem + 0x34))[1])(pSubItem + 0x34, g_nUnknown8306BC78) & 0xFF))
        pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x470);
    else
        pHeld = 0;
    if (pHeld == 0)
        return 1;
    if (((char (*)(void*))VSLOT(pHeld, 0x4F8))(pHeld) & 0xFF)
    {
        cEquipmentInventory* pNext = (cEquipmentInventory*)(*(char**)(pThis + 0x10) + 0x1C0);
        char* pOther = pNext->Unknown823578E8();
        bool bFound = false;
        if (pOther != 0)
        {
            pOther = ((cEquipmentInventory*)(*(char**)(pThis + 0x10) + 0x1C0))->Unknown823578E8();
            if (((char (*)(void*, int))(*(void***)(pOther + 0x34))[1])(pOther + 0x34, g_nUnknown8306BC78) & 0xFF)
            {
                pOther = ((cEquipmentInventory*)(*(char**)(pThis + 0x10) + 0x1C0))->Unknown823578E8();
                bFound = pOther != 0 && pHeld != pOther;
            }
        }
        if (!bFound)
        {
            pOther = 0;
            if (sub_82357B10(*(char**)(pThis + 0x10) + 0x1C0) != 0)
            {
                char* pFirst = sub_82357B10(*(char**)(pThis + 0x10) + 0x1C0);
                if (((char (*)(void*, int))(*(void***)(pFirst + 0x34))[1])(pFirst + 0x34, g_nUnknown8306BC78) & 0xFF)
                    pOther = sub_82357B10(*(char**)(pThis + 0x10) + 0x1C0);
            }
        }
        if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x234E) & 0x80)
        {
            // ORIGINAL BUG: pOther is null when no replacement item exists.
            if (!(((char (*)(void*))VSLOT(pOther, 0x4F8))(pOther) & 0xFF) ||
                (((char (*)(void*))VSLOT(pOther, 0x49C))(pOther) & 0xFF))
                return ((char (*)(void*))VSLOT(pThis, 0x8C))(pThis);
        }
        if (*(char**)(pThis + 4) != Glob_82E52A99)
        {
            ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A99;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(char*)(*(char**)(pThis + 0x10) + 0x49F) = 0xA;
            *(unsigned short*)(*(char**)(pThis + 0x10) + 0x116) = *(unsigned short*)(pThis + 0x18);
        }
        sub_82257E20(*(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x184), 2, 0.0f, 0);
        return 1;
    }
    if (*(char**)(pThis + 4) != Glob_82E52A97)
    {
        ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A97;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(char*)(*(char**)(pThis + 0x10) + 0x49F) = 9;
        *(unsigned short*)(*(char**)(pThis + 0x10) + 0x116) = *(unsigned short*)(pThis + 0x18);
    }
    if (CBaseActionIF_OwnerIsLinked(pThis) && !(((char (*)(void*))VSLOT(pHeld, 0x49C))(pHeld) & 0xFF) &&
        *(int*)(pHeld + 0x520) == *(int*)(*(char**)(pHeld + 0x98) + 0x240))
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x66;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
    }
    return 1;
}

extern void sub_823C7310(void* pAllocator, void* pNode);   // retail 823C7310 (returns a list node to its pool)

// retail 8230CEB0 (PROVISIONAL name; vtable 8208CA30 slot 31): empties the owner's object list (+0x310), calling
// virtual +0x524 on each with its running index and playing effect 10.
char AI_cBaseActionIF_ReleaseHeldList_8230CEB0(char* pThis)
{
    unsigned char nIndex = 0;
    while (*(int*)(*(char**)(pThis + 0x10) + 0x320) > 0)
    {
        char* pList = *(char**)(pThis + 0x10) + 0x310;
        char* pObj = 0;
        if (*(int*)(pList + 0x10))
        {
            char* pItem = *(char**)(*(char**)(pList + 8) + 0x14);
            if (pItem)
                pObj = pItem - 0x20;
        }
        if (*(int*)(pList + 0x10))
        {
            int* pNode = *(int**)(pList + 8);
            if (*(int**)(pList + 0xC) == pNode)
                *(int*)(pList + 0xC) = pNode[0];
            if (*(int**)(pList + 8) == pNode)
                *(int*)(pList + 8) = pNode[1];
            if (pNode[0])
                *(int*)(pNode[0] + 4) = pNode[1];
            if (pNode[1])
                *(int*)pNode[1] = pNode[0];
            pNode[1] = 0;
            pNode[0] = 0;
            *(int*)(pList + 0x10) -= 1;
            sub_823C7310(*(void**)(pList + 4), pNode);
        }
        if (pObj)
        {
            ((void (*)(void*, unsigned char))VSLOT(pObj, 0x524))(pObj, nIndex);
            ++nIndex;
            sub_82257E20(*(int*)(pObj + 0x184), 0xA, 0.0f, 0);
        }
    }
    return 1;
}

// retail 82305610 (PROVISIONAL name; vtable 8208C368 slot 13): maps the key event at +0xC to a request id (+0x1A),
// runs virtual +0x1C and consumes the event.
void AI_cBaseActionIF_SelectRequestByKey_82305610(char* pThis, char* pEvent)
{
    unsigned short nRequest;
    switch (*(int*)(pEvent + 0xC))
    {
    case 3:
    case 10:
        if (!(((char (*)(void*, int))VSLOT(pThis, 0x54))(pThis, 0) & 0xFF) && !(*(unsigned int*)(pThis + 0x20) >> 30 & 1))
            return;
        nRequest = 2;
        break;
    case 11:
        if (!(((char (*)(void*, int))VSLOT(pThis, 0x54))(pThis, 0) & 0xFF))
            return;
        nRequest = 1;
        break;
    case 12:
        if (!(((char (*)(void*, int))VSLOT(pThis, 0x54))(pThis, 0) & 0xFF))
            return;
        nRequest = 4;
        break;
    case 4:
    case 13:
        if (!(((char (*)(void*, int))VSLOT(pThis, 0x54))(pThis, 0) & 0xFF) && !(*(unsigned int*)(pThis + 0x20) >> 30 & 1))
            return;
        nRequest = 3;
        break;
    default:
        return;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (((char (*)(void*))VSLOT(pBody, 0xC4))(pBody) & 0xFF)
        return;
    *(unsigned short*)(pThis + 0x1A) = nRequest;
    ((void (*)(void*))VSLOT(pThis, 0x1C))(pThis);
    *(unsigned char*)(pEvent + 0xA) = 0;
    *(int*)(pEvent + 0xC) = 0;
}

extern char Glob_82E52A93[];
extern char Glob_82E52A94[];

// retail 82309D88 (PROVISIONAL name; vtable 8208C0B0 slot 7): runs the pending request (+0x1A), clearing it once
// taken, then runs and clears the one-shot callback at +0x1C.
void AI_cBaseActionIF_DispatchRequest_82309D88(char* pThis)
{
    unsigned char bDone = 0;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 2;
        msg.m_bStatus = 1;
        msg.m_n0C = 1;
        msg.m_b10 = 0;
        msg.m_f14 = Glob_820722DC;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        bDone = msg.m_bStatus == 0;
        break;
    }
    case 2:
        bDone = AI_cBaseActionIF_EnterState82E52A92_8230A230(pThis) != 0;
        break;
    case 3:
        if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        {
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            ((void (*)(void*))VSLOT(pBody, 0x170))(pBody);
        }
        if (*(char**)(pThis + 4) != Glob_82E52A93)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A93;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CheckOwnerFlagsOnly_8230A700;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0xC;
            *(unsigned short*)(pOwner + 0x114) = nId;
        }
        bDone = 1;
        break;
    case 4:
        bDone = AI_cBaseActionIF_EnterState82E52A95_8230A318(pThis) != 0;
        break;
    case 5:
        if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52A94)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A94;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CheckOwnerFlags_8230A748;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0xE;
            *(unsigned short*)(pOwner + 0x114) = nId;
        }
        bDone = 1;
        break;
    case 6:
        bDone = AI_cBaseActionIF_SendKind5Nudge_8230A3E8(pThis);
        break;
    }
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void(*)(void*))*(void**)(pThis + 0x1C))(pThis);
        *(void**)(pThis + 0x1C) = 0;
    }
}

extern char Glob_82E52A74[];
extern void sub_82304B68(char* pThis);   // retail 82304B68, declared only
void AI_cBaseActionIF_SetBackPush_823038D8(char* pThis);

// retail 82304A98 (PROVISIONAL name): for each requested flag whose own enable byte (+0x87..0x89) is set, cancels
// or enters the 82E52A74 state (owner+0x49E = 0x62).
void AI_cBaseActionIF_ApplyRequests_82304A98(char* pThis, unsigned char bCancel, unsigned char bEnter, unsigned char bRefresh)
{
    if (bCancel && *(unsigned char*)(pThis + 0x88))
        sub_82304B68(pThis);
    if (bEnter && *(unsigned char*)(pThis + 0x87) && *(char**)(pThis + 4) != Glob_82E52A74)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A74;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_StoreOwnerCode_82305140;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x62;
        *(unsigned short*)(pOwner + 0x114) = nId;
        AI_cBaseActionIF_SetBackPush_823038D8(pThis);
    }
    if (bRefresh && *(unsigned char*)(pThis + 0x89))
        sub_82304B68(pThis);
}

// retail 823038D8 (PROVISIONAL name): writes a push of magnitude 82BAE734[5] opposite the action's facing (+0x40/+0x48,
// with 82BAE734[4] as the vertical part) to the owner body at +0x750, unless its object at +0x934 blocks it.
void AI_cBaseActionIF_SetBackPush_823038D8(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    XMVECTOR vDir = XMVectorSet(-*(float*)(pThis + 0x40), g_fTbl_82BAE734[4], -*(float*)(pThis + 0x48), 1.0f);
    XMVECTOR vPush = XMVectorScale(XMVector3Normalize(vDir), g_fTbl_82BAE734[5]);
    char* pObj = *(char**)(pBody + 0x934);
    if (pObj && *(unsigned char*)(pObj + 0x524) && !*(unsigned char*)(pObj + 0x525))
        return;
    *(XMVECTOR*)(pBody + 0x750) = vPush;
}

extern char Glob_82E52A71[];
extern char Glob_82E52A72[];
extern char Glob_82E52A73[];

// retail 82303710 (PROVISIONAL name): true while the action is in one of the 82E52A71..82E52A74 states.
unsigned char AI_cBaseActionIF_IsInChangeState_82303710(char* pThis)
{
    char* pState = *(char**)(pThis + 4);
    return pState == Glob_82E52A71 || pState == Glob_82E52A72 || pState == Glob_82E52A73 || pState == Glob_82E52A74;
}
extern int AI_cCharacterManager_RelinkToList_82299DF0(void* pThis, char* pChar);
extern void* g_p82DE2584;                          // retail 82DE2584 (character manager)

// retail 82304B68 (PROVISIONAL name): sends the action-change message that matches the current action (+0x30 == 9)
// and the owner body's state, then relinks the body in the character manager's list.
void AI_cBaseActionIF_SendChange_82304B68(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    bool bC4 = (((char (*)(void*))VSLOT(pBody, 0xC4))(pBody) & 0xFF) != 0;
    int nAction = *(int*)(pThis + 0x30);
    if (bC4)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (nAction == 9 && (*(unsigned char*)(pBody + 0x234D) & 0x80) &&
            !(((char (*)(void*))VSLOT(pBody, 0x430))(pBody) & 0xFF) && !AI_cBaseActionIF_IsInChangeState_82303710(pThis) &&
            !(*(unsigned char*)(*(char**)(pThis + 0x10) + 0x496) & 0x13))
            AI_cBaseActionIF_SendKind12B_82304DC8(pThis);
        else
            AI_cBaseActionIF_SendKind12A_82304D60(pThis);
    }
    else
    {
        unsigned char bFlag = 0;
        if (nAction == 9)
        {
            pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (!(((char (*)(void*))VSLOT(pBody, 0x430))(pBody) & 0xFF) && !AI_cBaseActionIF_IsInChangeState_82303710(pThis) &&
                !(*(unsigned char*)(*(char**)(pThis + 0x10) + 0x496) & 0x13))
                bFlag = 1;
        }
        AI_cBaseActionIF_SendKind11_82304CE0(pThis, bFlag);
    }
    AI_cCharacterManager_RelinkToList_82299DF0(g_p82DE2584, *(char**)(*(char**)(pThis + 0x10) + 0x104));
}

void AI_cBaseActionIF_FinishMove_82303D28(char* pThis, char* pEvent);   // retail 82303D28
extern float g_f82071E28;                              // retail 82071E28
extern float g_f82071FE0;                              // retail 82071FE0 (0.25f)
extern void sub_823571F0(void* pList, const float* pA, int nB, const float* pC, float f1, float f2, int nD); // retail 823571F0

// retail 823030D8 (PROVISIONAL name; action-state virtual): handles key event types 1 and 2 (2 is stored at +0x2C).
void AI_cBaseActionIF_HandleEvent12_823030D8(char* pThis, char* pEvent)
{
    int nType = *(int*)(pEvent + 0xC);
    if (nType != 1)
    {
        if (nType != 2)
            return;
        *(int*)(pThis + 0x2C) = nType;
    }
    AI_cBaseActionIF_FinishMove_82303D28(pThis, pEvent);
    *(unsigned char*)(pEvent + 0xA) = 0;
}

// retail 82303670 (PROVISIONAL name; action-state virtual): fills the output record from the owner (+0x124..0x12C).
void AI_cBaseActionIF_FillRecord_82303670(char* pThis, char* pOut)
{
    *(unsigned char*)(pOut + 0xA) = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x125);
    *(unsigned char*)(pOut + 0xB) = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x124);
    *(int*)(pOut + 0xC) = *(unsigned char*)(*(char**)(pThis + 0x10) + 0x124);
    *(unsigned short*)(pOut + 0x14) = *(unsigned short*)(*(char**)(pThis + 0x10) + 0x12C);
    *(float*)(pOut + 0x10) = *(float*)(pThis + 0x70);
}

// retail 82308AE8 (PROVISIONAL name; action-state virtual): sets bit 2 of the output flags and clears bit 7 of +0xA.
void AI_cBaseActionIF_SetOutFlag4_82308AE8(char* pThis, unsigned char* pOut)
{
    pOut[0] |= 4;
    pOut[0xA] &= 0x7F;
}

// retail 82308B08 (PROVISIONAL name; action-state virtual): requests 7 when the body's +0x534 exceeds 82071E28, then
// runs the current handler at +8.
void AI_cBaseActionIF_CheckRequest7_82308B08(char* pThis)
{
    if (*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x534) > g_f82071E28)
        *(unsigned short*)(pThis + 0x1A) = 7;
    ((void (*)(char*))*(void**)(pThis + 8))(pThis);
}

// retail 82308E68 (PROVISIONAL name; action-state virtual): resets the state's flags, request and timer.
void AI_cBaseActionIF_ResetState_82308E68(char* pThis)
{
    *(unsigned char*)(pThis + 0x2C) = 0;
    *(int*)(pThis + 0x24) = 0;
    int nBits = *(int*)g_fTbl_82BAE734;
    *(unsigned char*)(pThis + 0x2E) = 0;
    *(unsigned char*)(pThis + 0x2D) = 0;
    *(unsigned short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x28) = nBits;
}

// retail 82308FF0 (PROVISIONAL name; action-state virtual): copies the state's flags into the output record.
void AI_cBaseActionIF_CopyFlags_82308FF0(char* pThis, char* pOut)
{
    pOut[0x35] = pThis[0x2E];
    pOut[0x37] = (char)*(int*)(pThis + 0x28);
    pOut[0x36] = pThis[0x2D];
    pThis[0x2E] = 0;
}

// retail 82309F98 (PROVISIONAL name; action-state virtual): sets the output flags for this state.
void AI_cBaseActionIF_SetOutFlags_82309F98(char* pThis, unsigned char* pOut)
{
    unsigned char nB = pOut[9];
    pOut[0] |= 2;
    pOut[0xA] &= 0x7F;
    pOut[9] = nB & 0xFB;
    if (!pThis[0x30] && !pThis[0x31])
        pOut[8] &= 0xBF;
}

// retail 8230C2C8 (PROVISIONAL name; action-state virtual): clears the owner's +0x1C0 object with zero vectors.
void AI_cBaseActionIF_ClearOwnerTarget_8230C2C8(char* pThis)
{
    sub_823571F0(*(char**)(pThis + 0x10) + 0x1C0, g_aVec_8306F480, 0, g_aVec_8306F480, g_f82071FE0, 0.0f, 0);
}

// retail 8230EE50 (PROVISIONAL name; action-state virtual): sets the output flags for this state.
void AI_cBaseActionIF_SetOutFlags_8230EE50(char* pThis, unsigned char* pOut)
{
    pOut[3] |= 0x20;
    pOut[4] |= 0x20;
    pOut[9] &= 0x3E;
    pOut[0xA] &= 0xDB;
}

// retail 82302558 (PROVISIONAL name; action-state virtual): true when the state is latched (+0x20) and +0x17F is set.
bool AI_cBaseActionIF_IsLatchedFlag_82302558(char* pThis)
{
    if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
        return false;
    return pThis[0x17F] != 0;
}

// retail 82307AF0 (PROVISIONAL name; action-state virtual): resets the state and reseeds its random byte at +0x4C.
void AI_cBaseActionIF_ResetAim_82307AF0(char* pThis)
{
    pThis[0x24] = 0;
    pThis[0x4E] = 0;
    pThis[0x4F] = 0;
    pThis[0x50] = 0;
    pThis[0x51] = 0;
    *(__vector4*)(pThis + 0x30) = *(const __vector4*)g_aVec_8306F480;
    *(int*)(pThis + 0x40) = 0;
    *(float*)(pThis + 0x44) = g_fTbl_82BAE734[4];
    *(int*)(pThis + 0x48) = 0;
    g_uUnknown82E508A4 = g_uUnknown82E508A4 * 0x41C64E6D + 0x3039;
    g_nUnknown82E508A8 = 0;
    *(unsigned short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(unsigned short*)(pThis + 0x4C) = (unsigned char)(g_uUnknown82E508A4 >> 16);
}

// retail 82307B70 (PROVISIONAL name; action-state virtual): copies the state and owner input into the output record.
void AI_cBaseActionIF_FillRecord_82307B70(char* pThis, char* pOut)
{
    pOut[8] = pThis[0x24];
    pThis[0x24] = 0;
    pOut[0xA] = *(char*)(*(char**)(pThis + 0x10) + 0x125);
    pOut[0xB] = *(char*)(*(char**)(pThis + 0x10) + 0x124);
    *(int*)(pOut + 0xC) = *(short*)(*(char**)(pThis + 0x10) + 0x126);
    *(unsigned short*)(pOut + 0x14) = *(unsigned short*)(*(char**)(pThis + 0x10) + 0x12C);
    pOut[0x39] = pThis[0x51];
}

// retail 82309FE8 (PROVISIONAL name; action-state virtual): requests 6 when the latched state's body +0x534 exceeds
// 82071E28, then runs the current handler at +8.
void AI_cBaseActionIF_CheckRequest6_82309FE8(char* pThis)
{
    if (((*(unsigned int*)(pThis + 0x20) >> 30) & 1) && !pThis[0x30]
        && *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x534) > g_f82071E28)
        *(unsigned short*)(pThis + 0x1A) = 6;
    ((void (*)(char*))*(void**)(pThis + 8))(pThis);
}

extern int g_n8307107C;                          // retail 8307107C (game time)
extern float g_f82070DD0;                        // retail 82070DD0
extern char Glob_82E52A89[];                     // retail 82E52A89 (state hash)
extern void AI_cBaseActionIF_UpdateReaction_823092C8(void* pThis);           // retail 823092C8 (update handler)
extern void AI_cBaseActionIF_SelectReaction_82309018(char* pThis);           // retail 82309018

// retail 82308DE8 (PROVISIONAL name; reaction-state helper): when body +0x234D bit 7 is clear, sets +0x2C and picks a
// random deadline 500..1999 ticks ahead at +0x24.
void AI_cBaseActionIF_ScheduleReaction_82308DE8(char* pThis)
{
    if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x234D) & 0x80)
        return;
    pThis[0x2C] = 1;
    g_uUnknown82E508A4 = g_uUnknown82E508A4 * 0x41C64E6D + 0x3039;
    g_nUnknown82E508A8 = 0;
    *(int*)(pThis + 0x24) = (*(unsigned short*)&g_uUnknown82E508A4 & 0x7FFF) % 1500 + g_n8307107C + 500;
}

// retail 82308EF0 (PROVISIONAL name; reaction-state helper): releases the body's hold, then switches to the 82E52A89
// state (handler 823092C8) and stamps the owner's state code.
bool AI_cBaseActionIF_EnterReaction_82308EF0(char* pThis)
{
    if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    else
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* p = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody) + 0xC0;
        *(float*)(p + 0x970) = g_f82070DD0;
        *(unsigned char*)(p + 0x98C) |= 0x40;
    }
    if (*(char**)(pThis + 4) != Glob_82E52A89)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A89;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateReaction_823092C8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned char nCode = 1;
        unsigned char nB = *(unsigned char*)(*(char**)(pOwner + 0x104) + 0x234D);
        *(unsigned short*)(pOwner + 0x114) = *(unsigned short*)(pThis + 0x18);
        if (!(nB & 0x80))
            nCode = 2;
        *(unsigned char*)(pOwner + 0x49E) = nCode;
        *(int*)(*(char**)(pThis + 0x10) + 0x1B4) = -1;
    }
    return true;
}

// retail 82308B48 (PROVISIONAL name; action-state virtual): on event type 1 or 4 (when slot 0x54 allows, or the event
// is forced), enters the follow-up state or reaction.
void AI_cBaseActionIF_HandleHitEvent_82308B48(char* pThis, char* pEvent)
{
    int nType = *(int*)(pEvent + 0xC);
    if (nType != 1)
    {
        if (nType != 4)
            return;
        if (((unsigned char (*)(char*, int))VSLOT(pThis, 0x54))(pThis, 1) || pEvent[0x10])
        {
            AI_cBaseActionIF_EnterReaction_82308EF0(pThis);
            char* pOwner = *(char**)(pThis + 0x10);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            *(unsigned char*)(pOwner + 0x49E) = 1;
            *(unsigned short*)(pOwner + 0x114) = nId;
            AI_cBaseActionIF_ScheduleReaction_82308DE8(pThis);
            *(unsigned char*)(pEvent + 0xA) = 0;
            *(int*)(pEvent + 0xC) = 0;
        }
        return;
    }
    if (!((unsigned char (*)(char*, int))VSLOT(pThis, 0x54))(pThis, 1) && !pEvent[0x10])
        return;
    char* pOwner = *(char**)(pThis + 0x10);
    bool bArmed = (*(unsigned char*)(pOwner + 0x493) & 0x20) || (*(unsigned char*)(pOwner + 0x492) & 0x20);
    bool bAllowed = bArmed && !(*(unsigned char*)(pOwner + 0x493) & 0x80);
    if (bAllowed)
    {
        if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
            cActionManager_ReleaseHandlersA_822DB7E8(pOwner);
        AI_cBaseActionIF_SelectReaction_82309018(pThis);
    }
    else
        AI_cBaseActionIF_EnterReaction_82308EF0(pThis);
    *(unsigned char*)(pEvent + 0xA) = 0;
    *(int*)(pEvent + 0xC) = 0;
}

// retail 8230C018 (PROVISIONAL name; action-state virtual): while the owner has a +0x470 target and +0x49B bit 6, sends a
// type-82089DF0 message carrying +0x24 (true when it was consumed); otherwise defers to slot 0x6C.
bool AI_cBaseActionIF_SendTargetMsg_8230C018(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x470) != 0 && (*(unsigned char*)(pOwner + 0x49B) & 0x40))
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DF0;
        msg.m_n04 = 0;
        *(float*)&msg.m_n0C = 0.0f;
        msg.m_b10 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 8;
        msg.m_b09 = 2;
        msg.m_bStatus = 1;
        bool bFlag = !(*(unsigned char*)(pOwner + 0x49C) & 1) || (*(unsigned char*)(pOwner + 0x494) & 1);
        msg.m_b10 = pThis[0x24];
        msg.m_b0B = (msg.m_b0B & ~0x40) | (bFlag ? 0x40 : 0);
        cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
        return msg.m_bStatus == 0;
    }
    return ((bool (*)(char*))VSLOT(pThis, 0x6C))(pThis);
}

// retail 823092C8 (PROVISIONAL name; reaction-state update handler): hands over to 82309018 once the owner can act again; otherwise, when
// the +0x24 deadline has passed, picks one of the three reaction codes 15..17.
void AI_cBaseActionIF_UpdateReaction_823092C8(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    bool bArmed = (*(unsigned char*)(pOwner + 0x493) & 0x20) || (*(unsigned char*)(pOwner + 0x492) & 0x20);
    bool bAllowed = bArmed && !(*(unsigned char*)(pOwner + 0x493) & 0x80);
    if (!bAllowed && !(*(unsigned char*)(pOwner + 0x494) & 0x80) && !(*(unsigned char*)(pOwner + 0x493) & 2))
    {
        if (pThis[0x2C] && !(*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x1551) & 0x40)
            && (unsigned)g_n8307107C > *(unsigned*)(pThis + 0x24))
        {
            g_uUnknown82E508A4 = g_uUnknown82E508A4 * 0x41C64E6D + 0x3039;
            g_nUnknown82E508A8 = 0;
            unsigned nRnd = *(unsigned short*)&g_uUnknown82E508A4 & 0x7FFF;
            char* p = *(char**)(pThis + 0x10);
            *(unsigned short*)(p + 0x114) = *(unsigned short*)(pThis + 0x18);
            *(unsigned char*)(p + 0x49E) = (unsigned char)(nRnd % 3 + 15);
            pThis[0x2C] = 0;
        }
        return;
    }
    AI_cBaseActionIF_SelectReaction_82309018(pThis);
}

extern char Glob_82E52A80[];                     // retail 82E52A80..A88 (state hashes)
extern char Glob_82E52A83[];
extern char Glob_82E52A84[];
extern char Glob_82E52A85[];
extern char Glob_82E52A86[];
extern char Glob_82E52A87[];
extern char Glob_82E52A88[];

// retail 823065C0 (PROVISIONAL name; action-state virtual): counts the +0x44 delay down in the 82E52A83/84 states and
// requests 7/8 when it expires, then runs the current handler.
void AI_cBaseActionIF_TickTransition_823065C0(char* pThis, float fDt)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    if ((*(float*)(pBody + 0x534) < *(float*)(*(char**)(pBody + 0x4D0) + 0x23C) && (*(unsigned char*)(pBody + 0x53C) & 0x40))
        || *(unsigned char*)(*(char**)(pOwner + 0x104) + 0x370))
    {
        bool bIsA83 = *(char**)(pThis + 4) == Glob_82E52A83;
        if (bIsA83 || *(char**)(pThis + 4) == Glob_82E52A84)
        {
            if (*(float*)(pThis + 0x44) > g_fTbl_82BAE734[4])
                *(float*)(pThis + 0x44) -= fDt;
            else if (bIsA83)
                *(unsigned short*)(pThis + 0x1A) = 7;
            else if (*(char**)(pThis + 4) == Glob_82E52A84)
                *(unsigned short*)(pThis + 0x1A) = 8;
        }
        if (*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x370))
            pThis[0x51] = 1;
    }
    if (*(unsigned char*)(*(char**)(*(char**)(pOwner + 0x104) + 0x4D4) + 0x378) & 8)
        *(int*)(pOwner + 0x10C) = g_n8307107C + 2;
    ((void (*)(char*))*(void**)(pThis + 8))(pThis);
}

// retail 82306450 (PROVISIONAL name; action-state virtual): builds the output flags for the current state.
void AI_cBaseActionIF_SetStateOutFlags_82306450(char* pThis, unsigned char* pOut)
{
    char* pState = *(char**)(pThis + 4);
    if (pState == Glob_82E52A85 || pState == Glob_82E52A86 || pState == Glob_82E52A87 || pState == Glob_82E52A88)
    {
        pOut[6] |= 1;
        unsigned char nB = *(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370);
        pOut[0xA] = (pOut[0xA] & ~0x08) | ((nB << 3) & 0x08);
    }
    else
    {
        pOut[6] |= 6;
        pOut[0xA] &= 0xF7;
        pOut[8] &= 0xF7;
    }
    pState = *(char**)(pThis + 4);
    if (pState == Glob_82E52A83 || pState == Glob_82E52A84 || pState == Glob_82E52A80)
        pOut[8] |= 0x80;
    pOut[4] |= 1;
    pOut[0xA] &= 0xE8;
    pOut[9] &= 0xEE;
    pOut[0xC] &= 0xBE;
    pOut[8] &= 0xBB;
    pOut[0xB] &= 0x9F;
}

extern float g_f820722D0;                        // retail 820722D0

// retail 82306960 (PROVISIONAL name; action-state virtual): turns animation events 0x6B..0x71 into state requests.
void AI_cBaseActionIF_HandleAnimEvent_82306960(char* pThis, int* pMsgType, int nCode, short nValue)
{
    if (*pMsgType != 1)
        return;
    unsigned short nRequest;
    switch (nCode)
    {
    case 0x6B:
    case 0x6D:
        if (nValue != -1)
            return;
        nRequest = 4;
        break;
    case 0x6C:
        if (nValue != -1)
            return;
        nRequest = 5;
        break;
    case 0x70:
        if (nValue != -1)
            return;
        nRequest = *(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370) ? 0xD : 0xA;
        break;
    case 0x6E:
    case 0x6F:
    case 0x71:
        if (nValue == 2)
        {
            pThis[0x4E] = 1;
            *pMsgType = 0;
            return;
        }
        if (nValue != -1)
            return;
        nRequest = *(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370) ? 0xD : 0xC;
        break;
    default:
        return;
    }
    *(unsigned short*)(pThis + 0x1A) = nRequest;
    ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    *pMsgType = 0;
}

// retail 82308CA8 (PROVISIONAL name; action-state virtual): handles the reaction animation events.
void AI_cBaseActionIF_HandleReactionAnimEvent_82308CA8(char* pThis, int* pMsgType, int nCode, short nValue)
{
    if (*pMsgType != 1)
        return;
    switch (nCode)
    {
    case 2:
    case 15:
    case 16:
    case 17:
        if (nValue == -1)
        {
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(unsigned char*)(pOwner + 0x49E) = 1;
            *(unsigned short*)(pOwner + 0x114) = nId;
            AI_cBaseActionIF_ScheduleReaction_82308DE8(pThis);
        }
        return;
    case 10:
        if (nValue != -2)
            return;
        if (fabsf(*(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x1048)) > g_f820722D0)
        {
            *pMsgType = 0;
            return;
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        if (nValue != -1)
            return;
        break;
    default:
        return;
    }
    *(unsigned short*)(pThis + 0x1A) = 1;
    ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    *pMsgType = 0;
}

extern float cCharacter_GetOffset_822A25E8(char* p);
extern float g_f820EDB08;                        // retail 820EDB08
extern char Glob_82E52A8A[];                     // retail 82E52A8A..A91 (reaction state hashes)
extern char Glob_82E52A8B[];
extern char Glob_82E52A8C[];
extern char Glob_82E52A8D[];
extern char Glob_82E52A8E[];
extern char Glob_82E52A8F[];
extern char Glob_82E52A90[];
extern char Glob_82E52A91[];
extern void AI_cBaseActionIF_UpdateReaction3_823093E8(void* pThis);           // reaction update handlers, declared only
extern void AI_cBaseActionIF_UpdateReaction8_82309478(void* pThis);
extern void AI_cBaseActionIF_UpdateReaction9_82309598(void* pThis);
extern void AI_cBaseActionIF_UpdateAirReaction_82309748(void* pThis);
extern void AI_cBaseActionIF_UpdateReaction6_82309858(void* pThis);
extern void AI_cBaseActionIF_UpdateReaction4_82309978(void* pThis);
extern void AI_cBaseActionIF_UpdateReaction7_82309AD0(void* pThis);
extern void AI_cBaseActionIF_UpdateReaction5_82309C48(void* pThis);

// retail 823096B8 (PROVISIONAL name; reaction-state helper): stamps state code 10 and records whether the body can roll
// (+0x2D) and which of two height classes it is in (+0x28).
void AI_cBaseActionIF_PrepareAirReaction_823096B8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned short nId = *(unsigned short*)(pThis + 0x18);
    *(unsigned char*)(pOwner + 0x49E) = 10;
    *(unsigned short*)(pOwner + 0x114) = nId;
    pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    pThis[0x2D] = !(*(unsigned char*)(pBody + 0x232C) & 4) && *(unsigned char*)(pBody + 0x107D);
    *(int*)(pThis + 0x28) = cCharacter_GetOffset_822A25E8(*(char**)(pOwner + 0x104)) < g_fTbl_82BAE734[4] ? 1 : 2;
}

// Switches to reaction state pHash (unless already in it), stamping the owner's state code.
#define AI_REACTION_STATE(pHash, pUpdate, nCode)                                  \
    if (*(char**)(pThis + 4) != pHash)                                            \
    {                                                                             \
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);                         \
        *(char**)(pThis + 4) = pHash;                                             \
        *(void**)(pThis + 8) = (void*)pUpdate;                                    \
        *(void**)(pThis + 0xC) = (void*)sub_82299000;                             \
        char* p = *(char**)(pThis + 0x10);                                        \
        *(unsigned short*)(p + 0x114) = *(unsigned short*)(pThis + 0x18);         \
        *(unsigned char*)(p + 0x49E) = nCode;                                     \
    }

// retail 82309018 (PROVISIONAL name; reaction-state selector): enters the reaction state matching the fall speed or the
// hit side at owner+0x1B4, then clears that side.
void AI_cBaseActionIF_SelectReaction_82309018(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (fabsf(*(float*)(*(char**)(pOwner + 0x104) + 0x1048)) > g_f820EDB08)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A91)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A91;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateAirReaction_82309748;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cBaseActionIF_PrepareAirReaction_823096B8(pThis);
        }
    }
    else
    {
        int nSide = *(int*)(pOwner + 0x1B4);
        if (nSide == 5)
        {
            AI_REACTION_STATE(Glob_82E52A8F, AI_cBaseActionIF_UpdateReaction8_82309478, 8)
        }
        else if (nSide == 4)
        {
            AI_REACTION_STATE(Glob_82E52A90, AI_cBaseActionIF_UpdateReaction9_82309598, 9)
        }
        else if (nSide == 0)
        {
            AI_REACTION_STATE(Glob_82E52A8D, AI_cBaseActionIF_UpdateReaction6_82309858, 6)
        }
        else if (nSide == 1)
        {
            AI_REACTION_STATE(Glob_82E52A8B, AI_cBaseActionIF_UpdateReaction4_82309978, 4)
        }
        else if (nSide == 2)
        {
            AI_REACTION_STATE(Glob_82E52A8C, AI_cBaseActionIF_UpdateReaction5_82309C48, 5)
        }
        else if (nSide == 3)
        {
            AI_REACTION_STATE(Glob_82E52A8E, AI_cBaseActionIF_UpdateReaction7_82309AD0, 7)
        }
        else
        {
            AI_REACTION_STATE(Glob_82E52A8A, AI_cBaseActionIF_UpdateReaction3_823093E8, 3)
        }
    }
    *(int*)(*(char**)(pThis + 0x10) + 0x1B4) = -1;
}
#undef AI_REACTION_STATE

extern bool AI_cBaseActionIF_CanContinueReaction_82308E98(char* pThis);           // retail 82308E98, declared only
extern float g_f8207047C;                        // retail 8207047C

// Attack input held (owner +0x492/493 bit 5) and not blocked (+0x493 bit 7): inlined in the reaction handlers.
static inline bool cBaseActionIF_CanAct(const char* pOwner)
{
    bool bArmed = (*(const unsigned char*)(pOwner + 0x493) & 0x20) || (*(const unsigned char*)(pOwner + 0x492) & 0x20);
    return bArmed && !(*(const unsigned char*)(pOwner + 0x493) & 0x80);
}

static inline bool cBaseActionIF_IsFallingFast(const char* pOwner)
{
    return fabsf(*(const float*)(*(char* const*)(pOwner + 0x104) + 0x1048)) > g_f820EDB08;
}

static inline void cBaseActionIF_EnterAirReaction(char* pThis)
{
    if (*(char**)(pThis + 4) != Glob_82E52A91)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A91;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_UpdateAirReaction_82309748;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        AI_cBaseActionIF_PrepareAirReaction_823096B8(pThis);
    }
}

// retail 823093E8 (PROVISIONAL name; reaction update handler): requests 1 once the owner is idle, else re-selects.
void AI_cBaseActionIF_UpdateReaction3_823093E8(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    if (!cBaseActionIF_CanAct(pOwner) && !(*(unsigned char*)(pOwner + 0x494) & 0x80)
        && !(*(unsigned char*)(pOwner + 0x493) & 2))
        *(unsigned short*)(pThis + 0x1A) = 1;
    else
        AI_cBaseActionIF_SelectReaction_82309018(pThis);
}

// retail 82309478 (PROVISIONAL name; reaction update handler, side 5).
void AI_cBaseActionIF_UpdateReaction8_82309478(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    if (cBaseActionIF_CanAct(pOwner) && (*(unsigned char*)(pOwner + 0x494) & 2))
    {
        if (cBaseActionIF_IsFallingFast(pOwner))
            cBaseActionIF_EnterAirReaction(pThis);
    }
    else
        *(unsigned short*)(pThis + 0x1A) = 1;
}

// retail 82309598 (PROVISIONAL name; reaction update handler, side 4).
void AI_cBaseActionIF_UpdateReaction9_82309598(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    if (cBaseActionIF_CanAct(pOwner) && (*(unsigned char*)(pOwner + 0x492) & 2))
    {
        if (cBaseActionIF_IsFallingFast(pOwner))
            cBaseActionIF_EnterAirReaction(pThis);
    }
    else
        *(unsigned short*)(pThis + 0x1A) = 1;
}

// retail 82309748 (PROVISIONAL name; air reaction update handler): on landing, releases the body and picks the next state.
void AI_cBaseActionIF_UpdateAirReaction_82309748(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    char* pBody = *(char**)(pOwner + 0x104);
    bool bCanRoll = !(*(unsigned char*)(pBody + 0x232C) & 4) && *(unsigned char*)(pBody + 0x107D);
    pThis[0x2D] = !bCanRoll;
    pBody = *(char**)(pOwner + 0x104);
    if (fabsf(*(float*)(pBody + 0x1048)) > g_f820722D0)
        return;
    if (AI_cBaseActionIF_CanContinueReaction_82308E98(pThis))
    {
        char* p = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody) + 0xC0;
        *(float*)(p + 0x970) = g_f8207047C;
        *(unsigned char*)(p + 0x98C) |= 0x40;
        if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        AI_cBaseActionIF_SelectReaction_82309018(pThis);
    }
    else
        AI_cBaseActionIF_EnterReaction_82308EF0(pThis);
}

// retail 82309858 (PROVISIONAL name; reaction update handler, side 0).
void AI_cBaseActionIF_UpdateReaction6_82309858(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char nB = *(unsigned char*)(pOwner + 0x494);
    if (!(nB & 0x80))
    {
        if (*(unsigned char*)(pOwner + 0x493) & 4)
            *(unsigned short*)(pThis + 0x1A) = 4;
        else if (nB & 0x40)
            *(unsigned short*)(pThis + 0x1A) = 6;
        else
            *(unsigned short*)(pThis + 0x1A) = 1;
    }
    else if (cBaseActionIF_IsFallingFast(pOwner))
        cBaseActionIF_EnterAirReaction(pThis);
    else if (*(int*)(pOwner + 0x1B4) == 0)
    {
        *(int*)(pOwner + 0x1B4) = -1;
        pThis[0x2E] = 1;
    }
}

// retail 82309978 (PROVISIONAL name; reaction update handler, side 1).
void AI_cBaseActionIF_UpdateReaction4_82309978(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    if (cBaseActionIF_CanAct(pOwner) && (*(unsigned char*)(pOwner + 0x493) & 4))
    {
        if (cBaseActionIF_IsFallingFast(pOwner))
            cBaseActionIF_EnterAirReaction(pThis);
        else if (*(int*)(pOwner + 0x1B4) == 1)
        {
            *(int*)(pOwner + 0x1B4) = -1;
            pThis[0x2E] = 1;
        }
    }
    else
        *(unsigned short*)(pThis + 0x1A) = (*(unsigned char*)(pOwner + 0x494) & 0x40) ? 6 : 5;
}

// retail 82309AD0 (PROVISIONAL name; reaction update handler, side 3).
void AI_cBaseActionIF_UpdateReaction7_82309AD0(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    if (cBaseActionIF_CanAct(pOwner) && (*(unsigned char*)(pOwner + 0x494) & 0x40))
    {
        if (cBaseActionIF_IsFallingFast(pOwner))
            cBaseActionIF_EnterAirReaction(pThis);
        else if (*(int*)(pOwner + 0x1B4) == 3)
        {
            *(int*)(pOwner + 0x1B4) = -1;
            pThis[0x2E] = 1;
        }
    }
    else if (*(unsigned char*)(pOwner + 0x494) & 0x80)
        *(unsigned short*)(pThis + 0x1A) = 3;
    else if (*(unsigned char*)(pOwner + 0x493) & 4)
        *(unsigned short*)(pThis + 0x1A) = 4;
    else
        *(unsigned short*)(pThis + 0x1A) = 1;
}

// retail 82309C48 (PROVISIONAL name; reaction update handler, side 2).
void AI_cBaseActionIF_UpdateReaction5_82309C48(void* pContext)
{
    char* pThis = (char*)pContext;
    char* pOwner = *(char**)(pThis + 0x10);
    if (!(*(unsigned char*)(pOwner + 0x493) & 2))
        *(unsigned short*)(pThis + 0x1A) = 3;
    else if (cBaseActionIF_IsFallingFast(pOwner))
        cBaseActionIF_EnterAirReaction(pThis);
    else if (*(int*)(pOwner + 0x1B4) == 2)
    {
        *(int*)(pOwner + 0x1B4) = -1;
        pThis[0x2E] = 1;
    }
}

// retail 82308E98 (PROVISIONAL name; reaction-state helper): the owner holds attack and is not blocked.
bool AI_cBaseActionIF_CanContinueReaction_82308E98(char* pThis)
{
    return cBaseActionIF_CanAct(*(char**)(pThis + 0x10));
}

extern char Glob_82E52A6A[];                     // retail 82E52A6A..A6F, A75..A78 (state hashes)
extern char Glob_82E52A6B[];
extern char Glob_82E52A6C[];
extern char Glob_82E52A6D[];
extern char Glob_82E52A6E[];
extern char Glob_82E52A6F[];
extern char Glob_82E52A75[];
extern char Glob_82E52A76[];
extern char Glob_82E52A77[];
extern char Glob_82E52A78[];

// retail 82302200 (PROVISIONAL name; action-state virtual): builds the output flags for the climb/hang states.
void AI_cBaseActionIF_SetClimbOutFlags_82302200(char* pThis, unsigned char* pOut)
{
    unsigned char nB9 = pOut[9] & 0xDD;
    pOut[9] = nB9;
    char* pState = *(char**)(pThis + 4);
    if (pState == Glob_82E52A6C || pState == Glob_82E52A6D)
    {
        if (!pThis[0x17F])
            pOut[9] = nB9 & 0xFB;
    }
    else if (pState == Glob_82E52A6A || pState == Glob_82E52A6B)
    {
        if (!pThis[0x180] && pThis[0x181])
            pOut[9] = nB9 & 0xFB;
        else
        {
            pOut[9] = nB9 & 0xFB;
            pOut[0xA] &= 0x7F;
            pOut[8] &= 0xBF;
        }
    }
    else if (pState == Glob_82E52A6E || pState == Glob_82E52A6F)
    {
        pOut[9] = nB9 & 0xFB;
        if (!pThis[0x17F])
        {
            pOut[0xA] &= 0x7F;
            pOut[8] &= 0xBF;
        }
    }
    pOut[9] &= 0x3E;
    pOut[4] |= 1;
    pOut[2] |= 0x80;
    pOut[0xC] &= 0xBF;
    pOut[0xB] &= 0x57;
    pOut[0xA] &= 0xDF;
}

// retail 82302F30 (PROVISIONAL name; action-state virtual): builds the output flags for the change states.
void AI_cBaseActionIF_SetChangeOutFlags_82302F30(char* pThis, unsigned char* pOut)
{
    pOut[9] &= 0xEF;
    pOut[9] &= 0xFE;
    pOut[0xA] &= 0xF4;
    pOut[0xB] &= 0x7F;
    pOut[0xA] &= 0xFB;
    pOut[8] = (pOut[8] & ~0x08) | ((*(char**)(pThis + 4) != Glob_82E52A71) ? 0x08 : 0);
    char* pState = *(char**)(pThis + 4);
    if (pState == Glob_82E52A77 || pState == Glob_82E52A78)
        pOut[8] &= 0xBF;
    else if (pState == Glob_82E52A75 || pState == Glob_82E52A76)
    {
        pOut[0] |= 1;
        pOut[8] &= 0xBF;
    }
    unsigned char bChange = AI_cBaseActionIF_IsInChangeState_82303710(pThis);
    pOut[0xA] &= 0xDF;
    pOut[0xB] &= 0xDF;
    pOut[6] = (pOut[6] & ~0x10) | ((bChange << 4) & 0x10);
    pOut[4] |= 1;
    pOut[8] = (pOut[8] & 0x7F) | ((pOut[6] << 3) & 0x80);
    pOut[0xC] &= 0x87;
    if (pOut[6] & 0x10)
        pOut[0xB] &= 0xBF;
    pOut[6] |= 0x20;
}

extern sActionMsg Glob_82BAE87C;                 // retail 82BAE87C (shared handler message)
extern void cActionManager_OfferToHandlers_822DB978(char* pThis);
extern void sub_82301E88(char* pThis);           // retail 82301E88, declared only
void AI_cBaseActionIF_TrackFallHeight_82307340(char* pThis);           // retail 82307340, declared only

// retail 82307BC0 (PROVISIONAL name; action-state handler): stamps state code 0x6A and continues with 82307340.
void AI_cBaseActionIF_Enter6A_82307BC0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned short nId = *(unsigned short*)(pThis + 0x18);
    *(unsigned char*)(pOwner + 0x49E) = 0x6A;
    *(unsigned short*)(pOwner + 0x114) = nId;
    AI_cBaseActionIF_TrackFallHeight_82307340(pThis);
}

// retail 82307BD8 (PROVISIONAL name; action-state handler): requests 6 unless the body is grounded or holding.
void AI_cBaseActionIF_CheckFall6_82307BD8(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (*(unsigned char*)(pBody + 0x53C) & 0x40)
        return;
    if (*(unsigned char*)(pBody + 0x370))
        return;
    *(unsigned short*)(pThis + 0x1A) = 6;
}

// retail 82305CC0 (PROVISIONAL name; action-state handler): requests 2 once the body is grounded or holding.
void AI_cBaseActionIF_CheckLand2_82305CC0(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(unsigned char*)(pBody + 0x53C) & 0x40) || *(unsigned char*)(pBody + 0x370))
        *(unsigned short*)(pThis + 0x1A) = 2;
}

extern char Glob_82E52A7B[], Glob_82E52A7C[], Glob_82E52A7D[], Glob_82E52A7E[]; // state markers
extern void sub_822D9980(char* pOwner); // retail 822D9980, declared only
extern int Linear_82305C70(int nThis); // retail 82305C70 (LinearFuncs.cpp)
extern int Linear_82305CF0(int nThis); // retail 82305CF0 (LinearFuncs.cpp)
extern int Linear_82305D40(int nThis); // retail 82305D40 (LinearFuncs.cpp)

// retail 82305220 - PROVISIONAL name (vtable 8208C368 slot 7): enters the state for the pending request (+0x1A, 1..6),
// then runs and clears the one-shot callback at +0x1C.
void AI_cBaseActionIF_DispatchRequest_82305220(char* pThis)
{
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        sub_822D9730(*(char**)(pThis + 0x10));
        sub_822D9980(*(char**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52A79)
        {
            ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A79;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cBaseActionIF_SelectAnim_82305BB0(pThis);
        }
        break;
    case 2:
        if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        sub_822D9730(*(char**)(pThis + 0x10));
        sub_822D9980(*(char**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52A7C)
        {
            ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A7C;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            Linear_82305D40((int)pThis);
        }
        break;
    case 3:
        if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        sub_822D9730(*(char**)(pThis + 0x10));
        sub_822D9980(*(char**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52A7B)
        {
            ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A7B;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            Linear_82305CF0((int)pThis);
        }
        break;
    case 5:
        if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        sub_822D9730(*(char**)(pThis + 0x10));
        sub_822D9980(*(char**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52A7E)
        {
            ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A7E;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CheckFall6_82307BD8;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(char*)(*(char**)(pThis + 0x10) + 0x49E) = 0x73;
            *(unsigned short*)(*(char**)(pThis + 0x10) + 0x114) = *(unsigned short*)(pThis + 0x18);
            sub_82305920(pThis);
        }
        break;
    case 4:
        if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        sub_822D9730(*(char**)(pThis + 0x10));
        sub_822D9980(*(char**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52A7D)
        {
            ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A7D;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CheckFall6_82307BD8;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(char*)(*(char**)(pThis + 0x10) + 0x49E) = 0x72;
            *(unsigned short*)(*(char**)(pThis + 0x10) + 0x114) = *(unsigned short*)(pThis + 0x18);
            sub_82305920(pThis);
        }
        break;
    case 6:
        if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52A7A)
        {
            ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A7A;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CheckLand2_82305CC0;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            Linear_82305C70((int)pThis);
        }
        break;
    default:
        goto callback;
    }
    *(short*)(pThis + 0x1A) = 0;
callback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void (*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// retail 82307CF0 (PROVISIONAL name; action-state handler): requests the follow-up 0xC/0xD once it was queued at +0x4E.
void AI_cBaseActionIF_CheckQueued_82307CF0(char* pThis)
{
    if (!pThis[0x4E])
        return;
    char* pOwner = *(char**)(pThis + 0x10);
    if (!(*(unsigned char*)(pOwner + 0x121) & 2))
        return;
    *(unsigned short*)(pThis + 0x1A) = *(unsigned char*)(*(char**)(pOwner + 0x104) + 0x370) ? 0xD : 0xC;
}

// retail 82307D30 (PROVISIONAL name; action-state handler): stamps state code 0x70 and offers the shared message.
void AI_cBaseActionIF_Enter70_82307D30(char* pThis)
{
    unsigned short nId = *(unsigned short*)(pThis + 0x18);
    char* pOwner = *(char**)(pThis + 0x10);
    *(unsigned short*)(pOwner + 0x114) = nId;
    *(unsigned char*)(pOwner + 0x49E) = 0x70;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x20;
    char* p = *(char**)(pThis + 0x10);
    Glob_82BAE87C.m_b09 = 0;
    Glob_82BAE87C.m_b0B &= 0x1F;
    Glob_82BAE87C.m_n04 = 0;
    Glob_82BAE87C.m_bStatus = 0xC;
    cActionManager_OfferToHandlers_822DB978(p);
}

// retail 82302808 (PROVISIONAL name; action-state handler): runs 82301E88 while +0x180 is set and +0x38 is below 20.
void AI_cBaseActionIF_TickWhileHeld_82302808(char* pThis)
{
    if (pThis[0x180] && *(unsigned*)(pThis + 0x38) < 0x14)
        sub_82301E88(pThis);
}

// retail 82308768 (PROVISIONAL name; action-state handler): forwards (5, 0x13, 3) to the body's linked object (+0x141C).
void AI_cBaseActionIF_NotifyLinked_82308768(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPtr = *(char**)(pBody + 0x141C);
    if (pPtr && (pPtr - 0x20) != 0)
    {
        char* pTarget = (*(char**)(pBody + 0x141C) != 0) ? *(char**)(pBody + 0x141C) - 0x20 : 0;
        ((void (*)(char*, int, int, int))VSLOT(pTarget, 0x118))(pTarget, 5, 0x13, 3);
    }
}

// retail 82304550 (PROVISIONAL name; action-state helper): true when the hit record (+0x84 id, +0x80 kind) is a heavy one.
bool AI_cBaseActionIF_IsHeavyHit_82304550(char* pThis)
{
    int nId = *(signed char*)(pThis + 0x84);
    if (nId != -1 && nId != 5 && nId != 4)
        return false;
    int nKind = *(int*)(pThis + 0x80);
    return nKind == 2 || nKind == 3 || nKind == 7 || nKind == 8 || nKind == 0xB || nKind == 0xC;
}

void AI_cBaseActionIF_DampBodyVec_82301B10(char* pThis, int nDir, float fDt); // retail 82301B10
extern void AI_cBaseActionIF_SendRelease_82307048(char* pThis);           // retail 82307048, declared only
void AI_cBaseActionIF_FlipOwnerVec_82307100(char* pThis);           // retail 82307100, declared only

// Common ledge step: run the held-state tick, then move in direction nDir.
static inline void cBaseActionIF_LedgeStep(char* pThis, int nDir, float fDt)
{
    if (pThis[0x180] && *(unsigned*)(pThis + 0x38) < 0x14)
        sub_82301E88(pThis);
    AI_cBaseActionIF_DampBodyVec_82301B10(pThis, nDir, fDt);
}

// retail 82302588 (PROVISIONAL name; action-state handler, direction 1): requests 8 on input or a fast body.
void AI_cBaseActionIF_LedgeMove1_82302588(char* pThis, float fDt)
{
    cBaseActionIF_LedgeStep(pThis, 1, fDt);
    if (pThis[0x17F]
        && (AI_cBaseActionIF_HasInput_822DF3F0(pThis)
            || *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > g_f82071E28))
        *(unsigned short*)(pThis + 0x1A) = 8;
}

// retail 82302640 (PROVISIONAL name; action-state handler, direction 2).
void AI_cBaseActionIF_LedgeMove2_82302640(char* pThis, float fDt)
{
    cBaseActionIF_LedgeStep(pThis, 2, fDt);
    if (pThis[0x17F]
        && (AI_cBaseActionIF_HasInput_822DF3F0(pThis)
            || *(float*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x530) > g_f82071E28))
        *(unsigned short*)(pThis + 0x1A) = 8;
}

// retail 823026F8 (PROVISIONAL name; action-state handler, direction 3).
void AI_cBaseActionIF_LedgeMove3_823026F8(char* pThis, float fDt)
{
    cBaseActionIF_LedgeStep(pThis, 3, fDt);
    if (pThis[0x17F])
    {
        *(unsigned short*)(pThis + 0x1A) = 8;
        pThis[0x17D] = 0;
    }
    else
        pThis[0x17D] = 0;
}

// retail 82302780 (PROVISIONAL name; action-state handler, direction 4).
void AI_cBaseActionIF_LedgeMove4_82302780(char* pThis, float fDt)
{
    cBaseActionIF_LedgeStep(pThis, 4, fDt);
    if (pThis[0x17F])
    {
        *(unsigned short*)(pThis + 0x1A) = 8;
        pThis[0x17D] = 0;
    }
    else
        pThis[0x17D] = 0;
}

// Releases the owner's hold and switches to ledge state pHash with the fall check as handler.
static inline void cBaseActionIF_StartLedge(char* pThis, char* pHash, unsigned char nCode)
{
    if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    AI_cBaseActionIF_SendRelease_82307048(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(float*)(pThis + 0x44) = *(float*)(*(char**)(pBody + 0x4D0) + 0x238);
    if (*(char**)(pThis + 4) != pHash)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = pHash;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CheckFall6_82307BD8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        *(unsigned char*)(pOwner + 0x49E) = nCode;
        *(unsigned short*)(pOwner + 0x114) = nId;
        AI_cBaseActionIF_FlipOwnerVec_82307100(pThis);
    }
}

// retail 82306BB8 (PROVISIONAL name; action-state virtual): starts the 82E52A83 ledge state.
bool AI_cBaseActionIF_StartLedge68_82306BB8(char* pThis)
{
    cBaseActionIF_StartLedge(pThis, Glob_82E52A83, 0x68);
    return true;
}

// retail 82306C88 (PROVISIONAL name; action-state virtual): starts the 82E52A84 ledge state.
bool AI_cBaseActionIF_StartLedge69_82306C88(char* pThis)
{
    cBaseActionIF_StartLedge(pThis, Glob_82E52A84, 0x69);
    return true;
}

extern float g_f8207094C;                        // retail 8207094C (upper clamp)
extern float g_f820709BC;                        // retail 820709BC (lower clamp)
extern float g_f820ED634;                        // retail 820ED634

// Forwards (5, 0x13, 1) to the body's linked object (+0x141C) and stamps the owner's state code.
static inline void cBaseActionIF_EnterLinked(char* pThis, unsigned char nCode)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pPtr = *(char**)(pBody + 0x141C);
    if (pPtr && (pPtr - 0x20) != 0)
    {
        char* pTarget = (*(char**)(pBody + 0x141C) != 0) ? *(char**)(pBody + 0x141C) - 0x20 : 0;
        ((void (*)(char*, int, int, int))VSLOT(pTarget, 0x118))(pTarget, 5, 0x13, 1);
    }
    unsigned short nId = *(unsigned short*)(pThis + 0x18);
    char* pOwner = *(char**)(pThis + 0x10);
    *(unsigned short*)(pOwner + 0x114) = nId;
    *(unsigned char*)(pOwner + 0x49E) = nCode;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x20;
}

// retail 82307048 (PROVISIONAL name; action-state helper): tells the owner's target handlers to let go (type 82089DF0).
void AI_cBaseActionIF_SendRelease_82307048(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char nB = *(unsigned char*)(pOwner + 0x120);
    if (!(nB & 0x80) && !((nB & 0x40) && *(int*)(pOwner + 0x470) != 0))
        return;
    if (*(unsigned char*)(pOwner + 0x493) & 8)
        return;
    if (nB & 0x10)
        return;
    sActionMsg msg;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b10 = 0;
    *(float*)&msg.m_n0C = 0.0f;
    msg.m_b08 = 8;
    msg.m_b09 = 2;
    msg.m_bStatus = 1;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0xC0;
    cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
}

// retail 823085E0 (PROVISIONAL name; action-state handler): state code 0x71 on a linked object.
void AI_cBaseActionIF_Enter71_823085E0(char* pThis)
{
    cBaseActionIF_EnterLinked(pThis, 0x71);
}

// retail 82307C08 (PROVISIONAL name; action-state handler): state code 0x6E on a linked object; offers the shared message
// while the body is holding.
void AI_cBaseActionIF_Enter6E_82307C08(char* pThis)
{
    cBaseActionIF_EnterLinked(pThis, 0x6E);
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x370))
    {
        Glob_82BAE87C.m_b09 = 0;
        Glob_82BAE87C.m_b0B &= 0x1F;
        Glob_82BAE87C.m_n04 = 0;
        Glob_82BAE87C.m_bStatus = 0xC;
        cActionManager_OfferToHandlers_822DB978(*(char**)(pThis + 0x10));
    }
}

// retail 82305018 (PROVISIONAL name; action-state handler): stores the clamped launch speed from the +0x40 vector.
void AI_cBaseActionIF_EnterLaunch60_82305018(char* pThis)
{
    float fX = *(float*)(pThis + 0x40);
    float fZ = *(float*)(pThis + 0x48);
    float fY = g_fTbl_82BAE734[4];
    float fLo = g_f820709BC;
    float fHi = g_f8207094C;
    float fSpeed = (float)sqrt(fX * fX + fY * fY + fZ * fZ) * g_f820ED634;
    *(float*)(pThis + 0x70) = (fSpeed > fHi) ? fHi : ((fSpeed < fLo) ? fLo : fSpeed);
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned short nId = *(unsigned short*)(pThis + 0x18);
    pThis[0x86] = (*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x53C) >> 6) & 1;
    *(unsigned char*)(pOwner + 0x49E) = 0x60;
    *(unsigned short*)(pOwner + 0x114) = nId;
}

extern float g_f820EDB0C;                        // retail 820EDB0C
extern char Glob_82E52A82[];                     // retail 82E52A82 (state hash)

// retail 82304EF0 (PROVISIONAL name; action-state handler): as 82305018 with state code 0x5E.
void AI_cBaseActionIF_EnterLaunch5E_82304EF0(char* pThis)
{
    float fX = *(float*)(pThis + 0x40);
    float fZ = *(float*)(pThis + 0x48);
    float fY = g_fTbl_82BAE734[4];
    float fLo = g_f820709BC;
    float fHi = g_f8207094C;
    float fSpeed = (float)sqrt(fX * fX + fY * fY + fZ * fZ) * g_f820EDB0C;
    *(float*)(pThis + 0x70) = (fSpeed > fHi) ? fHi : ((fSpeed < fLo) ? fLo : fSpeed);
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned short nId = *(unsigned short*)(pThis + 0x18);
    pThis[0x86] = (*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x53C) >> 6) & 1;
    *(unsigned char*)(pOwner + 0x49E) = 0x5E;
    *(unsigned short*)(pOwner + 0x114) = nId;
}

// retail 82308680 (PROVISIONAL name; action-state handler): state code 0x6F on a linked object; offers the shared message
// while the body is holding.
void AI_cBaseActionIF_Enter6F_82308680(char* pThis)
{
    cBaseActionIF_EnterLinked(pThis, 0x6F);
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x370))
    {
        Glob_82BAE87C.m_b09 = 0;
        Glob_82BAE87C.m_b0B &= 0x1F;
        Glob_82BAE87C.m_n04 = 0;
        Glob_82BAE87C.m_bStatus = 0xC;
        cActionManager_OfferToHandlers_822DB978(*(char**)(pThis + 0x10));
    }
}

// retail 82306AA0 (PROVISIONAL name; action-state virtual): leaves the ledge into the 82E52A82 state (code 0x6C).
bool AI_cBaseActionIF_LeaveLedge_82306AA0(char* pThis)
{
    char* pState = *(char**)(pThis + 4);
    if (!(pState == Glob_82E52A86 && pThis[0x4E]) && (pState == Glob_82E52A84 || pState == Glob_82E52A82))
        return true;
    if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    AI_cBaseActionIF_SendRelease_82307048(pThis);
    if (*(char**)(pThis + 4) != Glob_82E52A82)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A82;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        *(unsigned char*)(pOwner + 0x49E) = 0x6C;
        *(unsigned short*)(pOwner + 0x114) = nId;
        AI_cBaseActionIF_FlipOwnerVec_82307100(pThis);
    }
    return true;
}

// retail 82307100 - PROVISIONAL name: once per this+0x4F, hands the negated owner vtbl+0x150 value to 822BAF90
void AI_cBaseActionIF_FlipOwnerVec_82307100(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x4F) != 0)
        return;
    char* pChar = *(char**)(pThis + 0x10);
    unsigned char nMode = *(unsigned char*)(pChar + 0x125);
    if (nMode == 1)
        {
            void* pOwner = *(void**)(pChar + 0x104);
            sBlob16_82305A98* p = ((sBlob16_82305A98* (*)(void*))(*(void***)pOwner)[0x150 / 4])(pOwner);
            float v[4];
            *(sBlob16_82305A98*)v = *p;
            float n[4];
            n[3] = g_f820722DC;
            n[0] = -v[0];
            n[1] = -v[1];
            n[2] = -v[2];
            sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), (sBlob16_82305A98*)n);
        }
    else if (nMode == 2)
        {
            void* pOwner = *(void**)(pChar + 0x104);
            sBlob16_82305A98* p = ((sBlob16_82305A98* (*)(void*))(*(void***)pOwner)[0x150 / 4])(pOwner);
            float v[4];
            *(sBlob16_82305A98*)v = *p;
            float n[4];
            n[3] = g_f820722DC;
            n[0] = -v[0];
            n[1] = -v[1];
            n[2] = -v[2];
            sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), (sBlob16_82305A98*)n);
        }
    *(unsigned char*)(pThis + 0x4F) = 1;
}

// retail 82307278 - PROVISIONAL name: undoes 82307100 by handing the unnegated value back
void AI_cBaseActionIF_RestoreOwnerVec_82307278(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x4F) == 0)
        return;
    char* pChar = *(char**)(pThis + 0x10);
    unsigned char nMode = *(unsigned char*)(pChar + 0x125);
    if (nMode == 1)
        {
            void* pOwner = *(void**)(pChar + 0x104);
            sBlob16_82305A98* p = ((sBlob16_82305A98* (*)(void*))(*(void***)pOwner)[0x150 / 4])(pOwner);
            sBlob16_82305A98 v = *p;
            sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), &v);
        }
    else if (nMode == 2)
        {
            void* pOwner = *(void**)(pChar + 0x104);
            sBlob16_82305A98* p = ((sBlob16_82305A98* (*)(void*))(*(void***)pOwner)[0x150 / 4])(pOwner);
            sBlob16_82305A98 v = *p;
            sub_822BAF90(*(void**)(*(char**)(pThis + 0x10) + 0x104), &v);
        }
    *(unsigned char*)(pThis + 0x4F) = 0;
}

// retail 823007B8 - PROVISIONAL name: switches to the 82E52A6F state (handler 82302808), state code 0x97
char AI_cBaseActionIF_EnterHeld_823007B8(char* pThis)
{
    if (*(char**)(pThis + 4) != Glob_82E52A6F)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A6F;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_TickWhileHeld_82302808;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pChar + 0x49E) = 0x97;
        *(unsigned short*)(pChar + 0x114) = nId;
    }
    return 1;
}

// retail 82300A08 - PROVISIONAL name: sends a kind-2 message, then releases the body's hold
char AI_cBaseActionIF_SendKind2Release_82300A08(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 2;
    msg.m_n0C = 1;
    msg.m_b10 = 0;
    msg.m_f14 = g_f820722DC;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* p = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody) + 0xC0;
    *(float*)(p + 0x970) = g_f82070DD0;
    *(unsigned char*)(p + 0x98C) |= 0x40;
    return msg.m_bStatus == 0;
}

// retail 82301B10 - PROVISIONAL name: scales the body's +0x750 vector (or 8306F480 when the +0x934 flags ask) by 1 - 0.01 * this+0x2C * fDt, clamped to 0..1
void AI_cBaseActionIF_DampBodyVec_82301B10(char* pThis, int nDir, float fDt)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pState = *(char**)(pBody + 0x934);
    float* pSrc = (pState && pState[0x524] && !pState[0x525]) ? (float*)g_aVec_8306F480 : (float*)(pBody + 0x750);
    float f = *(float*)(pThis + 0x2C) * fDt;
    float v[4];
    v[0] = pSrc[0];
    v[1] = pSrc[1];
    v[2] = pSrc[2];
    v[3] = 1.0f;
    float fScale = 1.0f - f * 0.01f;
    fScale = fScale >= 0.0f ? fScale : 0.0f;
    fScale = fScale - 1.0f >= 0.0f ? 1.0f : fScale;
    v[0] *= fScale;
    v[1] *= fScale;
    v[2] *= fScale;
    v[3] *= fScale;
    pState = *(char**)(pBody + 0x934);
    if (pState && pState[0x524] && !pState[0x525])
        return;
    *(sBlob16_82305A98*)(pBody + 0x750) = *(sBlob16_82305A98*)v;
}

// retail 82301D60 - PROVISIONAL name: loads this+0x30 / this+0x17E from the body's anim set for direction 1..5, resets the timers
void AI_cBaseActionIF_LoadDirection_82301D60(char* pThis, int nDir)
{
    char* pChar;
    switch (nDir)
    {
    case 1:
        pChar = *(char**)(pThis + 0x10);
        *(int*)(pThis + 0x30) = *(int*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x140);
        pThis[0x17E] = *(unsigned char*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x379) >> 7;
        break;
    case 2:
        pChar = *(char**)(pThis + 0x10);
        *(int*)(pThis + 0x30) = *(int*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x144);
        pThis[0x17E] = *(unsigned char*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x378) & 1;
        break;
    case 3:
        pChar = *(char**)(pThis + 0x10);
        *(int*)(pThis + 0x30) = *(int*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x148);
        pThis[0x17E] = (*(unsigned char*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x378) >> 1) & 1;
        break;
    case 4:
        pChar = *(char**)(pThis + 0x10);
        *(int*)(pThis + 0x30) = *(int*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x14C);
        pThis[0x17E] = (*(unsigned char*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x378) >> 2) & 1;
        break;
    case 5:
        pChar = *(char**)(pThis + 0x10);
        *(int*)(pThis + 0x30) = *(int*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x13C);
        pThis[0x17E] = (*(unsigned char*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x379) >> 6) & 1;
        break;
    }
    *(float*)(pThis + 0x2C) = g_f820722DC;
    *(float*)(pThis + 0x24) = 0.3f;
    *(float*)(pThis + 0x28) = 0.7f;
}

extern int g_n82D1AEE8;                                  // retail 82D1AEE8 (allocator pointer)
extern void sub_82956410(char* pMem, float fRadius);     // retail 82956410 (sphere shape constructor)
extern void sub_82301368(char* pThis, float* pFrom, float* pTo, float* pDir, char* pShape, float fRadius); // retail 82301368

// retail 82301E88 - PROVISIONAL name: sweeps a sphere (radius +0x24) from the body towards bone +0x30, extended by +0x28.
void AI_cBaseActionIF_SweepBone_82301E88(char* pThis)
{
    float vFrom[4];
    vFrom[0] = g_f820722DC;
    vFrom[1] = g_f820722DC;
    vFrom[2] = g_f820722DC;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void (*)(void*, float*))VSLOT(pBody, 0x154))(pBody, vFrom);

    int nBone = *(int*)(pThis + 0x30);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pSkel = ((char* (*)(void*))VSLOT(pBody, 0x448))(pBody);
    float vBone[4];
    if (*(unsigned char*)(*(char**)(pSkel + 0x10) + 0xBB) & 1)
    {
        const float* m = (const float*)(pSkel + 0x60);
        const float* v = (const float*)(*(char**)(pSkel + 0xC8) + nBone * 64 + 0x30);
        for (int i = 0; i < 4; ++i)
            vBone[i] = v[2] * m[8 + i] + (v[1] * m[4 + i] + (v[0] * m[i] + m[12 + i]));
    }
    else
    {
        char* pFrame = *(char**)(pSkel + 0x10);
        const float* v = (const float*)(((char* (*)(void*))VSLOT(pFrame, 0x150))(pFrame) + 0x30);
        for (int i = 0; i < 4; ++i)
            vBone[i] = v[i];
    }

    float fReach = *(float*)(pThis + 0x28);
    float fRadius = *(float*)(pThis + 0x24);
    float vDir[4];
    for (int i = 0; i < 4; ++i)
        vDir[i] = vBone[i] - vFrom[i];
    float fLenSq = vDir[0] * vDir[0] + vDir[1] * vDir[1] + vDir[2] * vDir[2];
    float fInv = fLenSq != 0.0f ? 1.0f / sqrtf(fLenSq) : 0.0f;
    float vTo[4];
    for (int i = 0; i < 4; ++i)
    {
        vDir[i] *= fInv;
        vTo[i] = vBone[i] + vDir[i] * fReach;
    }

    char* pShape = ((char* (*)(int, int, int))(*(void***)g_n82D1AEE8)[0x10 / 4])(g_n82D1AEE8, 0x10, 0x24);
    *(unsigned short*)(pShape + 4) = 0x10;
    sub_82956410(pShape, fRadius);
    sub_82301368(pThis, vFrom, vTo, vDir, pShape, fRadius);
    if (*(unsigned short*)(pShape + 4) != 0 && --*(short*)(pShape + 6) == 0)
        ((void (*)(void*, int))VSLOT(pShape, 0))(pShape, 1);
}

void AI_cBaseActionIF_FinishMove_82303D28(char* pThis, char* pEvent); // retail 82303D28

// retail 82302CF0 - PROVISIONAL name: handles the pending request (+0x1A, 1..5), then runs and clears the callback at +0x1C.
void AI_cBaseActionIF_DispatchRequest_82302CF0(char* pThis)
{
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if (((char (*)(void*, int))VSLOT(pThis, 0x54))(pThis, 0) & 0xFF)
        {
            AI_cBaseActionIF_FinishMove_82303D28(pThis, 0);
        }
        else
        {
            *(int*)(pThis + 0x2C) = 0;
            memcpy(pThis + 0x50, Glob_8306F480, 16);
            memcpy(pThis + 0x60, Glob_8306F480, 16);
            char* pOwner = *(char**)(pThis + 0x10);
            pThis[0x87] = 0;
            *(float*)(pThis + 0x74) = g_afUnknown82BAE734[4];
            pThis[0x88] = 0;
            *(float*)(pThis + 0x78) = g_f820722DC;
            pThis[0x89] = 0;
            pThis[0x8E] = 0;
            *(unsigned char*)(pThis + 0x84) = 0xFF;
            *(unsigned char*)(pOwner + 0x120) &= 0xFE;
        }
        break;
    case 2:
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (((char (*)(void*))VSLOT(pBody, 0xC4))(pBody) & 0xFF)
            AI_cBaseActionIF_SendKind12A_82304D60(pThis);
        else
            AI_cBaseActionIF_SendKind11_82304CE0(pThis, 0);
        break;
    }
    case 3:
    {
        sActionMsg msg;
        msg.m_pType = Glob_82089DA8;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 2;
        msg.m_bStatus = 1;
        msg.m_n0C = 1;
        msg.m_b10 = 0;
        msg.m_f14 = g_f820722DC;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
        msg.m_pType = Glob_8208B0FC;
        break;
    }
    case 4:
    {
        sActionMsg msg;
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 10;
        msg.m_bStatus = 7;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 4);
        msg.m_pType = Glob_8208B0FC;
        break;
    }
    case 5:
    {
        sActionMsg msg;
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 7;
        msg.m_bStatus = 4;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
        msg.m_pType = Glob_8208B0FC;
        break;
    }
    default:
        goto callback;
    }
    *(short*)(pThis + 0x1A) = 0;
callback:
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void (*)())*(void**)(pThis + 0x1C))();
        *(void**)(pThis + 0x1C) = 0;
    }
}

// Sync checksum accumulator embedded at +0x40 of the character's +0x104 object (PROVISIONAL).
struct sActionChecksum
{
    char m_Unknown00[0x38];
    double m_fSum;            // +0x38
    char m_Unknown40[0x4A - 0x40];
    unsigned short m_nCount;  // +0x4A
    void Add(double f) { m_fSum += f; ++m_nCount; }
};
#define ACTION_CHECKSUM(pThis) ((sActionChecksum*)(*(char**)(*(char**)((pThis) + 0x10) + 0x104) + 0x40))

extern void cCwTransCharacterWrapper_Slot27_822DEFD0(char* pThis); // retail 822DEFD0 (identical-body fold of the base slot)

// retail 82305D98 - PROVISIONAL name (vtable 8208C368 slot 27): adds this state's fields to the sync checksum.
void AI_cBaseActionIF_AddToChecksum_82305D98(char* pThis)
{
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
    ACTION_CHECKSUM(pThis)->Add(*(float*)(pThis + 0x30));
    ACTION_CHECKSUM(pThis)->Add(*(float*)(pThis + 0x34));
    ACTION_CHECKSUM(pThis)->Add(*(float*)(pThis + 0x38));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned int*)(pThis + 0x40));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x4F));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x4E));
    ACTION_CHECKSUM(pThis)->Add(*(float*)(pThis + 0x44));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x50));
    ACTION_CHECKSUM(pThis)->Add(*(int*)(pThis + 0x48));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x51));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned short*)(pThis + 0x4C));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x24));
}




extern void sub_82300470(char* pThis);   // retail 82300470, declared only

// retail 823006E8 - PROVISIONAL name: loads direction 5 and switches to the 82E52A6E state (code 0x96); from 82E52A6F goes to 823007B8
char AI_cBaseActionIF_EnterDirection5_823006E8(char* pThis)
{
    if (*(char**)(pThis + 4) != Glob_82E52A6F)
    {
        sub_82300470(pThis);
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        AI_cBaseActionIF_LoadDirection_82301D60(pThis, 5);
        if (*(char**)(pThis + 4) != Glob_82E52A6E)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            char* pChar = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A6E;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(int*)(pThis + 0x34) = 0;
            *(unsigned char*)(pChar + 0x49E) = 0x96;
            *(unsigned short*)(pChar + 0x114) = nId;
        }
        return 1;
    }
    return AI_cBaseActionIF_EnterHeld_823007B8(pThis);
}

// retail 82303798 - PROVISIONAL name: clamps this+0x74 to the anim set's range, turns this+0x60 * it / (body vtbl+0x16C) into this+0x40
// and, when this+0x85 is clear and the +0x934 flags allow, adds it to the body's +0x750 vector
void AI_cBaseActionIF_ApplyImpulse_82303798(char* pThis)
{
    float* pVal = (float*)(pThis + 0x74);
    char* pChar = *(char**)(pThis + 0x10);
    char* pAnim = *(char**)(*(char**)(pChar + 0x104) + 0x4D0);
    float* pHi = (float*)(pAnim + 0x224);
    float* pLo = (float*)(pAnim + 0x220);
    float f = *pVal;
    float* pSel = f > *pHi ? pHi : (f < *pLo ? pLo : pVal);
    float fVal = *pSel;
    *pVal = fVal;
    char* pBody = *(char**)(pChar + 0x104);
    float* pDir = (float*)(pThis + 0x60);
    float v[4];
    v[0] = pDir[0] * fVal;
    v[1] = pDir[1] * fVal;
    v[2] = pDir[2] * fVal;
    v[3] = pDir[3] * fVal;
    float fScale = 1.0f / ((float (*)(char*))VSLOT(pBody, 0x16C))(pBody);
    v[0] *= fScale;
    v[1] *= fScale;
    v[2] *= fScale;
    v[3] *= fScale;
    if (pThis[0x85] == 0)
    {
        char* pBody2 = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pState = *(char**)(pBody2 + 0x934);
        if (!(pState && pState[0x524] && !pState[0x525]))
        {
            float* pOut = (float*)(pBody2 + 0x750);
            pOut[0] += v[0];
            pOut[1] += v[1];
            pOut[2] += v[2];
            pOut[3] += v[3];
        }
    }
    *(sBlob16_82305A98*)(pThis + 0x40) = *(sBlob16_82305A98*)v;
}

extern char sub_82307768(char* pThis, void* pVec, float fRange, void* pOut); // retail 82307768, declared only
extern void sub_82306D58(char* pThis);                                       // retail 82306D58, declared only
extern void sub_82307D88(char* pThis);                                       // retail 82307D88, declared only
extern void sub_822D92D0(char* pOwner);                                      // retail 822D92D0, declared only
extern char sub_823075C8(char* pThis, float* pVec, float fA, float fB);      // retail 823075C8, defined below

// retail 82306E30 - PROVISIONAL name: probes 10.0 ahead of the body; on a miss runs 82306D58, else releases and enters the 82E52A87 state
char AI_cBaseActionIF_ProbeLedge_82306E30(char* pThis)
{
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x20;
    char buf[16];
    void* pVec = ((void* (*)(void*, char*))VSLOT(pSub, 0xC))(buf, pSub);
    if (!sub_82307768(pThis, pVec, 10.0f, pThis + 0x30))
    {
        sub_82306D58(pThis);
        return 1;
    }
    if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    AI_cBaseActionIF_SendRelease_82307048(pThis);
    if (*(char**)(pThis + 4) != Glob_82E52A87)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A87;
        *(void**)(pThis + 8) = (void*)sub_82307D88;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        AI_cBaseActionIF_Enter70_82307D30(pThis);
    }
    return 1;
}

// retail 82306F38 - PROVISIONAL name: arms the owner's +0x10C timer and sends a kind-2 message, flagged when in state 82E52A88
char AI_cBaseActionIF_SendKind2Timed_82306F38(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    *(int*)(pChar + 0x10C) = *(int*)(*(char**)(*(char**)(pChar + 0x104) + 0x4D4) + 0x36C) + g_n8307107C;
    if (*(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x934) != 0)
        sub_822D92D0(*(char**)(pThis + 0x10));
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x120) |= 0x20;
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_bStatus = 1;
    msg.m_n0C = 1;
    bool bHeld = *(char**)(pThis + 4) == Glob_82E52A88;
    msg.m_f14 = g_f820722DC;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 2;
    if (bHeld)
        msg.m_b0B |= 0x40;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    return msg.m_bStatus == 0;
}

// retail 82307558 - PROVISIONAL name: runs 823075C8 (0.2, 2.5) on a copy of pState+0x30 and writes the xyz back
void AI_cBaseActionIF_AdjustPoint_82307558(char* pThis, char* pState)
{
    long long v[2];
    v[0] = *(long long*)(pState + 0x30);
    v[1] = *(long long*)(pState + 0x38);
    sub_823075C8(pThis, (float*)v, 0.2f, 2.5f);
    *(float*)(pState + 0x30) = ((float*)v)[0];
    *(float*)(pState + 0x34) = ((float*)v)[1];
    *(float*)(pState + 0x38) = ((float*)v)[2];
}

extern void sub_822D9F68(char* pOwner, float fFall, int nKind);   // retail 822D9F68, declared only

// retail 82307340 - PROVISIONAL name: tracks the peak height in owner+0x1B0 while airborne, reports the drop on landing and requests state 1 or 0xB
void AI_cBaseActionIF_TrackFallHeight_82307340(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!(*(unsigned char*)(pBody + 0x53C) & 0x40) && pBody[0x370] == 0)
    {
        char* pXf = ((char* (*)(char*))VSLOT(pBody, 0x150))(pBody) + 0x30;
        long long v[2];
        v[0] = *(long long*)pXf;
        v[1] = *(long long*)(pXf + 8);
        float fY = ((float*)v)[1];
        if (pThis[0x50] != 0)
        {
            char* pChar = *(char**)(pThis + 0x10);
            if (!(*(float*)(pChar + 0x1B0) >= fY))
                *(float*)(pChar + 0x1B0) = fY;
        }
        else
        {
            *(float*)(*(char**)(pThis + 0x10) + 0x1B0) = fY;
            *(unsigned char*)(*(char**)(pThis + 0x10) + 0x122) &= 0xEF;
            pThis[0x50] = 1;
        }
        return;
    }
    if (pThis[0x50] != 0)
    {
        char* pXf = ((char* (*)(char*))VSLOT(pBody, 0x150))(pBody) + 0x30;
        char* pChar = *(char**)(pThis + 0x10);
        float fPeak = *(float*)(pChar + 0x1B0);
        long long v[2];
        v[0] = *(long long*)pXf;
        v[1] = *(long long*)(pXf + 8);
        sub_822D9F68(pChar, fPeak - ((float*)v)[1], 1);
        pThis[0x50] = 0;
    }
    char* pBody2 = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(unsigned short*)(pThis + 0x1A) = ((char (*)(char*))VSLOT(pBody2, 0xC4))(pBody2) ? 1 : 0xB;
}

extern void cCharacterMotion_ResetVec_822BB4A8(char* p);   // retail 822BB4A8 (cCharacterMotion.cpp)

// retail 82300840 - PROVISIONAL name: releases the body's hold (strength 8206F394 when this+0x17D) and ends the 82E52A6A..6D states
// with the kind-5 or kind-2 message
char AI_cBaseActionIF_EndAirState_82300840(char* pThis)
{
    char* pState = *(char**)(pThis + 4);
    if (pState != Glob_82E52A6C && pState != Glob_82E52A6D)
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* p;
        float f;
        if (pThis[0x17D] != 0)
        {
            p = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody);
            f = Glob_8206F394;
        }
        else
        {
            p = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody);
            f = g_f820722DC;
        }
        p += 0xC0;
        *(unsigned char*)(p + 0x98C) |= 0x40;
        *(float*)(p + 0x970) = f;
        pState = *(char**)(pThis + 4);
        if ((pState == Glob_82E52A6A || pState == Glob_82E52A6B) && AI_cBaseActionIF_HasInput_822DF3F0(pThis))
            AI_cBaseActionIF_SendKind5_82300AD8(pThis);
        else
        {
            cCharacterMotion_ResetVec_822BB4A8(*(char**)(*(char**)(pThis + 0x10) + 0x104));
            AI_cBaseActionIF_SendKind2Release_82300A08(pThis);
        }
    }
    else if (AI_cBaseActionIF_HasInput_822DF3F0(pThis))
        AI_cBaseActionIF_SendKind5_82300AD8(pThis);
    else
    {
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* p = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody) + 0xC0;
        *(float*)(p + 0x970) = g_f820722DC;
        *(unsigned char*)(p + 0x98C) |= 0x40;
        cCharacterMotion_ResetVec_822BB4A8(*(char**)(*(char**)(pThis + 0x10) + 0x104));
        sActionMsg msg;
        msg.m_pType = Glob_8208B0FC;
        msg.m_n04 = 0;
        msg.m_b09 = 0;
        msg.m_b0B &= 0x1F;
        msg.m_b08 = 7;
        msg.m_bStatus = 3;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
    }
    return 1;
}

extern void sub_82305158(char* pThis);   // retail 82305158, declared only
extern void sub_82305190(char* pThis);   // retail 82305190, declared only
extern void sub_823051C8(char* pThis);   // retail 823051C8, declared only
extern char sub_822DF460(char* pThis, float fDist);   // retail 822DF460, defined above
extern char sub_822DF5F8(char* pThis, float fDist);   // retail 822DF5F8, defined above

// retail 823045B8 - PROVISIONAL name: after the idle delay picks the 82E52A75/77 fidget state, and re-arms its timer at random
void AI_cBaseActionIF_UpdateIdleFidget_823045B8(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    char* pAnim = *(char**)(*(char**)(pChar + 0x104) + 0x4D4);
    if (*(unsigned char*)(pAnim + 0x378) & 0x80)
        return;
    char* pState = *(char**)(pThis + 4);
    if (pState != Glob_82E52A77 && pState != Glob_82E52A75)
    {
        if ((unsigned)g_n8307107C < *(unsigned*)(pChar + 0x128))
            return;
        if (*(unsigned char*)(pChar + 0x490) & 1)
        {
            if (pState != Glob_82E52A75)
            {
                ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
                unsigned short nId = *(unsigned short*)(pThis + 0x18);
                char* pOwner = *(char**)(pThis + 0x10);
                int nNow = g_n8307107C;
                *(char**)(pThis + 4) = Glob_82E52A75;
                *(void**)(pThis + 0xC) = (void*)sub_823051C8;
                *(void**)(pThis + 8) = (void*)sub_82305158;
                *(unsigned char*)(pOwner + 0x49E) = 0x64;
                *(unsigned short*)(pOwner + 0x114) = nId;
                *(int*)(pThis + 0x24) = nNow;
                *(int*)(pThis + 0x28) = nNow;
            }
        }
        else if (pState != Glob_82E52A77)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            int nNow = g_n8307107C;
            *(char**)(pThis + 4) = Glob_82E52A77;
            *(void**)(pThis + 0xC) = (void*)sub_823051C8;
            *(void**)(pThis + 8) = (void*)sub_82305190;
            *(unsigned char*)(pOwner + 0x49E) = 0x66;
            *(unsigned short*)(pOwner + 0x114) = nId;
            *(int*)(pThis + 0x24) = nNow;
            *(int*)(pThis + 0x28) = nNow;
        }
    }
    else
    {
        unsigned short nLo = *(unsigned short*)(pAnim + 0x370);
        unsigned nDelay = *(unsigned short*)(pAnim + 0x372);
        unsigned nNow = (unsigned)g_n8307107C;
        if (nLo < nDelay)
        {
            unsigned nRange = nDelay - nLo;
            g_uUnknown82E508A4 = g_uUnknown82E508A4 * 0x41C64E6D + 0x3039;
            g_nUnknown82E508A8 = 0;
            nDelay = (*(unsigned short*)&g_uUnknown82E508A4 & 0x7FFF) % nRange + *(unsigned short*)(pAnim + 0x370);
        }
        if (*(unsigned*)(pThis + 0x24) + nDelay > nNow)
            *(unsigned*)(pThis + 0x28) = nNow + 10;
    }
}

// retail 82304950 - PROVISIONAL name: probes 0.3 * fDist ahead and caches the blocked (+0x87), grounded (+0x88) and slow (+0x89) flags
void AI_cBaseActionIF_UpdateProbeFlags_82304950(char* pThis, float fDist)
{
    if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 8)
    {
        pThis[0x89] = 1;
        return;
    }
    float f = fDist * 0.3f;
    pThis[0x87] = (sub_822DF460(pThis, f) || (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x80)) ? 1 : 0;
    pThis[0x88] = (sub_822DF5F8(pThis, f) || *(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x370)) ? 1 : 0;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float* pVec = ((float* (*)(char*))VSLOT(pBody, 0xBC))(pBody);
    float v[4];
    v[3] = 1.0f;
    v[1] = g_fTbl_82BAE734[4];
    v[0] = pVec[0];
    v[2] = pVec[2];
    float fLenSq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    pThis[0x89] = fLenSq < 4.0f ? 1 : 0;
}

extern const float g_vec8306F4A0[4];   // retail 8306F4A0

// retail 82304780 - PROVISIONAL name: releases the body, then picks the 82E52A71/72/73 launch state from the facing of this+0x60
void AI_cBaseActionIF_SelectLaunch_82304780(char* pThis)
{
    if (!((*(unsigned int*)(pThis + 0x20) >> 30) & 1))
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    sub_822D9730(*(char**)(pThis + 0x10));
    float a[4], b[4];
    b[1] = *(float*)(pThis + 0x64);
    b[2] = *(float*)(pThis + 0x68);
    a[0] = g_vec8306F4A0[0];
    a[1] = g_vec8306F4A0[1];
    a[2] = g_vec8306F4A0[2];
    a[3] = 1.0f;
    b[3] = 1.0f;
    b[0] = *(float*)(pThis + 0x60);
    float fDot = b[0] * a[0] + b[1] * a[1] + b[2] * a[2];
    if (fDot > 0.3f)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A71)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A71;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CallDefault_82304EE0;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cBaseActionIF_ApplyClampedRatio_82304E30(pThis);
        }
    }
    else if (fDot < -0.3f)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A72)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A72;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CallFromBodyFlags_82304FB0;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cBaseActionIF_EnterLaunch5E_82304EF0(pThis);
        }
    }
    else
    {
        if (*(char**)(pThis + 4) != Glob_82E52A73)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A73;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_CallFromBodyFlags2_823050D8;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cBaseActionIF_EnterLaunch60_82305018(pThis);
        }
    }
    AI_cCharacterManager_RelinkToList_82299DF0(g_p82DE2584, *(char**)(*(char**)(pThis + 0x10) + 0x104));
}

extern bool cActionManager_SendKind15Msg_822D9530(char* pOwner);   // retail 822D9530
extern void sub_822D9980(char* pOwner);                            // retail 822D9980, declared only
extern void sub_82303EE8(char* pThis);                             // retail 82303EE8, declared only

// retail 82303D28 - PROVISIONAL name: rescales +0x50/+0x60/+0x74 by 1/+0x78, normalizes +0x60, sends the end-of-move messages
// and resets the move fields
void AI_cBaseActionIF_FinishMove_82303D28(char* pThis, char* pEvent)
{
    float* pA = (float*)(pThis + 0x50);
    float* pB = (float*)(pThis + 0x60);
    float fInv = 1.0f / *(float*)(pThis + 0x78);
    pA[0] *= fInv;
    pA[1] *= fInv;
    pA[2] *= fInv;
    pA[3] *= fInv;
    fInv = 1.0f / *(float*)(pThis + 0x78);
    pB[0] *= fInv;
    pB[1] *= fInv;
    pB[2] *= fInv;
    pB[3] *= fInv;
    *(float*)(pThis + 0x74) /= *(float*)(pThis + 0x78);
    float fLenSq = pB[0] * pB[0] + pB[1] * pB[1] + pB[2] * pB[2];
    if (fLenSq > 0.0001f)
    {
        float f = fLenSq == 0.0f ? 0.0f : (float)(1.0 / sqrt(fLenSq));
        pB[0] *= f;
        pB[1] *= f;
        pB[2] *= f;
        pB[3] *= f;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    bool bFlag = ((char (*)(char*))VSLOT(pBody, 0xC4))(pBody) != 0;
    int nState = *(int*)(pThis + 0x2C);
    if (bFlag)
    {
        if (nState != 0)
        {
            cActionManager_SendKind15Msg_822D9530(*(char**)(pThis + 0x10));
            sub_822D9730(*(char**)(pThis + 0x10));
        }
    }
    else
    {
        if (nState == 2)
            cActionManager_SendKind15Msg_822D9530(*(char**)(pThis + 0x10));
        sub_822D9730(*(char**)(pThis + 0x10));
        sub_822D9980(*(char**)(pThis + 0x10));
    }
    sub_82303EE8(pThis);
    *(int*)(pThis + 0x2C) = 0;
    *(sBlob16_82305A98*)pA = *(sBlob16_82305A98*)g_aVec_8306F480;
    *(sBlob16_82305A98*)pB = *(sBlob16_82305A98*)g_aVec_8306F480;
    char* pChar = *(char**)(pThis + 0x10);
    float fDef = g_fTbl_82BAE734[4];
    pThis[0x87] = 0;
    pThis[0x88] = 0;
    *(float*)(pThis + 0x74) = fDef;
    pThis[0x89] = 0;
    *(float*)(pThis + 0x78) = g_f820722DC;
    pThis[0x8E] = 0;
    pThis[0x84] = -1;
    *(unsigned char*)(pChar + 0x120) &= 0xFE;
}

// retail 82315678 - PROVISIONAL name: state code 0x9B, starts the table effect on the body and plays sound 0x1F
extern int g_nGenChar82D7AE30;   // retail 82D7AE30

void AI_cBaseActionIF_EnterEffect9B_82315678(char* pThis)
{
    char* pChar = *(char**)(pThis + 0x10);
    *(unsigned char*)(pChar + 0x49E) = 0x9B;
    *(unsigned short*)(pChar + 0x114) = *(unsigned short*)(pThis + 0x18);
    ((VFX::cUnknownEffectTarget*)*(char**)(*(char**)(pThis + 0x10) + 0x104))
        ->Unknown822A5190(*(int*)((char*)&g_nGenChar82D7AE30 + 0x20), g_af83198300[0x110 / 4], false, 0);
    sub_82257E20(*(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x184), 0x1F, g_f820722DC, 0);
}

// ---- action-state handlers of tables 8208C4xx..8208C5xx (PROVISIONAL names) ----

extern char sub_822FAC48(char* pThis);   // retail 822FAC48
extern char sub_822FAD00(char* pThis);   // retail 822FAD00
extern void cActionManager_ClearAttachedObject_822DCD50(char* pThis);

// retail 822F9DB0 - PROVISIONAL name: resets the state's timers and releases the object held at +0x30
void sub_822F9DB0(char* pThis)
{
    char* pObj = *(char**)(pThis + 0x30);
    *(float*)(pThis + 0x28) = 0.0f;
    *(float*)(pThis + 0x38) = 0.0f;
    pThis[0x24] = 0;
    pThis[0x25] = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x2C) = -1;
    if (pObj != 0)
    {
        if (*(unsigned short*)(pObj + 4) != 0 && --*(short*)(pObj + 6) == 0)
            ((void (*)(char*, int))VSLOT(pObj, 0))(pObj, 1);
        *(int*)(pThis + 0x30) = 0;
    }
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822F9FA0 - PROVISIONAL name: adjusts the control mask and copies this state's flag to the owner
void sub_822F9FA0(char* pThis, unsigned char* pMask)
{
    pMask[3] |= 0x40;
    pMask[9] &= ~1;
    pMask[6] &= 0x7F;
    pMask[0xB] &= 0x9F;
    pMask[0xA] &= 0xFB;
    (*(char**)(pThis + 0x10))[0x1A8] = pThis[0x24];
}

// retail 822F9FF0 - PROVISIONAL name: message handler for keys 0x13 and 0x15
void sub_822F9FF0(char* pThis, int* pMsg, int nKey, short nArg)
{
    if (*pMsg != 2)
        return;
    if (nKey == 0x13)
    {
        if (nArg != -1)
            return;
        *(short*)(pThis + 0x1A) = 3;
        ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    }
    else
    {
        if (nKey != 0x15 || nArg != -1)
            return;
        pThis[0x24] = 0;
        *(short*)(pThis + 0x1A) = 1;
        ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    }
    *pMsg = 0;
}

// retail 822FA0A0 - PROVISIONAL name: runs the pending state entry and clears it when it succeeds
void sub_822FA0A0(char* pThis)
{
    char bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bDone = AI_cBaseActionIF_Enter2A5E_822FAAD8(pThis);
        break;
    case 2:
        bDone = AI_cBaseActionIF_Enter2A5F_822FAB90(pThis);
        break;
    case 3:
        bDone = sub_822FAC48(pThis);
        break;
    case 4:
        bDone = sub_822FAD00(pThis);
        break;
    default:
        return;
    }
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
}

// retail 822FAE28 - PROVISIONAL name
void sub_822FAE28(char* pThis, int* pOut)
{
    if (pThis[0x24] != 0)
    {
        pOut[0x18 / 4] = 4;
        return;
    }
    pOut[0x18 / 4] = *(int*)(*(char**)(pThis + 0x10) + 0x1A0);
}

// retail 822FAFB8 - PROVISIONAL name: adds the two flag bytes to the body's action checksum
void sub_822FAFB8(char* pThis)
{
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
    ACTION_CHECKSUM(pThis)->Add((double)(unsigned long long)(unsigned char)pThis[0x24]);
    ACTION_CHECKSUM(pThis)->Add((double)(unsigned long long)(unsigned char)pThis[0x25]);
}

// retail 822FB040 - PROVISIONAL name: drops the attached object, then enters state 82E52A21
void sub_822FB040(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) & 0x40000000) && pThis[0x25] != 0 && *(int*)(*(char**)(pThis + 0x10) + 0x1A4) != 0)
    {
        if (sub_822DEE38(pThis))
            ((void (*)(char*, int, int, int))VSLOT(pThis, 0x5C))(pThis, *(int*)(*(char**)(pThis + 0x10) + 0x1A4), 2, 0);
        *(int*)(*(char**)(pThis + 0x10) + 0x1A0) = 0;
        cActionManager_ClearAttachedObject_822DCD50(*(char**)(pThis + 0x10) + 0x120);
        (*(char**)(pThis + 0x10))[0x121] &= 0xDF;
        (*(char**)(pThis + 0x10))[0x121] &= 0xBF;
    }
    AI_cBaseActionIF_EnterState2A21_822DF0F8(pThis);
}

// retail 822FB238 - PROVISIONAL name: adjusts the control mask
void sub_822FB238(char* pThis, unsigned char* pMask)
{
    pMask[2] |= 0x21;
    pMask[9] &= ~1;
    pMask[6] &= 0x7F;
    pMask[0xB] &= 0x9F;
    pMask[0xA] &= 0xFB;
}

// retail 822FB278 - PROVISIONAL name: requests stage 3 when armed, then runs the update handler
void sub_822FB278(char* pThis)
{
    if (pThis[0x24] != 0 && pThis[0x25] != 0 && ((*(char**)(pThis + 0x10))[0x121] & 2) && *(unsigned short*)(pThis + 0x1A) == 0)
        *(short*)(pThis + 0x1A) = 3;
    (*(void (**)(char*))(pThis + 8))(pThis);
}

// retail 822FB2C8 - PROVISIONAL name: on message 5, when virtual 0x60 agrees, requests stage 1
void sub_822FB2C8(char* pThis, unsigned char* pMsg)
{
    if (pMsg[0xA] == 5 && ((char (*)(char*))VSLOT(pThis, 0x60))(pThis))
    {
        *(short*)(pThis + 0x1A) = 1;
        ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
        pMsg[0xA] = 0;
    }
}

// retail 822FB348 - PROVISIONAL name: message handler for key 0x19
void sub_822FB348(char* pThis, int* pMsg, int nKey, short nArg)
{
    if (*pMsg != 2 || nKey != 0x19)
        return;
    if (nArg == 2)
    {
        pThis[0x24] = 1;
        *pMsg = 0;
        return;
    }
    short nStage;
    if (nArg == 1)
        nStage = 2;
    else if (nArg == -1)
        nStage = 3;
    else
        return;
    *(short*)(pThis + 0x1A) = nStage;
    ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    *pMsg = 0;
}

extern char Glob_82E52A60[];   // retail 82E52A60 (state marker)
extern char sub_822FC808(char* pThis, int nArg);                 // retail 822FC808
extern void sub_822FC910(char* pThis);                           // retail 822FC910
extern void sub_822FD4A0(char* pThis, int nArg);                 // retail 822FD4A0
extern unsigned char sub_822D7B78(char* pOwner, int pHeld, void* pPos); // retail 822D7B78
extern void sub_822B8DF0(void* pThis, int nFlag, int nArg);      // retail 822B8DF0

// retail 822FAC48 - PROVISIONAL name: leaves the current state for 82E52A60 while something is held
char sub_822FAC48(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x1A4) != 0)
    {
        if (!(*(unsigned*)(pThis + 0x20) & 0x40000000))
            cActionManager_ReleaseHandlersB_822DB8B8(pOwner);
        if (*(char**)(pThis + 4) != Glob_82E52A60)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A60;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pOwner[0x49F] = 0x14;
            *(unsigned short*)(pOwner + 0x116) = nId;
        }
        return 1;
    }
    return 0;
}

// retail 822FBD58 - PROVISIONAL name: triggers the state when the owner's input flags allow it
char sub_822FBD58(char* pThis)
{
    unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x1A4) != 0 && (pOwner[0x121] & 0x20) && (pOwner[0x49C] & 0x10)
        && !(unsigned char)((pOwner[0x492] & 2) || (pOwner[0x494] & 2))
        && (!(pOwner[0x492] & 0x20) || (pOwner[0x493] & 0x80)))
        return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
    return 0;
}

// retail 822FBDF0 - PROVISIONAL name: adds the two flag bytes to the body's action checksum
void sub_822FBDF0(char* pThis)
{
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
    ACTION_CHECKSUM(pThis)->Add((double)(unsigned long long)(unsigned char)pThis[0x25]);
    ACTION_CHECKSUM(pThis)->Add((double)(unsigned long long)(unsigned char)pThis[0x26]);
}

// retail 822FBE78 - PROVISIONAL name: drops the attached object or continues the move, then enters state 82E52A21
void sub_822FBE78(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) & 0x40000000) && *(int*)(*(char**)(pThis + 0x10) + 0x1A4) != 0)
    {
        if (pThis[0x26] == 0)
        {
            if (sub_822DEE38(pThis))
                ((void (*)(char*, int, int, int))VSLOT(pThis, 0x5C))(pThis, *(int*)(*(char**)(pThis + 0x10) + 0x1A4), 2, 0);
            (*(char**)(pThis + 0x10))[0x121] &= 0xDF;
            (*(char**)(pThis + 0x10))[0x121] &= 0xBF;
            *(int*)(*(char**)(pThis + 0x10) + 0x1A0) = 0;
            cActionManager_ClearAttachedObject_822DCD50(*(char**)(pThis + 0x10) + 0x120);
        }
        else if (pThis[0x27] == 0)
        {
            sub_822FC808(pThis, 0);
        }
    }
    AI_cBaseActionIF_EnterState2A21_822DF0F8(pThis);
}

// retail 822FC230 - PROVISIONAL name: handles the pending action event
void sub_822FC230(char* pThis, char* pEvent)
{
    switch ((unsigned char)pEvent[0xA])
    {
    case 8:
        if (((unsigned char (*)(char*, int))VSLOT(pThis, 0x64))(pThis, *(int*)(pEvent + 4)))
        {
            pThis[0x24] = 1;
            ((void (*)(char*, int))VSLOT(pThis, 0x60))(pThis, *(int*)(pEvent + 4));
            pEvent[0xA] = 0;
        }
        break;
    case 6:
    case 9:
        if (((unsigned char (*)(char*, int))VSLOT(pThis, 0x64))(pThis, *(int*)(pEvent + 4)))
        {
            ((void (*)(char*, int))VSLOT(pThis, 0x60))(pThis, *(int*)(pEvent + 4));
            pEvent[0xA] = 0;
        }
        break;
    case 7:
    case 10:
        if ((*(unsigned*)(pThis + 0x20) & 0x40000000) && pThis[0x26] != 0)
        {
            sub_822FC808(pThis, 1);
            pEvent[0xA] = 0;
        }
        break;
    }
}

// retail 822FC358 - PROVISIONAL name: handles an animation callback
void sub_822FC358(char* pThis, int* pState, int nEvent, short nArg)
{
    if (*pState != 1)
        return;
    if (nEvent == 0x33)
    {
        if (nArg == 2)
        {
            pThis[0x25] = 1;
            *pState = 0;
            return;
        }
        else if (nArg == 0)
            *(short*)(pThis + 0x1A) = 4;
        else if (nArg == -1)
            *(short*)(pThis + 0x1A) = 5;
        else
            return;
        ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
        *pState = 0;
    }
    else if (nEvent == 0x34)
    {
        if (nArg == 3)
            sub_822FC910(pThis);
        else if (nArg == -1)
        {
            *(short*)(pThis + 0x1A) = 6;
            ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
        }
        else
            return;
        *pState = 0;
    }
}

// retail 822FC428 - PROVISIONAL name: picks the next pending stage from whether the held object can be carried
void sub_822FC428(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    int pHeld = *(int*)(pOwner + 0x1A4);
    if (pHeld == 0)
    {
        *(short*)(pThis + 0x1A) = 6;
        return;
    }
    bool bCarry = false;
    if (((cCarryChecker*)pOwner)->CanCarry((cGameBase*)pHeld))
    {
        char* pOwner2 = *(char**)(pThis + 0x10);
        float v[4];
        char* pSub = *(char**)(pOwner2 + 0x104) + 0x20;
        void* pPos = ((void* (*)(float*, char*))VSLOT(pSub, 0xC))(v, pSub);
        if (sub_822D7B78(pOwner2, pHeld, pPos))
            bCarry = true;
    }
    if (bCarry && pThis[0x24] == 0)
    {
        *(short*)(pThis + 0x1A) = 2;
        return;
    }
    *(short*)(pThis + 0x1A) = 3;
}

// retail 822FD2E8 - PROVISIONAL name: adjusts the control mask
void sub_822FD2E8(char* pThis, unsigned char* pMask)
{
    pMask[2] |= 0x20;
    pMask[3] |= 0x80;
    pMask[9] &= ~1;
    pMask[6] &= 0x7F;
    pMask[0xB] &= 0x9F;
    pMask[0xA] &= 0xFB;
}

// retail 822FD338 - PROVISIONAL name: handles the pending action event
void sub_822FD338(char* pThis, char* pEvent)
{
    if (pEvent[0xA] == 6 || pEvent[0xA] == 0xB)
    {
        if (((unsigned char (*)(char*, int))VSLOT(pThis, 0x60))(pThis, *(int*)(pEvent + 4)))
        {
            sub_822FD4A0(pThis, *(int*)(pEvent + 4));
            pEvent[0xA] = 0;
        }
    }
}

// retail 822FD3B8 - PROVISIONAL name: handles an animation callback
void sub_822FD3B8(char* pThis, int* pState, int nEvent, short nArg)
{
    if (!(*(unsigned*)(pThis + 0x20) & 0x40000000) || *pState != 2 || nEvent != 0x11)
        return;
    if (nArg == 2)
    {
        pThis[0x24] = 1;
        *pState = 0;
        return;
    }
    if (nArg == 0)
        *(short*)(pThis + 0x1A) = 3;
    else if (nArg == -1)
        *(short*)(pThis + 0x1A) = 4;
    else
        return;
    ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    *pState = 0;
}

// retail 822FDC78 - PROVISIONAL name: drops the attached object, then enters state 82E52A21
void sub_822FDC78(char* pThis)
{
    if ((*(unsigned*)(pThis + 0x20) & 0x40000000) && pThis[0x2E] != 0 && *(int*)(*(char**)(pThis + 0x10) + 0x1A4) != 0)
    {
        if (sub_822DEE38(pThis))
            ((void (*)(char*, int, int, int))VSLOT(pThis, 0x5C))(pThis, *(int*)(*(char**)(pThis + 0x10) + 0x1A4), 2, 0);
        (*(char**)(pThis + 0x10))[0x121] &= 0xDF;
        (*(char**)(pThis + 0x10))[0x121] &= 0xBF;
        *(int*)(*(char**)(pThis + 0x10) + 0x1A0) = 0;
        cActionManager_ClearAttachedObject_822DCD50(*(char**)(pThis + 0x10) + 0x120);
    }
    AI_cBaseActionIF_EnterState2A21_822DF0F8(pThis);
}

// retail 822FDE70 - PROVISIONAL name: adjusts the control mask for the current action
void sub_822FDE70(char* pThis, unsigned char* pMask)
{
    pMask[2] |= 0x22;
    pMask[9] &= ~1;
    pMask[6] &= 0x7F;
    pMask[0xB] &= 0x9F;
    pMask[0xA] &= 0xFB;
    switch ((*(unsigned char**)(pThis + 0x10))[0x49F])
    {
    case 0x16:
        pMask[2] |= 0x10;
        break;
    case 0x17:
        pMask[2] |= 8;
        break;
    case 0x18:
        pMask[2] |= 4;
        break;
    }
    if (pThis[0x2E] == 0 && (*(unsigned char**)(pThis + 0x10))[0x49F] == 0x18)
        pMask[9] &= 0xFB;
}

// retail 822FDF10 - PROVISIONAL name: restores the body setting recorded at +0x30
void sub_822FDF10(char* pThis)
{
    int nState = *(int*)(pThis + 0x30);
    if (nState != 0)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if (!(*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x234D) & 0x80))
        {
            sub_822B8DF0(*(char**)(pOwner + 0x104), 0, nState == 1 ? 1 : 0);
            *(int*)(pThis + 0x30) = 0;
        }
    }
}

// retail 822FE140 - PROVISIONAL name: handles an animation callback
void sub_822FE140(char* pThis, int* pState, int nEvent, short nArg)
{
    if (*pState != 2)
        return;
    if (nEvent == 0x18)
    {
        if (nArg == 2)
        {
            pThis[0x2C] = 1;
            *pState = 0;
            return;
        }
        if (nArg == 1)
            *(short*)(pThis + 0x1A) = 2;
        else if (nArg == -1)
            *(short*)(pThis + 0x1A) = 3;
        else
            return;
        ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
        *pState = 0;
    }
    else if (nEvent == 0x16 && nArg == -1)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        *(unsigned short*)(pOwner + 0x116) = *(unsigned short*)(pThis + 0x18);
        pOwner[0x49F] = pThis[0x2D] != 0 ? 0x17 : 0x18;
        *pState = 0;
    }
}

extern int Glob_83098230;        // retail 83098230 (class id)
extern char Glob_82E52A61[];     // retail 82E52A61 (state marker)
extern void sub_822FAF28(char* pThis);                           // retail 822FAF28
extern void sub_822FAF90(char* pThis);                           // retail 822FAF90

// retail 822FAD00 - PROVISIONAL name: leaves the current state for 82E52A61 while something is held
char sub_822FAD00(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x1A4) != 0)
    {
        if (!(*(unsigned*)(pThis + 0x20) & 0x40000000))
            cActionManager_ReleaseHandlersB_822DB8B8(pOwner);
        if (*(char**)(pThis + 4) != Glob_82E52A61)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A61;
            *(void**)(pThis + 8) = (void*)sub_822FAF28;
            *(void**)(pThis + 0xC) = (void*)sub_822FAF90;
            pOwner[0x49F] = 0x15;
            *(unsigned short*)(pOwner + 0x116) = nId;
        }
        return 1;
    }
    return 0;
}

// retail 822FCDB8 - PROVISIONAL name: true (via 822DF1F8(this, 1)) when pItem is of class 83098230, virtual 0x36C is not 2 and the owner flags allow picking it up
char sub_822FCDB8(char* pThis, char* pItem)
{
    if (pItem == 0 || ((char (*)(void*, int))(*(void***)(pItem + 0x34))[1])(pItem + 0x34, Glob_83098230) == 0)
        return 0;
    if (((int (*)(void*))VSLOT(pItem, 0x36C))(pItem) == 2)
        return 0;
    if (*(int*)(pItem + 0xC8) != 0 || ((unsigned char (*)(void*))VSLOT(pItem, 0x214))(pItem))
        return 0;
    unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
    if (!(pOwner[0x499] & 0x40) || !(pOwner[0x49A] & 0x20) || !(pOwner[0x49C] & 0x20)
        || (pOwner[0x121] & 0x20) || (pOwner[0x121] & 0x40) || *(int*)(pOwner + 0x1A4) != 0
        || ((pOwner[0x121] & 0x20) && *(void**)(pOwner + 0x1A4) != 0))
        return 0;
    if (((char (*)(void*, int))(*(void***)(pItem + 0x34))[1])(pItem + 0x34, Glob_8306BBFC) != 0)
        return 0;
    if ((*(unsigned char**)(pThis + 0x10))[0x492] & 0x20)
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

// retail 822FD910 - PROVISIONAL name: as 822FCDB8, for items whose virtual 0x36C is 2
char sub_822FD910(char* pThis, char* pItem)
{
    if (pItem == 0 || ((char (*)(void*, int))(*(void***)(pItem + 0x34))[1])(pItem + 0x34, Glob_83098230) == 0)
        return 0;
    if (((int (*)(void*))VSLOT(pItem, 0x36C))(pItem) != 2)
        return 0;
    if (*(int*)(pItem + 0xC8) != 0 || ((unsigned char (*)(void*))VSLOT(pItem, 0x214))(pItem))
        return 0;
    unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
    if (!(pOwner[0x499] & 0x40) || !(pOwner[0x49A] & 0x20) || !(pOwner[0x49C] & 0x20)
        || (pOwner[0x121] & 0x20) || (pOwner[0x121] & 0x40) || *(int*)(pOwner + 0x1A4) != 0
        || ((pOwner[0x121] & 0x20) && *(void**)(pOwner + 0x1A4) != 0))
        return 0;
    if (((char (*)(void*, int))(*(void***)(pItem + 0x34))[1])(pItem + 0x34, Glob_8306BBFC) != 0)
        return 0;
    if ((*(unsigned char**)(pThis + 0x10))[0x492] & 0x20)
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

// retail 822FDF80 - PROVISIONAL name: advances the stage when the owner flag is set, then runs the update handler
void sub_822FDF80(char* pThis)
{
    if (pThis[0x2C] != 0 && pThis[0x2E] != 0 && ((*(unsigned char**)(pThis + 0x10))[0x121] & 2))
        *(short*)(pThis + 0x1A) = 3;
    ((void (*)(char*))*(void**)(pThis + 8))(pThis);
}

// retail 822FE9F0 - PROVISIONAL name: resets the state fields
void sub_822FE9F0(char* pThis)
{
    pThis[0x2C] = 0;
    pThis[0x2D] = 0;
    pThis[0x2E] = 0;
    *(float*)(pThis + 0x24) = *(float*)&Glob_82BAE744;
    *(int*)(pThis + 0x28) = 3;
    *(int*)(pThis + 0x30) = 0;
    pThis[0x34] = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822FEA30 - PROVISIONAL name: fills the held-object part of the message
void sub_822FEA30(char* pThis, char* pMsg)
{
    if ((*(char**)(pThis + 0x10))[0x1A8] != 0)
        pMsg[0x3B] = 1;
    *(int*)(pMsg + 0x18) = *(int*)(*(char**)(pThis + 0x10) + 0x1A0);
}

// retail 822FEA58 - PROVISIONAL name: triggers the state when the owner's input flags allow it
char sub_822FEA58(char* pThis)
{
    unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
    if (*(int*)(pOwner + 0x1A4) != 0 && (pOwner[0x121] & 0x20) && (pOwner[0x49C] & 8)
        && !(pOwner[0x492] & 1)
        && (!(pOwner[0x492] & 0x20) || (pOwner[0x493] & 0x80)))
        return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
    return 0;
}

// retail 822FEC00 - PROVISIONAL name: adds the state fields to the body's action checksum
void sub_822FEC00(char* pThis)
{
    ACTION_CHECKSUM(pThis)->Add((double)(unsigned long long)(unsigned char)pThis[0x169]);
    ACTION_CHECKSUM(pThis)->Add((double)(unsigned long long)(unsigned char)pThis[0x16A]);
    ACTION_CHECKSUM(pThis)->Add((double)(unsigned long long)*(unsigned*)(pThis + 0x24));
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
}

// retail 822FEDD0 - PROVISIONAL name: adjusts the control mask
void sub_822FEDD0(char* pThis, unsigned char* pMask)
{
    if (pThis[0x169] != 0)
        pMask[2] &= 0x7F;
    else
    {
        pMask[3] |= 0x20;
        pMask[2] |= 0x80;
    }
    pMask[2] |= 0x40;
    pMask[4] |= 1;
    pMask[9] &= 0x3E;
    pMask[0xB] &= 0xDF;
    pMask[0xA] &= 0xDB;
}

// retail 822FEE40 - PROVISIONAL name: handles the pending action event
void sub_822FEE40(char* pThis, char* pEvent)
{
    if (*(int*)(pEvent + 0xC) == 1 && ((unsigned char (*)(char*))VSLOT(pThis, 0x60))(pThis))
    {
        *(short*)(pThis + 0x1A) = 1;
        ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
        *(int*)(pEvent + 0xC) = 0;
        pEvent[0xA] = 0;
    }
}

// retail 822FEEC8 - PROVISIONAL name: handles an animation callback
void sub_822FEEC8(char* pThis, int* pState, int nEvent, short nArg)
{
    if (*pState != 2 || nEvent != 0x1A)
        return;
    if (nArg == 6)
        pThis[0x16A] = 1;
    else if (nArg == 8)
        pThis[0x16A] = 0;
    else if (nArg == 2)
        pThis[0x169] = 1;
    else if (nArg == -1)
    {
        pThis[0x16A] = 0;
        *(short*)(pThis + 0x1A) = 2;
        ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    }
    *pState = 0;
}

// retail 822FFA60 - PROVISIONAL name: fills the weapon part of the message
void sub_822FFA60(char* pThis, char* pMsg)
{
    pMsg[9] = pThis[0x168];
    pThis[0x168] = 0;
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char bFlags = *(unsigned char*)(*(char**)(pOwner + 0x104) + 0x1550);
    char* pWeapon;
    if (bFlags & 0x80)
        pWeapon = *(char**)(pOwner + 0x470);
    else if (bFlags & 0x40)
        pWeapon = *(char**)(pOwner + 0x474);
    else
    {
        *(int*)(pMsg + 0x1C) = 0;
        return;
    }
    if (pWeapon != 0)
    {
        if (((int (*)(void*))VSLOT(pWeapon, 0x420))(pWeapon) == 1)
            *(int*)(pMsg + 0x1C) = 1;
        else if (((int (*)(void*))VSLOT(pWeapon, 0x420))(pWeapon) == 2)
            *(int*)(pMsg + 0x1C) = 2;
    }
}

extern float sub_82298430(char* pBody);                          // retail 82298430
extern int cCharacterMotion_ForwardPos_822BB838(char* p, float* pPos, float f1, float f2, int nA, int nB); // retail 822BB838
extern const char Glob_82089DA8[];   // retail 82089DA8 (message type)

// retail 822FC1A8 - PROVISIONAL name: adjusts the control mask
void sub_822FC1A8(char* pThis, unsigned char* pMask)
{
    pMask[2] |= 0x20;
    pMask[3] |= 0x80;
    pMask[9] &= ~1;
    pMask[6] &= 0x7F;
    pMask[0xA] &= 0xFB;
    pMask[0xB] &= 0x9F;
    if (pThis[0x25] == 0)
    {
        pMask[0xA] &= 0xEF;
        pMask[9] &= 0xDF;
        pMask[8] &= 0xBF;
    }
}

// retail 822FC220 - PROVISIONAL name: runs the update handler
void sub_822FC220(char* pThis)
{
    ((void (*)(char*))*(void**)(pThis + 8))(pThis);
}

// retail 822FC4E8 - PROVISIONAL name: sets pending stage 6
void sub_822FC4E8(char* pThis)
{
    *(short*)(pThis + 0x1A) = 6;
}

// retail 822FCC78 - PROVISIONAL name: sends a kind-2 message and sets the owner's flags 0x10 and 0x20
char sub_822FCC78(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_n04 = 0;
    msg.m_b08 = 2;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_n0C = 1;
    msg.m_b10 = 0;
    msg.m_f14 = 0.0f;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    (*(char**)(pThis + 0x10))[0x120] |= 0x10;
    (*(char**)(pThis + 0x10))[0x120] |= 0x20;
    return 1;
}

// retail 822FCD98 - PROVISIONAL name: resets the state fields
void sub_822FCD98(char* pThis)
{
    pThis[0x24] = 0;
    pThis[0x25] = 0;
    pThis[0x26] = 0;
    pThis[0x27] = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822FCF28 - PROVISIONAL name: advances to stage 5 while something is held
void sub_822FCF28(char* pThis)
{
    if (pThis[0x25] != 0 && (unsigned char)(pThis[0x26] != 0 && *(int*)(*(char**)(pThis + 0x10) + 0x1A4) != 0))
    {
        unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
        if ((pOwner[0x121] & 2) || !(pOwner[0x49C] & 0x20))
            *(short*)(pThis + 0x1A) = 5;
    }
}

// retail 822FCF98 - PROVISIONAL name: enters the state, then advances to stage 6 while something is held
void sub_822FCF98(char* pThis)
{
    unsigned short nId = *(unsigned short*)(pThis + 0x18);
    char* pOwner0 = *(char**)(pThis + 0x10);
    pOwner0[0x49E] = 0x34;
    *(unsigned short*)(pOwner0 + 0x114) = nId;
    sub_822FC910(pThis);
    if (pThis[0x25] != 0 && (unsigned char)(pThis[0x26] != 0 && *(int*)(*(char**)(pThis + 0x10) + 0x1A4) != 0))
    {
        unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
        if ((pOwner[0x121] & 2) || !(pOwner[0x49C] & 0x20))
            *(short*)(pThis + 0x1A) = 6;
    }
}

// retail 822FD470 - PROVISIONAL name: picks the pending stage from whether something is held
void sub_822FD470(char* pThis)
{
    *(short*)(pThis + 0x1A) = *(int*)(*(char**)(pThis + 0x10) + 0x1A4) != 0 ? 2 : 5;
}

// retail 822FD490 - PROVISIONAL name: sets pending stage 5
void sub_822FD490(char* pThis)
{
    *(short*)(pThis + 0x1A) = 5;
}

// retail 822FD8E8 - PROVISIONAL name: resets the state fields
void sub_822FD8E8(char* pThis)
{
    pThis[0x24] = 0;
    pThis[0x25] = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822FD900 - PROVISIONAL name: fills the held-object part of the message
void sub_822FD900(char* pThis, char* pMsg)
{
    *(int*)(pMsg + 0x18) = *(int*)(*(char**)(pThis + 0x10) + 0x1A0);
}

// retail 822FDA80 - PROVISIONAL name: advances to stage 4 while something is held
void sub_822FDA80(char* pThis)
{
    if (pThis[0x24] != 0 && (unsigned char)(pThis[0x25] != 0 && *(int*)(*(char**)(pThis + 0x10) + 0x1A4) != 0))
    {
        unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
        if ((pOwner[0x121] & 2) || !(pOwner[0x49C] & 0x20))
            *(short*)(pThis + 0x1A) = 4;
    }
}

// retail 822FEAC8 - PROVISIONAL name: moves the owner from sub-state 0x17 to 0x18
void sub_822FEAC8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((unsigned char)pOwner[0x49F] == 0x17 && pThis[0x2D] == 0)
    {
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        pOwner[0x49F] = 0x18;
        *(unsigned short*)(pOwner + 0x116) = nId;
    }
}

// retail 822FEAF8 - PROVISIONAL name: requests setting 3 at +0x30
void sub_822FEAF8(char* pThis)
{
    if (pThis[0x34] != 0)
        *(int*)(pThis + 0x30) = 3;
}

// retail 823074A8 - PROVISIONAL name: moves the body forward using its current or boosted speeds
void sub_823074A8(char* pThis, float* pPos, bool bBoost)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float f1 = ((float (*)(char*))VSLOT(pBody, 0x19C))(pBody);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float f2 = ((float (*)(char*))VSLOT(pBody, 0x198))(pBody);
    if (bBoost)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        f2 = *(float*)(pBody + 0x6D0);
        f1 = sub_82298430(pBody);
    }
    cCharacterMotion_ForwardPos_822BB838(*(char**)(*(char**)(pThis + 0x10) + 0x104), pPos, f1, f2, 0x68701, 0);
}

extern char sub_822FB5D0(char* pThis);                           // retail 822FB5D0
extern char sub_822FE448(char* pThis);                           // retail 822FE448
extern void cActionManager_Interrupt_822DB298(void* pUnused, char* pCharacter);      // retail 822DB298
extern void cNetPlayerSession_SendPeerRecord98_82473DB8(char* pThis, char* pArg);    // retail 82473DB8
extern void sub_822FFC88(char* pThis);                           // retail 822FFC88
extern char Glob_82E52A69[];     // retail 82E52A69 (state marker)

// retail 822FAF90 - PROVISIONAL name: switches to setting 3 with its blend time
void sub_822FAF90(char* pThis)
{
    if (*(unsigned short*)(pThis + 0x1A) != 3)
    {
        *(float*)(pThis + 0x38) = 0.2f;
        *(int*)(pThis + 0x34) = 3;
    }
}

// retail 822FBBC8 - PROVISIONAL name: starts the move once, then notifies the owner's vehicle
char sub_822FBBC8(char* pThis)
{
    if (pThis[0x25] == 0)
    {
        sub_822FB5D0(pThis);
        pThis[0x25] = 1;
    }
    char* pOwner = *(char**)(pThis + 0x10);
    if (pOwner[0x120] & 0x10)
        pOwner[0x120] |= 0x20;
    AI_cBaseActionIF_DispatchMsg1_822FE988(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pBody + 0x141C);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        char* pSub = *(char**)(pBody + 0x141C) != 0 ? *(char**)(pBody + 0x141C) - 0x20 : 0;
        ((void (*)(char*, int, int, int))VSLOT(pSub, 0x118))(pSub, 3, 5, 3);
    }
    return 1;
}

// retail 822FBC88 - PROVISIONAL name: sends the kind-8 request (sub 14) and clears the body's animation timer
char sub_822FBC88(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b08 = 8;
    msg.m_b09 = 5;
    msg.m_bStatus = 0xE;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80 | 0x20;
    *(float*)&msg.m_n0C = 0.0f;
    msg.m_b10 = 1;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pAnim = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody) + 0xC0;
    *(float*)(pAnim + 0x974) = 0.0f;
    pAnim[0x98C] |= 0x20;
    return msg.m_bStatus == 0;
}

// retail 822FE8C0 - PROVISIONAL name: as 822FBC88, with the alternate request flag
char sub_822FE8C0(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    msg.m_b08 = 8;
    msg.m_b09 = 5;
    msg.m_bStatus = 0xE;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0xA0;
    *(float*)&msg.m_n0C = 0.0f;
    msg.m_b10 = 1;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pAnim = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody) + 0xC0;
    *(float*)(pAnim + 0x974) = 0.0f;
    pAnim[0x98C] |= 0x20;
    return msg.m_bStatus == 0;
}

// retail 822FCB70 - PROVISIONAL name: optionally sends the kind-2 message, then the kind-9 request
char sub_822FCB70(char* pThis, unsigned char bSend)
{
    if (bSend)
    {
        sActionMsg first;
        first.m_pType = Glob_82089DA8;
        first.m_n04 = 0;
        first.m_b08 = 2;
        first.m_b09 = 0;
        first.m_bStatus = 1;
        first.m_b0B &= 0x1F;
        first.m_n0C = 1;
        first.m_b10 = 0;
        first.m_f14 = 0.0f;
        cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &first, 2);
        first.m_pType = Glob_8208B0FC;
    }
    sActionMsg msg;
    msg.m_pType = Glob_82089DCC;
    msg.m_n04 = 0;
    msg.m_b08 = 9;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    *(float*)&msg.m_n0C = 0.0f;
    cActionManager_DispatchMsg_822D68A8(*(char**)(pThis + 0x10), &msg);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pAnim = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody) + 0xC0;
    *(float*)(pAnim + 0x974) = 0.0f;
    pAnim[0x98C] |= 0x20;
    return msg.m_bStatus == 0;
}

// retail 822FC808 - PROVISIONAL name: releases the held object and notifies the owner's vehicle
char sub_822FC808(char* pThis, int nArg)
{
    char* pOwner = *(char**)(pThis + 0x10);
    pThis[0x27] = 1;
    char* pHeld = *(char**)(pOwner + 0x1A4);
    if (pThis[0x26] == 0)
    {
        cActionManager_Interrupt_822DB298(pOwner, pHeld);
        (*(char**)(pThis + 0x10))[0x121] |= 0x20;
        pThis[0x26] = 1;
    }
    char* pSession = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xC4);
    if (pSession != 0 && sub_822DEE38(pThis))
        cNetPlayerSession_SendPeerRecord98_82473DB8(
            *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xC4), pHeld);
    sub_822FCB70(pThis, (unsigned char)nArg);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pBody + 0x141C);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        char* pSub = *(char**)(pBody + 0x141C) != 0 ? *(char**)(pBody + 0x141C) - 0x20 : 0;
        ((void (*)(char*, int, int, int))VSLOT(pSub, 0x118))(pSub, 3, 4, 3);
    }
    return 1;
}

// retail 822FE800 - PROVISIONAL name: starts the move once, then notifies the owner's vehicle
char sub_822FE800(char* pThis)
{
    if (pThis[0x2E] == 0)
    {
        sub_822FE448(pThis);
        pThis[0x2E] = 1;
    }
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pBody + 0x141C);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        char* pSub = *(char**)(pBody + 0x141C) != 0 ? *(char**)(pBody + 0x141C) - 0x20 : 0;
        ((void (*)(char*, int, int, int))VSLOT(pSub, 0x118))(pSub, 3, 0xD, 3);
    }
    char* pOwner = *(char**)(pThis + 0x10);
    if (pOwner[0x120] & 0x10)
        pOwner[0x120] |= 0x20;
    AI_cBaseActionIF_DispatchMsg1_822FE988(pThis);
    return 1;
}

// retail 822FF8D0 - PROVISIONAL name: sends the kind-8 request picked by the owner flag
char sub_822FF8D0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    sActionMsg msg;
    msg.m_pType = Glob_82089DF0;
    msg.m_n04 = 0;
    *(float*)&msg.m_n0C = 0.0f;
    msg.m_b09 = 0;
    msg.m_b10 = 0;
    msg.m_bStatus = 1;
    msg.m_b08 = 8;
    msg.m_b0B = (msg.m_b0B & 0x1F) | 0xC0;
    if (pOwner[0x49B] & 0x40)
    {
        msg.m_bStatus = 1;
        msg.m_b09 = 2;
    }
    else
    {
        msg.m_b09 = 5;
        msg.m_bStatus = 0xD;
    }
    cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
    return msg.m_bStatus == 0;
}

// retail 822FF800 - PROVISIONAL name: sends the request and notifies the owner's vehicle
bool sub_822FF800(char* pThis)
{
    unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
    bool bResult;
    if (((pOwner[0x120] & 0x80) || (pOwner[0x120] & 0x40)) && (pOwner[0x49B] & 0x40))
        bResult = sub_822FF8D0(pThis) != 0;
    else
        bResult = AI_cBaseActionIF_DispatchMsg1_822FE988(pThis);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pBody + 0x141C);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        char* pSub = *(char**)(pBody + 0x141C) != 0 ? *(char**)(pBody + 0x141C) - 0x20 : 0;
        ((void (*)(char*, int, int, int))VSLOT(pSub, 0x118))(pSub, 6, 0x12, 3);
    }
    return bResult;
}

// retail 822FF770 - PROVISIONAL name: releases handlers and enters state 82E52A69
char sub_822FF770(char* pThis)
{
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A69)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A69;
        *(void**)(pThis + 8) = (void*)sub_822FFC88;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pOwner[0x49F] = 0x1A;
        *(unsigned short*)(pOwner + 0x116) = nId;
    }
    return 1;
}

extern char sub_822FB3F0(char* pThis);                           // retail 822FB3F0

// retail 822FA968 - PROVISIONAL name: handles the pending action event
void sub_822FA968(char* pThis, char* pEvent)
{
    switch ((unsigned char)pEvent[0xA])
    {
    case 1:
        if (((unsigned char (*)(char*, int))VSLOT(pThis, 0x54))(pThis, 1) || (pEvent[0xB] & 0x40))
        {
            AI_cBaseActionIF_Enter2A5E_822FAAD8(pThis);
            pEvent[0xA] = 0;
        }
        break;
    case 2:
        if (((unsigned char (*)(char*, int))VSLOT(pThis, 0x54))(pThis, 1) || (pEvent[0xB] & 0x40))
        {
            AI_cBaseActionIF_Enter2A5F_822FAB90(pThis);
            pEvent[0xA] = 0;
        }
        break;
    case 3:
        if (((unsigned char (*)(char*, int))VSLOT(pThis, 0x54))(pThis, 1) || (pEvent[0xB] & 0x40))
        {
            sub_822FAC48(pThis);
            pEvent[0xA] = 0;
        }
        break;
    case 4:
        if (((unsigned char (*)(char*, int))VSLOT(pThis, 0x54))(pThis, 1) || (pEvent[0xB] & 0x40))
        {
            sub_822FAD00(pThis);
            pEvent[0xA] = 0;
        }
        break;
    }
}

// retail 822FB108 - PROVISIONAL name: runs the pending stage, then the one-shot callback
void sub_822FB108(char* pThis)
{
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if ((*(char**)(*(char**)(pThis + 0x10) + 0x104))[0xBB] & 1)
        {
            if (sub_822FB3F0(pThis))
                *(short*)(pThis + 0x1A) = 0;
        }
        else
        {
            sub_822FB3F0(pThis);
            sub_822FB5D0(pThis);
            sub_822FBBC8(pThis);
            ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
            *(short*)(pThis + 0x1A) = 0;
        }
        break;
    case 2:
        if (sub_822FB5D0(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    case 3:
        if (sub_822FBBC8(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    case 4:
        *(short*)(pThis + 0x1A) = sub_822FBC88(pThis) ? 0 : 5;
        break;
    case 5:
        if (AI_cBaseActionIF_DispatchMsg1_822FE988(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    }
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void (*)())*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 822FECC0 - PROVISIONAL name: runs the pending stage, then the one-shot callback
void sub_822FECC0(char* pThis)
{
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if ((*(char**)(*(char**)(pThis + 0x10) + 0x104))[0xBB] & 1)
        {
            if (sub_822FF770(pThis))
                *(short*)(pThis + 0x1A) = 0;
        }
        else
        {
            sub_822FF770(pThis);
            sub_822FF800(pThis);
            ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
            *(short*)(pThis + 0x1A) = 0;
        }
        break;
    case 2:
        if (sub_822FF800(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    case 3:
        *(short*)(pThis + 0x1A) = sub_822FF8D0(pThis) ? 0 : 4;
        break;
    case 4:
        if (AI_cBaseActionIF_DispatchMsg1_822FE988(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    }
    if (*(void**)(pThis + 0x1C) != 0)
    {
        ((void (*)())*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 822FD688 - PROVISIONAL name: releases the held object and notifies the owner's vehicle
char sub_822FD688(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pHeld = *(char**)(pOwner + 0x1A4);
    if (pThis[0x25] == 0)
    {
        cActionManager_Interrupt_822DB298(pOwner, pHeld);
        (*(char**)(pThis + 0x10))[0x121] |= 0x20;
        pThis[0x25] = 1;
    }
    char* pSession = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xC4);
    if (pSession != 0 && sub_822DEE38(pThis))
        cNetPlayerSession_SendPeerRecord98_82473DB8(
            *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0xC4), pHeld);
    *(short*)(pThis + 0x1A) = 6;
    ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    pThis[0x25] = 0;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pBody + 0x141C);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        char* pSub = *(char**)(pBody + 0x141C) != 0 ? *(char**)(pBody + 0x141C) - 0x20 : 0;
        ((void (*)(char*, int, int, int))VSLOT(pSub, 0x118))(pSub, 3, 4, 3);
    }
    return 0;
}

// retail 822FD7B0 - PROVISIONAL name: drops the attached object and picks the next stage
char sub_822FD7B0(char* pThis)
{
    if (sub_822DEE38(pThis))
        ((void (*)(char*, int, int, int))VSLOT(pThis, 0x5C))(pThis, *(int*)(*(char**)(pThis + 0x10) + 0x1A4), 2, 0);
    (*(char**)(pThis + 0x10))[0x121] &= 0xDF;
    (*(char**)(pThis + 0x10))[0x121] &= 0xBF;
    cActionManager_ClearAttachedObject_822DCD50(*(char**)(pThis + 0x10) + 0x120);
    *(int*)(*(char**)(pThis + 0x10) + 0x1A0) = 0;
    pThis[0x25] = 0;
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pBody + 0x141C);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        char* pSub = *(char**)(pBody + 0x141C) != 0 ? *(char**)(pBody + 0x141C) - 0x20 : 0;
        ((void (*)(char*, int, int, int))VSLOT(pSub, 0x118))(pSub, 3, 4, 2);
    }
    char* pOwner = *(char**)(pThis + 0x10);
    short nStage = 8;
    if (*(int*)(pOwner + 0x470) != 0 && !(pOwner[0x120] & 0x80) && (pOwner[0x120] & 0x10))
        nStage = 7;
    *(short*)(pThis + 0x1A) = nStage;
    ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
    return 0;
}

// retail 822FFB58 - PROVISIONAL name: triggers the state when the body and owner flags allow it
char sub_822FFB58(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!((unsigned char (*)(char*))VSLOT(pBody, 0xC4))(pBody))
        return 0;
    unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
    if (!(pOwner[0x49B] & 0x80) || (pOwner[0x121] & 0x10))
        return 0;
    char* pState = *(char**)(pOwner + 0x50);
    bool bBusy = false;
    if (pState != 0)
    {
        if (*(unsigned*)(pState + 0x20) & 0x40000000)
            bBusy = (*(unsigned char**)(pState + 0x10))[0x49E] != 0x45;
        else
            bBusy = *(int*)(*(char**)(pState + 0x10) + 0x110) != 0;
    }
    if (bBusy || ((pOwner[0x493] & 0x20) && !(pOwner[0x494] & 0x40))
        || (pOwner[0x121] & 0x20) || (pOwner[0x492] & 0x20))
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

// retail 82302388 - PROVISIONAL name: as 822FFB58, with the further input flags that block it
char sub_82302388(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!((unsigned char (*)(char*))VSLOT(pBody, 0xC4))(pBody))
        return 0;
    unsigned char* pOwner = *(unsigned char**)(pThis + 0x10);
    if (!(pOwner[0x49B] & 0x80) || (pOwner[0x121] & 0x10))
        return 0;
    char* pState = *(char**)(pOwner + 0x50);
    bool bBusy = false;
    if (pState != 0)
    {
        if (*(unsigned*)(pState + 0x20) & 0x40000000)
            bBusy = (*(unsigned char**)(pState + 0x10))[0x49E] != 0x45;
        else
            bBusy = *(int*)(*(char**)(pState + 0x10) + 0x110) != 0;
    }
    if (bBusy || ((pOwner[0x493] & 0x20) && !(pOwner[0x494] & 0x40))
        || (pOwner[0x121] & 0x20) || (pOwner[0x492] & 0x20)
        || (pOwner[0x495] & 2) || (pOwner[0x495] & 8) || (pOwner[0x495] & 1) || (pOwner[0x495] & 0x10)
        || (pOwner[0x495] & 4) || (pOwner[0x496] & 0x20) || (pOwner[0x496] & 2) || (pOwner[0x496] & 1)
        || (pOwner[0x491] & 0x40))
        return 0;
    if ((pOwner[0x490] & 1) && !sub_822B2DA0(*(char**)(pOwner + 0x104) + 0x540, 0))
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}
extern char sub_822FA4A0(char* pThis);                           // retail 822FA4A0
extern char sub_822FA5D0(char* pThis);                           // retail 822FA5D0
extern char sub_822FE238(char* pThis);                           // retail 822FE238
extern float Glob_82072F40Scale[];                               // retail 82072F40

// retail 822F9E58 - PROVISIONAL name: adds this state's fields to the sync checksum
void sub_822F9E58(char* pThis)
{
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x24));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x25));
    ACTION_CHECKSUM(pThis)->Add(*(float*)(pThis + 0x28));
    ACTION_CHECKSUM(pThis)->Add(*(int*)(pThis + 0x2C));
    ACTION_CHECKSUM(pThis)->Add(*(int*)(pThis + 0x34));
    ACTION_CHECKSUM(pThis)->Add(*(float*)(pThis + 0x38));
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
}

// retail 822FDAF0 - PROVISIONAL name: adds this state's fields to the sync checksum
void sub_822FDAF0(char* pThis)
{
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x2C));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x2D));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x2E));
    ACTION_CHECKSUM(pThis)->Add(*(float*)(pThis + 0x24));
    ACTION_CHECKSUM(pThis)->Add(*(int*)(pThis + 0x28));
    ACTION_CHECKSUM(pThis)->Add(*(int*)(pThis + 0x30));
    ACTION_CHECKSUM(pThis)->Add(*(unsigned char*)(pThis + 0x34));
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
}

// retail 822FA148 - PROVISIONAL name: per-frame update of the timed action at +0x38
void sub_822FA148(char* pThis, float fDelta)
{
    if ((*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x234D)) & 0x80)
        return;
    if (*(int*)(pThis + 0x34) == 0 && *(unsigned char*)(pThis + 0x24) == 0)
        return;
    if (*(float*)(pThis + 0x38) >= 0.0f)
    {
        *(float*)(pThis + 0x38) -= fDelta;
    }
    else if (*(int*)(pThis + 0x34) != 0)
    {
        *(float*)(pThis + 0x38) = 0.0f;
        *(int*)(pThis + 0x34) = 0;
        pThis[0x24] = 0;
        AI_cBaseActionIF_DispatchMsg9_822FADB8(pThis);
    }
    switch (*(int*)(pThis + 0x34))
    {
    case 1:
    case 2:
        if (!sub_822FA4A0(pThis))
        {
            if (*(int*)(pThis + 0x34) == 1)
            {
                char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
                sub_822B8DF0(pBody, *(unsigned char*)(pBody + 0x234D) >> 7, 1);
            }
            else if (*(int*)(pThis + 0x34) == 2)
            {
                char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
                sub_822B8DF0(pBody, *(unsigned char*)(pBody + 0x234D) >> 7, 0);
            }
            else
                return;
            *(float*)(pThis + 0x38) = 0.0f;
            *(int*)(pThis + 0x34) = 0;
        }
        break;
    case 3:
        if (!AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(pThis) && !AI_cBaseActionIF_QueryBody_822FA7C8(pThis))
        {
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            sub_822B8DF0(pBody, *(unsigned char*)(pBody + 0x234D) >> 7, 0);
            char* pObj = *(char**)(pThis + 0x30);
            *(float*)(pThis + 0x38) = 0.0f;
            *(int*)(pThis + 0x34) = 0;
            if (*(unsigned short*)(pObj + 4) != 0)
            {
                if (--*(short*)(pObj + 6) == 0)
                    ((void (*)(char*, int))VSLOT(pObj, 0))(pObj, 1);
            }
            *(char**)(pThis + 0x30) = 0;
        }
        else
        {
            *(float*)(pThis + 0x28) = Glob_82071FE0;
            *(int*)(pThis + 0x34) = 0;
            *(short*)(pThis + 0x1A) = 3;
        }
        break;
    }
}

// retail 822FA308 - PROVISIONAL name: per-frame update while holding a type 3 object
void sub_822FA308(char* pThis, float fDelta)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (!((*(unsigned char*)(*(char**)(pOwner + 0x104) + 0x234D)) & 0x80))
    {
        char* pHeld = *(char**)(pOwner + 0x1A4);
        if (((int (*)(char*))VSLOT(pHeld, 0x36C))(pHeld) == 3)
        {
            unsigned char bA = sub_822FA5D0(pThis);
            unsigned char bB = sub_822FA4A0(pThis);
            if (*(char**)(pThis + 4) == Glob_82E52A5E)
            {
                if (bA && !bB)
                {
                    *(float*)(pThis + 0x28) = Glob_82072F40Scale[0];
                    AI_cBaseActionIF_Enter2A5F_822FAB90(pThis);
                }
                else if (bA && bB)
                    AI_cBaseActionIF_DispatchMsg9_822FADB8(pThis);
            }
            else if (*(char**)(pThis + 4) == Glob_82E52A60)
            {
                if (*(float*)(pThis + 0x28) > 0.0f && !bB)
                {
                    *(float*)(pThis + 0x28) -= fDelta;
                    if (*(float*)(pThis + 0x28) <= 0.0f)
                    {
                        if (!bA && !AI_cBaseActionIF_IsMovingOrNotFlagged_822DF360(pThis) && !AI_cBaseActionIF_QueryBody_822FA7C8(pThis))
                        {
                            *(float*)(pThis + 0x28) = 0.0f;
                            sub_822FAD00(pThis);
                        }
                        else
                            *(float*)(pThis + 0x28) = Glob_82072F40Scale[0];
                    }
                }
                else if (bA && bB)
                    AI_cBaseActionIF_DispatchMsg9_822FADB8(pThis);
            }
        }
    }
    ((void (*)(char*, float))*(void**)(pThis + 8))(pThis, fDelta);
}

// retail 822FA4A0 - PROVISIONAL name: casts a ray upward from the body by the held object's height
char sub_822FA4A0(char* pThis)
{
    __declspec(align(16)) float vFrom[4] = { 0.0f, 0.0f, 0.0f };
    __declspec(align(16)) float vTo[4] = { 0.0f, 0.0f, 0.0f };
    __declspec(align(16)) float vPos[4];
    int aHit[12] = { 0 };
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x1A4);
    float fUp = ((float (*)(char*))VSLOT(pHeld, 0x19C))(pHeld) * Glob_82072F40Scale[0];
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x20;
    float* pPos = ((float* (*)(float*, char*))VSLOT(pSub, 0xC))(vPos, pSub);
    memcpy(vFrom, pPos, 16);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    vFrom[1] += ((float (*)(char*))VSLOT(pBody, 0x198))(pBody);
    memcpy(vTo, vFrom, 16);
    vTo[1] += fUp;
    return (char)TtcRayCast_CastSegment_82494600(vFrom, vTo, 0x28701, aHit, 0, 0, 0) != 0;
}

// retail 822FDD40 - PROVISIONAL name: runs the pending stage, then the one-shot callback
void sub_822FDD40(char* pThis)
{
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        if ((*(char**)(*(char**)(pThis + 0x10) + 0x104))[0xBB] & 1)
        {
            if (sub_822FE238(pThis))
                *(short*)(pThis + 0x1A) = 0;
        }
        else
        {
            sub_822FE238(pThis);
            sub_822FE448(pThis);
            sub_822FE800(pThis);
            ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
            *(short*)(pThis + 0x1A) = 0;
        }
        break;
    case 2:
        if (sub_822FE448(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    case 3:
        if (sub_822FE800(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    case 4:
        *(short*)(pThis + 0x1A) = sub_822FE8C0(pThis) ? 0 : 5;
        break;
    case 5:
        if (AI_cBaseActionIF_DispatchMsg1_822FE988(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    }
    if (*(void**)(pThis + 0x1C))
    {
        ((void (*)())*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 822FDFC0 - PROVISIONAL name: handles the pending action event
void sub_822FDFC0(char* pThis, char* pEvent)
{
    switch ((unsigned char)pEvent[0xA])
    {
    case 13:
        if (((unsigned char (*)(char*))VSLOT(pThis, 0x60))(pThis))
        {
            *(float*)(pThis + 0x24) = *(float*)(pEvent + 0xC);
            pThis[0x2D] = 0;
            *(short*)(pThis + 0x1A) = 1;
            ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
            pEvent[0xA] = 0;
        }
        break;
    case 14:
        if (((unsigned char (*)(char*))VSLOT(pThis, 0x60))(pThis))
        {
            pThis[0x2D] = 1;
            *(float*)(pThis + 0x24) = Glob_82BAE734[4];
            *(short*)(pThis + 0x1A) = 1;
            ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
            pEvent[0xA] = 0;
        }
        break;
    case 15:
        if ((*(unsigned int*)(pThis + 0x20) & 0x40000000) && pThis[0x2D])
        {
            *(float*)(pThis + 0x24) = *(float*)(pEvent + 0xC);
            pThis[0x2D] = 0;
            pEvent[0xA] = 0;
        }
        break;
    case 16:
        if ((*(unsigned int*)(pThis + 0x20) & 0x40000000) && pThis[0x2C] && pThis[0x2E] && *(unsigned short*)(pThis + 0x1A) != 3)
        {
            *(short*)(pThis + 0x1A) = 3;
            ((void (*)(char*))VSLOT(pThis, 0x1C))(pThis);
            pEvent[0xA] = 0;
        }
        break;
    }
}

extern char Glob_82E52A64[];                                    // retail 82E52A64 (state marker)
extern char Glob_82E52A65[];                                    // retail 82E52A65 (state marker)

// retail 822FBF60 - PROVISIONAL name: runs the pending stage (2..9), then the one-shot callback
void sub_822FBF60(char* pThis)
{
    switch (*(short*)(pThis + 0x1A))
    {
    case 2:
        if (*(char**)(pThis + 4) != Glob_82E52A64)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nId = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A64;
            pThis[0x25] = 0;
            *(void**)(pThis + 8) = (void*)sub_822FCF28;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pOwner[0x49E] = 0x33;
            *(unsigned short*)(pOwner + 0x114) = nId;
        }
        *(short*)(pThis + 0x1A) = 0;
        break;
    case 3:
        if (*(char**)(pThis + 4) != Glob_82E52A65)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A65;
            pThis[0x25] = 0;
            *(void**)(pThis + 8) = (void*)sub_822FCF98;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
        }
        *(short*)(pThis + 0x1A) = 0;
        break;
    case 4:
    {
        char* pOwner = *(char**)(pThis + 0x10);
        cActionManager_Interrupt_822DB298(pOwner, *(char**)(pOwner + 0x1A4));
        (*(char**)(pThis + 0x10))[0x121] |= 0x20;
        pThis[0x26] = 1;
        *(short*)(pThis + 0x1A) = 0;
        break;
    }
    case 5:
        if (sub_822FC808(pThis, 1))
            *(short*)(pThis + 0x1A) = 0;
        break;
    case 6:
    {
        pThis[0x27] = 1;
        char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pLink = *(char**)(pBody + 0x141C);
        if (pLink && pLink - 0x20)
        {
            char* pSub = *(char**)(pBody + 0x141C) ? *(char**)(pBody + 0x141C) - 0x20 : 0;
            ((void (*)(char*, int, int, int))VSLOT(pSub, 0x118))(pSub, 3, 4, 2);
        }
        char* pOwner = *(char**)(pThis + 0x10);
        if (*(int*)(pOwner + 0x470) != 0 && !(*(unsigned char*)(pOwner + 0x120) & 0x80) && (*(unsigned char*)(pOwner + 0x120) & 0x10))
            sub_822FCC78(pThis);
        else
            AI_cBaseActionIF_SendKind2Msg_822FCD20(pThis);
        *(short*)(pThis + 0x1A) = 0;
        break;
    }
    case 7:
        if (sub_822FCB70(pThis, 1))
            *(short*)(pThis + 0x1A) = 0;
        break;
    case 8:
        *(short*)(pThis + 0x1A) = sub_822FCC78(pThis) ? 0 : 9;
        break;
    case 9:
        if (AI_cBaseActionIF_SendKind2Msg_822FCD20(pThis))
            *(short*)(pThis + 0x1A) = 0;
        break;
    }
    if (*(void**)(pThis + 0x1C))
    {
        ((void (*)())*(void**)(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}
extern char Glob_82E52A62[];                                    // retail 82E52A62 (state marker)
extern char Glob_82E52A66[];                                    // retail 82E52A66 (state marker)
extern char Glob_82E52A68[];                                    // retail 82E52A68 (state marker)
class cNonGameBase;
extern void cActionManager_SetAttachedObject_822DCCF0(char* pThis, cNonGameBase* pObj, cNonGameBase* pOwner); // retail 822DCCF0
extern int ShapeCast_82496770(int a, int b, int unused, int c, int d, int e, int f, int g, float fRadius);
extern float Glob_8207169C;
extern float Glob_82072008;
extern float Glob_820EDDB0;
extern float Glob_82071F00;

// Releases the held object's handlers with a message picked by whether it is a type 2 object.
static __forceinline void SendHeldReleaseMsg(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(pOwner + 0x493) & 0x80)
    {
        char* pHeld = *(char**)(pOwner + 0x1A4);
        unsigned char bType2 = 0;
        if (pHeld)
            bType2 = ((int (*)(char*))VSLOT(pHeld, 0x36C))(pHeld) == 2;
        pOwner = *(char**)(pThis + 0x10);
        if (bType2)
        {
            sActionMsg msg;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            *(float*)&msg.m_n0C = Glob_820722DC;
            msg.m_pType = Glob_82089DCC;
            msg.m_b08 = 9;
            msg.m_bStatus = 0xC;
            msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
            cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
            msg.m_pType = Glob_8208B0FC;
        }
        else
        {
            sActionMsg msg;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            *(float*)&msg.m_n0C = Glob_820722DC;
            msg.m_pType = Glob_82089DCC;
            msg.m_b08 = 9;
            msg.m_bStatus = 0xA;
            msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
            cActionManager_SendMessage_822D67C0(pOwner, &msg, 0x13);
            char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            char* pSub = ((char* (*)(char*))VSLOT(pBody, 0x448))(pBody) + 0xC0;
            *(float*)(pSub + 0x974) = Glob_820722DC;
            *(unsigned char*)(pSub + 0x98C) |= 0x20;
            msg.m_pType = Glob_8208B0FC;
        }
    }
}

// retail 822FB3F0 - PROVISIONAL name: releases the held object's handlers and enters the 82E52A62 state
char sub_822FB3F0(char* pThis)
{
    SendHeldReleaseMsg(pThis);
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    char* pOwner = *(char**)(pThis + 0x10);
    cActionManager_Interrupt_822DB298(pOwner, *(char**)(pOwner + 0x1A4));
    if (*(char**)(pThis + 4) != Glob_82E52A62)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A62;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pOwner[0x49F] = 0x19;
        *(unsigned short*)(pOwner + 0x116) = nId;
    }
    return 0;
}

// retail 822FE238 - PROVISIONAL name: releases the held object's handlers and enters the 82E52A68 state
char sub_822FE238(char* pThis)
{
    SendHeldReleaseMsg(pThis);
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x1A4);
    if (((int (*)(char*))VSLOT(pHeld, 0x36C))(pHeld) == 3)
        pThis[0x34] = 1;
    cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A68)
    {
        ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A68;
        *(void**)(pThis + 8) = (void*)sub_822FEAC8;
        *(void**)(pThis + 0xC) = (void*)sub_822FEAF8;
        pOwner[0x49F] = 0x16;
        *(unsigned short*)(pOwner + 0x116) = nId;
        *(int*)(*(char**)(pThis + 0x10) + 0x1B4) = 4;
        if (pThis[0x34])
            *(int*)(pThis + 0x30) = 1;
    }
    return 1;
}

// retail 822FD4A0 - PROVISIONAL name: attaches the object to the owner and enters the 82E52A66 state
char sub_822FD4A0(char* pThis, char* pObj)
{
    if (pObj
        && ((unsigned char (*)(char*, int))VSLOT(pObj + 0x34, 4))(pObj + 0x34, Glob_83098230)
        && !((unsigned char (*)(char*))VSLOT(pObj, 0x214))(pObj))
    {
        (*(char**)(pThis + 0x10))[0x121] |= 0x40;
        char* pOwner = *(char**)(pThis + 0x10);
        char* pData = pOwner + 0x120;
        char* pBody = *(char**)(pOwner + 0x104);
        cActionManager_ClearAttachedObject_822DCD50(pData);
        cActionManager_SetAttachedObject_822DCCF0(pData, (cNonGameBase*)pObj, (cNonGameBase*)pBody);
        pOwner = *(char**)(pThis + 0x10);
        *(int*)(pOwner + 0x1A0) = ((int (*)(char*))VSLOT(pObj, 0x36C))(pObj);
        pOwner = *(char**)(pThis + 0x10);
        if ((*(unsigned char*)(pOwner + 0x120) & 0x80) || (*(unsigned char*)(pOwner + 0x120) & 0x40))
        {
            sActionMsg msg;
            msg.m_n04 = 0;
            msg.m_b10 = 0;
            *(float*)&msg.m_n0C = Glob_820722DC;
            msg.m_pType = Glob_82089DF0;
            msg.m_b08 = 8;
            msg.m_b09 = 5;
            msg.m_bStatus = 0xD;
            msg.m_b0B = (msg.m_b0B & 0x1F) | 0xE0;
            cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
            (*(char**)(pThis + 0x10))[0x120] |= 0x10;
            msg.m_pType = Glob_8208B0FC;
        }
        cActionManager_ReleaseHandlersB_822DB8B8(*(char**)(pThis + 0x10));
        pThis[0x25] = 0;
        if (*(char**)(pThis + 4) != Glob_82E52A66)
        {
            ((void (*)(char*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A66;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
        }
        *(short*)(pThis + 0x1A) = 0;
        ((void (*)(char*, char*, int, int, int))VSLOT(pThis, 0x58))(pThis, *(char**)(*(char**)(pThis + 0x10) + 0x1A4), 1, 0, 1);
        return 0;
    }
    sub_822FD7B0(pThis);
    *(short*)(pThis + 0x1A) = 0;
    return 0;
}

// retail 822FA5D0 - PROVISIONAL name: sweeps a sphere along the body's facing to test the held object's reach
char sub_822FA5D0(char* pThis)
{
    __declspec(align(16)) float vFrom[4] = { 0.0f, 0.0f, 0.0f };
    __declspec(align(16)) float vTo[4] = { 0.0f, 0.0f, 0.0f };
    __declspec(align(16)) float vDir[4] = { 0.0f, 0.0f, 0.0f };
    __declspec(align(16)) float vPos[4];
    int aHit[12] = { 0 };
    char* pHeld = *(char**)(*(char**)(pThis + 0x10) + 0x1A4);
    float fReach = ((float (*)(char*))VSLOT(pHeld, 0x19C))(pHeld);
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fHeight = ((float (*)(char*))VSLOT(pBody, 0x198))(pBody);
    float fRadius = Glob_8207169C;
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fLimit = fHeight * Glob_8207047C * Glob_82072008;
    float fSpeed = *(float*)(pBody + 0x530);
    if (fSpeed > ((float (*)(char*))VSLOT(pBody, 0x48C))(pBody))
        fRadius = Glob_82071F00;
    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x20;
    float* pPos = ((float* (*)(float*, char*))VSLOT(pSub, 0xC))(vPos, pSub);
    memcpy(vFrom, pPos, 16);
    pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    vFrom[1] += fHeight * Glob_820EDDB0;
    char* pMtx = ((char* (*)(char*))VSLOT(pBody, 0x150))(pBody);
    memcpy(vDir, pMtx + 0x20, 16);
    for (int i = 0; i < 4; ++i)
        vDir[i] = vFrom[i] + vDir[i] * fRadius;
    memcpy(vTo, vDir, 16);
    if (fReach > fLimit)
        fReach = fLimit;
    return (char)ShapeCast_82496770((int)vFrom, (int)vTo, 0, 0x28701, (int)aHit, 0, 0, 0, fReach) != 0;
}

extern char* cCharacterController_QueueMotionSimple_822A8ED8(float fA, float fB);
extern int sub_82496AA8(int pStart, int pEnd, int nFilter, int pHit, int n5, int pBody, int* pShape, int n8); // retail 82496AA8

// retail 823075C8 - PROVISIONAL name: sweeps the body's motion shape from fUp above to fDown below pVec; writes the hit point back
char sub_823075C8(char* pThis, float* pVec, float fUp, float fDown)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float aPos[4];
    aPos[0] = pVec[0];
    aPos[1] = pVec[1];
    aPos[2] = pVec[2];
    aPos[3] = 1.0f;
    float aStart[4];
    float aEnd[4];
    for (int i = 0; i < 4; i++)
    {
        aStart[i] = aPos[i] + g_v8306F4A0[i] * fUp;
        aEnd[i] = aPos[i] - g_v8306F4A0[i] * fDown;
    }
    float aHit[12];
    aHit[4] = aHit[5] = aHit[6] = g_f820722DC;
    aHit[8] = aHit[9] = aHit[10] = g_f820722DC;
    float fRadius = *(float*)(pBody + 0x6D0);
    char* pShape = cCharacterController_QueueMotionSimple_822A8ED8(sub_82298430(pBody), fRadius);
    int nHit = sub_82496AA8((int)aStart, (int)aEnd, 0x217AFF57, (int)aHit, 0, (int)pBody, (int*)pShape, 0);
    if (*(unsigned short*)(pShape + 4) != 0)
    {
        short nRefs = (short)(*(unsigned short*)(pShape + 6) - 1);
        *(short*)(pShape + 6) = nRefs;
        if (nRefs == 0)
            (*(void (**)(char*, int))*(void**)pShape)(pShape, 1);
    }
    if ((unsigned char)nHit == 0)
        return 0;
    pVec[0] = aHit[8];
    pVec[1] = aHit[9];
    pVec[2] = aHit[10];
    pVec[3] = aHit[11];
    return 1;
}

// Virtuals of the action-state tables 8208D278 / 8208D3A0 / 8208D420 / 8208D488 (all names PROVISIONAL)
extern char Glob_82E52A55_State[];              // retail 82E52A55 (state id)
extern char Glob_82E52A4C_State[];              // retail 82E52A4C (state id)
void AI_cBaseActionIF_Update_822ED5D0(char* pThis); // retail 822ED5D0 (state update)
extern char Glob_82E52A5D_State[];              // retail 82E52A5D (state id)
extern void cCwTransCharacterWrapper_Slot27_822DEFD0(char* pThis); // retail 822DEFD0

// retail 822E04C0: table 8208D278 slot 8
void AI_cBaseActionIF_FilterFlags_822E04C0(char* pThis, unsigned char* pFlags)
{
    if (!pThis[0x6E])
    {
        if (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x495) & 0x10)
            pFlags[8] &= ~0x20;
    }
    else if (pThis[0x6D])
    {
        pFlags[0] |= 0x80;
    }
}

// retail 822EB3E0: table 8208D420 slot 8
void AI_cBaseActionIF_FilterFlags_822EB3E0(char* pThis, unsigned char* pFlags)
{
    pFlags[5] |= 0x21;
    if (*(float*)(pThis + 0x28) < *(const float*)0x82072F40)
        pFlags[9] &= ~0x10;
    if (*(char**)(pThis + 4) == Glob_82E52A4C_State)
        pFlags[8] &= ~4;
    pFlags[4] |= 1;
    pFlags[9] &= ~0x24;
    pFlags[0xA] &= ~0x20;
    pFlags[0xB] &= ~0x20;
    pFlags[0xC] &= ~0x40;
}

// retail 822EB478: table 8208D420 slot 9
void AI_cBaseActionIF_UpdateReady_822EB478(char* pThis)
{
    char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    bool bOver = *(float*)(pChar + 0x530) > *(float*)(*(char**)(pChar + 0x4D0) + 0x1D0);
    pThis[0x2C] = !bOver;
}

// retail 822EB4B0: table 8208D420 slot 10
void AI_cBaseActionIF_Advance_822EB4B0(char* pThis, float fDelta)
{
    float fValue;
    if (*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40)
        fValue = g_fTbl_82BAE734[4];
    else
        fValue = *(float*)(pThis + 0x28) + fDelta;
    *(float*)(pThis + 0x28) = fValue;
    (*(void (**)(char*))(pThis + 8))(pThis);
}

// retail 822EB4F0: table 8208D420 slot 13
void AI_cBaseActionIF_OnRequest_822EB4F0(char* pThis, char* pMsg)
{
    typedef bool (*tCan)(char*);
    short nState;
    int nKind = *(int*)(pMsg + 0x1C);
    if (nKind == 9)
    {
        if (!(*(tCan**)pThis)[24](pThis))
            return;
        nState = 1;
    }
    else if (nKind == 0xA)
    {
        if (!(*(tCan**)pThis)[24](pThis))
            return;
        nState = 2;
    }
    else
    {
        return;
    }
    *(short*)(pThis + 0x1A) = nState;
    (*(void (***)(char*))pThis)[7](pThis);
    pMsg[0xA] = 0;
    *(int*)(pMsg + 0x1C) = 0;
}

// retail 822ECAE0: table 8208D3A0 slot 7
void AI_cBaseActionIF_RunPending_822ECAE0(char* pThis)
{
    typedef bool (*tCan)(char*);
    bool bDone = false;
    short nState = *(short*)(pThis + 0x1A);
    if (nState == 1)
        bDone = (*(tCan**)pThis)[24](pThis);
    else if (nState == 2)
        bDone = AI_cBaseActionIF_SendKind8_822ECDE0(pThis);
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
    if (*(void (**)())(pThis + 0x1C) != 0)
    {
        (*(void (**)())(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 822ECB70: table 8208D3A0 slot 11
void AI_cBaseActionIF_Refresh_822ECB70(char* pThis)
{
    if (*(char**)(pThis + 4) == Glob_82E52A55_State &&
        !(*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x53C) & 0x40))
    {
        *(short*)(pThis + 0x1A) = 2;
    }
    (*(void (***)(char*))pThis)[20](pThis);
}

// retail 822ECBC0: table 8208D3A0 slot 8
void AI_cBaseActionIF_FilterFlags_822ECBC0(char* pThis, unsigned char* pFlags)
{
    pFlags[5] |= 0x30;
    pFlags[0xA] &= ~0x20;
    pFlags[8] &= ~0x28;
    pFlags[9] &= ~0x30;
}

// retail 822ECBF8: table 8208D3A0 slot 13
void AI_cBaseActionIF_OnRequest_822ECBF8(char* pThis, char* pMsg)
{
    typedef bool (*tCan)(char*);
    switch (*(int*)(pMsg + 0x1C))
    {
    case 1:
        if (*(unsigned int*)(pThis + 0x20) >> 30 & 1)
            pThis[0x50] = 0;
        break;
    case 2:
        if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) && *(unsigned short*)(pThis + 0x1A) == 0)
        {
            *(short*)(pThis + 0x1A) = 2;
            *(int*)(pMsg + 0x1C) = 0;
            pMsg[0xA] = 0;
        }
        break;
    case 3:
        if ((*(tCan**)pThis)[31](pThis))
        {
            *(short*)(pThis + 0x1A) = 1;
            (*(void (***)(char*))pThis)[7](pThis);
            *(int*)(pMsg + 0x1C) = 0;
            pMsg[0xA] = 0;
        }
        break;
    }
}

// retail 822ECCD8: table 8208D3A0 slot 14
void AI_cBaseActionIF_OnEvent_822ECCD8(char* pThis, int* pKind, int nId, short nPhase)
{
    if (*pKind == 1 && nId == 0x1C && (nPhase == -1 || nPhase == 2))
    {
        *(short*)(pThis + 0x1A) = 2;
        (*(void (***)(char*))pThis)[7](pThis);
        *pKind = 0;
    }
}

// retail 822F9B28: table 8208D488 slot 14
void AI_cBaseActionIF_OnEvent_822F9B28(char* pThis, int* pKind, int nId, short nPhase)
{
    if (*pKind == 1 && nId >= 0x35 && nId <= 0x36 && (nPhase == -1 || nPhase == 2))
    {
        *(short*)(pThis + 0x1A) = 2;
        (*(void (***)(char*))pThis)[7](pThis);
        *pKind = 0;
    }
}

// retail 822F9AD8: table 8208D488 slot 8
void AI_cBaseActionIF_FilterFlags_822F9AD8(char* pThis, unsigned char* pFlags)
{
    pFlags[6] &= ~0x80;
    pFlags[0xA] &= ~0x80;
    pFlags[0xC] &= ~1;
    pFlags[8] &= ~0x60;
    pFlags[9] &= ~0x14;
    pFlags[0xB] &= ~0x40;
}

// retail 822ECD48: table 8208D3A0 slot 24: switches to the 82E52A55 state
int AI_cBaseActionIF_EnterState_822ECD48(char* pThis)
{
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A55_State)
    {
        (*(void (**)(char*))(pThis + 0xC))(pThis);
        unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A55_State;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822ED5D0;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x1C;
        *(unsigned short*)(pOwner + 0x114) = nSerial;
    }
    pThis[0x50] = 1;
    return 1;
}

// retail 822EB5A8: table 8208D420 slot 14
void AI_cBaseActionIF_OnEvent_822EB5A8(char* pThis, int* pKind, int nId, short nPhase)
{
    unsigned char nCode;
    if (*pKind != 1)
        return;
    switch (nId)
    {
    case 0x28:
        if (nPhase != -1)
            return;
        nCode = 0x2A;
        break;
    case 0x29:
        if (nPhase == -1 || nPhase == 2)
        {
            *(short*)(pThis + 0x1A) = AI_cBaseActionIF_HasInput_822DF3F0(pThis) ? 3 : 4;
            (*(void (***)(char*))pThis)[7](pThis);
            *pKind = 0;
        }
        return;
    case 0x2A:
    case 0x2C:
        if (nPhase == -2)
            *(int*)(pThis + 0x24) = *(int*)(pThis + 0x24) + 1;
        return;
    case 0x2B:
        if (nPhase != -1)
            return;
        nCode = 0x2C;
        break;
    default:
        return;
    }
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
    *(unsigned char*)(pOwner + 0x49E) = nCode;
    *(unsigned short*)(pOwner + 0x114) = nSerial;
    *pKind = 0;
}

// retail 822F9A18: table 8208D488 slot 3 - state hash
void AI_cBaseActionIF_Hash_822F9A18(char* pThis)
{
    char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    int nValue = (unsigned char)pThis[0x60];
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    nValue = (unsigned char)pThis[0x61];
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    nValue = (unsigned char)pThis[0x50];
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
}

// retail 822F9BA0: table 8208D488 slot 24: switches to the 82E52A5D state
int AI_cBaseActionIF_EnterState_822F9BA0(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    pThis[0x60] = (*(unsigned char*)(pOwner + 0x496) >> 6) & 1;
    char* pLink = *(char**)(pOwner + 0x50);
    pThis[0x61] = pLink != 0 ? pLink[0x1D1] : 0;
    cActionManager_ReleaseHandlersA_822DB7E8(pOwner);
    pThis[0x50] = 1;
    if (*(char**)(pThis + 4) != Glob_82E52A5D_State)
    {
        (*(void (**)(char*))(pThis + 0xC))(pThis);
        unsigned char bAlt = pThis[0x60];
        *(char**)(pThis + 4) = Glob_82E52A5D_State;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
        char* pChar = *(char**)(pThis + 0x10);
        *(unsigned short*)(pChar + 0x114) = nSerial;
        if (bAlt)
            *(unsigned char*)(pChar + 0x49E) = 0x36;
        else
            *(unsigned char*)(pChar + 0x49E) = 0x35;
    }
    return 1;
}

// retail 822EBBB0: table 8208D420 slot 19: resets the action
void AI_cBaseActionIF_Reset_822EBBB0(char* pThis)
{
    pThis[0x2C] = 0;
    *(int*)(pThis + 0x24) = *(const int*)&g_fTbl_82BAE734[0];
    *(float*)(pThis + 0x28) = g_fTbl_82BAE734[4];
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822F9D30: table 8208D488 slot 31
char AI_cBaseActionIF_CanStart_822F9D30(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(pOwner + 0x499) & 0x20)
    {
        char* pOther = *(char**)(pOwner + 0x50);
        bool bBusy = false;
        if (pOther != 0)
        {
            char* pState = *(char**)(pOther + 0x10);
            if (*(unsigned int*)(pOther + 0x20) >> 30 & 1)
                bBusy = *(unsigned char*)(pState + 0x49E) != 0x45;
            else
                bBusy = *(int*)(pState + 0x110) != 0;
        }
        if (bBusy)
            return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
    }
    return 0;
}

// retail 823087C0: table 8208C050 slot 3
void AI_cBaseActionIF_Hash_823087C0(char* pThis)
{
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
    int nValue = *(int*)(pThis + 0x28);
    char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)(unsigned int)nValue + *(double*)(pSum + 0x38);
}

// retail 82309D30: table 8208C0B0 slot 3
void AI_cBaseActionIF_Hash_82309D30(char* pThis)
{
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
    int nValue = *(int*)(pThis + 0x2C);
    char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)(unsigned int)nValue + *(double*)(pSum + 0x38);
}

extern char Glob_82E52A23_State[];
extern void sub_82303128(char* pThis, int* pKind, int nId, short nPhase);
extern bool AI_cBaseActionIF_BeginStage_822E9C98(char* pThis);
extern bool AI_cBaseActionIF_BeginStage_822E9D48(char* pThis);
extern bool AI_cBaseActionIF_BeginStage_822E9DF8(char* pThis);

// retail 822E0190: table 8208C308 slot 8
void AI_cBaseActionIF_FilterFlags_822E0190(char* pThis, unsigned char* pFlags)
{
    if (*(char**)(pThis + 4) == Glob_82E52A23_State)
        pFlags[8] &= ~0x40;
    AI_cBaseActionIF_SetChangeOutFlags_82302F30(pThis, pFlags);
}

// retail 822DFE20: table 8208C308 slot 14
void AI_cBaseActionIF_OnEvent_822DFE20(char* pThis, int* pKind, int nId, short nPhase)
{
    if (*pKind == 1 && nId == 0x63 && nPhase == -1)
    {
        char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        bool bResult = (*(bool (***)(char*))pCharacter)[49](pCharacter);
        *(short*)(pThis + 0x1A) = bResult ? 3 : 2;
        (*(void (***)(char*))pThis)[7](pThis);
        *pKind = 0;
    }
    sub_82303128(pThis, pKind, nId, nPhase);
}

struct cActionStateBits24
{
    unsigned char bBit0 : 1;
    unsigned char bBit1 : 1;
    unsigned char bBit2 : 1;
};

struct cActionOutBits1
{
    unsigned char bBit0 : 1;
    unsigned char bBit1 : 1;
    unsigned char bBit2 : 1;
    unsigned char bBit3 : 1;
};

// retail 822E9A98: table 8208C178 slot 8
void AI_cBaseActionIF_FilterFlags_822E9A98(char* pThis, unsigned char* pFlags)
{
    cActionStateBits24* pState = (cActionStateBits24*)(pThis + 0x24);
    cActionOutBits1* pOut = (cActionOutBits1*)(pFlags + 1);
    pOut->bBit0 = pState->bBit0;
    pOut->bBit2 = pState->bBit1;
    pOut->bBit3 = pState->bBit2;
}

// retail 822E97C8: table 8208C178 slot 3
void AI_cBaseActionIF_Hash_822E97C8(char* pThis)
{
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
    cActionStateBits24* pState = (cActionStateBits24*)(pThis + 0x24);
    {
        unsigned char nValue = pState->bBit0;
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = pState->bBit1;
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = pState->bBit2;
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
}

// retail 822E9C28: table 8208C178 slot 14
void AI_cBaseActionIF_OnEvent_822E9C28(char* pThis, int* pKind, int nId, short nPhase)
{
    if (*pKind == 1 && nId >= 0x15 && nId <= 0x16 && nPhase == -1)
    {
        *(short*)(pThis + 0x1A) = 6;
        (*(void (***)(char*))pThis)[7](pThis);
        *pKind = 0;
    }
}

// retail 822E9AE0: table 8208C178 slot 13
void AI_cBaseActionIF_OnRequest_822E9AE0(char* pThis, unsigned char* pRequest)
{
    switch (pRequest[0xA])
    {
    case 1:
        if (!(*(bool (***)(char*, int))pThis)[21](pThis, 1))
            return;
        AI_cBaseActionIF_BeginStage_822E9C98(pThis);
        break;
    case 2:
        if (!(*(bool (***)(char*, int))pThis)[21](pThis, 1))
            return;
        AI_cBaseActionIF_BeginStage_822E9D48(pThis);
        break;
    case 3:
        if (!(*(bool (***)(char*, int))pThis)[21](pThis, 1))
            return;
        AI_cBaseActionIF_BeginStage_822E9DF8(pThis);
        break;
    case 4:
        if (!(*(bool (***)(char*, int))pThis)[21](pThis, 1))
            return;
        {
            char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (*(float*)(pCharacter + 0x534) > *(float*)(*(char**)(pCharacter + 0x4D0) + 0x110))
                AI_cBaseActionIF_BeginStage_822E9D48(pThis);
            else
                AI_cBaseActionIF_BeginStage_822E9C98(pThis);
        }
        break;
    default:
        return;
    }
    pRequest[0xA] = 0;
}

extern char Glob_82E52A48_State[];
extern char Glob_82E52A49_State[];
extern char Glob_82E52A4A_State[];
extern void sub_822D9F68(char* pOwner, float fDelta, int nFlag);
bool AI_cBaseActionIF_IsDescending_822EAF10(char* pThis);

union cActionPos
{
    __int64 q[2];
    float f[4];
};

// PROVISIONAL name: the character's animation controller state at +0x524/+0x525
static inline bool AnimIsDriving(const unsigned char* pAnim)
{
    return pAnim[0x524] && !pAnim[0x525];
}

// retail 822EA338: table 8208C628 slot 3
void AI_cBaseActionIF_Hash_822EA338(char* pThis)
{
    {
        float nValue = *(float*)(pThis + 0x28);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = nValue + *(double*)(pSum + 0x38);
    }
    {
        float nValue = *(float*)(pThis + 0x2C);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = (unsigned char)pThis[0x30];
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = (unsigned char)pThis[0x31];
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = (unsigned char)pThis[0x32];
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = (unsigned char)pThis[0x33];
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
}

// retail 822EA478: table 8208C628 slot 4
void AI_cBaseActionIF_Exit_822EA478(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) & 0x40000000) && pThis[0x30])
    {
        char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        char* pTransform = (*(char* (***)(char*))pCharacter)[84](pCharacter);
        char* pOwner = *(char**)(pThis + 0x10);
        cActionPos vPos = *(cActionPos*)(pTransform + 0x30);
        sub_822D9F68(pOwner, *(float*)(pOwner + 0x1B0) - vPos.f[1], 0);
        pThis[0x30] = 0;
    }
    AI_cBaseActionIF_EnterState2A21_822DF0F8(pThis);
}

// retail 822EA7B0: table 8208C628 slot 8
void AI_cBaseActionIF_FilterFlags_822EA7B0(char* pThis, unsigned char* pFlags)
{
    pFlags[8] &= ~0x08;
    pFlags[0xA] &= ~0x20;
    pFlags[5] |= 0x24;
    pFlags[9] &= ~0x30;
    if (pThis[0x33])
        pFlags[0xB] &= ~0x20;
    char* pState = *(char**)(pThis + 4);
    if (pState != Glob_82E52A49_State && pState != Glob_82E52A4A_State)
    {
        pFlags[8] &= ~0x10;
        pFlags[0xA] &= ~0x08;
    }
    else
        pFlags[6] |= 0x80;
}

// retail 822EA858: table 8208C628 slot 9
void AI_cBaseActionIF_Update_822EA858(char* pThis, float fDeltaTime)
{
    if (*(char**)(pThis + 4) == Glob_82E52A48_State)
        return;
    char* pOwner = *(char**)(pThis + 0x10);
    if (pOwner[0x495] & 2)
        return;
    char* pCharacter = *(char**)(pOwner + 0x104);
    unsigned char* pAnim = *(unsigned char**)(pCharacter + 0x934);
    float fSpeed;
    if (pAnim && AnimIsDriving(pAnim))
        fSpeed = Glob_82BAE734[4];
    else
        fSpeed = *(float*)(pCharacter + 0x754);
    if (fSpeed > 0.0f)
    {
        fSpeed -= *(float*)(pThis + 0x24) * fDeltaTime * fSpeed;
        pAnim = *(unsigned char**)(pCharacter + 0x934);
        if (pAnim && AnimIsDriving(pAnim))
            return;
        *(float*)(pCharacter + 0x754) = fSpeed;
    }
}

// retail 822EA938: table 8208C628 slot 11
void AI_cBaseActionIF_PreUpdate_822EA938(char* pThis, int nArg)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pTransform = (*(char* (***)(char*))pCharacter)[84](pCharacter);
    cActionPos vPos = *(cActionPos*)(pTransform + 0x30);
    char* pOwner = *(char**)(pThis + 0x10);
    if (!pThis[0x30])
    {
        pOwner[0x122] &= ~0x10;
        pThis[0x30] = 1;
        *(float*)(*(char**)(pThis + 0x10) + 0x1B0) = vPos.f[1];
    }
    else if (!(*(float*)(pOwner + 0x1B0) >= vPos.f[1]))
        *(float*)(pOwner + 0x1B0) = vPos.f[1];
    if (*(char**)(pThis + 4) == Glob_82E52A48_State && AI_cBaseActionIF_IsDescending_822EAF10(pThis))
        *(short*)(pThis + 0x1A) = 2;
    (*(void (***)(char*, int))pThis)[20](pThis, nArg);
}

// retail 822EAB70: table 8208C628 slot 14
void AI_cBaseActionIF_OnEvent_822EAB70(char* pThis, int* pKind, int nId, short nPhase)
{
    if (*pKind != 1)
        return;
    if (nId == 0x1D)
    {
        if (nPhase != -1)
            return;
        char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        float* pVelocity = (*(float* (***)(char*))pCharacter)[47](pCharacter);
        if (!(pVelocity[1] > 0.0f) || ((*(char**)(*(char**)(pThis + 0x10) + 0x104))[0x53C] & 0x40))
        {
            *(short*)(pThis + 0x1A) = 2;
            (*(void (***)(char*))pThis)[7](pThis);
        }
    }
    else if (nId == 0x1E && nPhase == -1)
    {
        *(short*)(pThis + 0x1A) = 3;
        (*(void (***)(char*))pThis)[7](pThis);
    }
    else
        return;
    *pKind = 0;
}

// retail 822EB240: table 8208C628 slot 19
void AI_cBaseActionIF_Reset_822EB240(char* pThis)
{
    *(float*)(pThis + 0x24) = Glob_82BAE734[5];
    *(float*)(pThis + 0x28) = Glob_82BAE734[4];
    *(float*)(pThis + 0x2C) = Glob_82BAE734[4];
    pThis[0x30] = 0;
    pThis[0x31] = 0;
    pThis[0x32] = 0;
    pThis[0x33] = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822EAA30: table 8208C628 slot 13
void AI_cBaseActionIF_OnRequest_822EAA30(char* pThis, char* pRequest)
{
    switch (*(int*)(pRequest + 0x1C))
    {
    case 5:
        if ((*(bool (***)(char*))pThis)[24](pThis))
        {
            unsigned char nSide = (unsigned char)pRequest[0x1A];
            *(short*)(pThis + 0x1A) = 3;
            (*(void (***)(char*))pThis)[7](pThis);
            pThis[0x33] = nSide;
            *(int*)(pRequest + 0x1C) = 0;
            pRequest[0xA] = 0;
        }
        break;
    case 4:
        if ((*(bool (***)(char*))pThis)[24](pThis))
        {
            pThis[0x31] = pRequest[0x19];
            pThis[0x32] = pRequest[0x18];
            pThis[0x33] = pRequest[0x1A];
            *(float*)(pThis + 0x28) = *(float*)(pRequest + 0x10);
            *(float*)(pThis + 0x2C) = *(float*)(pRequest + 0x14);
            *(float*)(pThis + 0x24) = *(float*)(pRequest + 0xC);
            *(short*)(pThis + 0x1A) = AI_cBaseActionIF_IsDescending_822EAF10(pThis) ? 2 : 1;
            (*(void (***)(char*))pThis)[7](pThis);
            *(int*)(pRequest + 0x1C) = 0;
            pRequest[0xA] = 0;
        }
        break;
    case 1:
        if (*(unsigned int*)(pThis + 0x20) & 0x40000000)
            pThis[0x31] = 0;
        break;
    }
}

// retail 822EBC58: table 8208C690 slot 3
void AI_cBaseActionIF_Hash_822EBC58(char* pThis)
{
    {
        unsigned char nValue = (unsigned char)pThis[0x24];
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = (unsigned char)pThis[0x25];
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
}

struct cActionOutBits5
{
    unsigned char bBit0 : 1;
    unsigned char bBit1 : 1;
    unsigned char bBit2 : 1;
    unsigned char bBit3 : 1;
    unsigned char bBit4 : 1;
};

// retail 822EBEA0: table 8208C690 slot 8
void AI_cBaseActionIF_FilterFlags_822EBEA0(char* pThis, unsigned char* pFlags)
{
    pFlags[5] |= 0x20;
    ((cActionOutBits5*)(pFlags + 5))->bBit4 = !pThis[0x25];
    pFlags[0xA] &= ~0x20;
    if (!pThis[0x26])
    {
        pFlags[4] |= 1;
        pFlags[9] &= ~0x04;
        pFlags[0xC] &= ~0x41;
        pFlags[0xB] &= ~0x20;
    }
    if (!pThis[0x24])
        pFlags[8] &= ~0x40;
}

// retail 822EBF28: table 8208C690 slot 13
void AI_cBaseActionIF_OnRequest_822EBF28(char* pThis, char* pRequest)
{
    switch (*(int*)(pRequest + 0x1C))
    {
    case 8:
        if (!(*(bool (***)(char*))pThis)[24](pThis))
            return;
        *(short*)(pThis + 0x1A) = 3;
        break;
    case 7:
        if (!(*(bool (***)(char*))pThis)[24](pThis))
            return;
        *(short*)(pThis + 0x1A) = 2;
        break;
    case 6:
        if (!(*(bool (***)(char*))pThis)[24](pThis))
            return;
        *(short*)(pThis + 0x1A) = 1;
        break;
    default:
        return;
    }
    (*(void (***)(char*))pThis)[7](pThis);
    *(int*)(pRequest + 0x1C) = 0;
    pRequest[0xA] = 0;
}

// retail 822EC010: table 8208C690 slot 14
void AI_cBaseActionIF_OnEvent_822EC010(char* pThis, int* pKind, int nId, short nPhase)
{
    if (*pKind != 1)
        return;
    switch (nId)
    {
    case 0x20:
    case 0x21:
    case 0x22:
        if (nPhase == 9)
        {
            pThis[0x26] = 1;
            *pKind = 0;
            return;
        }
        if (nPhase == 2)
        {
            pThis[0x26] = 1;
            pThis[0x25] = 1;
            *pKind = 0;
            return;
        }
        if (nPhase != -1)
            return;
        *(short*)(pThis + 0x1A) = 4;
        break;
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
        if (nPhase == 9)
        {
            pThis[0x26] = 1;
            *pKind = 0;
            return;
        }
        if (nPhase != -1 && nPhase != 2)
            return;
        *(short*)(pThis + 0x1A) = 5;
        break;
    default:
        return;
    }
    (*(void (***)(char*))pThis)[7](pThis);
    *pKind = 0;
}

extern void sub_822E1A28(char* pThis, int nA, int nB);
extern void sub_822E1D20(char* pThis);
extern void sub_822BA470(char* pCharacter);

// retail 822E15E8: table 8208BEB0 slot 3
void AI_cBaseActionIF_Hash_822E15E8(char* pThis)
{
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
    char* pSum;
    {
    unsigned int nValue = *(unsigned int*)(pThis + 0x24);
    pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = *(float*)(pThis + 0x30) + *(double*)(pSum + 0x38);
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = *(float*)(pThis + 0x34) + *(double*)(pSum + 0x38);
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = *(float*)(pThis + 0x38) + *(double*)(pSum + 0x38);
    pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = *(float*)(pThis + 0x40) + *(double*)(pSum + 0x38);
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = *(float*)(pThis + 0x44) + *(double*)(pSum + 0x38);
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = *(float*)(pThis + 0x48) + *(double*)(pSum + 0x38);
    {
    short nValue = *(short*)(pThis + 0x50);
    pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
    unsigned char nValue = *(unsigned char*)(pThis + 0x54);
    pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
    short nValue = *(short*)(pThis + 0x52);
    pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
    *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
    *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
}

// retail 822E1850: table 8208BEB0 slot 14
void AI_cBaseActionIF_OnEvent_822E1850(char* pThis, int* pKind, int nId, short nPhase)
{
    if (*pKind == 0)
        return;
    switch (nPhase)
    {
    case 0x14:
        sub_822E1A28(pThis, 1, 0);
        break;
    case 0x15:
        sub_822E1A28(pThis, 1, 1);
        break;
    case 0x16:
        {
            char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (*(int*)(pCharacter + 0x934))
                sub_822BA470(pCharacter);
        }
        break;
    case 0x17:
        sub_822E1D20(pThis);
        break;
    default:
        return;
    }
    *pKind = 0;
}

// retail 822E82F0: table 8208B108 slot 21
char AI_cBaseActionIF_CanStart_822E82F0(char* pThis, unsigned char bCheckGround)
{
    if (bCheckGround && !((*(char**)(*(char**)(pThis + 0x10) + 0x104))[0x53C] & 0x40))
        return 0;
    if (!((*(char**)(pThis + 0x10))[0x499] & 0x80))
        return 0;
    return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
}

// retail 822E82C8: table 8208B108 slot 22
void AI_cBaseActionIF_Request_822E82C8(char* pThis, char* pTarget, int nArg1, int nArg2)
{
    if (pThis[0x54])
        return;
    pThis[0x55] = 1;
    pThis[0x54] = 0;
    AI_cBaseActionIF_TrySendBodyRequest_822DF2D8(pThis, pTarget, nArg1, nArg2, false);
}

// retail 822E5A58: table 8208B108 slot 16
void AI_cBaseActionIF_OnMessage_822E5A58(char* pThis, char* pMessage)
{
    pThis[0x54] = 1;
    pThis[0x53] = (char)*(int*)(pMessage + 4);
    pThis[0x4F] = (char)*(int*)(pMessage + 8);
    if (pMessage[0x20])
    {
        pThis[0x57] = 1;
        *(XMVECTOR*)(pThis + 0x30) = *(XMVECTOR*)(pMessage + 0x10);
    }
}

// retail 822F86F8: table 8208B168 slot 20
void AI_cBaseActionIF_WriteState_822F86F8(char* pThis, char* pOut)
{
    *(XMMATRIX*)(pOut + 0x50) = *(XMMATRIX*)(pThis + 0x1210);
    pOut[0x41] = pThis[0x1D1];
    pOut[0x42] = pThis[0x630];
}

// retail 822F2440: table 8208B168 slot 24
char AI_cBaseActionIF_CanStart_822F2440(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((pOwner[0x496] & 0x80) && (pOwner[0x499] & 1) && (pOwner[0x495] & 2))
        return AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
    return 0;
}

struct cActionInt3
{
    int x, y, z;
};

// retail 822F18A0: table 8208B168 slot 11
void AI_cBaseActionIF_PreUpdate_822F18A0(char* pThis)
{
    (*(void (***)(char*))pThis)[20](pThis);
    *(cActionInt3*)(*(char**)(*(char**)(pThis + 0x10) + 0x108) + 0x1C) = *(cActionInt3*)(pThis + 0x145C);
    *(cActionInt3*)(*(char**)(*(char**)(pThis + 0x10) + 0x108) + 0x10) = *(cActionInt3*)(pThis + 0x1450);
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    (*(void (***)(char*, char*))pCharacter)[43](pCharacter, pThis + 0x1120);
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    (*(void (***)(char*))pCharacter)[25](pCharacter);
}

// retail 822E3388: table 8208B108 slot 3
void AI_cBaseActionIF_Hash_822E3388(char* pThis)
{
    cCwTransCharacterWrapper_Slot27_822DEFD0(pThis);
    {
        unsigned char nValue = *(unsigned char*)(pThis + 0x55);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = *(unsigned char*)(pThis + 0x54);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = *(unsigned char*)(pThis + 0x53);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = *(unsigned char*)(pThis + 0x59);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = *(unsigned char*)(pThis + 0x5A);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned int nValue = *(unsigned int*)(pThis + 0x48);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
    {
        unsigned char nValue = *(unsigned char*)(pThis + 0x56);
        char* pSum = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x40;
        *(unsigned short*)(pSum + 0x4A) = *(unsigned short*)(pSum + 0x4A) + 1;
        *(double*)(pSum + 0x38) = (double)(__int64)nValue + *(double*)(pSum + 0x38);
    }
}

// PROVISIONAL name: intrusive safe-pointer node (+0 vtable, +4/+8 links, +0xC target); clearing
// unlinks it from the target's list
static inline void ActionSafePtr_Clear(char* pNode)
{
    if (*(int*)(pNode + 0xC))
    {
        *(char**)(*(char**)(pNode + 8) + 4) = *(char**)(pNode + 4);
        *(char**)(*(char**)(pNode + 4) + 8) = *(char**)(pNode + 8);
    }
    *(int*)(pNode + 0xC) = 0;
}

// retail 822ED250: table 8208D3A0 slot 19
void AI_cBaseActionIF_Reset_822ED250(char* pThis)
{
    *(XMVECTOR*)(pThis + 0x30) = *(XMVECTOR*)Glob_8306F480;
    ActionSafePtr_Clear(pThis + 0x40);
    pThis[0x50] = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822FF988: table 8208CAB8 slot 19
void AI_cBaseActionIF_Reset_822FF988(char* pThis)
{
    pThis[0x168] = 1;
    pThis[0x169] = 0;
    pThis[0x16A] = 0;
    for (int i = 0; i < 20; i++)
        ActionSafePtr_Clear(pThis + 0x28 + i * 0x10);
    *(int*)(pThis + 0x24) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 823020D8: table 8208CB20 slot 19
void AI_cBaseActionIF_Reset_823020D8(char* pThis)
{
    *(int*)(pThis + 0x34) = 0;
    pThis[0x17C] = 0;
    pThis[0x17D] = 0;
    pThis[0x180] = 0;
    pThis[0x181] = 0;
    pThis[0x182] = 0;
    pThis[0x17F] = 0;
    *(float*)(pThis + 0x24) = Glob_82BAE734[4];
    *(float*)(pThis + 0x28) = Glob_82BAE734[4];
    *(float*)(pThis + 0x2C) = Glob_82BAE734[4];
    *(int*)(pThis + 0x30) = *(int*)&Glob_82BAE734[0];
    pThis[0x17E] = 0;
    for (int i = 0; i < 20; i++)
        ActionSafePtr_Clear(pThis + 0x3C + i * 0x10);
    *(int*)(pThis + 0x38) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

extern bool AI_cBaseActionIF_BeginStage_822EB6D0(char* pThis);
extern bool AI_cBaseActionIF_BeginStage_822EB7C8(char* pThis);
extern bool AI_cBaseActionIF_SendStage_822EB8C0(char* pThis);
extern bool AI_cBaseActionIF_SendStage_822EB998(char* pThis);

// retail 822EB288: table 8208D420 slot 7: runs the pending stage, then the pending callback
void AI_cBaseActionIF_Update_822EB288(char* pThis)
{
    bool bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bDone = AI_cBaseActionIF_BeginStage_822EB6D0(pThis);
        break;
    case 2:
        bDone = AI_cBaseActionIF_BeginStage_822EB7C8(pThis);
        break;
    case 3:
        {
            char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            unsigned char* pAnim = *(unsigned char**)(pCharacter + 0x934);
            if (!(pAnim && pAnim[0x524] && !pAnim[0x525]))
                *(XMVECTOR*)(pCharacter + 0x750) = *(XMVECTOR*)Glob_8306F480;
            sActionMsg msg;
            msg.m_pType = Glob_8208B0FC;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_b0B &= 0x1F;
            msg.m_b08 = 7;
            msg.m_bStatus = 4;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
            bDone = msg.m_bStatus == 0;
        }
        break;
    case 4:
        bDone = AI_cBaseActionIF_SendStage_822EB8C0(pThis);
        break;
    case 5:
        bDone = AI_cBaseActionIF_SendStage_822EB998(pThis);
        break;
    default:
        bDone = false;
        break;
    }
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
    if (*(void (**)())(pThis + 0x1C))
    {
        (*(void (**)())(pThis + 0x1C))();
        *(int*)(pThis + 0x1C) = 0;
    }
}

// retail 822F0F08: table 8208B168 slot 19
void AI_cBaseActionIF_Reset_822F0F08(char* pThis)
{
    *(float*)(pThis + 0xD0) = Glob_820722DC;
    *(short*)(pThis + 0x1456) = 0;
    *(float*)(pThis + 0x130) = Glob_820722DC;
    *(pThis + 0x1458) = 0;
    *(float*)(pThis + 0x1390) = Glob_820722DC;
    *(short*)(pThis + 0x1454) = 0;
    *(float*)(pThis + 0x13E0) = Glob_820722DC;
    *(int*)(pThis + 0x1450) = 0;
    *(float*)(pThis + 0x1430) = Glob_820722DC;
    *(pThis + 0x1459) = 0;
    *(float*)(pThis + 0x190) = Glob_820722DC;
    *(pThis + 0x145A) = 0;
    *(float*)(pThis + 0x240) = Glob_820722DC;
    *(pThis + 0x145B) = 0;
    *(float*)(pThis + 0x330) = Glob_820722DC;
    *(short*)(pThis + 0x1462) = 0;
    *(float*)(pThis + 0x360) = Glob_820722DC;
    *(pThis + 0x1464) = 0;
    *(float*)(pThis + 0x390) = Glob_820722DC;
    *(short*)(pThis + 0x1460) = 0;
    *(float*)(pThis + 0x410) = Glob_820722DC;
    *(int*)(pThis + 0x145C) = 0;
    *(float*)(pThis + 0x5D0) = Glob_820722DC;
    *(pThis + 0x1465) = 0;
    *(float*)(pThis + 0x1088) = Glob_820722DC;
    *(pThis + 0x1466) = 0;
    *(float*)(pThis + 0x1078) = Glob_820722DC;
    *(pThis + 0x1467) = 0;
    *(float*)(pThis + 0x107C) = Glob_820722DC;
    *(pThis + 0x146C) = 0;
    *(float*)(pThis + 0x1074) = Glob_820722DC;
    *(pThis + 0x40) = 0;
    *(float*)(pThis + 0x1080) = Glob_820722DC;
    *(pThis + 0x24) = 0;
    *(float*)(pThis + 0x1084) = Glob_820722DC;
    *(pThis + 0x1D1) = 0;
    *(float*)(pThis + 0x1090) = Glob_820722DC;
    *(pThis + 0x291) = 0;
    *(pThis + 0x292) = 0;
    *(pThis + 0x2E0) = 0;
    *(pThis + 0x2E1) = 0;
    *(int*)(pThis + 0x3F0) = 0;
    *(pThis + 0x5D4) = 1;
    *(pThis + 0x5D5) = 0;
    *(pThis + 0x5D6) = 0;
    *(pThis + 0x5D7) = 0;
    *(pThis + 0x5D8) = 0;
    *(pThis + 0x5D9) = 0;
    *(pThis + 0x5DA) = 0;
    *(pThis + 0x630) = 0;
    *(pThis + 0x960) = 0;
    *(pThis + 0x108C) = 0;
    *(pThis + 0x961) = 0;
    *(pThis + 0x1095) = 0;
    *(pThis + 0x116C) = 0;
    *(pThis + 0x116D) = 0;
    *(pThis + 0x116E) = 0;
    *(pThis + 0x1290) = 0;
    *(pThis + 0x12F0) = 0;
    *(pThis + 0x12F1) = 0;
    *(pThis + 0x12F2) = 0;
    *(pThis + 0x12F3) = 1;
    *(pThis + 0x1D0) = 0;
    *(int*)(pThis + 0x1164) = 0;
    *(int*)(pThis + 0x1168) = 1000;
    *(pThis + 0x1162) = 1;
    *(pThis + 0x1160) = 0;
    *(pThis + 0x1161) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822E5FF8: table 8208B108 slot 19
void AI_cBaseActionIF_Reset_822E5FF8(char* pThis)
{
    pThis[0x57] = 0;
    *(XMVECTOR*)(pThis + 0x30) = *(XMVECTOR*)Glob_8306F480;
    *(float*)(pThis + 0x40) = 10000000.0f;
    pThis[0x4C] = 0;
    pThis[0x5D] = 0;
    pThis[0x5E] = 0;
    pThis[0x51] = 1;
    pThis[0x58] = 0;
    pThis[0x5B] = 0;
    pThis[0x55] = 0;
    pThis[0x54] = 0;
    pThis[0x50] = 0;
    pThis[0x53] = 0;
    pThis[0x52] = 0;
    pThis[0x59] = 0;
    pThis[0x5A] = 0;
    *(int*)(pThis + 0x48) = 0;
    g_uUnknown82E508A4 = g_uUnknown82E508A4 * 0x41C64E6D + 0x3039;
    unsigned nRnd = *(unsigned short*)&g_uUnknown82E508A4 & 0x7FFF;
    (&g_uUnknown82E508A4)[1] = 0;
    pThis[0x4E] = 0;
    *(int*)(pThis + 0x44) = 0;
    pThis[0x4F] = -1;
    pThis[0x5C] = 0;
    pThis[0x56] = 0;
    pThis[0x4D] = (char)(nRnd % 10 + 3);
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) &= ~0x08;
    char* pOwner = *(char**)(pThis + 0x10);
    char* pSub = pOwner + 0x120;
    char* pCharacter = *(char**)(pOwner + 0x104);
    char* pTable = *(char**)(pSub + 0x7C);
    if (pTable)
    {
        for (unsigned i = 0; i < 12; i++)
        {
            if (((char**)(pTable + 0x1170))[i] == pCharacter)
            {
                ((int*)pTable)[i + 0x45C] = 0;
                break;
            }
        }
        *(int*)(pSub + 0x7C) = 0;
    }
    *(int*)(*(char**)(pThis + 0x10) + 0x198) = 0;
    *(*(char**)(pThis + 0x10) + 0x12E) = -1;
    *(*(char**)(pThis + 0x10) + 0x12F) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

extern bool sub_822EC138(char* pThis);
extern bool sub_822EC2D8(char* pThis);
extern bool sub_822EC4E0(char* pThis);

// retail 822EBCE0: table 8208C690 slot 7
void AI_cBaseActionIF_Update_822EBCE0(char* pThis)
{
    bool bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bDone = sub_822EC138(pThis);
        break;
    case 2:
        bDone = sub_822EC2D8(pThis);
        break;
    case 3:
        bDone = sub_822EC4E0(pThis);
        break;
    case 4:
        {
            sActionMsg msg;
            msg.m_pType = Glob_82089DA8;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_b10 = 0;
            msg.m_f14 = Glob_820722DC;
            msg.m_b0B &= 0x1F;
            msg.m_bStatus = 1;
            msg.m_b08 = 2;
            msg.m_n0C = 1;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
            bDone = msg.m_bStatus == 0;
            msg.m_pType = Glob_8208B0FC;
        }
        break;
    case 5:
        {
            sActionMsg msg;
            msg.m_pType = Glob_8208B0FC;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_b0B &= 0x1F;
            msg.m_b08 = 7;
            msg.m_bStatus = 4;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
            bDone = msg.m_bStatus == 0;
            msg.m_pType = Glob_8208B0FC;
        }
        break;
    case 6:
        {
            sActionMsg msg;
            msg.m_pType = Glob_8208B0FC;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_b0B &= 0x1F;
            msg.m_b08 = 7;
            msg.m_bStatus = 3;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 5);
            bDone = msg.m_bStatus == 0;
            msg.m_pType = Glob_8208B0FC;
        }
        break;
    default:
        goto callback;
    }
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
callback:
    void (*pfn)() = *(void (**)())(pThis + 0x1C);
    if (pfn)
    {
        pfn();
        *(int*)(pThis + 0x1C) = 0;
    }
}

extern char Glob_82E52A45_State[];
void AI_cBaseActionIF_Update_822EA180(char* pThis);

// retail 822E98A0: table 8208C178 slot 7
void AI_cBaseActionIF_Update_822E98A0(char* pThis)
{
    bool bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bDone = AI_cBaseActionIF_BeginStage_822E9C98(pThis);
        break;
    case 2:
        bDone = AI_cBaseActionIF_BeginStage_822E9D48(pThis);
        break;
    case 3:
        if (!(*(unsigned*)(pThis + 0x20) & 0x40000000))
            cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
        if (*(char**)(pThis + 4) != Glob_82E52A45_State)
        {
            (*(void (**)(char*))(pThis + 0xC))(pThis);
            char* pOwner = *(char**)(pThis + 0x10);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            *(char**)(pThis + 4) = Glob_82E52A45_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EA180;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pOwner[0x49E] = 0x15;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
            *(unsigned char*)(pThis + 0x24) &= 0x1F;
        }
        bDone = true;
        break;
    case 4:
        bDone = AI_cBaseActionIF_BeginStage_822E9DF8(pThis);
        break;
    case 5:
        {
            sActionMsg msg;
            msg.m_pType = Glob_8208B0FC;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_b08 = 0xB;
            msg.m_bStatus = 5;
            msg.m_b0B = (msg.m_b0B & 0x1F) | 0x80;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 6);
            bDone = msg.m_bStatus == 0;
            msg.m_pType = Glob_8208B0FC;
        }
        break;
    case 6:
        {
            sActionMsg msg;
            msg.m_pType = Glob_82089DA8;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_b10 = 0;
            msg.m_f14 = Glob_820722DC;
            msg.m_b0B &= 0x1F;
            msg.m_bStatus = 1;
            msg.m_b08 = 2;
            msg.m_n0C = 1;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
            bDone = msg.m_bStatus == 0;
            msg.m_pType = Glob_8208B0FC;
        }
        break;
    default:
        goto callback;
    }
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
callback:
    void (*pfn)() = *(void (**)())(pThis + 0x1C);
    if (pfn)
    {
        pfn();
        *(int*)(pThis + 0x1C) = 0;
    }
}

extern char Glob_82E52A35_State[];
extern char Glob_82E52A3B_State[];
extern char Glob_82E52A3C_State[];
extern char Glob_82E52A3D_State[];
extern char Glob_82E52A3E_State[];
extern char Glob_82E52A3F_State[];
extern char Glob_82E52A40_State[];
extern char Glob_82E52A41_State[];
extern char Glob_82E52A42_State[];
extern char Glob_82E52A43_State[];
extern int CanProceed49C(char* pOwner);                  // retail 822DA230 (bool result)
bool AI_cBaseActionIF_Drop_822E5C28(char* pThis);
void AI_cBaseActionIF_Detach_822E6800(char* pThis, int nArg);
bool AI_cBaseActionIF_Launch_822E5D70(char* pThis);
bool AI_cBaseActionIF_Enter92_822E5F30(char* pThis);
void AI_cBaseActionIF_Attach_822E9658(char* pThis);
void AI_cBaseActionIF_Attach_822E9710(char* pThis);
void AI_cBaseActionIF_Update_822E97C0(char* pThis);

// retail 822E5A08 - PROVISIONAL name: entry byte-0x12E of the owner's +0x19C pointer array, 0 when out of range
char* AI_cBaseActionIF_GetTarget_822E5A08(char* pThis)
{
    if (*(int*)(*(char**)(pThis + 0x10) + 0x19C))
    {
        char* pOwner = *(char**)(pThis + 0x10);
        char* pSet = *(char**)(pOwner + 0x19C);
        int nIndex = *(unsigned char*)(pOwner + 0x12E);
        char** ppEnd = (char**)(pSet + 0xC30);
        if (*ppEnd - (pSet + 0xC30) - 0x10 >> 2 > nIndex)
            return *(char**)(pSet + (nIndex + 0x310) * 4);
    }
    return 0;
}

// retail 822E3518: table 8208B108 slot 7
void AI_cBaseActionIF_Update_822E3518(char* pThis)
{
    bool bDone;
    switch (*(short*)(pThis + 0x1A))
    {
    case 1:
        bDone = AI_cBaseActionIF_Drop_822E5C28(pThis);
        if (!bDone)
            AI_cBaseActionIF_Detach_822E6800(pThis, 0);
        break;
    case 2:
        bDone = AI_cBaseActionIF_Launch_822E5D70(pThis);
        break;
    case 3:
        if (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x10)
        {
            if (*(char**)(pThis + 4) != Glob_82E52A40_State)
            {
                (*(void (**)(char*))(pThis + 0xC))(pThis);
                *(char**)(pThis + 4) = Glob_82E52A40_State;
                *(void**)(pThis + 8) = (void*)sub_82299000;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                AI_cBaseActionIF_Attach_822E9658(pThis);
            }
        }
        bDone = true;
        break;
    case 4:
        if (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x10)
        {
            if (*(char**)(pThis + 4) != Glob_82E52A41_State)
            {
                (*(void (**)(char*))(pThis + 0xC))(pThis);
                *(char**)(pThis + 4) = Glob_82E52A41_State;
                *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822E97C0;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                AI_cBaseActionIF_Attach_822E9710(pThis);
            }
        }
        bDone = true;
        break;
    case 5:
        bDone = AI_cBaseActionIF_Enter92_822E5F30(pThis);
        break;
    default:
        goto callback;
    }
    if (bDone)
        *(short*)(pThis + 0x1A) = 0;
callback:
    void (*pfn)() = *(void (**)())(pThis + 0x1C);
    if (pfn)
    {
        pfn();
        *(int*)(pThis + 0x1C) = 0;
    }
}

static inline bool ActionIsState(char* pThis, const char* pState)
{
    return pState == *(char**)(pThis + 4);
}

static inline bool ActionCharacterFlag(char* pThis)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    return (*(bool (***)(char*))pCharacter)[49](pCharacter);
}

static inline int ActionBodyState(char* pThis)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    return (*(unsigned char* (***)(char*))pCharacter)[274](pCharacter)[0xB0];
}

// retail 822E5AB0: table 8208B108 slot 18
void AI_cBaseActionIF_OnRequest_822E5AB0(char* pThis, char* pMsg)
{
    if (pThis[0x53])
        return;
    if (ActionIsState(pThis, Glob_82E52A3E_State) || ActionIsState(pThis, Glob_82E52A3D_State)
        || ActionIsState(pThis, Glob_82E52A42_State) || ActionIsState(pThis, Glob_82E52A43_State))
    {
        if (ActionBodyState(pThis) == 0x8E || ActionBodyState(pThis) == 0x8D
            || ActionBodyState(pThis) == 0x92 || ActionBodyState(pThis) == 0x93)
        {
            pThis[0x55] = 1;
            pThis[0x54] = 1;
            pThis[0x53] = (char)*(int*)(pMsg + 4);
            if (pMsg[0x20])
            {
                pThis[0x57] = 1;
                *(XMVECTOR*)(pThis + 0x30) = *(XMVECTOR*)(pMsg + 0x10);
            }
        }
    }
}

// retail 822E4498: table 8208B108 slot 15
void AI_cBaseActionIF_OnRequest_822E4498(char* pThis, char* pArg)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (!(*(unsigned char*)(pOwner + 0x121) & 0x10))
        return;
    if (ActionIsState(pThis, Glob_82E52A3B_State) || ActionIsState(pThis, Glob_82E52A40_State)
        || ActionIsState(pThis, Glob_82E52A41_State))
        return;
    if (!(char)CanProceed49C(pOwner))
        return;
    if (pThis[0x58])
    {
        if (*(int*)(pArg + 0x78) != 2)
        {
            char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if ((*(bool (***)(char*))pCharacter)[49](pCharacter))
                return;
        }
        *(short*)(pThis + 0x1A) = 2;
    }
    else if (!ActionIsState(pThis, Glob_82E52A43_State))
    {
        if (*(unsigned short*)(pThis + 0x1A) == 0)
            *(short*)(pThis + 0x1A) = 5;
        g_uUnknown82E508A4 = g_uUnknown82E508A4 * 0x41C64E6D + 0x3039;
        unsigned nRnd = *(unsigned short*)&g_uUnknown82E508A4 & 0x7FFF;
        (&g_uUnknown82E508A4)[1] = 0;
        pThis[0x4C] = (char)(nRnd % 3);
    }
}

// retail 822E3698: table 8208B108 slot 8
void AI_cBaseActionIF_FilterFlags_822E3698(char* pThis, unsigned char* pFlags)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bClear = true;
    if (*(unsigned char*)(pOwner + 0x121) & 0x10)
    {
        char* pTarget = AI_cBaseActionIF_GetTarget_822E5A08(pThis);
        char* pA = *(char**)(pTarget + 0xBC);
        pA = pA ? pA - 0x20 : 0;
        char* pB = *(char**)(*(char**)(pOwner + 0x104) + 0x141C);
        pB = pB ? pB - 0x20 : 0;
        bClear = pA == pB && pThis[0x58];
    }
    if (bClear)
        pFlags[8] &= ~0x40;
    pFlags[0] = (pFlags[0] & ~0x08) | (ActionIsState(pThis, Glob_82E52A35_State) << 3);
    pFlags[0xB] &= 0x1F;
    pFlags[0xC] &= 0xBD;
    pFlags[0xA] &= 0xD1;
    pFlags[0] = (pFlags[0] & ~0x10) | (ActionIsState(pThis, Glob_82E52A3F_State) << 4);
    pFlags[9] &= 0x8E;
    if (ActionIsState(pThis, Glob_82E52A3B_State) || ActionIsState(pThis, Glob_82E52A3C_State)
        || ActionIsState(pThis, Glob_82E52A41_State) || ActionIsState(pThis, Glob_82E52A42_State)
        || ActionIsState(pThis, Glob_82E52A43_State))
        pFlags[0xA] &= ~0x01;
    if (ActionIsState(pThis, Glob_82E52A3B_State) || ActionIsState(pThis, Glob_82E52A41_State))
        pFlags[0xC] &= ~0x04;
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!(*(bool (***)(char*))pCharacter)[49](pCharacter))
        pFlags[8] &= ~0x04;
}

extern const float Glob_820722CC;
extern const float Glob_820704AC;
extern const char Glob_82089DC0[];   // retail 82089DC0 (message type)
extern int g_n82D98EE4;              // retail 82D98EE4
extern int g_n82DE3EA8;              // retail 82DE3EA8
extern float g_f82D7AF64;            // retail 82D7AF64
extern void sub_822BAEC0(char* pCharacter);
bool AI_cBaseActionIF_Exit_822E5778(char* pThis, int nArg, int nQuiet);
void AI_cBaseActionIF_PickPose_822E6768(char* pThis);
void AI_cBaseActionIF_ThrowVelocity_822E6900(char* pThis, float* pVec);
void AI_cBaseActionIF_Unlink_822E74B8(char* pThis, int bNotify, int bDrop);
void AI_cBaseActionIF_Release_822E75D0(char* pThis);
extern void sub_822E7768(char* pThis);
extern void sub_824D86B8(char* pSet, char* pCharacter, unsigned char nIndex, XMVECTOR* pPos);
extern void sub_824D9E40(char* pSet, unsigned char nIndex, float fValue);

// PROVISIONAL name: object embedded at character+0x20; slot 3 returns a position by value
struct cActionPosSource
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual XMVECTOR GetPosition();
};

// retail 822E9658 - PROVISIONAL name
void AI_cBaseActionIF_Attach_822E9658(char* pThis)
{
    pThis[0x58] = 1;
    XMVECTOR vPos = ((cActionPosSource*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x20))->GetPosition();
    char* pOwner = *(char**)(pThis + 0x10);
    sub_824D86B8(*(char**)(pOwner + 0x19C), *(char**)(pOwner + 0x104), *(unsigned char*)(pOwner + 0x12E), &vPos);
    unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
    pOwner = *(char**)(pThis + 0x10);
    pOwner[0x49E] = (char)0x90;
    *(unsigned short*)(pOwner + 0x114) = nSerial;
    AI_cBaseActionIF_Unlink_822E74B8(pThis, 0, 0);
    AI_cBaseActionIF_Release_822E75D0(pThis);
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    (*(void (***)(char*, XMVECTOR*))pCharacter)[41](pCharacter, &vPos);
    AI_cBaseActionIF_PickPose_822E6768(pThis);
}

static inline bool ActionIsBlocked()
{
    return g_n82D98EE4 && !g_n82DE3EA8;
}

// retail 822E9710 - PROVISIONAL name
void AI_cBaseActionIF_Attach_822E9710(char* pThis)
{
    unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
    pThis[0x58] = 1;
    char* pOwner = *(char**)(pThis + 0x10);
    pOwner[0x49E] = (char)0x91;
    *(unsigned short*)(pOwner + 0x114) = nSerial;
    pOwner = *(char**)(pThis + 0x10);
    char* pSet = *(char**)(pOwner + 0x19C);
    if (pSet && !ActionIsBlocked())
        sub_824D9E40(pSet, *(unsigned char*)(pOwner + 0x12E), g_f82D7AF64);
    AI_cBaseActionIF_Unlink_822E74B8(pThis, 0, 0);
    AI_cBaseActionIF_PickPose_822E6768(pThis);
}

// retail 822E5F30 - PROVISIONAL name
bool AI_cBaseActionIF_Enter92_822E5F30(char* pThis)
{
    if (ActionIsState(pThis, Glob_82E52A3E_State) || ActionIsState(pThis, Glob_82E52A3D_State))
    {
        if (*(char**)(pThis + 4) != Glob_82E52A42_State)
        {
            (*(void (**)(char*))(pThis + 0xC))(pThis);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A42_State;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            pOwner[0x49E] = (char)0x92;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
            AI_cBaseActionIF_PickPose_822E6768(pThis);
        }
    }
    return true;
}

// retail 822E5D70 - PROVISIONAL name
bool AI_cBaseActionIF_Launch_822E5D70(char* pThis)
{
    (*(char**)(pThis + 0x10))[0x125] = 4;
    (*(char**)(pThis + 0x10))[0x124] = 0;
    int nKind = 0x11;
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if ((*(bool (***)(char*))pCharacter)[49](pCharacter))
        nKind = 0x12;
    sActionMsg msg;
    msg.m_pType = Glob_82089DC0;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 6;
    msg.m_n0C = 3;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, nKind);
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pBody = (*(char* (***)(char*))pCharacter)[84](pCharacter);
    float fScale = Glob_820704AC;
    char* pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    XMVECTOR vDir = *(XMVECTOR*)(pBody + 0x20);
    XMVECTOR vScaled = XMVectorScale(vDir, fScale);
    XMVECTOR vCopy = vScaled;
    XMVECTOR vPush;
    if (pSet)
        vPush = XMVectorAdd(vScaled, *(XMVECTOR*)(*(char* (***)(char*))pSet)[47](pSet));
    else
        vPush = vCopy;
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!AnimIsDriving((const unsigned char*)pCharacter))
        *(XMVECTOR*)(pCharacter + 0x750) = XMVectorAdd(*(XMVECTOR*)(pCharacter + 0x750), vPush);
    return msg.m_bStatus == 0;
}

// retail 822E6800 - PROVISIONAL name
void AI_cBaseActionIF_Detach_822E6800(char* pThis, int nArg)
{
    if (pThis[0x5A])
    {
        AI_cBaseActionIF_Exit_822E5778(pThis, 1, nArg);
        return;
    }
    if (!pThis[0x5D])
        AI_cBaseActionIF_Release_822E75D0(pThis);
    sub_822E7768(pThis);
    if (!(char)nArg)
    {
        char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if ((*(bool (***)(char*))pCharacter)[49](pCharacter))
        {
            sActionMsg msg;
            msg.m_pType = Glob_82089DA8;
            msg.m_f14 = Glob_820722DC;
            msg.m_b0B &= 0x1F;
            msg.m_b08 = 2;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_bStatus = 1;
            msg.m_n0C = 1;
            msg.m_b10 = 1;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
            return;
        }
    }
    AI_cBaseActionIF_Launch_822E5D70(pThis);
}

// retail 822E5C28 - PROVISIONAL name
bool AI_cBaseActionIF_Drop_822E5C28(char* pThis)
{
    __declspec(align(16)) float av[4];
    av[0] = ((const float*)Glob_8306F480)[0];
    av[1] = ((const float*)Glob_8306F480)[1];
    av[2] = ((const float*)Glob_8306F480)[2];
    av[3] = Glob_820722CC;
    AI_cBaseActionIF_ThrowVelocity_822E6900(pThis, av);
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    (*(void (***)(char*, float*))pCharacter)[93](pCharacter, av);
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!AnimIsDriving((const unsigned char*)pCharacter))
        *(XMVECTOR*)(pCharacter + 0x750) = *(XMVECTOR*)av;
    sub_822BAEC0(*(char**)(*(char**)(pThis + 0x10) + 0x104));
    struct sMsgDrop
    {
        const void* m_pType;
        unsigned m_n04;
        unsigned char m_b08, m_b09, m_bStatus, m_b0B;
        float m_f0C, m_f10, m_f14;
        unsigned char m_b18, m_b19, m_b1A;
        unsigned m_n1C;
    } msg;
    msg.m_pType = Glob_82089D9C;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b18 = 0;
    msg.m_b19 = 0;
    msg.m_b1A = 1;
    msg.m_f0C = g_afUnknown82BAE734[5];
    msg.m_f10 = g_afUnknown82BAE734[4];
    msg.m_f14 = g_afUnknown82BAE734[4];
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 3;
    msg.m_n1C = 5;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), (sActionMsg*)&msg, 8);
    return msg.m_bStatus == 0;
}

extern char Glob_82E52A56_State[];
extern char Glob_82E57C6C_State[];
extern char* g_p830B1DB8;            // retail 830B1DB8
extern float g_f82BA9090;            // retail 82BA9090
extern const float Glob_820EDAFC;
extern void cActionManager_SetUserObject_822DCBB0(char* pThis, char* pObject, int nUser);
bool AI_cBaseActionIF_PickUp_822E5050(char* pThis, char* pItem, int nEntry);
bool AI_cBaseActionIF_Exit11_822E5270(char* pThis);
bool AI_cBaseActionIF_PickUp_822E53E8(char* pThis, char* pItem);
bool AI_cBaseActionIF_Exit23_822E5608(char* pThis);
int AI_cBaseActionIF_NearestEntry_822E7138(char* pThis);
void AI_cBaseActionIF_SelectEntry_822E6710(char* pThis, int nIndex);
void AI_cBaseActionIF_Equip_822E7270(char* pThis);
void AI_cBaseActionIF_Occupy_822E7820(char* pThis);

// retail 822E3BC0: table 8208B108 slot 13
void AI_cBaseActionIF_OnRequest_822E3BC0(char* pThis, char* pMsg)
{
    switch ((unsigned char)pMsg[0xA])
    {
    case 2:
        if (!(*(bool (***)(char*, int))pThis)[21](pThis, 1))
            return;
        AI_cBaseActionIF_PickUp_822E5050(pThis, *(char**)(pMsg + 0x24), *(int*)(pMsg + 0x20));
        break;
    case 3:
        if (!(*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x10))
            return;
        AI_cBaseActionIF_Exit11_822E5270(pThis);
        break;
    case 4:
        if (!(*(bool (***)(char*, int))pThis)[21](pThis, 1))
            return;
        AI_cBaseActionIF_PickUp_822E53E8(pThis, *(char**)(pMsg + 0x24));
        break;
    case 5:
        if (!(*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x10))
            return;
        AI_cBaseActionIF_Exit23_822E5608(pThis);
        break;
    case 6:
        {
            if (!(*(bool (***)(char*, int))pThis)[21](pThis, 0))
                return;
            int nValue = *(int*)(pMsg + 0x20);
            if (nValue == -1)
                nValue = AI_cBaseActionIF_NearestEntry_822E7138(pThis);
            char* pObject = *(char**)(pMsg + 0x24);
            if (pObject && pObject != *(char**)(*(char**)(pThis + 0x10) + 0x1A4))
            {
                char* pOwner = *(char**)(pThis + 0x10);
                cActionManager_SetUserObject_822DCBB0(pOwner + 0x120, pObject, *(int*)(pOwner + 0x104));
                AI_cBaseActionIF_SelectEntry_822E6710(pThis, nValue);
                pOwner = *(char**)(pThis + 0x10);
                if (*(int*)(pOwner + 0x19C))
                {
                    cActionManager_ReleaseHandlersA_822DB7E8(pOwner);
                    sub_822D9730(*(char**)(pThis + 0x10));
                }
                AI_cBaseActionIF_Occupy_822E7820(pThis);
                AI_cBaseActionIF_Equip_822E7270(pThis);
                AI_cBaseActionIF_PickPose_822E6768(pThis);
            }
        }
        break;
    case 7:
        if (!(*(unsigned*)(pThis + 0x20) & 0x40000000))
            return;
        if (!(*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x10))
            AI_cBaseActionIF_Detach_822E6800(pThis, 0);
        else
            AI_cBaseActionIF_Exit_822E5778(pThis, 1, 0);
        break;
    case 8:
        if (!(*(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) & 0x10))
            return;
        AI_cBaseActionIF_Exit_822E5778(pThis, 1, 0);
        break;
    default:
        return;
    }
    pMsg[0xA] = 0;
}

// retail 822F1360: table 8208B168 slot 8
void AI_cBaseActionIF_FilterFlags_822F1360(char* pThis, unsigned char* pFlags)
{
    pFlags[6] = (pFlags[6] & ~0x40)
        | ((*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49E) == 0x38) << 6);
    switch (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49E))
    {
    case 0x3D: case 0x3E: case 0x3F: case 0x40: case 0x41: case 0x42:
    case 0x45: case 0x46: case 0x47: case 0x48: case 0x49:
    case 0x4B: case 0x4C:
    case 0x4E: case 0x4F:
    case 0x51: case 0x52:
    case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B:
        pFlags[9] &= ~0x20;
        break;
    }
    if (ActionIsState(pThis, Glob_82E52A56_State))
        pFlags[9] &= ~0x20;
    pFlags[8] &= ~0x40;
    pFlags[9] &= ~0x04;
    if (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49E) != 0x40)
        pFlags[8] &= ~0x20;
    pFlags[9] &= ~0x11;
    pFlags[0xB] &= 0x3F;
    pFlags[8] &= ~0x08;
    pFlags[0xA] &= 0x57;
    pFlags[0xC] &= ~0x40;
}

// retail 8231A0A8: table 8208DE68
void AI_cBaseActionIF_Update_8231A0A8(char* pThis)
{
    char* pHolder = *(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x1420);
    char* pObj = (*(char* (***)(char*))pHolder)[28](pHolder);
    if (pObj)
    {
        if (!(*(bool (***)(char*, char*))(pObj + 0x34))[1](pObj + 0x34, g_p830B1DB8))
            return;
        if ((*(bool (***)(char*))pObj)[306](pObj))
            *(XMVECTOR*)(pThis + 0x30) = ((cActionPosSource*)(pObj + 0x20))->GetPosition();
        if (pObj[0x918])
        {
            if (*(char**)(pThis + 4) != Glob_82E57C6C_State)
            {
                (*(void (**)(char*))(pThis + 0xC))(pThis);
                *(char**)(pThis + 4) = Glob_82E57C6C_State;
                *(void**)(pThis + 8) = (void*)sub_82299000;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
            }
            char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            __declspec(align(16)) float av[4];
            av[0] = Glob_820722DC;
            av[2] = Glob_820722DC;
            av[1] = Glob_820EDAFC;
            (*(void (***)(char*, float*))pCharacter)[93](pCharacter, av);
        }
        else
            (*(void (***)(char*))pThis)[4](pThis);
    }
    else
    {
        *(float*)(pThis + 0x24) -= Glob_8206F394;
        if (*(float*)(pThis + 0x24) < g_f82BA9090)
        {
            *(float*)(pThis + 0x24) = Glob_820722DC;
            pThis[0x40] = 1;
        }
    }
}

extern float g_f820ED7F4;            // retail 820ED7F4
extern char* g_p82DE3F3C;            // retail 82DE3F3C
extern void* g_p82DE40A8;            // retail 82DE40A8 (hud)
extern void sub_8258D0F0(void* pHud, void* pMsg);   // cHud::PostMessage
extern void cNetPlayerSession_SendLinkRecord_82473F58(char* pThis, char* pArg, unsigned char bMark);
extern void cActionManager_NotifyDynamicBody_822DB5C8(char* pThis, char* pObj);
extern void sub_822A8BC8(char* pThis, int nArg);
extern void sub_822A8FA0(char* pThis, int nA, int nB);
extern void sub_822D92D0(char* pOwner);
void AI_cBaseActionIF_Update_822E7B48(char* pThis);
extern void sub_8213E580(char* pThis);
extern void sub_824DFB30(char* pObj, char* pTarget);
extern char* sub_824DFC58(void* pOut, char* pObj, int nArg, char* pBody, int nFlag);

static inline char* ActionSetEntry(char* pSet, int nIndex)
{
    char** ppEnd = (char**)(pSet + 0xC30);
    if (*ppEnd - (pSet + 0xC30) - 0x10 >> 2 > nIndex)
        return *(char**)(pSet + (nIndex + 0x310) * 4);
    return 0;
}

// retail 822E6710 - PROVISIONAL name: select entry nIndex of the owner's +0x19C set
void AI_cBaseActionIF_SelectEntry_822E6710(char* pThis, int nIndex)
{
    (*(char**)(pThis + 0x10))[0x12E] = (char)nIndex;
    char* pOwner = *(char**)(pThis + 0x10);
    *(char**)(pOwner + 0x198) = ActionSetEntry(*(char**)(pOwner + 0x19C), nIndex);
    pThis[0x50] = (char)*(int*)(*(char**)(*(char**)(pThis + 0x10) + 0x198) + 0xC);
}

// retail 822E6768 - PROVISIONAL name
void AI_cBaseActionIF_PickPose_822E6768(char* pThis)
{
    pThis[0x51] = 1;
    if (pThis[0x59])
        pThis[0x51] = 0;
    else if (ActionIsState(pThis, Glob_82E52A35_State))
        pThis[0x51] = 2;
    else if (ActionIsState(pThis, Glob_82E52A3B_State) || ActionIsState(pThis, Glob_82E52A41_State))
        pThis[0x51] = 3;
    else
        pThis[0x51] = 1;
}

// retail 822E75D0 - PROVISIONAL name
void AI_cBaseActionIF_Release_822E75D0(char* pThis)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (pCharacter[0xBB] & 1)
        sub_822A8FA0(pCharacter + 0x540, 1, 0);
    pThis[0x5A] = 0;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) &= ~0x10;
    char* pOwner = *(char**)(pThis + 0x10);
    (*(void (***)(char*, char*, int, unsigned char))pThis)[23](pThis, *(char**)(pOwner + 0x19C), 0x1C,
        (unsigned char)pOwner[0x12E]);
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pRef = *(char**)(pCharacter + 0x141C);
    if (pRef && pRef - 0x20)
    {
        pRef = *(char**)(pCharacter + 0x141C);
        char* pObj = pRef ? pRef - 0x20 : 0;
        (*(void (***)(char*, int, int, int))pObj)[70](pObj, 4, 0x10, 3);
    }
    pOwner = *(char**)(pThis + 0x10);
    pCharacter = *(char**)(pOwner + 0x104);
    if (*(char**)(pCharacter + 0xC4) != 0)
    {
        unsigned char bMark = (*(unsigned char*)(pOwner + 0x121) & 0x10) ? pOwner[0x12E] == 0 : 0;
        cNetPlayerSession_SendLinkRecord_82473F58(*(char**)(pCharacter + 0xC4), *(char**)(pOwner + 0x19C), bMark);
    }
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLocal = 0;
    if (g_p82DE3F3C)
    {
        pLocal = *(char**)(g_p82DE3F3C + 0x124);
        pLocal = pLocal ? pLocal - 0x20 : 0;
    }
    if (pCharacter == pLocal)
    {
        struct { int m_nType; int m_n04; } msg;
        msg.m_n04 = 0;
        msg.m_nType = 0x6E;
        sub_8258D0F0(g_p82DE40A8, &msg);
    }
    pThis[0x5D] = 1;
}

// retail 822E74B8 - PROVISIONAL name
void AI_cBaseActionIF_Unlink_822E74B8(char* pThis, int bNotify, int bDrop)
{
    char* pOwner = *(char**)(pThis + 0x10);
    bool bFirst = (*(unsigned char*)(pOwner + 0x121) & 0x10) ? pOwner[0x12E] == 0 : false;
    if (bFirst && (char)bNotify)
    {
        char* pSet = *(char**)(pOwner + 0x19C);
        (*(void (***)(char*))pSet)[284](pSet);
    }
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (pCharacter[0xBB] & 1)
    {
        sub_822A8FA0(pCharacter + 0x540, 1, 0);
        char* pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
        if ((*(bool (***)(char*))pSet)[133](pSet))
        {
            pOwner = *(char**)(pThis + 0x10);
            pSet = *(char**)(pOwner + 0x19C);
            cActionManager_NotifyDynamicBody_822DB5C8(pOwner, (*(char* (***)(char*))pSet)[134](pSet));
        }
        else if ((char)bDrop)
        {
            pOwner = *(char**)(pThis + 0x10);
            cActionManager_NotifyDynamicBody_822DB5C8(pOwner, *(char**)(pOwner + 0x19C));
        }
    }
    pThis[0x59] = 0;
    *(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x170) + 0x6CB) = 0;
}

// retail 822E5778 - PROVISIONAL name
bool AI_cBaseActionIF_Exit_822E5778(char* pThis, int nArg, int nQuiet)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (!*(int*)(pOwner + 0x19C))
        return false;
    if (*(int*)(*(char**)(pOwner + 0x104) + 0x934))
        sub_822D92D0(pOwner);
    AI_cBaseActionIF_Unlink_822E74B8(pThis, 1, 0);
    AI_cBaseActionIF_Update_822E7B48(pThis);
    AI_cBaseActionIF_Release_822E75D0(pThis);
    sub_822E7768(pThis);
    if (!(char)nQuiet)
    {
        char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if ((*(bool (***)(char*))pCharacter)[49](pCharacter))
        {
            sActionMsg msg;
            msg.m_pType = Glob_82089DA8;
            msg.m_f14 = Glob_820722DC;
            msg.m_b0B &= 0x1F;
            msg.m_b08 = 2;
            msg.m_n04 = 0;
            msg.m_b09 = 0;
            msg.m_bStatus = 1;
            msg.m_n0C = 1;
            msg.m_b10 = 1;
            cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
            return true;
        }
    }
    AI_cBaseActionIF_Launch_822E5D70(pThis);
    return true;
}

// retail 822E7138 - PROVISIONAL name: index of the set entry nearest the character
int AI_cBaseActionIF_NearestEntry_822E7138(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pSet = *(char**)(pOwner + 0x19C);
    if (!pSet)
        return 0;
    char** ppEnd = (char**)(pSet + 0xC30);
    int nBest = 0;
    float fBest = g_f820ED7F4;
    int nCount = *ppEnd - (pSet + 0xC30) - 0x10 >> 2;
    XMVECTOR vPos = ((cActionPosSource*)(*(char**)(pOwner + 0x104) + 0x20))->GetPosition();
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pBody = (*(char* (***)(char*))pCharacter)[270](pCharacter);
    for (int i = 0; i < nCount; i++)
    {
        char* pObj = ActionSetEntry(pSet, i);
        __declspec(align(16)) char aOut[0x40];
        XMVECTOR vEntry = *(XMVECTOR*)(sub_824DFC58(aOut, pObj, 0, pBody, 1) + 0x30);
        XMVECTOR vDiff = XMVectorSubtract(vPos, vEntry);
        float fDist = XMVector3Dot(vDiff, vDiff).x;
        if (fDist < fBest)
        {
            fBest = fDist;
            nBest = i;
        }
    }
    return nBest;
}

// retail 822E7820 - PROVISIONAL name
void AI_cBaseActionIF_Occupy_822E7820(char* pThis)
{
    pThis[0x5A] = 1;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) |= 0x10;
    sub_822A8BC8(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x540, 1);
    sub_8213E580(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x1360);
    char* pOwner = *(char**)(pThis + 0x10);
    char* pSet = *(char**)(pOwner + 0x19C);
    char* pObj = pSet ? ActionSetEntry(pSet, (unsigned char)pOwner[0x12E]) : 0;
    char* pRef = *(char**)(*(char**)(pOwner + 0x104) + 0x141C);
    sub_824DFB30(pObj, pRef ? pRef - 0x20 : 0);
    pThis[0x59] = 1;
}

// retail 822E5270 - PROVISIONAL name
bool AI_cBaseActionIF_Exit11_822E5270(char* pThis)
{
    if (!pThis[0x53])
    {
        if ((ActionIsState(pThis, Glob_82E52A3E_State) && ActionBodyState(pThis) == 0x8E)
            || (ActionIsState(pThis, Glob_82E52A3D_State) && ActionBodyState(pThis) == 0x8D)
            || (ActionIsState(pThis, Glob_82E52A42_State) && ActionBodyState(pThis) == 0x92
                && ActionCharacterFlag(pThis)))
        {
            pThis[0x52] = 0x11;
            char* pOwner = *(char**)(pThis + 0x10);
            (*(void (***)(char*, char*, int, unsigned char, int))pThis)[22](pThis, *(char**)(pOwner + 0x19C), 0x11,
                (unsigned char)pOwner[0x12E], 1);
            pThis[0x58] = 1;
            return true;
        }
    }
    return false;
}

// retail 822E5608 - PROVISIONAL name
bool AI_cBaseActionIF_Exit23_822E5608(char* pThis)
{
    if (!pThis[0x53])
    {
        if ((ActionIsState(pThis, Glob_82E52A3E_State) && ActionBodyState(pThis) == 0x8E)
            || (ActionIsState(pThis, Glob_82E52A3D_State) && ActionBodyState(pThis) == 0x8D)
            || (ActionIsState(pThis, Glob_82E52A42_State) && ActionBodyState(pThis) == 0x92
                && ActionCharacterFlag(pThis)))
        {
            pThis[0x52] = 0x23;
            char* pOwner = *(char**)(pThis + 0x10);
            (*(void (***)(char*, char*, int, unsigned char, int))pThis)[22](pThis, *(char**)(pOwner + 0x19C), 0x23,
                (unsigned char)pOwner[0x12E], 1);
            return true;
        }
    }
    return false;
}

extern char Glob_82E52A44_State[];              // retail 82E52A44 (state id)
extern char Glob_82E52A46_State[];              // retail 82E52A46 (state id)
extern char Glob_82E52A47_State[];              // retail 82E52A47 (state id)
extern char Glob_82E52A4B_State[];              // retail 82E52A4B (state id)
void AI_cBaseActionIF_Update_822E9EC8(char* pThis);
void AI_cBaseActionIF_Update_822EA020(char* pThis);
void AI_cBaseActionIF_Update_822EBBE0(char* pThis);
void AI_cBaseActionIF_Update_822EBC28(char* pThis);
extern char Glob_82E52A4C_State[];

// retail 822E9C98 - PROVISIONAL name: releases the handlers (unless bit 30 of +0x20), enters the 82E52A44 state and marks the owner with stage 0x12
bool AI_cBaseActionIF_BeginStage_822E9C98(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A44_State)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
        *(char**)(pThis + 4) = Glob_82E52A44_State;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822E9EC8;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x12;
        *(unsigned short*)(pOwner + 0x114) = nSerial;
        *(unsigned char*)(pThis + 0x24) = (*(unsigned char*)(pThis + 0x24) & 0x1F) | 0x80;
    }
    return true;
}

// retail 822E9D48 - PROVISIONAL name: releases the handlers (unless bit 30 of +0x20), enters the 82E52A46 state and marks the owner with stage 0x13
bool AI_cBaseActionIF_BeginStage_822E9D48(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A46_State)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
        *(char**)(pThis + 4) = Glob_82E52A46_State;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EA020;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x13;
        *(unsigned short*)(pOwner + 0x114) = nSerial;
        *(unsigned char*)(pThis + 0x24) = (*(unsigned char*)(pThis + 0x24) & 0x1F) | 0x40;
    }
    return true;
}

// retail 822E9DF8 - PROVISIONAL name: releases the handlers (unless bit 30 of +0x20), enters the 82E52A47 state and marks the owner with stage 0x16
bool AI_cBaseActionIF_BeginStage_822E9DF8(char* pThis)
{
    if ((*(unsigned int*)(pThis + 0x20) >> 30 & 1) == 0)
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A47_State)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        char* pOwner = *(char**)(pThis + 0x10);
        unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
        *(char**)(pThis + 4) = Glob_82E52A47_State;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EA180;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x16;
        *(unsigned short*)(pOwner + 0x114) = nSerial;
        *(unsigned char*)(pThis + 0x24) = (*(unsigned char*)(pThis + 0x24) & 0x1F) | 0x20;
    }
    return true;
}

// retail 822EB6D0 - PROVISIONAL name: releases the handlers, enters the 82E52A4B state (owner stage 0x28), then calls vtable slot 70 (5, 1, 3) on the object linked at character+0x141C
bool AI_cBaseActionIF_BeginStage_822EB6D0(char* pThis)
{
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A4B_State)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A4B_State;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EBBE0;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x28;
        *(unsigned short*)(pOwner + 0x114) = nSerial;
    }
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(pOwner + 0x121) & 0x40)
        sub_822D9730(pOwner);
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pCharacter + 0x141C);
    if (pLink && pLink - 0x20)
    {
        char* pItem = *(char**)(pCharacter + 0x141C) ? *(char**)(pCharacter + 0x141C) - 0x20 : 0;
        (*(void (**)(char*, int, int, int))(*(char**)pItem + 0x118))(pItem, 5, 1, 3);
    }
    return true;
}

// retail 822EB7C8 - PROVISIONAL name: releases the handlers, enters the 82E52A4C state (owner stage 0x2C), then calls vtable slot 70 (5, 1, 3) on the object linked at character+0x141C
bool AI_cBaseActionIF_BeginStage_822EB7C8(char* pThis)
{
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    if (*(char**)(pThis + 4) != Glob_82E52A4C_State)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A4C_State;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EBC28;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x2C;
        *(unsigned short*)(pOwner + 0x114) = nSerial;
    }
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(pOwner + 0x121) & 0x40)
        sub_822D9730(pOwner);
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pCharacter + 0x141C);
    if (pLink && pLink - 0x20)
    {
        char* pItem = *(char**)(pCharacter + 0x141C) ? *(char**)(pCharacter + 0x141C) - 0x20 : 0;
        (*(void (**)(char*, int, int, int))(*(char**)pItem + 0x118))(pItem, 5, 1, 3);
    }
    return true;
}

// retail 822EB8C0 - PROVISIONAL name: parks the character's +0x750 vector (unless its animation is driving) and sends message type 82089DA8; true once the message status is clear
bool AI_cBaseActionIF_SendStage_822EB8C0(char* pThis)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    unsigned char* pAnim = *(unsigned char**)(pCharacter + 0x934);
    if (!(pAnim && pAnim[0x524] && !pAnim[0x525]))
        *(XMVECTOR*)(pCharacter + 0x750) = *(XMVECTOR*)Glob_8306F480;
    sActionMsg msg;
    msg.m_pType = Glob_82089DA8;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b10 = 0;
    msg.m_f14 = Glob_820722DC;
    msg.m_n0C = 1;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 2;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, 2);
    return msg.m_bStatus == 0;
}

extern char Glob_82E52A4D_State[];
extern char Glob_82E52A4E_State[];
extern char Glob_82E52A4F_State[];
extern char Glob_82E52A50_State[];
extern char Glob_82E52A51_State[];
extern char Glob_82E52A52_State[];
extern char Glob_82E52A53_State[];
void AI_cBaseActionIF_Update_822EC980(char* pThis);

// retail 822EC930 - PROVISIONAL name: update of the 82E52A4D/4E/4F states: when +0x25 is set and there is input, pending stage 4
void AI_cBaseActionIF_Update_822EC930(char* pThis)
{
    if (*(char*)(pThis + 0x25) != 0 && AI_cBaseActionIF_HasInput_822DF3F0(pThis))
        *(short*)(pThis + 0x1A) = 4;
}

// retail 822EC738 - PROVISIONAL name: clears +0x26; while bit 6 or 7 of owner+0x120 is set (and bit 3 of +0x493 is not), dispatches a type 82089DF0 message
void AI_cBaseActionIF_SendStop_822EC738(char* pThis)
{
    *(char*)(pThis + 0x26) = 0;
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned char bFlags = *(unsigned char*)(pOwner + 0x120);
    if (((bFlags & 0x80) || (bFlags & 0x40)) && !(*(unsigned char*)(pOwner + 0x493) & 0x08))
    {
        sActionMsg msg;
        msg.m_n04 = 0;
        msg.m_b10 = 0;
        msg.m_b08 = 8;
        msg.m_b09 = 2;
        *(float*)&msg.m_n0C = Glob_820722DC;
        msg.m_bStatus = 1;
        msg.m_pType = Glob_82089DF0;
        msg.m_b0B = (msg.m_b0B & 0x1F) | 0x40;
        cActionManager_DispatchMsg_822D68A8(pOwner, &msg);
    }
}

// retail 822EC808 - PROVISIONAL name: marks the owner with stage 0x20 and the state serial, calls character vtable slot 92, clears +0x24
void AI_cBaseActionIF_MarkStage_822EC808(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
    *(unsigned char*)(pOwner + 0x49E) = 0x20;
    *(unsigned short*)(pOwner + 0x114) = nSerial;
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    (*(void (**)(char*))(*(char**)pCharacter + 0x170))(pCharacter);
    *(char*)(pThis + 0x24) = 0;
}

// retail 822EC868 - PROVISIONAL name: marks the owner with stage 0x21 and the state serial, calls character vtable slot 92, clears +0x24
void AI_cBaseActionIF_MarkStage_822EC868(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
    *(unsigned char*)(pOwner + 0x49E) = 0x21;
    *(unsigned short*)(pOwner + 0x114) = nSerial;
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    (*(void (**)(char*))(*(char**)pCharacter + 0x170))(pCharacter);
    *(char*)(pThis + 0x24) = 0;
}

// retail 822EC8C8 - PROVISIONAL name: marks the owner with stage 0x22 and the state serial, calls character vtable slot 92, clears +0x24 and dispatches the stop message
void AI_cBaseActionIF_MarkStage_822EC8C8(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
    *(unsigned char*)(pOwner + 0x49E) = 0x22;
    *(unsigned short*)(pOwner + 0x114) = nSerial;
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    (*(void (**)(char*))(*(char**)pCharacter + 0x170))(pCharacter);
    *(char*)(pThis + 0x24) = 0;
    AI_cBaseActionIF_SendStop_822EC738(pThis);
}

// retail 822EC138 - PROVISIONAL name: releases the handlers, then enters state 82E52A4D (character+0x530 outside the profile limits) or 82E52A50, and signals the linked object
bool AI_cBaseActionIF_BeginStage_822EC138(char* pThis)
{
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    bool bOut = !(*(float*)(pBody + 0x530) > *(float*)(*(char**)(pBody + 0x4D0) + 0x110));
    if (!bOut)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        bOut = *(float*)(pBody + 0x530) < *(float*)(*(char**)(pBody + 0x4D0) + 0x118)
            && !AI_cBaseActionIF_HasInput_822DF3F0(pThis);
    }
    if (bOut)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A4D_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A4D_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EC930;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cBaseActionIF_MarkStage_822EC808(pThis);
        }
    }
    else
    {
        if (*(char**)(pThis + 4) != Glob_82E52A50_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A50_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EC980;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0x23;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
        }
    }
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pCharacter + 0x141C);
    if (pLink && pLink - 0x20)
    {
        char* pItem = *(char**)(pCharacter + 0x141C) ? *(char**)(pCharacter + 0x141C) - 0x20 : 0;
        (*(void (**)(char*, int, int, int))(*(char**)pItem + 0x118))(pItem, 5, 1, 3);
    }
    return true;
}

// retail 822EC2D8 - PROVISIONAL name: as 822EC138 with the 82E52A4E / 82E52A53 / 82E52A51 states (bit 0 of owner+0x498 picks the second)
bool AI_cBaseActionIF_BeginStage_822EC2D8(char* pThis)
{
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    bool bOut = !(*(float*)(pBody + 0x530) > *(float*)(*(char**)(pBody + 0x4D0) + 0x110));
    if (!bOut)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        bOut = *(float*)(pBody + 0x530) < *(float*)(*(char**)(pBody + 0x4D0) + 0x118)
            && !AI_cBaseActionIF_HasInput_822DF3F0(pThis);
    }
    if (bOut)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A4E_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A4E_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EC930;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cBaseActionIF_MarkStage_822EC868(pThis);
        }
    }
    else if (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x498) & 1)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A53_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A53_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EC980;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0x26;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
        }
    }
    else
    {
        if (*(char**)(pThis + 4) != Glob_82E52A51_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A51_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EC980;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0x24;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
        }
    }
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pCharacter + 0x141C);
    if (pLink && pLink - 0x20)
    {
        char* pItem = *(char**)(pCharacter + 0x141C) ? *(char**)(pCharacter + 0x141C) - 0x20 : 0;
        (*(void (**)(char*, int, int, int))(*(char**)pItem + 0x118))(pItem, 5, 1, 3);
    }
    return true;
}

// retail 822EC4E0 - PROVISIONAL name: as 822EC138 with the 82E52A4F / 82E52A53 / 82E52A52 states (bit 0 of owner+0x498 picks the second)
bool AI_cBaseActionIF_BeginStage_822EC4E0(char* pThis)
{
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    bool bOut = !(*(float*)(pBody + 0x530) > *(float*)(*(char**)(pBody + 0x4D0) + 0x110));
    if (!bOut)
    {
        pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        bOut = *(float*)(pBody + 0x530) < *(float*)(*(char**)(pBody + 0x4D0) + 0x118)
            && !AI_cBaseActionIF_HasInput_822DF3F0(pThis);
    }
    if (bOut)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A4F_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            *(char**)(pThis + 4) = Glob_82E52A4F_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EC930;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            AI_cBaseActionIF_MarkStage_822EC8C8(pThis);
        }
    }
    else if (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x498) & 1)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A53_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A53_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EC980;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0x26;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
        }
    }
    else
    {
        if (*(char**)(pThis + 4) != Glob_82E52A52_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A52_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822EC980;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0x25;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
        }
    }
    char* pTarget = *(char**)(*(char**)(pThis + 0x10) + 0x1A4);
    if (!(pTarget && (*(int (**)(char*))(*(char**)pTarget + 0x36C))(pTarget) == 2))
        sub_822D9730(*(char**)(pThis + 0x10));
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pCharacter + 0x141C);
    if (pLink && pLink - 0x20)
    {
        char* pItem = *(char**)(pCharacter + 0x141C) ? *(char**)(pCharacter + 0x141C) - 0x20 : 0;
        (*(void (**)(char*, int, int, int))(*(char**)pItem + 0x118))(pItem, 5, 1, 3);
    }
    return true;
}

// retail 822EAF10 - PROVISIONAL name: true once the character is below the +0x28/+0x2C height (or has stopped moving while flagged)
bool AI_cBaseActionIF_IsDescending_822EAF10(char* pThis)
{
    bool bResult = false;
    float fLimit;
    XMFLOAT4 vPos;
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    vPos = *(XMFLOAT4*)((*(char* (**)(char*))(*(char**)pCharacter + 0x150))(pCharacter) + 0x30);
    if (*(unsigned char*)(pThis + 0x31) || *(unsigned char*)(pThis + 0x32))
        fLimit = *(float*)(pThis + 0x28);
    else
        fLimit = *(float*)(pThis + 0x2C);
    if (!(vPos.y < fLimit))
        bResult = true;
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    unsigned char* pAnim = *(unsigned char**)(pCharacter + 0x934);
    float fSpeed;
    if (pAnim && pAnim[0x524] && !pAnim[0x525])
        fSpeed = g_afUnknown82BAE734[4];
    else
        fSpeed = *(float*)(pCharacter + 0x754);
    if (fSpeed < Glob_82070428
        && *(float*)((*(char* (**)(char*))(*(char**)pCharacter + 0xBC))(pCharacter) + 4) < Glob_82070428)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if (*(unsigned char*)(pOwner + 0x495) & 0x02)
            return true;
        pCharacter = *(char**)(pOwner + 0x104);
        if ((*(unsigned char*)(pCharacter + 0x53C) & 0x40)
            || (*(unsigned char*)(pCharacter + 0x92A) & 0x04)
            || *(unsigned char*)(pCharacter + 0x370))
            return true;
    }
    return bResult;
}

// retail 822EB998 - PROVISIONAL name: records on the owner which side of the character the body's axis points (+0x125 = 3/4) and sends message type 82089DC0; true once the status is clear
bool AI_cBaseActionIF_SendStage_822EB998(char* pThis)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pBodyState = (*(char* (**)(char*))(*(char**)pCharacter + 0x448))(pCharacter);
    XMVECTOR vAxis;
    if (*(unsigned char*)(*(char**)(pBodyState + 0x10) + 0xBB) & 1)
    {
        XMVECTOR v = *(XMVECTOR*)(*(char**)(pBodyState + 0xC8) + 0xA0);
        vAxis = XMVectorMultiply(XMVectorSplatX(v), *(XMVECTOR*)(pBodyState + 0x60));
        vAxis = XMVectorMultiplyAdd(XMVectorSplatY(v), *(XMVECTOR*)(pBodyState + 0x70), vAxis);
        vAxis = XMVectorMultiplyAdd(XMVectorSplatZ(v), *(XMVECTOR*)(pBodyState + 0x80), vAxis);
    }
    else
    {
        char* pShape = *(char**)(pBodyState + 0x10);
        vAxis = *(XMVECTOR*)((*(char* (**)(char*))(*(char**)pShape + 0x150))(pShape) + 0x20);
    }
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    XMVECTOR vAt = *(XMVECTOR*)((*(char* (**)(char*))(*(char**)pCharacter + 0x150))(pCharacter) + 0x20);
    XMVECTOR vDot = XMVector3Dot(vAt, vAxis);
    float fDot = *(float*)&vDot;
    char* pOwner = *(char**)(pThis + 0x10);
    *(unsigned char*)(pOwner + 0x125) = fDot > g_afUnknown82BAE734[4] ? 4 : 3;
    *(unsigned char*)(*(char**)(pThis + 0x10) + 0x124) = 0;
    int nPriority = ActionCharacterFlag(pThis) ? 0x12 : 0x11;
    sActionMsg msg;
    msg.m_n04 = 0;
    msg.m_b09 = 0;
    msg.m_n0C = 3;
    msg.m_bStatus = 1;
    msg.m_pType = Glob_82089DC0;
    msg.m_b0B &= 0x1F;
    msg.m_b08 = 6;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, nPriority);
    return msg.m_bStatus == 0;
}

extern const float Glob_82071E28;   // retail 82071E28
extern const float Glob_820722D0;   // retail 820722D0
extern const float Glob_820709BC;   // retail 820709BC
extern char* cCharacterMotion_GetVec_822BB4F8(char* pCharacter);

static inline bool ActionIsAtRest(char* pCharacter)
{
    XMVECTOR v = *(XMVECTOR*)cCharacterMotion_GetVec_822BB4F8(pCharacter);
    XMVECTOR vSq = XMVector3Dot(v, v);
    return !(*(float*)&vSq > Glob_82070428);
}

static inline bool ActionIsHeld(char* pOwner)
{
    if ((*(unsigned char*)(pOwner + 0x493) & 0x20) || (*(unsigned char*)(pOwner + 0x492) & 0x20))
        return true;
    if (*(unsigned char*)(pOwner + 0x121) & 0x01)
        return true;
    if (*(unsigned char*)(pOwner + 0x494) & 0xC0)
        return true;
    return (*(unsigned char*)(pOwner + 0x493) & 0x02) != 0;
}

static inline void ActionSetBodyBlend(char* pCharacter)
{
    char* pBody = (*(char* (**)(char*))(*(char**)pCharacter + 0x448))(pCharacter) + 0xC0;
    *(float*)(pBody + 0x970) = Glob_820709BC;
    *(unsigned char*)(pBody + 0x98C) |= 0x40;
}

// retail 822EC980 - PROVISIONAL name: pending stage 6 while character+0x530 is not above the profile's +0x110 limit
void AI_cBaseActionIF_Update_822EC980(char* pThis)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!(*(float*)(pCharacter + 0x530) > *(float*)(*(char**)(pCharacter + 0x4D0) + 0x110)))
        *(short*)(pThis + 0x1A) = 6;
}

// retail 822EBBE0 - PROVISIONAL name: once +0x2C is set or +0x24 reaches 2, marks the owner with stage 0x29; runs 822BAEC0 on the character
void AI_cBaseActionIF_Update_822EBBE0(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x2C) || *(unsigned int*)(pThis + 0x24) >= 2)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if (*(unsigned char*)(pOwner + 0x49E) != 0x29)
        {
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            *(unsigned char*)(pOwner + 0x49E) = 0x29;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
        }
    }
    sub_822BAEC0(*(char**)(*(char**)(pThis + 0x10) + 0x104));
}

// retail 822EBC28 - PROVISIONAL name: once +0x2C is set or +0x24 reaches 2, pending stage 5; runs 822BAEC0 on the character
void AI_cBaseActionIF_Update_822EBC28(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x2C) || *(unsigned int*)(pThis + 0x24) >= 2)
        *(short*)(pThis + 0x1A) = 5;
    sub_822BAEC0(*(char**)(*(char**)(pThis + 0x10) + 0x104));
}

// retail 822E9EC8 - PROVISIONAL name: picks the pending stage from the character's +0x534 value, input and rest state
void AI_cBaseActionIF_Update_822E9EC8(char* pThis)
{
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fValue = *(float*)(pCharacter + 0x534);
    if (fValue < Glob_82071E28)
    {
        if (!AI_cBaseActionIF_HasInput_822DF3F0(pThis))
        {
            char* pOwner = *(char**)(pThis + 0x10);
            char* pBody = *(char**)(pOwner + 0x104);
            if (ActionIsAtRest(pBody))
            {
                if (ActionIsHeld(pOwner))
                {
                    ActionSetBodyBlend(pBody);
                    *(short*)(pThis + 0x1A) = 6;
                    return;
                }
            }
        }
        *(short*)(pThis + 0x1A) = 3;
    }
    else if (fValue > *(float*)(*(char**)(pCharacter + 0x4D0) + 0x110))
    {
        *(short*)(pThis + 0x1A) = 2;
    }
}

// retail 822EA020 - PROVISIONAL name: as 822E9EC8 for the walking state: stage 4 at rest, else 1 or 5 from the profile limits
void AI_cBaseActionIF_Update_822EA020(char* pThis)
{
    if (!AI_cBaseActionIF_HasInput_822DF3F0(pThis))
    {
        char* pOwner = *(char**)(pThis + 0x10);
        char* pBody = *(char**)(pOwner + 0x104);
        if (ActionIsAtRest(pBody))
        {
            if (ActionIsHeld(pOwner))
            {
                ActionSetBodyBlend(pBody);
                *(short*)(pThis + 0x1A) = 6;
            }
            else
            {
                *(short*)(pThis + 0x1A) = 4;
            }
            return;
        }
    }
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pProfile = *(char**)(pCharacter + 0x4D0);
    float fValue = *(float*)(pCharacter + 0x534);
    if (fValue < *(float*)(pProfile + 0x110))
        *(short*)(pThis + 0x1A) = 1;
    else if (fValue > *(float*)(pProfile + 0x128))
        *(short*)(pThis + 0x1A) = 5;
}

// retail 822EA180 - PROVISIONAL name: as 822E9EC8 for the running state (character+0x1048 is the turn amount)
void AI_cBaseActionIF_Update_822EA180(char* pThis)
{
    if (!AI_cBaseActionIF_HasInput_822DF3F0(pThis))
    {
        char* pOwner = *(char**)(pThis + 0x10);
        char* pBody = *(char**)(pOwner + 0x104);
        if (ActionIsAtRest(pBody))
        {
            if (ActionIsHeld(pOwner))
            {
                ActionSetBodyBlend(pBody);
                *(short*)(pThis + 0x1A) = 6;
            }
            else if (fabsf(*(float*)(pBody + 0x1048)) > Glob_820722D0)
            {
                *(short*)(pThis + 0x1A) = 6;
            }
            return;
        }
    }
    char* pOwner = *(char**)(pThis + 0x10);
    char* pCharacter = *(char**)(pOwner + 0x104);
    float fValue = *(float*)(pCharacter + 0x534);
    if (fValue > *(float*)(*(char**)(pCharacter + 0x4D0) + 0x110))
        *(short*)(pThis + 0x1A) = 2;
    else if (!(fValue > Glob_82071E28)
        && fabsf(*(float*)(*(char**)(pOwner + 0x104) + 0x1048)) > Glob_820722D0)
        *(short*)(pThis + 0x1A) = 1;
}

void AI_cBaseActionIF_Draw_822E7900(char* pThis, bool bAllowQuick);
extern void cNetPlayerSession_SendPeerRecord_82473E60(char* pThis, char* pArg, unsigned char bMark);

extern char Glob_82E52A2C_State[];   // retail 82E52A2C (state id)

// retail 822E5050 - PROVISIONAL name: takes hold of a usable item (not the current one, body state not 0x83/0x84): selects an entry and either enters the 82E52A2C state or signals the linked object. Returns false
bool AI_cBaseActionIF_PickUp_822E5050(char* pThis, char* pItem, int nEntry)
{
    if (pItem && pItem != *(char**)(*(char**)(pThis + 0x10) + 0x1A4)
        && (*(bool (**)(char*))(*(char**)pItem + 0x534))(pItem)
        && ActionBodyState(pThis) != 0x83 && ActionBodyState(pThis) != 0x84)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        cActionManager_SetUserObject_822DCBB0(pOwner + 0x120, pItem, (int)*(char**)(pOwner + 0x104));
        AI_cBaseActionIF_SelectEntry_822E6710(pThis, nEntry == -1 ? AI_cBaseActionIF_NearestEntry_822E7138(pThis) : nEntry);
        pOwner = *(char**)(pThis + 0x10);
        if ((*(bool (**)(char*, char*, int))(*(char**)pItem + 0x53C))(pItem, *(char**)(pOwner + 0x104), *(unsigned char*)(pOwner + 0x12E)))
        {
            pOwner = *(char**)(pThis + 0x10);
            if (*(int*)(pOwner + 0x19C))
            {
                cActionManager_ReleaseHandlersA_822DB7E8(pOwner);
                sub_822D9730(*(char**)(pThis + 0x10));
            }
            if (*(char**)(pThis + 4) != Glob_82E52A2C_State)
            {
                ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
                unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
                pOwner = *(char**)(pThis + 0x10);
                *(char**)(pThis + 4) = Glob_82E52A2C_State;
                *(void**)(pThis + 8) = (void*)sub_82299000;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                *(unsigned char*)(pOwner + 0x49E) = 0x7B;
                *(unsigned short*)(pOwner + 0x114) = nSerial;
                AI_cBaseActionIF_PickPose_822E6768(pThis);
            }
            *(char*)(pThis + 0x52) = 8;
            pOwner = *(char**)(pThis + 0x10);
            (*(void (**)(char*, int, int, int, int))(*(char**)pThis + 0x58))(
                pThis, *(int*)(pOwner + 0x19C), 8, *(unsigned char*)(pOwner + 0x12E), 1);
        }
        else
        {
            (*(void (**)(char*))(*(char**)pThis + 0x4C))(pThis);
            char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            char* pLink = *(char**)(pCharacter + 0x141C);
            if (pLink && pLink - 0x20)
            {
                char* pLinked = *(char**)(pCharacter + 0x141C) ? *(char**)(pCharacter + 0x141C) - 0x20 : 0;
                (*(void (**)(char*, int, int, int))(*(char**)pLinked + 0x118))(pLinked, 4, 0xF, 2);
            }
        }
    }
    return false;
}

// retail 822E53E8 - PROVISIONAL name: takes hold of a usable item (not the current one, body state not 0x83/0x84): selects an entry and either enters the 82E52A2C state or signals the linked object. Returns false
bool AI_cBaseActionIF_PickUp_822E53E8(char* pThis, char* pItem)
{
    if (pItem && pItem != *(char**)(*(char**)(pThis + 0x10) + 0x1A4)
        && (*(bool (**)(char*))(*(char**)pItem + 0x534))(pItem)
        && ActionBodyState(pThis) != 0x83 && ActionBodyState(pThis) != 0x84)
    {
        char* pOwner = *(char**)(pThis + 0x10);
        cActionManager_SetUserObject_822DCBB0(pOwner + 0x120, pItem, (int)*(char**)(pOwner + 0x104));
        AI_cBaseActionIF_SelectEntry_822E6710(pThis, AI_cBaseActionIF_NearestEntry_822E7138(pThis));
        pOwner = *(char**)(pThis + 0x10);
        if ((*(bool (**)(char*, char*, int))(*(char**)pItem + 0x53C))(pItem, *(char**)(pOwner + 0x104), *(unsigned char*)(pOwner + 0x12E)))
        {
            pOwner = *(char**)(pThis + 0x10);
            if (*(int*)(pOwner + 0x19C))
            {
                cActionManager_ReleaseHandlersA_822DB7E8(pOwner);
                sub_822D9730(*(char**)(pThis + 0x10));
            }
            if (*(char**)(pThis + 4) != Glob_82E52A2C_State)
            {
                ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
                unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
                pOwner = *(char**)(pThis + 0x10);
                *(char**)(pThis + 4) = Glob_82E52A2C_State;
                *(void**)(pThis + 8) = (void*)sub_82299000;
                *(void**)(pThis + 0xC) = (void*)sub_82299000;
                *(unsigned char*)(pOwner + 0x49E) = 0x7B;
                *(unsigned short*)(pOwner + 0x114) = nSerial;
                AI_cBaseActionIF_PickPose_822E6768(pThis);
            }
            *(char*)(pThis + 0x52) = 3;
            pOwner = *(char**)(pThis + 0x10);
            (*(void (**)(char*, int, int, int, int))(*(char**)pThis + 0x58))(
                pThis, *(int*)(pOwner + 0x19C), 3, *(unsigned char*)(pOwner + 0x12E), 1);
        }
        else
        {
            (*(void (**)(char*))(*(char**)pThis + 0x4C))(pThis);
            char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            char* pLink = *(char**)(pCharacter + 0x141C);
            if (pLink && pLink - 0x20)
            {
                char* pLinked = *(char**)(pCharacter + 0x141C) ? *(char**)(pCharacter + 0x141C) - 0x20 : 0;
                (*(void (**)(char*, int, int, int))(*(char**)pLinked + 0x118))(pLinked, 4, 0x11, 2);
            }
        }
    }
    return false;
}

// retail 822E7270 - PROVISIONAL name: brings out the selected item: stops it first when it is entry 0 and held, signals the linked object, sends the peer record and, for the local player, posts HUD messages 0x6D/0x70
void AI_cBaseActionIF_Equip_822E7270(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if ((*(unsigned char*)(pOwner + 0x121) & 0x10) && !*(unsigned char*)(pOwner + 0x12E))
    {
        char* pSet = *(char**)(pOwner + 0x19C);
        (*(void (**)(char*))(*(char**)pSet + 0x46C))(pSet);
    }
    AI_cBaseActionIF_Draw_822E7900(pThis, 0);
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    char* pLink = *(char**)(pCharacter + 0x141C);
    if (pLink && pLink - 0x20)
    {
        char* pLinked = *(char**)(pCharacter + 0x141C) ? *(char**)(pCharacter + 0x141C) - 0x20 : 0;
        (*(void (**)(char*, int, int, int))(*(char**)pLinked + 0x118))(pLinked, 4, 0xF, 3);
    }
    pOwner = *(char**)(pThis + 0x10);
    if (*(char**)(*(char**)(pOwner + 0x104) + 0xC4))
    {
        bool bMark = (*(unsigned char*)(pOwner + 0x121) & 0x10) ? !*(unsigned char*)(pOwner + 0x12E) : false;
        cNetPlayerSession_SendPeerRecord_82473E60(*(char**)(*(char**)(pOwner + 0x104) + 0xC4),
            *(char**)(pOwner + 0x19C), bMark);
    }
    pOwner = *(char**)(pThis + 0x10);
    (*(void (**)(char*, int, int, int))(*(char**)pThis + 0x5C))(
        pThis, *(int*)(pOwner + 0x19C), 0xC, *(unsigned char*)(pOwner + 0x12E));
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    *(char*)(*(char**)(pCharacter + 0x170) + 0x6CB) = 1;
    char* pLocal = 0;
    pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (g_p82DE3F3C)
    {
        pLocal = *(char**)(g_p82DE3F3C + 0x124);
        pLocal = pLocal ? pLocal - 0x20 : 0;
    }
    if (pCharacter == pLocal)
    {
        sHudMessage hudMsg;
        hudMsg.nID = 0x6D;
        hudMsg.nParam = 0;
        g_pHud_82DE40A8->PostMessage(hudMsg);
        char* pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
        if ((*(bool (**)(char*))(*(char**)pSet + 0x498))(pSet))
        {
            unsigned short nKind = 0;
            switch (*(int*)(*(char**)(*(char**)(*(char**)(pThis + 0x10) + 0x19C) + 0x98) + 0x228))
            {
            case 2:
                nKind = 1;
                break;
            case 3:
                nKind = 2;
                break;
            }
            sHudMessage hudMsg2;
            hudMsg2.nID = 0x70;
            hudMsg2.nParam = nKind;
            g_pHud_82DE40A8->PostMessage(hudMsg2);
        }
    }
}


bool AI_cBaseActionIF_AutoFire_822E6D60(char* pThis);
void AI_cBaseActionIF_CheckEmpty_822E6AD8(char* pThis);

// retail 822E6C30 - PROVISIONAL name: entry 1 quick action (not flagged at +0x58, first set entry unused, body state 0x8E and its +0x590 not 1 or 6): asks vtable slot 22 for mode 0x23
bool AI_cBaseActionIF_TryQuick_822E6C30(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (*(unsigned char*)(pOwner + 0x12E) != 1 || *(unsigned char*)(pThis + 0x58))
        return false;
    char* pSet = *(char**)(pOwner + 0x19C);
    int nBytes = (*(int*)(pSet + 0xC30) - (int)(pSet + 0xC30) - 0x10) & ~3;
    if (nBytes > 0)
    {
        char* pEntry = *(char**)(*(char**)(pSet + 0xC40) + 0xBC);
        if (pEntry && pEntry - 0x20)
            return false;
    }
    if (ActionBodyState(pThis) != 0x8E)
        return false;
    char* pCharacter = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int nMode = *(int*)((*(char* (**)(char*))(*(char**)pCharacter + 0x448))(pCharacter) + 0x590);
    if (nMode == 1 || nMode == 6)
        return false;
    *(char*)(pThis + 0x55) = 1;
    pOwner = *(char**)(pThis + 0x10);
    (*(void (**)(char*, int, int, int, int))(*(char**)pThis + 0x58))(
        pThis, *(int*)(pOwner + 0x19C), 0x23, *(unsigned char*)(pOwner + 0x12E), 1);
    return true;
}

// retail 822E9560 - PROVISIONAL name: update of the 82E52A3D state (unless bit 7 of character+0x234D is set, restarts via 822E6D60 and asks slot 23 for mode 0x29)
void AI_cBaseActionIF_Update_822E9560(char* pThis)
{
    if (!(*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x234D) & 0x80))
    {
        AI_cBaseActionIF_AutoFire_822E6D60(pThis);
        char* pOwner = *(char**)(pThis + 0x10);
        (*(void (**)(char*, int, int, int))(*(char**)pThis + 0x5C))(
            pThis, *(int*)(pOwner + 0x19C), 0x29, *(unsigned char*)(pOwner + 0x12E));
    }
    AI_cBaseActionIF_CheckEmpty_822E6AD8(pThis);
}

// retail 822E95D0 - PROVISIONAL name: as 822E9560 for the 82E52A3E state, giving the quick action a chance first
void AI_cBaseActionIF_Update_822E95D0(char* pThis)
{
    if (!(*(unsigned char*)(*(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x234D) & 0x80))
    {
        AI_cBaseActionIF_AutoFire_822E6D60(pThis);
        AI_cBaseActionIF_TryQuick_822E6C30(pThis);
        if (!*(unsigned char*)(pThis + 0x53))
        {
            char* pOwner = *(char**)(pThis + 0x10);
            (*(void (**)(char*, int, int, int))(*(char**)pThis + 0x5C))(
                pThis, *(int*)(pOwner + 0x19C), 0x29, *(unsigned char*)(pOwner + 0x12E));
        }
    }
    AI_cBaseActionIF_CheckEmpty_822E6AD8(pThis);
}

// retail 822E7900 - PROVISIONAL name: draws the selected item: enters the 82E52A3D state (entry 0 when held), 82E52A3E (unless the quick action takes it), or 82E52A43 when the character cannot (vtable slot 49)
void AI_cBaseActionIF_Draw_822E7900(char* pThis, bool bAllowQuick)
{
    if (!ActionCharacterFlag(pThis))
    {
        if (*(char**)(pThis + 4) != Glob_82E52A43_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A43_State;
            *(void**)(pThis + 8) = (void*)sub_82299000;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0x93;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
            AI_cBaseActionIF_PickPose_822E6768(pThis);
        }
        return;
    }
    char* pHolder = *(char**)(pThis + 0x10);
    bool bHeld = (*(unsigned char*)(pHolder + 0x121) & 0x10) ? !*(unsigned char*)(pHolder + 0x12E) : false;
    if (bHeld)
    {
        if (*(char**)(pThis + 4) != Glob_82E52A3D_State)
        {
            ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
            unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
            char* pOwner = *(char**)(pThis + 0x10);
            *(char**)(pThis + 4) = Glob_82E52A3D_State;
            *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822E9560;
            *(void**)(pThis + 0xC) = (void*)sub_82299000;
            *(unsigned char*)(pOwner + 0x49E) = 0x8D;
            *(unsigned short*)(pOwner + 0x114) = nSerial;
            *(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) |= 0x08;
            *(char*)(pThis + 0x4E) = 0;
            AI_cBaseActionIF_PickPose_822E6768(pThis);
        }
        return;
    }
    if (bAllowQuick && AI_cBaseActionIF_TryQuick_822E6C30(pThis))
        return;
    if (*(char**)(pThis + 4) != Glob_82E52A3E_State)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nSerial = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A3E_State;
        *(void**)(pThis + 8) = (void*)AI_cBaseActionIF_Update_822E95D0;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        *(unsigned char*)(pOwner + 0x49E) = 0x8E;
        *(unsigned short*)(pOwner + 0x114) = nSerial;
        *(unsigned char*)(*(char**)(pThis + 0x10) + 0x121) &= ~0x08;
        *(char*)(pThis + 0x4E) = 0;
        AI_cBaseActionIF_PickPose_822E6768(pThis);
    }
}


extern char* g_pUnknown82DE2674;                 // retail 82DE2674 (cGameManager instance)
extern int g_n8307107C;                          // retail 8307107C (game time)
extern const float Glob_8207047C;   // retail 8207047C (0.5f)
extern const float Glob_820722DC;
extern const float Glob_82072038;   // retail 82072038
extern bool sub_824D9B18(char* pSet, int nSeat);
extern int sub_824DA028(void* pBody, int nSeat);
extern int sub_824DFC00(char* pChar); // retail 824DFC00

// retail 822E6D60 - PROVISIONAL name: repeats the selected item's action (modes 0x1D/0x1E) while the +0x4E count is below +0x4D, at most once per 300 ticks
bool AI_cBaseActionIF_AutoFire_822E6D60(char* pThis)
{
    if (*(unsigned char*)(pThis + 0x4D) > *(unsigned char*)(pThis + 0x4E)
        && *(unsigned int*)(pThis + 0x44) < (unsigned int)(g_pUnknown82DE2674 ? g_n8307107C : 0))
    {
        bool bAllowed = true;
        char* pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
        char* pTarget = AI_cBaseActionIF_GetTarget_822E5A08(pThis);
        if ((*(float (**)(char*))(*(char**)pSet + 0x2A4))(pSet) > Glob_82072038)
        {
            bAllowed = false;
        }
        else
        {
            char* pEntry = *(char**)(*(char**)(pSet + 0xC40) + 0xBC);
            if (!(pEntry && pEntry - 0x20))
            {
                char* pOwner = *(char**)(pThis + 0x10);
                if ((*(unsigned char*)(pOwner + 0x122) & 0x80) && *(unsigned char*)(pOwner + 0x12E) == 1)
                    bAllowed = false;
            }
        }
        if (bAllowed && !*(int*)(pSet + 0xC8))
        {
            int nMode = 0;
            if (sub_824D9B18(pSet, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E)))
            {
                if (sub_824DFC00(pTarget) == 1)
                    nMode = 0x1D;
            }
            else
            {
                int nSeat = sub_824DA028(pSet, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E));
                int nCount = (*(int*)(pSet + 0xC30) - (int)(pSet + 0xC30) - 0x10) >> 2;
                if (nCount > nSeat)
                {
                    char* pSlot = *(char**)(pSet + (nSeat + 0x310) * 4);
                    if (pSlot && sub_824DFC00(pSlot) == 0
                        && sub_824D9B18(pSet, *(unsigned char*)(*(char**)(pThis + 0x10) + 0x12E)))
                        nMode = 0x1E;
                }
            }
            if (nMode)
            {
                *(char*)(pThis + 0x55) = 1;
                char* pOwner = *(char**)(pThis + 0x10);
                (*(void (**)(char*, char*, int, int, int))(*(char**)pThis + 0x58))(
                    pThis, pSet, nMode, *(unsigned char*)(pOwner + 0x12E), 1);
                unsigned int nNow = g_pUnknown82DE2674 ? g_n8307107C : 0;
                *(unsigned int*)(pThis + 0x44) = nNow + 0x12C;
                ++*(unsigned char*)(pThis + 0x4E);
                return true;
            }
        }
    }
    return false;
}

// retail 822E6AD8 - PROVISIONAL name: when the set's flag +0x370 is on and half its range plus the reported height is below +0x36C, leaves via 822E5270
void AI_cBaseActionIF_CheckEmpty_822E6AD8(char* pThis)
{
    char* pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    if (*(unsigned char*)(pSet + 0x370))
    {
        float fLimit = *(float*)(pSet + 0x36C);
        float fRange = (*(float (**)(char*))(*(char**)pSet + 0x198))(pSet);
        float afPos[3];
        afPos[0] = Glob_820722DC;
        afPos[1] = Glob_820722DC;
        afPos[2] = Glob_820722DC;
        (*(void (**)(char*, float*))(*(char**)pSet + 0x154))(pSet, afPos);
        if (fRange * Glob_8207047C + afPos[1] < fLimit)
            AI_cBaseActionIF_Exit11_822E5270(pThis);
    }
}

extern void sub_822E8090(char* pThis);

// retail 822E97C0 - PROVISIONAL name
void AI_cBaseActionIF_Update_822E97C0(char* pThis)
{
    sub_822E8090(pThis);
}

// retail 822ED5D0 - PROVISIONAL name
void AI_cBaseActionIF_Update_822ED5D0(char* pThis)
{
    char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    if (!(pChar[0x53C] & 0x40))
        *(short*)(pThis + 0x1A) = 2;
}

extern char sub_824D81E8(char* pSet, char* pCharacter, float* pPos);
extern char sub_824D8A80(char* pSet, char* pCharacter, int nSel, float* pPos);
extern void sub_821858C0(float* pMatrix, XMVECTOR* pDir);
extern XMVECTOR g_aMatrix_82C3E430[4];

// retail 822E7B48 - PROVISIONAL name: turns the character towards the position at this+0x30
void AI_cBaseActionIF_Update_822E7B48(char* pThis)
{
    float* pPos = (float*)(pThis + 0x30);
    if (!pThis[0x57])
    {
        char* pOwner = *(char**)(pThis + 0x10);
        char* pSet = *(char**)(pOwner + 0x19C);
        if (!sub_824D81E8(pSet, *(char**)(pOwner + 0x104), pPos))
        {
            pOwner = *(char**)(pThis + 0x10);
            if (!sub_824D8A80(pSet, *(char**)(pOwner + 0x104), *(unsigned char*)(pOwner + 0x12E), pPos))
                return;
        }
    }
    __declspec(align(16)) float aMatrix[16];
    aMatrix[0] = 1.0f; aMatrix[1] = 0.0f; aMatrix[2] = 0.0f;
    aMatrix[4] = 0.0f; aMatrix[5] = 1.0f; aMatrix[6] = 0.0f;
    aMatrix[8] = 0.0f; aMatrix[9] = 0.0f; aMatrix[10] = 1.0f;
    aMatrix[12] = 0.0f; aMatrix[13] = 0.0f; aMatrix[14] = 0.0f;

    char* pSub = *(char**)(*(char**)(pThis + 0x10) + 0x104) + 0x20;
    typedef XMVECTOR* (*tGetPos)(XMVECTOR*, char*);
    XMVECTOR vPos;
    XMVECTOR vDir = XMVectorSubtract(*(XMVECTOR*)pPos, *((tGetPos)VSLOT(pSub, 0xC))(&vPos, pSub));
    ((float*)&vDir)[1] = 0.0f;
    XMVECTOR vDot = XMVector3Dot(vDir, vDir);
    float fLength = sqrtf(*(float*)&vDot);
    if (fLength > 0.0001f)
    {
        vDir = XMVectorMultiply(vDir, XMVectorReplicate(1.0f / fLength));
        sub_821858C0(aMatrix, &vDir);
    }
    else
    {
        *(XMVECTOR*)&aMatrix[0] = g_aMatrix_82C3E430[0];
        *(XMVECTOR*)&aMatrix[4] = g_aMatrix_82C3E430[1];
        *(XMVECTOR*)&aMatrix[8] = g_aMatrix_82C3E430[2];
        *(XMVECTOR*)&aMatrix[12] = g_aMatrix_82C3E430[3];
    }
    aMatrix[12] = pPos[0];
    aMatrix[13] = pPos[1];
    aMatrix[14] = pPos[2];
    char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void (*)(char*, float*))VSLOT(pChar, 0xAC))(pChar, aMatrix);
    pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void (*)(char*))VSLOT(pChar, 0x64))(pChar);
}

extern float g_f82D7AF70;
extern float g_f82D7AF74;
extern XMVECTOR* sub_8213C980(XMVECTOR* pOut, void* pFrame);

// retail 822E6900 - PROVISIONAL name: blends the character facing and the frame vector at the weapon set's throw speed
void AI_cBaseActionIF_ThrowVelocity_822E6900(char* pThis, float* pVec)
{
    char* pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    float fSpeed = ((float (*)(char*))VSLOT(pSet, 0x2A4))(pSet) * g_f82D7AF74;
    pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    const float* pFacing = ((const float* (*)(char*))VSLOT(pSet, 0xBC))(pSet);
    XMVECTOR vFacing = XMVectorSet(pFacing[0], pFacing[1], pFacing[2], 1.0f);
    pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    XMVECTOR vNormal = XMVector3Normalize(vFacing);
    void* pFrame = ((void* (*)(char*))VSLOT(pSet, 0x150))(pSet);
    XMVECTOR vOut;
    XMVECTOR vAim = *sub_8213C980(&vOut, pFrame);
    float fBase = g_fTbl_82BAE734[5];
    float fSign = pThis[0x50] ? -fBase : fBase;
    float k = g_f82D7AF70;
    XMVECTOR vResult = XMVectorAdd(XMVectorMultiply(vNormal, XMVectorReplicate(fBase - k)),
                                   XMVectorMultiply(XMVectorMultiply(vAim, XMVectorReplicate(fSign)), XMVectorReplicate(k)));
    *(XMVECTOR*)pVec = XMVectorMultiply(vResult, XMVectorReplicate(fSpeed));
}

// retail 822E5A98 - PROVISIONAL name
void AI_cBaseActionIF_Begin_822E5A98(char* pThis, const int* pData)
{
    pThis[0x54] = 1;
    pThis[0x53] = (char)pData[1];
}

// retail 822E6F90 - PROVISIONAL name
void AI_cBaseActionIF_SetWeaponValue_822E6F90(char* pThis, float fValue)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pSet = *(char**)(pOwner + 0x19C);
    if (pSet && !(g_n82D98EE4 && !g_n82DE3EA8))
        sub_824D9E40(pSet, *(unsigned char*)(pOwner + 0x12E), fValue);
}

// retail 822E9EA8 - PROVISIONAL name
void AI_cBaseActionIF_ClearPending_822E9EA8(char* pThis)
{
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(unsigned char*)(pThis + 0x24) &= 0x1F;
}

// retail 822EC7E0 - PROVISIONAL name
void AI_cBaseActionIF_Reset_822EC7E0(char* pThis)
{
    pThis[0x25] = 0;
    pThis[0x24] = 1;
    pThis[0x26] = 1;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
}

// retail 822E7AE8 - PROVISIONAL name: moves the character to a position
void AI_cBaseActionIF_MoveTo_822E7AE8(char* pThis, float* pPos)
{
    float f1 = sub_82298430(*(char**)(*(char**)(pThis + 0x10) + 0x104));
    char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    typedef int (*tForward)(char*, float*, float, float, int, char*, int);
    ((tForward)cCharacterMotion_ForwardPos_822BB838)(pChar, pPos, f1, *(float*)(pChar + 0x6D0), -1, pChar, 0);
}

// retail 822E6B80 - PROVISIONAL name
void AI_cBaseActionIF_Stop_822E6B80(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    if (pThis[0x5A])
    {
        if (pOwner[0x122] & 0x80)
            return;
    }
    else
    {
        char* pChar = *(char**)(pOwner + 0x104);
        if (!(pChar[0x53C] & 0x40) || *(float*)(pChar + 0x530) > 0.0f)
        {
            AI_cBaseActionIF_Detach_822E6800(pThis, 0);
            return;
        }
    }
    pOwner = *(char**)(pThis + 0x10);
    ((void (*)(char*, char*, int, int, int))VSLOT(pThis, 0x58))(
        pThis, *(char**)(pOwner + 0x19C), 0x1D, *(unsigned char*)(pOwner + 0x12E), 1);
}

extern char Glob_82E52A2F_State[];
extern char Glob_82E52A32_State[];
extern char Glob_82E52A33_State[];
extern float g_f82D7AF5C;
extern float g_f82D7AF60;
extern float g_f820709BC;
extern void sub_824D9F20(char* pSet, unsigned char nIndex, float fValue);

// retail 822E7068 - PROVISIONAL name
void AI_cBaseActionIF_SetSpeedForState_822E7068(char* pThis)
{
    char* pOwner = *(char**)(pThis + 0x10);
    char* pSet = *(char**)(pOwner + 0x19C);
    if (!pSet)
        return;
    char* pState = *(char**)(pThis + 4);
    unsigned char nSel = *(unsigned char*)(pOwner + 0x12E);
    float f = g_f820709BC;
    if (pState == Glob_82E52A2F_State)
        f = g_f82D7AF60;
    else if (pState == Glob_82E52A32_State)
        f = g_f82D7AF5C;
    else if (pState == Glob_82E52A33_State)
    {
        f = g_f82D7AF5C;
        nSel = (unsigned char)sub_824DA028(pSet, nSel);
    }
    sub_824D9F20(pSet, nSel, f);
}

extern void sub_822EB280();

// retail 822EAC48 - PROVISIONAL name: releases the owner's handlers and enters the 82E52A4A state
char AI_cBaseActionIF_Enter82E52A4A_822EAC48(char* pThis)
{
    if (!(*(unsigned int*)(pThis + 0x20) >> 30 & 1))
    {
        char* pOwner = *(char**)(pThis + 0x10);
        if ((pOwner[0x493] & 0x80) && !(pOwner[0x498] & 0x40))
            sub_822D9730(pOwner);
        cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    }
    if (*(char**)(pThis + 4) != Glob_82E52A4A_State)
    {
        ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
        unsigned short nId = *(unsigned short*)(pThis + 0x18);
        char* pOwner = *(char**)(pThis + 0x10);
        *(char**)(pThis + 4) = Glob_82E52A4A_State;
        *(void**)(pThis + 8) = (void*)sub_822EB280;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
        pOwner[0x49E] = 0x1F;
        *(unsigned short*)(pOwner + 0x114) = nId;
    }
    return 1;
}

struct sActionMsgMove : sActionMsg
{
    float m_f18;                // +0x18 (overlays the base tail)
    unsigned char m_b19;
    unsigned char m_b1A;
    unsigned char m_b1B;
    int m_n1C;                  // +0x1C
};

// retail 822EAD10 - PROVISIONAL name: sends a kind 3 message (9, 0xA or 6) and returns whether it succeeded
bool AI_cBaseActionIF_SendMove_822EAD10(char* pThis)
{
    __declspec(align(16)) struct
    {
        const void* m_pType;
        int m_n04;
        unsigned char m_b08, m_b09, m_bStatus, m_b0B;
        float m_f0C, m_f10, m_f14;
        unsigned char m_b18, m_b19, m_b1A, m_b1B;
        int m_n1C;
    } msg;
    msg.m_pType = Glob_82089D9C;
    msg.m_n04 = 0;
    msg.m_b08 = 3;
    msg.m_b09 = 0;
    msg.m_bStatus = 1;
    msg.m_b0B &= 0x1F;
    msg.m_f0C = g_fTbl_82BAE734[5];
    msg.m_f10 = g_fTbl_82BAE734[4];
    msg.m_f14 = g_fTbl_82BAE734[4];
    msg.m_b18 = 0;
    msg.m_b19 = 0;
    msg.m_b1A = 0;
    msg.m_n1C = 0;
    int nKind = 9;
    if (pThis[0x33])
    {
        char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
        if (*(float*)(pChar + 0x530) > *(float*)(*(char**)(pChar + 0x4D0) + 0x1C8))
        {
            msg.m_n1C = 9;
            nKind = 0xA;
        }
        else
            msg.m_n1C = 6;
        msg.m_b0B |= 0x80;
    }
    else
        msg.m_n1C = 6;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), (sActionMsg*)&msg, nKind);
    pThis[0x33] = 0;
    return msg.m_bStatus == 0;
}

// retail 822EAE38 - PROVISIONAL name: sends the kind 0x11 / 0x12 message
bool AI_cBaseActionIF_SendKind11_822EAE38(char* pThis)
{
    sActionMsg msg;
    msg.m_pType = Glob_82089DC0;
    msg.m_b0B &= 0x1F;
    (*(char**)(pThis + 0x10))[0x125] = 4;
    (*(char**)(pThis + 0x10))[0x124] = 0;
    msg.m_b09 = 0;
    msg.m_n04 = 0;
    msg.m_bStatus = 1;
    msg.m_b08 = 6;
    msg.m_n0C = 3;
    msg.m_b0B &= 0x1F;
    char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    int nKind = 0x11;
    if (((char (*)(char*))VSLOT(pChar, 0xC4))(pChar))
        nKind = 0x12;
    cActionManager_SendMessage_822D67C0(*(char**)(pThis + 0x10), &msg, nKind);
    return msg.m_bStatus == 0;
}

// retail 822F2370 - PROVISIONAL name: owner stage in 0x37..0x5B except 0x45
bool AI_cBaseActionIF_IsStage_822F2370(char* pThis)
{
    switch (*(unsigned char*)(*(char**)(pThis + 0x10) + 0x49E))
    {
    case 0x37: case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E: case 0x3F:
    case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x46: case 0x47: case 0x48: case 0x49:
    case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50: case 0x51: case 0x52:
    case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: case 0x58: case 0x59: case 0x5A: case 0x5B:
        return true;
    default:
        return false;
    }
}

extern void sub_822DFD78();
extern char Glob_82E52A21_State[];
extern const char Glob_8208C2A8[];

// retail 82302828 - PROVISIONAL name: initialises the state object with vtable 8208C2A8
void AI_cBaseActionIF_ConstructState_82302828(char* pThis)
{
    *(short*)(pThis + 0x18) = -1;
    *(void**)(pThis + 8) = (void*)sub_82299000;
    *(void**)(pThis + 0xC) = (void*)sub_822DFD78;
    *(char**)(pThis + 4) = Glob_82E52A21_State;
    *(const char**)pThis = Glob_8208C2A8;
    *(int*)(pThis + 0x10) = 0;
    *(int*)(pThis + 0x14) = 0;
    *(short*)(pThis + 0x1A) = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(unsigned int*)(pThis + 0x20) &= 0x1FFFFFFF;
    float* pVec = (float*)(pThis + 0x40);
    pVec[0] = 0.0f; pVec[1] = 0.0f; pVec[2] = 0.0f;
    pVec[4] = 0.0f; pVec[5] = 0.0f; pVec[6] = 0.0f;
    pVec[8] = 0.0f; pVec[9] = 0.0f; pVec[10] = 0.0f;
    *(unsigned int*)(pThis + 0x20) |= 0x80000000;
}

extern unsigned char cCharacterMotion_ForwardProbe_822BB8B0(char* p, float* pPos, char* pSet, int nArg);
extern float g_f8206F394;
extern float g_f820722CC;

// retail 822E58A0 - PROVISIONAL name: true when nothing blocks the way from just above the position
bool AI_cBaseActionIF_IsProbeClear_822E58A0(char* pThis, float fValue, const float* pPos)
{
    char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fHeight = ((float (*)(char*))VSLOT(pChar, 0x19C))(pChar);
    __declspec(align(16)) float aFrom[4];
    aFrom[0] = pPos[0];
    aFrom[3] = g_f820722CC;
    aFrom[2] = pPos[2];
    aFrom[1] = pPos[1] + (fHeight + g_f820709BC) + g_f8206F394;
    char* pSet = *(char**)(*(char**)(pThis + 0x10) + 0x19C);
    float fRange = ((float (*)(char*))VSLOT(pSet, 0x2A4))(pSet);
    char* pOwner = *(char**)(pThis + 0x10);
    if (fRange > g_f8206F394)
    {
        pSet = *(char**)(pOwner + 0x19C);
        XMVECTOR* pA = ((XMVECTOR* (*)(char*))VSLOT(pSet, 0x184))(pSet);
        XMVECTOR* pB = ((XMVECTOR* (*)(char*))VSLOT(pSet, 0xBC))(pSet);
        XMVECTOR vDir = XMVectorAdd(*pB, *pA);
        XMVECTOR vTo = XMVectorAdd(*(XMVECTOR*)aFrom, XMVectorMultiply(vDir, XMVectorReplicate(fValue)));
        pOwner = *(char**)(pThis + 0x10);
        return cCharacterMotion_ProbeHit_822BB748(*(char**)(pOwner + 0x104), aFrom, (float*)&vTo, 0, *(char**)(pOwner + 0x19C));
    }
    return !cCharacterMotion_ForwardProbe_822BB8B0(*(char**)(pOwner + 0x104), aFrom, *(char**)(pOwner + 0x19C), 0);
}

extern char sub_822F9448(char* pThis);

// retail 822F1240 - PROVISIONAL name
char AI_cBaseActionIF_TryStart_822F1240(char* pThis)
{
    if (*(unsigned int*)(pThis + 0x20) >> 30 & 1)
        return 0;
    char* pOwner = *(char**)(pThis + 0x10);
    char bOk;
    if (!(pOwner[0x49A] & 4))
        bOk = 0;
    else if (pOwner[0x495] & 0x20)
        bOk = 0;
    else
    {
        char* pChar = *(char**)(pOwner + 0x104);
        if (*(float*)(pChar + 0x534) < 0.0f)
            bOk = 0;
        else
        {
            pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
            if (*(float*)(pChar + 0x534) > *(float*)(*(char**)(pChar + 0x4D0) + 0x25C))
                bOk = 0;
            else if (!(!(pChar[0x232C] & 4) && pChar[0x107D]))
                bOk = 0;
            else if (pChar[0x92A] & 0x80)
                bOk = 0;
            else
                bOk = AI_cBaseActionIF_CanTrigger_822DF1F8(pThis, 1);
        }
    }
    if (bOk)
        return sub_822F9448(pThis);
    return bOk;
}

extern bool sub_822F2800(char* pThis, XMVECTOR* pFrom, XMVECTOR* pTo, char* p220, char* p240, char* p230, char* p244);
extern const float g_flt82072D84; // -0.2
extern const float g_flt820EDDD8; // 0.22
extern const double g_dbl820EDE78; // 0.75

// retail 822F4CD8 - PROVISIONAL name: builds the probe segment below and above the position along the +0x3D0 axis
// and runs it (822F2800); the result goes to +0x1D1.
void AI_cBaseActionIF_SetupProbe_822F4CD8(char* pThis)
{
    XMVECTOR* pFrom = (XMVECTOR*)(pThis + 0x1E0);
    *pFrom = *(XMVECTOR*)(pThis + 0x3E0);
    float fY = *(float*)(pThis + 0x3E4);
    char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    float fHeight = ((float (*)(char*))VSLOT(pChar, 0x198))(pChar);
    XMVECTOR* pAxis = (XMVECTOR*)(pThis + 0x3D0);
    XMVECTOR* pDown = (XMVECTOR*)(pThis + 0x210);
    XMVECTOR* pUp = (XMVECTOR*)(pThis + 0x200);
    XMVECTOR* pTo = (XMVECTOR*)(pThis + 0x1F0);
    float fDown = g_flt82072D84;
    float fUp = g_flt820EDDD8;
    *(float*)(pThis + 0x1E4) = fY - (float)(fHeight * g_dbl820EDE78);
    *pDown = *pAxis;
    *pDown = XMVectorMultiply(*pDown, XMVectorReplicate(fDown));
    *pFrom = XMVectorAdd(*pFrom, *pDown);
    *pUp = *pAxis;
    *pUp = XMVectorMultiply(*pUp, XMVectorReplicate(fUp));
    *pTo = *pFrom;
    *pTo = XMVectorAdd(*pTo, *pUp);
    pThis[0x1D1] = sub_822F2800(pThis, pFrom, pTo, pThis + 0x220, pThis + 0x240, pThis + 0x230, pThis + 0x244) ? 1 : 0;
}
extern void sub_822F8750(char* pThis);
extern void sub_822F8818();
extern void sub_822F8820();

// retail 822F8088 - PROVISIONAL name: enters the 82E52A56 state (owner stage 0x37)
void AI_cBaseActionIF_Enter82E52A56_822F8088(char* pThis)
{
    cActionManager_ReleaseHandlersA_822DB7E8(*(char**)(pThis + 0x10));
    pThis[0x1290] = 0;
    char* pOwner = *(char**)(pThis + 0x10);
    *(unsigned short*)(pOwner + 0x114) = *(unsigned short*)(pThis + 0x18);
    pOwner[0x49E] = 0x37;
    pThis[0x40] = 1;
    char* pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    ((void (*)(char*, int))VSLOT(pChar, 0x434))(pChar, (pChar[0x234D] & 0x80) ? 4 : 3);
    AI_cBaseActionIF_SetupProbe_822F4CD8(pThis);
    XMVECTOR* pSrc = (XMVECTOR*)(pThis + 0x420);
    XMVECTOR* pDst = (XMVECTOR*)(pThis + 0x1250);
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    pDst[2] = pSrc[2];
    pDst[3] = pSrc[3];
    float fMax = *(float*)(pThis + 0x2B4);
    if (*(float*)(pThis + 0x2A4) > fMax)
        fMax = *(float*)(pThis + 0x2A4);
    pChar = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    XMVECTOR vPos = *(XMVECTOR*)(pThis + 0x1280);
    float fHeight = ((float (*)(char*))VSLOT(pChar, 0x198))(pChar);
    float* pOut = (float*)(pThis + 0x1280);
    pOut[0] = ((float*)&vPos)[0];
    pOut[1] = fMax - fHeight;
    pOut[2] = ((float*)&vPos)[2];
    if (*(char**)(pThis + 4) != Glob_82E52A56_State)
    {
        ((void (*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A56_State;
        *(void**)(pThis + 8) = (void*)sub_822F8818;
        *(void**)(pThis + 0xC) = (void*)sub_822F8820;
        sub_822F8750(pThis);
    }
}

extern void sub_8213C980(XMMATRIX* pOut, const void* pSource); // retail 8213C980, declared only
extern void sub_822F81F8(char* pThis);                          // retail 822F81F8, declared only
struct sVecCopy_822F8750 { __int64 a, b; };

// retail 822F8750 - PROVISIONAL name (helper of the 822F8088 state): +0x12E0 = (body position - +0x1280) * 82071FE0,
// then runs 822F81F8.
void AI_cBaseActionIF_822F8750(char* pThis)
{
    char* pBody = *(char**)(*(char**)(pThis + 0x10) + 0x104);
    XMMATRIX mBody;
    sub_8213C980(&mBody, ((void* (*)(char*))VSLOT(pBody, 0x150))(pBody));
    __declspec(align(16)) float afScale[4];
    float fScale = g_f82071FE0;
    afScale[0] = afScale[1] = afScale[2] = afScale[3] = fScale;
    XMVECTOR vScale = *(XMVECTOR*)afScale;
    __declspec(align(16)) sVecCopy_822F8750 start;
    start = *(sVecCopy_822F8750*)(pThis + 0x1280);
    *(XMVECTOR*)(pThis + 0x12E0) = XMVectorMultiply(XMVectorSubtract(mBody.r[3], *(XMVECTOR*)&start), vScale);
    pThis[0x12F0] = 4;
    pThis[0x12F1] = 4;
    sub_822F81F8(pThis);
    pThis[0x146C] = 0;
}
