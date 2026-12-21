// cBaseActionIF (z:\rtw\depts\prog\libraries\shared\character\cBaseActionIF.h) - raw-offset functional pass.
// this+0x10 = owning character interface; character+0x104 = character object. Asserts (L"Character") compiled out.

#include "fundamental/Vector.h"
using namespace Fun_Runtime;
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern char* g_p82DE3EA0; // retail 82DE3EA0

// retail 822DEE38: non-zero when the character can take input.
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

// ---- cStateMachine2 (Fundamental/cStateMachine2.h) instance helpers used by the action classes ----
extern char Glob_82E52A21[];   // retail 82E52A21 (idle-state marker)
// retail 822DB7E8: releases the object at +0xF4 and any of the 21 entries at +0x1C still active.
void sub_822DB7E8(void* pObj)
{
    typedef void (*tVirtual)(void*);
    char* p = (char*)pObj;
    void* pItem = *(void**)(p + 0xF4);
    if (pItem)
    {
        (*(tVirtual**)pItem)[0x10 / 4](pItem);
        *(void**)(p + 0xF4) = 0;
    }
    char** ppEntry = (char**)(p + 0x1C);
    for (int i = 0; i < 21; ++i, ++ppEntry)
    {
        char* e = *ppEntry;
        if (!e)
            continue;
        bool bUsed = *(short*)(e + 0x1A) > 0 || *(int*)(e + 0x1C) != 0;
        if (bUsed || (*(unsigned int*)(e + 0x20) & 0x40000000))
            (*(tVirtual**)*ppEntry)[0x10 / 4](*ppEntry);
    }
}

// retail 822DB8B8 - PROVISIONAL name: drop the +0xF8 state, then call virtual 0x10 on every active state in the +0x70 array
void sub_822DB8B8(void* pObj)
{
    typedef void (*tVirtual)(void*);
    char* p = (char*)pObj;
    void* pState = *(void**)(p + 0xF8);
    if (pState != 0)
    {
        (*(tVirtual**)pState)[0x10 / 4](pState);
        *(void**)(p + 0xF8) = 0;
    }
    char** pIt = (char**)(p + 0x70);
    for (int i = 0; i < *(unsigned char*)(p + 0xA6); ++i, ++pIt)
    {
        char* q = *pIt;
        bool bActive = *(short*)(q + 0x1A) > 0 || *(int*)(q + 0x1C) != 0;
        if (bActive || (*(unsigned*)(q + 0x20) & 0x40000000) != 0)
            (*(tVirtual**)*pIt)[0x10 / 4](*pIt);
    }
}

// retail 822DFD78: default state callback; registers the state on its owner (+0x10) by kind (+0x14: 3 or 4)
void sub_822DFD78(int* pThis)
{
    if (pThis[5] == 3)
    {
        char* pObj = (char*)pThis[4];
        sub_822DB7E8(pObj);
        *(int**)(pObj + 0xF4) = pThis;
    }
    else if (pThis[5] == 4)
    {
        char* pObj = (char*)pThis[4];
        sub_822DB8B8(pObj);
        *(int**)(pObj + 0xF8) = pThis;
    }
    pThis[8] |= 0x40000000;
}
extern void sub_82299000();    // retail 82299000 (default state data)

// retail 822DEF40 - PROVISIONAL name: reset the state machine to the idle state (if not there already) then call virtual 0x4C
void AI_cStateMachine2_ResetToIdle_822DEF40(int* pThis)
{
    if ((char*)pThis[1] != Glob_82E52A21)
    {
        ((void(*)())pThis[3])();
        pThis[1] = (int)Glob_82E52A21;
        pThis[3] = (int)sub_822DFD78;
        pThis[2] = (int)sub_82299000;
        pThis[8] = pThis[8] & 0xBFFFFFFF;
    }
    ((void(*)(void*))VSLOT(pThis, 0x4C))(pThis);
}

// retail 822DF0F8 - PROVISIONAL name: if flag bit30 is set, reset to idle and call virtual 0x4C; else clear short at +0x1A
void AI_cStateMachine2_ClearOrReset_822DF0F8(int* pThis)
{
    if (((unsigned)pThis[8] >> 0x1E & 1) == 0)
    {
        *(short*)((char*)pThis + 0x1A) = 0;
    }
    else
    {
        if ((char*)pThis[1] != Glob_82E52A21)
        {
            ((void(*)())pThis[3])();
            pThis[1] = (int)Glob_82E52A21;
            pThis[2] = (int)sub_82299000;
            pThis[3] = (int)sub_822DFD78;
            pThis[8] = pThis[8] & 0xBFFFFFFF;
        }
        ((void(*)(void*))VSLOT(pThis, 0x4C))(pThis);
    }
}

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

extern void sub_822DB8B8(void* pChar);

// retail 82313550 - PROVISIONAL name: begin state 0x1B on the owning character, then force the state machine to idle and set flags
char AI_cStateMachine2_EnterState1B_82313550(char* pThis)
{
    if (((unsigned)*(int*)(pThis + 0x20) >> 0x1E & 1) == 0)
    {
        sub_822DB8B8(*(void**)(pThis + 0x10));
    }
    char* pChar = *(char**)(pThis + 0x10);
    unsigned short nVal = *(unsigned short*)(pThis + 0x18);
    pChar[0x49F] = 0x1B;
    *(unsigned short*)(pChar + 0x116) = nVal;
    if (*(char**)(pThis + 4) != Glob_82E52A21)
    {
        ((void(*)(void*))*(void**)(pThis + 0xC))(pThis);
        *(char**)(pThis + 4) = Glob_82E52A21;
        *(void**)(pThis + 8) = (void*)sub_82299000;
        *(void**)(pThis + 0xC) = (void*)sub_82299000;
    }
    pThis[0x58] = 1;
    pThis[0x59] = 1;
    pThis[0x5B] = 0;
    return 1;
}

// Stack message dispatched through sub_822D67C0 (layout from the two senders below).
#include "character/cActionMsg.h"
extern void sub_822D67C0(void* pTarget, sActionMsg* pMsg, int nKind);
extern const char Glob_8208B0FC[];
extern const char Glob_82089DA8[];
extern const float Glob_820722DC;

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
    sub_822D67C0(*(void**)(pThis + 0x10), &msg, 5);
    return msg.m_bStatus == 0;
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
    sub_822D67C0(*(void**)(pThis + 0x10), &msg, 2);
    return msg.m_bStatus == 0;
}
