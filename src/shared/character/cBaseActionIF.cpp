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

extern void sub_82299000();    // retail 82299000 (default state data)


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

