// cBaseActionIF (z:\rtw\depts\prog\libraries\shared\character\cBaseActionIF.h) - raw-offset functional pass.
// this+0x10 = owning character interface; character+0x104 = character object. Asserts (L"Character") compiled out.

#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "character/cActionMsg.h"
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
extern void sub_82314D28();   // retail 82314D28 (82E52AAD state handler, declared only)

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
