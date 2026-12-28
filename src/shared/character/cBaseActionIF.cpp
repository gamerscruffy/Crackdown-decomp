// cBaseActionIF (z:\rtw\depts\prog\libraries\shared\character\cBaseActionIF.h) - raw-offset functional pass.
// this+0x10 = owning character interface; character+0x104 = character object. Asserts (L"Character") compiled out.

#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "character/cActionMsg.h"
#include "fundamental/Vector.h"
#include "hud/cHud.h"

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

extern void sub_822E75D0(char* pThis);   // retail 822E75D0, declared only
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
            sub_822E75D0(pThis);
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
