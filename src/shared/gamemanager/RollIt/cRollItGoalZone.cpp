#include <xtl.h>
#include <xboxmath.h>
#include <math.h>
#include "fundamental/Memory.h"
// z:\rtw\depts\prog\libraries\shared\gamemanager\rollit\cRollItGoalZone.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cRollItGoalZone.h"
#include "rws/attributes.h"
#include "fundamental/Matrix.h"

// retail 8238E870 (no .pdata)
const char* cRollItGoalZone::RetName() const
{
    return "cRollItGoalZone";
}

// retail 82B20758: static initialiser registering the class with the RWS class factory (object 830710F7).
RWS_REGISTERCLASS(cRollItGoalZone, 0xB0);

extern void sub_8238E390(void* pThis, const RWS::CAttributePacket& attr); // retail 8238E390 (zone base attribute handler, shared with cJammerZone)
extern char* sub_82AB6918(char* pDst, const void* pSrc, unsigned int nCount); // retail 82AB6918 (strncpy)

extern char Vtbl_82080E3C[]; // retail 82080E3C (CEventHandler)
extern char Vtbl_820A0C40[]; // retail 820A0C40
extern char Vtbl_820A0C74[]; // retail 820A0C74
extern int g_831A4680; // retail 831A4680 (message id)
extern int g_831A4BD8; // retail 831A4BD8 (ERROR_NOT_A_VALID_MESSAGE_ID)
extern void sub_827102D0(void* pHandler, void* pId, unsigned short priority); // retail 827102D0 (CEventHandler::LinkMsgToEventHandler)

// retail 8238EF60
cRollItGoalZone::cRollItGoalZone(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    int* h = (int*)(p + 0x18);
    *(int*)(p + 0x4) = 0;
    *(int*)(p + 0x8) = 0;
    *(int*)(p + 0xc) = 0;
    *(int*)(p + 0x10) = 0;
    *(int*)(p + 0x14) = 0;
    *(char**)h = Vtbl_82080E3C;
    h[1] = 1;
    *(char**)p = Vtbl_820A0C40;
    *(char**)h = Vtbl_820A0C74;
    ((Fun_Runtime::Mtx*)(p + 0x30))->Set(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    *(bool*)(p + 0x76) = false;
    *(bool*)(p + 0xac) = false;
    *(int*)(p + 0xa8) = 0;
    *(bool*)(p + 0x74) = false;
    *(bool*)(p + 0x75) = false;
    *(int*)(p + 0xa4) = 0;
    if (g_831A4680 != g_831A4BD8)
        sub_827102D0(h, &g_831A4680, 0x8000);
}

// retail 8238F100
void cRollItGoalZone::HandleAttributes(const RWS::CAttributePacket& attr)
{
    char* p = (char*)this;
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "cRollItGoalZone";
    cursor.Step(0);
    while (!cursor.IsFinished())
    {
        switch (cursor.m_pEntry->m_nType)
        {
        case 0:
            *(unsigned int*)(p + 0x70) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        case 1:
            sub_82AB6918(p + 0x76, &cursor.m_pEntry->m_Data, 0x1F);
            *(char*)(p + 0x95) = 0;
            break;
        case 2:
            *(unsigned int*)(p + 0x98) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        case 3:
            *(unsigned int*)(p + 0x9C) = SwapU32(&cursor.m_pEntry->m_Data);
            break;
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    sub_8238E390(this, attr);
}

extern char Vtbl_82075144[]; // retail 82075144
extern void sub_827101E0(void* pHandler, void* pMsg); // retail 827101E0 (cEventHandler::UnLinkMsg)
extern void sub_8270E458(void* pThis); // retail 8270E458 (attribute handler base cleanup)
extern int g_nUnknown831A4680; // retail 831A4680: the message id the handler at +0x18 listens for

// retail 8238F058: cRollItGoalZone scalar deleting destructor (compiler-generated; the base chain is not modelled yet).
void* cRollItGoalZone_DeletingDtor(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = Vtbl_820A0C40;
    *(void**)(p + 0x18) = Vtbl_820A0C74;
    sub_827101E0(p + 0x18, &g_nUnknown831A4680);
    *(void**)(p + 0x18) = Vtbl_82080E3C;
    *(void**)p = Vtbl_82075144;
    sub_8270E458(p + 0x8);
    if (nFlags & 1)
        operator delete(pThis);
    return pThis;
}

extern unsigned char* g_pUnknown82DE2674; // retail 82DE2674 (game manager singleton)
extern void sub_8238DD00(void* pManager, unsigned int nValue); // retail 8238DD00

// retail 8238E750: goal zone state setter (0 = idle, 1 = active, 2 = done); state stored at +0xB4.
void sub_8238E750(void* pThis, unsigned int nState)
{
    char* p = (char*)pThis;
    int nNew;
    if (nState == 0)
    {
        nNew = 0;
        *(int*)(p + 0xa0) = *(int*)(p + 0x94);
        *(int*)(p + 0xa4) = 0;
    }
    else if (nState == 1)
    {
        if (*(int*)(p + 0xb4) != 1)
        {
            if (*(int*)(p + 0xa0) == 0)
                *(int*)(p + 0xa0) = *(int*)(p + 0x94);
            *(int*)(p + 0xa4) = *(int*)(*(unsigned char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
        }
        nNew = 1;
    }
    else
    {
        if (nState > 2)
            return;
        if (*(int*)(p + 0xb4) != 2)
            sub_8238DD00(g_pUnknown82DE2674, *(unsigned int*)(p + 0x90) & 0xff);
        nNew = 2;
    }
    *(int*)(p + 0xb4) = nNew;
}

extern char* g_p82DE27E4; // retail 82DE27E4 (game state object)
void cRollItGoalZone_UpdateScoring_8238F298(char* pThis); // retail 8238F298

class cRollItTarget_
{
public:
    void SetHealth(float fHealth); // retail cGameBase::SetHealth
};

class cRollItZoneBase_
{
public:
#define RZ_(n) virtual void Slot##n();
#define RZ10_(n) RZ_(n##0) RZ_(n##1) RZ_(n##2) RZ_(n##3) RZ_(n##4) RZ_(n##5) RZ_(n##6) RZ_(n##7) RZ_(n##8) RZ_(n##9)
    RZ_(0) RZ_(1) RZ_(2) RZ_(3) RZ_(4) RZ_(5) RZ_(6) RZ_(7) RZ_(8) RZ_(9)
    RZ10_(1) RZ10_(2) RZ10_(3) RZ10_(4) RZ10_(5) RZ10_(6) RZ10_(7)
    RZ_(80) RZ_(81) RZ_(82) RZ_(83) RZ_(84) RZ_(85) RZ_(86) RZ_(87)
#undef RZ10_
#undef RZ_
    virtual void SetActive(int bActive); // +0x124 (slot 73)
};

// retail 8238EE18 (PROVISIONAL name): a goal was scored - counts it for the side, hides this zone and zeroes the health
// of every object on that side's list.
void cRollItGoalZone_Score_8238EE18(void* pThis, unsigned char nSide)
{
    char* pState = g_p82DE27E4;
    *(unsigned char*)(pState + 0x416) = nSide;
    if (nSide == 1)
        ++*(int*)(pState + 0x410);
    else
        ++*(int*)(pState + 0x40C);
    ((cRollItZoneBase_*)pThis)->SetActive(0);
    pState = g_p82DE27E4;
    char* pEntry;
    if (nSide == 1)
    {
        *(unsigned char*)(pState + 0x2FF) = 0;
        pEntry = *(char**)(pState + 0x458);
        *(unsigned char*)(pState + 0x2FF) = 1;
    }
    else
    {
        *(unsigned char*)(pState + 0x2FE) = 0;
        pEntry = *(char**)(pState + 0x498);
        *(unsigned char*)(pState + 0x2FE) = 1;
    }
    while (pEntry != 0)
    {
        char* pObj = *(char**)(pEntry + 0x1DC);
        if (pObj != 0 && *(char**)(pObj + 0x124) != 0 && *(char**)(pObj + 0x124) - 0x20 != 0)
        {
            char* pTarget = *(char**)(pObj + 0x124);
            pTarget = (pTarget != 0) ? pTarget - 0x20 : 0;
            ((cRollItTarget_*)pTarget)->SetHealth(0.0f);
        }
        if (nSide == 1)
        {
            unsigned char nNext = *(unsigned char*)(pState + 0x2FF);
            if (nNext >= 0x10)
                break;
            pEntry = ((char**)pState)[0x116 + nNext];
            *(unsigned char*)(pState + 0x2FF) = nNext + 1;
        }
        else
        {
            unsigned char nNext = *(unsigned char*)(pState + 0x2FE);
            if (nNext >= 0x10)
                break;
            pEntry = ((char**)pState)[0x126 + nNext];
            *(unsigned char*)(pState + 0x2FE) = nNext + 1;
        }
    }
}

extern char g_Unknown82C3E4C4[]; // retail 82C3E4C4 (tuning block)

// PROVISIONAL: true when the actor at pActor is within fRange of vCentre
static __forceinline bool RollIt_IsInside(char* pActor, const XMVECTOR& vCentre, float fRange)
{
    int* pSub = (int*)(pActor + 0x20);
    XMVECTOR vBuf;
    XMVECTOR* pPos = ((XMVECTOR* (*)(XMVECTOR*, int*))(*(void***)pSub)[0xC / 4])(&vBuf, pSub);
    XMVECTOR vDelta = XMVectorSubtract(*pPos, vCentre);
    return sqrtf(XMVector3Dot(vDelta, vDelta).x) < fRange - *(float*)(g_Unknown82C3E4C4 + 0x14);
}

// retail 8238F298 (PROVISIONAL name): scores when exactly one of the two actors has stayed in the zone for long enough
void cRollItGoalZone_UpdateScoring_8238F298(char* pThis)
{
    unsigned char* pMgr = g_pUnknown82DE2674;
    if (pMgr == 0)
        return;
    if (pThis[0xAC] == 0)
    {
        *(char**)(pMgr + 0x2C0) = pThis;
        pThis[0xAC] = 1;
    }
    pThis[0x74] = 0;
    pThis[0x75] = 0;
    XMVECTOR vCentre = *(XMVECTOR*)(pThis + 0x60);
    float fRange = (float)*(unsigned*)(pThis + 0x9C);
    if (*(char**)(pMgr + 0x2C8) != 0 && RollIt_IsInside(*(char**)(pMgr + 0x2C8), vCentre, fRange))
        pThis[0x74] = 1;
    if (*(char**)(pMgr + 0x2C4) != 0 && RollIt_IsInside(*(char**)(pMgr + 0x2C4), vCentre, fRange))
        pThis[0x75] = 1;
    if (!((pThis[0x74] != 0 && pThis[0x75] == 0) || (pThis[0x74] == 0 && pThis[0x75] != 0)))
    {
        *(int*)(pThis + 0xA8) = 0;
        *(int*)(pThis + 0xA4) = *(int*)(pThis + 0x98);
        return;
    }
    unsigned uNow = *(unsigned*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
    if (uNow - *(unsigned*)(pThis + 0xA8) > 1000)
    {
        --*(int*)(pThis + 0xA4);
        *(int*)(pThis + 0xA8) = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
    }
    if (*(int*)(pThis + 0xA4) == 0)
        cRollItGoalZone_Score_8238EE18(g_pUnknown82DE2674, pThis[0x74] != 0 ? 1 : 2);
}

// retail 8238F260 (PROVISIONAL name; vtable 820A0C74 slot 5, handler at +0x18): when the game state at (82DE27E4)+0x304 is 7
// and the message id is the one the handler listens for (831A4680), runs 8238F298 on the owning zone (handler - 0x18).
void cRollItGoalZone_Slot5_8238F260(char* pHandler, int* pMsg)
{
    if (*(int*)(g_p82DE27E4 + 0x304) != 7)
        return;
    if ((unsigned)*pMsg == (unsigned)g_831A4680)
        cRollItGoalZone_UpdateScoring_8238F298(pHandler - 0x18);
}

extern void sub_8238F058(void* pThis, unsigned nFlags); // retail 8238F058 (cRollItGoalZone scalar deleting destructor)

// retail 82390C08 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x18) tail-calling the scalar deleting destructor
void cRollItGoalZone_Slot0_82390C08(char* pThis, unsigned nFlags)
{
    sub_8238F058(pThis - 0x18, nFlags);
}
