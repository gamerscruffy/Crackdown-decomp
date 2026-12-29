// cGenericVehicleAgent.cpp - retail source path cGenericVehicleAgent.cpp (AI vehicle agents).
// The class is not modelled yet; functions are raw-offset free functions with PROVISIONAL names.

#include <xtl.h>
#include <xboxmath.h>
#include <math.h>
#include "ai/aieventmanager/cActionFinishedEvents.h"
#include "network/cNetRoleObject.h"
#include <new>
#include "fundamental/Memory.h"

extern float g_f8207047C;
extern bool sub_821AA980(char* pThis);
extern void sub_821BBC88(void* pObj, int nArg);
extern bool sub_821A0C90(float fA, float fB, int nA, int nB);
extern void sub_821B0050(char* pThis);
extern void sub_821AB5A0(char* pThis);
extern bool sub_821BC1E0(char* pTimer); // retail 821BC1E0
extern float g_afUnknown82BAB4E8[];
extern char* g_pUnknown82DE2674;

// The vehicle object's host, returned by value through vtable slot 0xC.
struct sGVAgentPos
{
    XMVECTOR m_v;
};

static float cGenericVehicleAgent_Now()
{
    return (float)*(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
}

// retail 821B34F0 - PROVISIONAL name: progress tracking of the state at +0x8C: counts moves of more than
// g_afUnknown82BAB4E8[5] (squared) and samples the speed for two timers.
void cGenericVehicleAgent_UpdateProgress_821B34F0(void* pObj)
{
    char* p = (char*)pObj;
    void* pHost = *(void**)(p + 0x64);
    sGVAgentPos pos;
    ((void (*)(sGVAgentPos*, void*))(*(void***)pHost)[3])(&pos, pHost);
    XMVECTOR* pLast = (XMVECTOR*)(p + 0xE0);
    XMVECTOR vDelta = XMVectorSubtract(pos.m_v, *pLast);
    if (XMVector3LengthSq(vDelta).x > g_afUnknown82BAB4E8[5])
    {
        *pLast = pos.m_v;
        ++*(int*)(p + 0xF0);
    }
    if (sub_821BC1E0(p + 0x110))
    {
        XMVECTOR* pSample = (XMVECTOR*)(p + 0x100);
        XMVECTOR v = XMVectorSubtract(pos.m_v, *pSample);
        *(float*)(p + 0xCC) = sqrtf(XMVector3LengthSq(v).x) / *(float*)(p + 0x118);
        *pSample = pos.m_v;
        *(float*)(p + 0x114) = 1.0f;
        *(float*)(p + 0x110) = cGenericVehicleAgent_Now();
        *(float*)(p + 0x118) = 1.0f;
    }
    if (sub_821BC1E0(p + 0x130))
    {
        XMVECTOR* pSample = (XMVECTOR*)(p + 0x120);
        float fScale = *(float*)(p + 0xD4);
        XMVECTOR v = XMVectorSubtract(pos.m_v, *pSample);
        *(float*)(p + 0xD0) = sqrtf(XMVector3LengthSq(v).x) / *(float*)(p + 0x138);
        *pSample = pos.m_v;
        *(float*)(p + 0x134) = fScale;
        *(float*)(p + 0x130) = cGenericVehicleAgent_Now();
        *(float*)(p + 0x138) = fScale;
    }
}
extern void sub_821B2F80(void* pObj, int nArg);
extern void sub_821B5FB8(void* pObj, float fArg);
extern float g_f82072038;
extern float g_f8206F5A4;
extern float g_f82072F40;
extern bool sub_821AC558(char* pThis, int nState);
extern void sub_821AC810(char* pThis, int nState);
extern bool sub_821AE410(char* pThis, int nState);
extern void sub_821AFB38(char* pThis, int nState);
extern void* Vtbl_8207EA08[];
extern void* Vtbl_8207B734[];
extern float g_f82BAB4F8;
extern float g_f82BAB4FC;
bool cGenericVehicleAgent_CheckVehicleLow_821AB360(char* pThis);
extern bool sub_821A93A0(const void* pFrom, const void* pTo, bool bAbs); // retail 821A93A0: 3 args
extern float Glob_820722CC;
extern void sub_821CBB90(void* pObj, int nFlag);
extern void sub_821AA8C0(char* pThis);
extern float Glob_820722DC;
extern void* Vtbl_8207EC00[];
extern float g_f82C626C0;
extern void* g_p82DE2368;
extern void* sub_821AAAD0(char* pThis);
extern float g_f82BAB4F8;
extern bool sub_822B7640(char* p, char* pOther);
extern void* sub_82140960(void* pPool, int nSize);
extern void sub_82140A40(void* pMgr, void* pEvent);
extern void sub_8213FE38(void* pEvent, int nType, void* pSource);
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;
extern void* Vtbl_8207EC6C[];
extern void* Vtbl_8207EC48[];
extern void* Vtbl_8207C2F0[];
extern void* Vtbl_820C49A0[];
extern void sub_824D22A0(void* pVehicle, void* pParams);

extern float g_f820ED650;

// retail 821A0B78 PROVISIONAL name: extent (max - min on one axis) of the vehicle's bounds, from vslot 0x268 filling an 8-float box
float cGenericVehicleAgent_GetBoundsExtent_821A0B78(void* pVehicle)
{
    float box[8];
    for (int i = 0; i < 8; ++i)
        box[i] = g_f820ED650;
    ((void(*)(void*, float*))(*reinterpret_cast<void***>(pVehicle))[0x268 / 4])(pVehicle, box);
    return box[6] - box[2];
}

// retail 821A9418 PROVISIONAL name: true while the agent has any reason to keep going (query, low vehicle, no target, fast vehicle)
bool cGenericVehicleAgent_ShouldContinue_821A9418(char* pThis)
{
    bool bA = *reinterpret_cast<unsigned char*>(pThis + 0x155) && *reinterpret_cast<int*>(pThis + 0x160);
    char* pVeh = *reinterpret_cast<char**>(pThis + 0x80);
    pVeh = pVeh ? pVeh - 0x20 : 0;
    char* pSub = pVeh + 0x20;
    char buf[0x10];
    ((void (*)(void*, void*))(*reinterpret_cast<void***>(pSub))[0xC / 4])(buf, pSub);
    bool bQuery = sub_821A93A0(pThis + 0x100, buf, bA != 0);
    bool bLow = cGenericVehicleAgent_CheckVehicleLow_821AB360(pThis);
    void* pTarget = *reinterpret_cast<void**>(pThis + 0x98);
    bool bNoTarget = !((bool (*)(void*))(*reinterpret_cast<void***>(pTarget))[0xC4 / 4])(pTarget);
    pVeh = *reinterpret_cast<char**>(pThis + 0x80);
    pVeh = pVeh ? pVeh - 0x20 : 0;
    bool bFast;
    if (*reinterpret_cast<unsigned char*>(pVeh + 0xBF0))
        bFast = false;
    else
        bFast = *reinterpret_cast<float*>(pVeh + 0xC10) > g_f82C626C0;
    return bQuery || bLow || bNoTarget || bFast;
}

// retail 821A98B0 PROVISIONAL name: clears flag +0x68, marks the brain, and posts a type-0x2A event for the vehicle's target
void cGenericVehicleAgent_PostTargetEvent_821A98B0(char* pThis)
{
    *reinterpret_cast<unsigned char*>(pThis + 0x68) = 0;
    *reinterpret_cast<unsigned char*>(*reinterpret_cast<char**>(pThis + 0x58) + 0x7F) = 1;
    char* pBrain = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 0x58) + 0xC0);
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x78);
    pVehicle = pVehicle ? pVehicle - 0x20 : 0;
    void* pTarget = ((void* (*)(void*))(*reinterpret_cast<void***>(pVehicle))[0x4F4 / 4])(pVehicle);
    if (pTarget && !(sub_822B7640(pBrain, (char*)pTarget) & 0xFF))
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (*reinterpret_cast<unsigned*>(pMgr + 0xA8) < 0x5DC)
        {
            char* pEvt = static_cast<char*>(sub_82140960(g_AIEventPool_82BACF90, 0x40));
            if (pEvt)
            {
                sub_8213FE38(pEvt, 0x2A, pBrain ? pBrain + 0x20 : 0);
                *reinterpret_cast<void***>(pEvt) = Vtbl_8207EC6C;
                *reinterpret_cast<void***>(pEvt + 0x14) = Vtbl_8207C2F0;
                *reinterpret_cast<void***>(pEvt + 0x1C) = Vtbl_820C49A0;
            }
            sub_82140A40(pMgr, pEvt);
        }
    }
}

// retail 821A9A18 PROVISIONAL name: on state change (4, 0xF/0x11, ...) posts an enter-vehicle-finished event, then sets +0x68
void cGenericVehicleAgent_OnStateChange_821A9A18(char* pThis, int nA, int nB, int nC)
{
    if (nA != 4)
        return;
    bool bFlag;
    if (nB == 0xF)
    {
        if (nC == 3)
            bFlag = true;
        else if (nC == 2)
            bFlag = false;
        else
            return;
    }
    else if (nB == 0x11 && nC == 3)
        bFlag = false;
    else
        return;
    char* pMgr = g_pAIEventMgr_82DE23A4;
    char* pBrain = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 0x58) + 0xC0);
    if (*reinterpret_cast<unsigned*>(pMgr + 0xA8) < 0x5DC)
    {
        cEnterVehicleFinishedEvent* pEvt = new cEnterVehicleFinishedEvent(pBrain ? reinterpret_cast<cScriptHost*>(pBrain + 0x20) : 0, bFlag);
        sub_82140A40(pMgr, pEvt);
    }
    *reinterpret_cast<unsigned char*>(pThis + 0x68) = 1;
}

// retail 821AA0A8 PROVISIONAL name: once, when the brain's target is within +0x6C, posts a type-0x6A event carrying a value from the owner
void cGenericVehicleAgent_CheckTargetInRange_821AA0A8(char* pThis)
{
    if (*reinterpret_cast<unsigned char*>(pThis + 0x69))
        return;
    char* pBrain = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 0x58) + 0xC0);
    char* pOwner = *reinterpret_cast<char**>(pBrain + 0x124);
    pOwner = pOwner ? pOwner - 0x20 : 0;
    char* pTarget = *reinterpret_cast<char**>(pOwner + 0x15CC);
    if (!pTarget)
        return;
    char* pListener = *reinterpret_cast<char**>(pTarget + 0x850);
    if (pListener && pListener - 0x20)
    {
        char* pSub = pListener - 0x20;
        ((void (*)(void*, float))(*reinterpret_cast<void***>(pSub))[0x120 / 4])(pSub, Glob_820722DC);
    }
    float fDist = ((float (*)(void*))(*reinterpret_cast<void***>(pTarget))[0xC0 / 4])(pTarget);
    float fRange = *reinterpret_cast<float*>(pThis + 0x6C);
    if (fDist > fRange * fRange)
        return;
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*reinterpret_cast<unsigned*>(pMgr + 0xA8) < 0x5DC)
    {
        char* pEvt = static_cast<char*>(sub_82140960(g_AIEventPool_82BACF90, 0x44));
        if (pEvt)
        {
            char* pSrc = pBrain ? pBrain + 0x20 : 0;
            sub_8213FE38(pEvt, 0x6A, pSrc);
            *reinterpret_cast<void***>(pEvt) = Vtbl_8207EC00;
            *reinterpret_cast<void***>(pEvt + 0x14) = Vtbl_8207C2F0;
            *reinterpret_cast<void***>(pEvt + 0x1C) = Vtbl_820C49A0;
            char* pObj = pSrc ? pSrc - 0x20 : 0;
            *reinterpret_cast<int*>(pEvt + 0x40) = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pObj + 0x9D8) + 0x94);
        }
        sub_82140A40(pMgr, pEvt);
    }
    *reinterpret_cast<unsigned char*>(pThis + 0x69) = 1;
}

// retail 821AA4A0 PROVISIONAL name: folds the vehicle and target ids plus two fields into the (+0x38 sum, +0x4A count) accumulator
void cGenericVehicleAgent_Accumulate_821AA4A0(char* pThis)
{
    double* pAcc = reinterpret_cast<double*>(pThis + 0x38);
    unsigned short* pCount = reinterpret_cast<unsigned short*>(pThis + 0x4A);
    short* pDec = reinterpret_cast<short*>(pThis + 0x48);
    char* pVeh = *reinterpret_cast<char**>(pThis + 0x80);
    double v1;
    if (pVeh && pVeh - 0x20)
    {
        char* pSub = pVeh - 0x20 + 0x18;
        v1 = (double)((int (*)(void*))(*reinterpret_cast<void***>(pSub))[1])(pSub);
    }
    else
    {
        *pDec = (short)(*pDec - 1);
        v1 = (double)*pDec;
    }
    *pCount += 1;
    *pAcc = v1 + *pAcc;
    *pCount += 1;
    *pAcc = (double)*reinterpret_cast<int*>(pThis + 0x94) + *pAcc;
    char* pTarget = *reinterpret_cast<char**>(pThis + 0x98);
    double v2;
    if (pTarget)
    {
        char* pSub = pTarget + 0x18;
        *pCount += 1;
        v2 = (double)((int (*)(void*))(*reinterpret_cast<void***>(pSub))[1])(pSub);
    }
    else
    {
        *pCount += 1;
        *pDec = (short)(*pDec - 1);
        v2 = (double)*pDec;
    }
    *pCount += 1;
    *pAcc = v2 + *pAcc;
    *pAcc = (double)*reinterpret_cast<unsigned char*>(pThis + 0x9C) + *pAcc;
}

// retail 821AB360 PROVISIONAL name: true when the vehicle's vector (vcall +0x150, +0x10) has y below
// the threshold and vcall +0x218 reports nothing.
bool cGenericVehicleAgent_CheckVehicleLow_821AB360(char* pThis)
{
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = pVehicle ? pVehicle - 0x20 : 0;
    char* pVec = ((char* (*)(void*))(*reinterpret_cast<void***>(pVehicle))[0x150 / 4])(pVehicle) + 0x10;
    float v[4];
    *reinterpret_cast<long long*>(&v[0]) = *reinterpret_cast<long long*>(pVec);
    *reinterpret_cast<long long*>(&v[2]) = *reinterpret_cast<long long*>(pVec + 8);
    bool bLow = !(v[1] >= g_f8207047C);
    pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = pVehicle ? pVehicle - 0x20 : 0;
    void* pRes = ((void* (*)(void*))(*reinterpret_cast<void***>(pVehicle))[0x218 / 4])(pVehicle);
    return pRes ? false : bLow;
}

// retail 821AB420 PROVISIONAL name: picks a status code (0xA low vehicle, 9 no target, 7 fast, 0 otherwise)
int cGenericVehicleAgent_GetStatusCode_821AB420(char* pThis)
{
    if (cGenericVehicleAgent_CheckVehicleLow_821AB360(pThis))
        return 0xA;
    void* pTarget = *reinterpret_cast<void**>(pThis + 0x98);
    if (!((bool (*)(void*))(*reinterpret_cast<void***>(pTarget))[0xC4 / 4])(pTarget))
        return 9;
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = pVehicle ? pVehicle - 0x20 : 0;
    bool bFast;
    if (*reinterpret_cast<unsigned char*>(pVehicle + 0xBF0))
        bFast = false;
    else
        bFast = *reinterpret_cast<float*>(pVehicle + 0xC10) > g_f82C626C0;
    return bFast ? 7 : 0;
}

extern float g_f82070A7C;

// retail 821AB508 PROVISIONAL name: true when the target's +0xD0 float is below a limit, +0x68 of the sub object is non-zero and the controller's +0x8EC float exceeds a threshold
bool cGenericVehicleAgent_CheckControllerValue_821AB508(char* pThis)
{
    if (*reinterpret_cast<float*>(*reinterpret_cast<char**>(pThis + 0x8C) + 0xD0) < g_f82070A7C
        && *reinterpret_cast<float*>(*reinterpret_cast<char**>(pThis + 0x88) + 0x68) != Glob_820722DC)
    {
        char* pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
        pVehicle = pVehicle ? pVehicle - 0x20 : 0;
        char* pCtl = *reinterpret_cast<char**>(pVehicle + 0x850);
        pCtl = pCtl ? pCtl - 0x20 : 0;
        bool bOver = *reinterpret_cast<float*>(pCtl + 0x8EC) > g_f82BAB4F8;
        return bOver != 0;
    }
    return false;
}

extern unsigned int g_nUnknown8307107C;   // retail 8307107C (frame tick)

// retail 821AB5A0 PROVISIONAL name: latches the +0x9E flag when the vehicle controller's +0x8EC float exceeds a threshold (also caching the controller's +0x8C0 value at +0xB0); otherwise clears both every 30th frame tick. Returns the flag.
unsigned char cGenericVehicleAgent_UpdateLatchedFlag_821AB5A0(char* pThis)
{
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = pVehicle ? pVehicle - 0x20 : 0;
    char* pCtl = *reinterpret_cast<char**>(pVehicle + 0x850);
    pCtl = pCtl ? pCtl - 0x20 : 0;
    bool bOver = *reinterpret_cast<float*>(pCtl + 0x8EC) > g_f82BAB4F8;
    if (bOver)
    {
        pThis[0x9E] = 1;
        pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
        pVehicle = pVehicle ? pVehicle - 0x20 : 0;
        pCtl = *reinterpret_cast<char**>(pVehicle + 0x850);
        pCtl = pCtl ? pCtl - 0x20 : 0;
        *reinterpret_cast<int*>(pThis + 0xB0) = *reinterpret_cast<int*>(pCtl + 0x8C0);
        return pThis[0x9E];
    }
    if (g_nUnknown8307107C % 30 == 0)
    {
        pThis[0x9E] = 0;
        *reinterpret_cast<int*>(pThis + 0xB0) = 0;
    }
    return pThis[0x9E];
}

// retail 821AB670 PROVISIONAL name: copies a flag into bit 5 of a byte on the vehicle's linked object and stores the byte at vehicle +0xBF3
void cGenericVehicleAgent_SetLinkedFlag_821AB670(char* pThis, unsigned char bFlag)
{
    char* p80 = *reinterpret_cast<char**>(pThis + 0x80);
    if (!p80)
        return;
    char* pVehicle = p80 - 0x20;
    if (!pVehicle)
        return;
    p80 = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = p80 ? p80 - 0x20 : 0;
    char* pB = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pVehicle + 0xC40) + 0xBC);
    if (!pB)
        return;
    char* pC = pB - 0x20;
    if (!pC)
        return;
    char* pD = *reinterpret_cast<char**>(pC + 0x124);
    if (!pD)
        return;
    if (!(pD - 0x20))
        return;
    pD = *reinterpret_cast<char**>(pC + 0x124);
    pD = pD ? pD - 0x20 : 0;
    unsigned char b = *reinterpret_cast<unsigned char*>(pD + 0x234E);
    *reinterpret_cast<unsigned char*>(pD + 0x234E) = (unsigned char)((b & ~0x20) | ((bFlag & 1) << 5));
    p80 = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = p80 ? p80 - 0x20 : 0;
    *reinterpret_cast<unsigned char*>(pVehicle + 0xBF3) = bFlag;
}

// retail 821AB710 PROVISIONAL name: stores state at +0x68 and posts a type 0x75 event (queue limit 0x5DC) carrying the state and the owner's +0x9D8 table entry +0x94
void cGenericVehicleAgent_SetStateAndPostEvent_821AB710(char* pThis, int nArg)
{
    *reinterpret_cast<int*>(pThis + 0x68) = nArg;
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*reinterpret_cast<unsigned int*>(pMgr + 0xA8) < 0x5DC)
    {
        int* p = reinterpret_cast<int*>(sub_82140960(g_AIEventPool_82BACF90, 0x4C));
        if (p)
        {
            char* pBrain = *reinterpret_cast<char**>(pThis + 0x98);
            sub_8213FE38(p, 0x75, pBrain ? pBrain + 0x20 : 0);
            int nState = *reinterpret_cast<int*>(pThis + 0x68);
            p[0] = reinterpret_cast<int>(Vtbl_8207EC48);
            p[5] = reinterpret_cast<int>(Vtbl_8207C2F0);
            p[7] = reinterpret_cast<int>(Vtbl_820C49A0);
            p[0x11] = nState;
            p[0x12] = 0;
            p[0x10] = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pBrain + 0x9D8) + 0x94);
        }
        sub_82140A40(pMgr, p);
    }
}

// retail 821ABC30 PROVISIONAL name: true when the vehicle's current table entry is missing or has flag 0x1000
bool cGenericVehicleAgent_IsEntryFlagged_821ABC30(char* pThis)
{
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = pVehicle ? pVehicle - 0x20 : 0;
    char* pRet = ((char* (*)(void*))(*reinterpret_cast<void***>(pVehicle))[0x458 / 4])(pVehicle);
    char* pInfo = *reinterpret_cast<char**>(pRet + 4);
    if (pInfo)
    {
        char* pTable = *reinterpret_cast<char**>(pInfo + 8);
        unsigned int nIndex = *reinterpret_cast<unsigned short*>(pInfo + 4);
        int* pFirst = *reinterpret_cast<int**>(pTable + 0x1C);
        if (pFirst && nIndex < (unsigned int)((*reinterpret_cast<int**>(pTable + 0x20) - pFirst)))
        {
            char* pEntry = reinterpret_cast<char**>(*reinterpret_cast<char**>(pTable + 0x1C))[nIndex];
            if (pEntry)
                return (*reinterpret_cast<unsigned int*>(pEntry + 4) & 0x1000) != 0;
        }
    }
    return true;
}

// retail 821ABCE0 PROVISIONAL name: puts the vehicle controller into state 3, resetting its target fields when it was not already in state 3
void cGenericVehicleAgent_EnterState3_821ABCE0(char* pThis)
{
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = pVehicle ? pVehicle - 0x20 : 0;
    char* pCtl = *reinterpret_cast<char**>(pVehicle + 0x850);
    pCtl = pCtl ? pCtl - 0x20 : 0;
    if (*reinterpret_cast<int*>(pCtl + 0x8DC) != 3)
    {
        *reinterpret_cast<int*>(pCtl + 0x8E0) = 1;
        *reinterpret_cast<int*>(pCtl + 0x78C) = -1;
        *reinterpret_cast<unsigned char*>(pCtl + 0x7A8) = 0;
        *reinterpret_cast<int*>(pCtl + 0x8DC) = 3;
        return;
    }
    *reinterpret_cast<int*>(pCtl + 0x8DC) = 3;
}

// retail 821ABD48 PROVISIONAL name: submits a default parameter block (zeros, three floats, +0x10 = 0xFF) to the vehicle
void cGenericVehicleAgent_SubmitDefaults_821ABD48(char* pThis)
{
    float f[3];
    unsigned char b[0x14];
    f[0] = g_f82BAB4F8;
    f[1] = g_f82BAB4F8;
    f[2] = g_f82BAB4F8;
    for (int i = 0; i < 0x14; ++i)
        b[i] = 0;
    b[4] = 0xFF;
    char blk[0x1C];
    for (int i = 0; i < 3; ++i)
        reinterpret_cast<float*>(blk)[i] = f[i];
    for (int i = 0; i < 0x10; ++i)
        blk[0xC + i] = b[i];
    char* pVehicle = *reinterpret_cast<char**>(pThis + 0x80);
    pVehicle = pVehicle ? pVehicle - 0x20 : 0;
    sub_824D22A0(pVehicle, blk);
}

// retail 821AC0A8 PROVISIONAL name: accumulates three counters into the double at +0x38
void cGenericVehicleAgent_AccumulateCounters_821AC0A8(char* pThis)
{
    cGenericVehicleAgent_Accumulate_821AA4A0(pThis);
    double d = (double)*reinterpret_cast<int*>(pThis + 0xCC) + (double)*reinterpret_cast<int*>(pThis + 0xC8)
        + (double)*reinterpret_cast<int*>(pThis + 0xC4);
    *reinterpret_cast<unsigned short*>(pThis + 0x4A) += 3;
    *reinterpret_cast<double*>(pThis + 0x38) = d + *reinterpret_cast<double*>(pThis + 0x38);
}

// retail 821AC130 PROVISIONAL name: caches the helper result and the first entry of the world's list
void cGenericVehicleAgent_CacheWorldEntry_821AC130(char* pThis)
{
    *reinterpret_cast<void**>(pThis + 0x98) = sub_821AAAD0(pThis);
    int* pEntry = *reinterpret_cast<int**>(*reinterpret_cast<char**>(reinterpret_cast<char*>(g_p82DE2368) + 0x158) + 0x50);
    *reinterpret_cast<int**>(pThis + 0x6C) = pEntry;
    if (pEntry)
        *reinterpret_cast<int*>(pThis + 0x70) = *pEntry;
}

// retail 821AC2F8 PROVISIONAL name: tears down the agent's helper objects and resets the vehicle's control state
void cGenericVehicleAgent_Shutdown_821AC2F8(char* pThis)
{
    char* pBrain = *reinterpret_cast<char**>(pThis + 0x84);
    void* pHandler = *reinterpret_cast<void**>(pBrain + 0xDC);
    if (pHandler)
    {
        ((void (*)(void*, int))(**reinterpret_cast<void****>(pHandler)))(pHandler, 1);
        *reinterpret_cast<void**>(pBrain + 0xDC) = 0;
    }
    if (*reinterpret_cast<int*>(pThis + 0xF4))
    {
        void* pA = *reinterpret_cast<void**>(pThis + 0xEC);
        if (pA)
            sub_821CBB90(pA, 1);
        void* pB = *reinterpret_cast<void**>(pThis + 0xF0);
        if (pB)
            sub_821CBB90(pB, 1);
    }
    sub_821AA8C0(pThis);
    char* pOwner = *reinterpret_cast<char**>(*reinterpret_cast<char**>(pThis + 0x98) + 0x124);
    pOwner = pOwner ? pOwner - 0x20 : 0;
    bool bRes = ((bool (*)(void*))(*reinterpret_cast<void***>(pOwner))[0xC4 / 4])(pOwner) != 0;
    char* pVeh = *reinterpret_cast<char**>(pThis + 0x80);
    if (!bRes && pVeh && pVeh - 0x20)
    {
        char* pV = pVeh - 0x20;
        char* pListener = *reinterpret_cast<char**>(pV + 0x850);
        if (pListener && pListener - 0x20)
        {
            char* pL = pListener - 0x20;
            ((void (*)(void*, float))(*reinterpret_cast<void***>(pL))[0x120 / 4])(pL, Glob_820722CC);
            pV = *reinterpret_cast<char**>(pThis + 0x80);
            pV = pV ? pV - 0x20 : 0;
            pL = *reinterpret_cast<char**>(pV + 0x850);
            pL = pL ? pL - 0x20 : 0;
            if (*reinterpret_cast<int*>(pL + 0x8DC) != 2)
                *reinterpret_cast<int*>(pL + 0x8E0) = 2;
            *reinterpret_cast<int*>(pL + 0x8DC) = 2;
            cGenericVehicleAgent_SubmitDefaults_821ABD48(pThis);
            pV = *reinterpret_cast<char**>(pThis + 0x80);
            pV = pV ? pV - 0x20 : 0;
            *reinterpret_cast<unsigned char*>(pV + 0x7DD) = 1;
            pV = *reinterpret_cast<char**>(pThis + 0x80);
            pV = pV ? pV - 0x20 : 0;
            pL = *reinterpret_cast<char**>(pV + 0x850);
            pL = pL ? pL - 0x20 : 0;
            char buf[0x10];
            ((void (*)(void*, void*))(*reinterpret_cast<void***>(pL))[0x104 / 4])(buf, pL);
        }
    }
}

// retail 821B0F28 PROVISIONAL name: constructor of the net-role helper object the agent creates (vtbl 8207EA08)
char* cGenericVehicleAgent_ConstructNetHelper_821B0F28(char* pThis)
{
    new (pThis) Network::cNetRoleObject();
    *reinterpret_cast<int*>(pThis + 0x58) = 0;
    *reinterpret_cast<int*>(pThis + 0x5C) = 0;
    *reinterpret_cast<void***>(pThis) = Vtbl_8207EA08;
    float* f = reinterpret_cast<float*>(pThis);
    f[0x60 / 4] = g_f82BAB4F8;
    f[0x64 / 4] = g_f82BAB4F8;
    f[0x68 / 4] = g_f82BAB4F8;
    f[0x6C / 4] = g_f82BAB4F8;
    f[0x70 / 4] = g_f82BAB4F8;
    f[0x80 / 4] = Glob_820722DC;
    f[0x84 / 4] = Glob_820722DC;
    f[0x88 / 4] = Glob_820722DC;
    f[0x90 / 4] = Glob_820722DC;
    f[0x94 / 4] = Glob_820722DC;
    f[0x98 / 4] = Glob_820722DC;
    f[0xA0 / 4] = Glob_820722DC;
    f[0xA4 / 4] = Glob_820722DC;
    f[0xA8 / 4] = Glob_820722DC;
    f[0xB0 / 4] = Glob_820722DC;
    f[0xB4 / 4] = Glob_820722DC;
    f[0xB8 / 4] = Glob_820722DC;
    f[0xC0 / 4] = Glob_820722DC;
    f[0xC4 / 4] = Glob_820722DC;
    f[0xC8 / 4] = Glob_820722DC;
    *reinterpret_cast<int*>(pThis + 0xDC) = 0;
    *reinterpret_cast<void***>(pThis + 0xD0) = Vtbl_8207B734;
    *reinterpret_cast<int*>(pThis + 0xE0) = 0;
    f[0xE4 / 4] = g_f82BAB4F8;
    f[0xE8 / 4] = g_f82BAB4F8;
    *reinterpret_cast<unsigned char*>(pThis + 0xEC) = 0;
    f[0xF0 / 4] = -g_f82BAB4FC;
    f[0xF4 / 4] = g_f82BAB4F8;
    return pThis;
}

// retail 821AFE40 PROVISIONAL name: per-tick state update; when the current state is 0x16 picks the first valid state, then advances
void cGenericVehicleAgent_UpdateState_821AFE40(char* pThis)
{
    int* pState = reinterpret_cast<int*>(pThis + 0xC4);
    if (*pState == 0x16)
    {
        int nState = 0;
        if (!sub_821AC558(pThis, 0))
        {
            while (nState != 0x16)
            {
                ++nState;
                if (sub_821AC558(pThis, nState))
                    break;
            }
        }
        *pState = nState;
        sub_821AC810(pThis, nState);
        *reinterpret_cast<unsigned char*>(pThis + 0xC0) = 1;
    }
    if (sub_821AE410(pThis, *pState))
    {
        sub_821AFB38(pThis, *pState);
        int nCur = *pState;
        bool bKeep = nCur == 0xC || nCur == 0x15;
        if (!bKeep)
            *reinterpret_cast<int*>(pThis + 0xCC) = nCur;
        int nNext = *reinterpret_cast<int*>(pThis + 0xC8);
        *pState = nNext;
        if (nNext != 0x16)
        {
            *reinterpret_cast<int*>(pThis + 0xC8) = 0x16;
            sub_821AC810(pThis, *pState);
            *reinterpret_cast<unsigned char*>(pThis + 0xC0) = 1;
            return;
        }
    }
    *reinterpret_cast<unsigned char*>(pThis + 0xC0) = 0;
}

// retail 821B2698 PROVISIONAL name: classifies the vehicle's scaled speed into a 0/1/2 state
void cGenericVehicleAgent_UpdateSpeedState_821B2698(char* pThis, char* pVeh)
{
    float fScaled = ((float(*)(void*))(*reinterpret_cast<void***>(pVeh))[0x358 / 4])(pVeh) * g_f8206F5A4;
    int nState;
    if (fScaled < g_f8207047C)
    {
        *reinterpret_cast<int*>(pThis + 0x5C) = 0;
        nState = 2;
    }
    else if (*reinterpret_cast<float*>(pThis + 0x64) < g_f82BAB4F8)
    {
        *reinterpret_cast<float*>(pThis + 0x60) = *reinterpret_cast<float*>(pThis + 0x64);
        *reinterpret_cast<float*>(pThis + 0x64) = g_f82BAB4F8;
        float fLimit = g_f82BAB4F8 * g_f82BAB4FC + fScaled;
        float fCur = *reinterpret_cast<float*>(pThis + 0x68);
        *reinterpret_cast<float*>(pThis + 0x68) = (fCur < fLimit) ? fCur : fLimit;
        *reinterpret_cast<int*>(pThis + 0x5C) = 0;
        nState = 1;
    }
    else
    {
        nState = 0;
        *reinterpret_cast<int*>(pThis + 0x5C) = 0;
    }
    *reinterpret_cast<int*>(pThis + 0x58) = nState;
}

// retail 821AFF40 PROVISIONAL name: per-tick update of the vehicle agent's controller
void cGenericVehicleAgent_Tick_821AFF40(char* pThis)
{
    if (!sub_821AA980(pThis))
        return;
    char* pCtl = *reinterpret_cast<char**>(pThis + 0x8C);
    if (*reinterpret_cast<unsigned int*>(*reinterpret_cast<char**>(pThis + 0x90) + 8) < 2)
    {
        cGenericVehicleAgent_SetStateAndPostEvent_821AB710(pThis, 1);
        return;
    }
    sub_821BBC88(*reinterpret_cast<void**>(pThis + 0x84), 0);
    if (sub_821A0C90(g_f82072038, *reinterpret_cast<float*>(pCtl + 0xCC), 10, 100))
        sub_821B0050(pThis);
    sub_821AB5A0(pThis);
    *reinterpret_cast<float*>(*reinterpret_cast<char**>(pThis + 0x8C) + 0xD4) = g_f82072F40;
    cGenericVehicleAgent_UpdateProgress_821B34F0(*reinterpret_cast<void**>(pThis + 0x8C));
    char* pVeh = *reinterpret_cast<char**>(pThis + 0x80);
    cGenericVehicleAgent_UpdateSpeedState_821B2698(*reinterpret_cast<char**>(pThis + 0x88), pVeh ? pVeh - 0x20 : 0);
    cGenericVehicleAgent_UpdateState_821AFE40(pThis);
    sub_821B2F80(*reinterpret_cast<void**>(pThis + 0x8C), 1);
    sub_821B5FB8(*reinterpret_cast<void**>(pThis + 0x8C), *reinterpret_cast<float*>(*reinterpret_cast<char**>(pThis + 0x88) + 0x68));
}

// retail 821A1880 (no .pdata): RetName virtual of cGenericVehicleAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cGenericVehicleAgent_RetName_821A1880(void* pThis)
{
    return "GenericVehicleAgent";
}

extern char Vtbl_8207EBA0[]; // retail 8207EBA0
extern void* Vtbl_820E5958[]; // retail 820E5958
extern char Vtbl_8207CAEC[]; // retail 8207CAEC
extern char Vtbl_8208E040[]; // retail 8208E040

// retail 821AA438: cGenericVehicleAgent destructor body (PROVISIONAL free-function form; symbol name kept so the deleting
// destructor in DeletingDestructors.cpp links). Unlinks the safe pointer at +0x74 and resets the vtables.
void Dtor_821AA438(void* pThis)
{
    char* p = (char*)pThis;
    char* pNode = p + 0x74;
    *(char**)p = Vtbl_8207EBA0;
    *(void***)pNode = Vtbl_8207B734; // retail 8207B734 (safe-pointer node vtable, live)
    if (*(char**)(pNode + 0xC) != 0)
    {
        *(char**)(*(char**)(pNode + 8) + 4) = *(char**)(pNode + 4);
        *(char**)(*(char**)(pNode + 4) + 8) = *(char**)(pNode + 8);
    }
    *(void***)pNode = Vtbl_820E5958; // retail 820E5958 (safe-pointer node vtable, final)
    *(char**)(p + 0x5C) = Vtbl_8207CAEC;
    *(char**)p = Vtbl_8208E040;
}

// retail 821AA620 (PROVISIONAL name): links the agent's safe pointer (+0x74/+0x80) to the driver's vehicle-agent target
// (player object +0x15CC), caches its type (vcall slot 1 on the sub-object at +0x18) and builds the four helper objects (+0x84..+0x90).
extern void sub_821CBFE0(int nArg0, void* pTarget, void* pArg2);
extern void* sub_821B6970(void* pMem);
extern void* sub_821B9DA0(void* pMem, void* pTarget, void* pArg2);
extern void* sub_821B2770(void* pMem, void* pArg1);
extern void* sub_82381650(int nSize, int nTag, const char* pFile, int nLine);
static const char kGenericVehicleAgentFile[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\agents\\vehicleagents\\cGenericVehicleAgent.cpp";

struct sSafePtrTemp { void* m_pVtbl; int m_nPrev; int m_nNext; int m_nTarget; };

void cGenericVehicleAgent_LinkTarget_821AA620(char* pThis)
{
    sSafePtrTemp tmp;
    int nPlayer = *(int*)(*(int*)(*(int*)(*(int*)(pThis + 0x58) + 0x14) + 0x128) + 0x124);
    int nBase = nPlayer - 0x20;
    if (nPlayer == 0)
        nBase = 0;
    int nTarget = *(int*)(nBase + 0x15CC) + 0x20;
    if (*(int*)(nBase + 0x15CC) == 0)
        nTarget = 0;
    tmp.m_nTarget = nTarget;
    if (nTarget != 0)
    {
        tmp.m_nNext = nTarget + 4;
        tmp.m_nPrev = *(int*)(nTarget + 8);
        *(int*)(nTarget + 8) = (int)&tmp;
        *(int*)(tmp.m_nPrev + 8) = (int)&tmp;
    }
    if (*(int*)(pThis + 0x80) != 0)
    {
        *(int*)(*(int*)(pThis + 0x7C) + 4) = *(int*)(pThis + 0x78);
        *(int*)(*(int*)(pThis + 0x78) + 8) = *(int*)(pThis + 0x7C);
    }
    *(int*)(pThis + 0x80) = nTarget;
    if (nTarget != 0)
    {
        *(int*)(pThis + 0x7C) = nTarget + 4;
        *(int*)(pThis + 0x78) = *(int*)(nTarget + 8);
        *(int*)(nTarget + 8) = (int)(pThis + 0x74);
        *(int*)(*(int*)(pThis + 0x78) + 8) = (int)(pThis + 0x74);
        if (nTarget != 0)
        {
            *(int*)(tmp.m_nNext + 4) = tmp.m_nPrev;
            *(int*)(tmp.m_nPrev + 8) = tmp.m_nNext;
        }
    }
    tmp.m_pVtbl = Vtbl_820E5958;
    int nObj = *(int*)(pThis + 0x80) - 0x20;
    if (*(int*)(pThis + 0x80) == 0)
        nObj = 0;
    char* pSub = (char*)nObj + 0x18;
    *(int*)(pThis + 0x28) = ((int (*)(char*))(*(void***)pSub)[1])(pSub);
    if (*(int*)(pThis + 0x80) != 0 && *(int*)(pThis + 0x80) != 0x20)
    {
        char* pObj = (char*)(*(int*)(pThis + 0x80) - 0x20);
        if (*(int*)(pThis + 0x80) == 0)
            pObj = 0;
        int nVal = ((int (*)(char*))(*(void***)pObj)[0x458 / 4])(pObj);
        int nLinked = *(int*)(pThis + 0x80) - 0x20;
        if (*(int*)(pThis + 0x80) == 0)
            nLinked = 0;
        sub_821CBFE0(nVal, (void*)nLinked, *(void**)(pThis + 0x90));
        bool bLow = cGenericVehicleAgent_CheckVehicleLow_821AB360(pThis);
        pThis[0x9E] = 0;
        *(int*)(pThis + 0xB0) = 0;
        pThis[0x9C] = !bLow;
        void* pMem = sub_82381650(0xB0, 0x26, kGenericVehicleAgentFile, 0xB0);
        *(void**)(pThis + 0x90) = pMem ? sub_821B6970(pMem) : 0;
        pMem = sub_82381650(0xE0, 0x26, kGenericVehicleAgentFile, 0xB2);
        if (pMem)
        {
            int nLinked2 = *(int*)(pThis + 0x80) - 0x20;
            if (*(int*)(pThis + 0x80) == 0)
                nLinked2 = 0;
            pMem = sub_821B9DA0(pMem, (void*)nLinked2, *(void**)(pThis + 0x90));
        }
        *(void**)(pThis + 0x84) = pMem;
        pMem = sub_82381650(0x100, 0x26, kGenericVehicleAgentFile, 0xB3);
        *(void**)(pThis + 0x88) = pMem ? cGenericVehicleAgent_ConstructNetHelper_821B0F28((char*)pMem) : 0;
        pMem = sub_82381650(0x150, 0x26, kGenericVehicleAgentFile, 0xB4);
        *(void**)(pThis + 0x8C) = pMem ? sub_821B2770(pMem, *(void**)(pThis + 0x90)) : 0;
    }
}

// retail 821B2D10 (PROVISIONAL name; vtable 8207EA08 slot 7): when the linked object (+0x64, stored 0x20 past its start) is
// set, tail-calls virtual 4 of the sub-object at linked+0x18.
void cGenericVehicleAgent_Slot7_821B2D10(char* pThis)
{
    int nLinked = *(int*)(pThis + 0x64);
    if (nLinked == 0 || nLinked - 0x20 == 0)
        return;
    char* pSub = (char*)(*(int*)(pThis + 0x64) - 0x20) + 0x18;
    ((void (*)(char*))(*(void***)pSub)[4 / 4])(pSub);
}

// retail 821ABDE0 (PROVISIONAL name): true when both components (+0xCC, +0xD0) of the object at +0x8C are below the threshold, the flag at +0x9E is set and the float at +0x68 of the object at +0x88 exceeds the limit.
unsigned char cGenericVehicleAgent_IsSettled_821ABDE0(char* pThis)
{
    char* pA = *reinterpret_cast<char**>(pThis + 0x8C);
    if (__fabs(*reinterpret_cast<float*>(pA + 0xCC)) < g_f8207047C
        && __fabs(*reinterpret_cast<float*>(pA + 0xD0)) < g_f8207047C
        && *reinterpret_cast<unsigned char*>(pThis + 0x9E) != 0
        && *reinterpret_cast<float*>(*reinterpret_cast<char**>(pThis + 0x88) + 0x68) > g_f82BAB4F8)
        return 1;
    return 0;
}

// retail 821B1020 (PROVISIONAL name): cGenericVehicleAgent scalar deleting destructor
void* cGenericVehicleAgent_DeletingDtor_821B1020(char* pThis, unsigned nFlags)
{
    *(void***)pThis = Vtbl_8207EA08;
    char* pNode = pThis + 0xD0;
    *(void***)pNode = Vtbl_8207B734;
    if (*(int*)(pNode + 0xC))
    {
        *(int*)(*(char**)(pNode + 8) + 4) = *(int*)(pNode + 4);
        *(int*)(*(char**)(pNode + 4) + 8) = *(int*)(pNode + 8);
    }
    *(int*)pNode = 0x820E5958;
    *(int*)pThis = 0x8208E040;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

extern float RaceMission_GetTextTimeLeft_821BC2B8(float* p); // retail 821BC2B8, {start tick, duration} pair

// retail 821B10C8: vtable 8207EA08 slot 3 (PROVISIONAL name): accumulates the agent state into the +0x38 checksum.
void cGenericVehicleAgent_Slot3_821B10C8(char* pThis)
{
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);

    double dHead = *(float*)(pThis + 0x6C) + *(float*)(pThis + 0x68);
    dHead += *(float*)(pThis + 0x64);
    dHead += *(float*)(pThis + 0x60);
    dHead += (double)*(int*)(pThis + 0x5C);
    dHead += (double)*(int*)(pThis + 0x58);
    *pCount = *pCount + 6;
    *pSum = dHead + *pSum;

    for (int nGroup = 0x80; nGroup <= 0xC0; nGroup += 0x10)
    {
        for (int i = 0; i < 3; ++i)
        {
            *pSum = *(float*)(pThis + nGroup + i * 4) + *pSum;
            *pCount = *pCount + 1;
        }
    }

    char* pRef = *(char**)(pThis + 0xDC);
    if (pRef && pRef - 0x20)
    {
        pRef = *(char**)(pThis + 0xDC);
        char* pObj = (pRef ? pRef - 0x20 : 0) + 0x18;
        typedef int (*tId)(void*);
        int nId = (*(tId**)pObj)[1](pObj);
        *pCount = *pCount + 1;
        *pSum = (double)nId + *pSum;
    }
    else
    {
        short* pMissing = (short*)(pThis + 0x48);
        *pCount = *pCount + 1;
        *pMissing = *pMissing - 1;
        *pSum = (double)*pMissing + *pSum;
    }

    int nValue = *(int*)(pThis + 0xE0);
    *pCount = *pCount + 2;
    *pSum = (*(float*)(pThis + 0xE4) + (double)nValue) + *pSum;
    float fLeft = RaceMission_GetTextTimeLeft_821BC2B8((float*)(pThis + 0xF0));
    *pCount = *pCount + 2;
    *pSum = ((double)*(float*)(pThis + 0xF4) + fLeft) + *pSum;
}

extern void* Vtbl_8207EC24[];

// retail 821AB7E0. PROVISIONAL name: posts a type-0x6B event carrying the vehicle's id (+0x9D8 -> +0x94)
void cGenericVehicleAgent_PostVehicleEvent_821AB7E0(char* pThis)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*reinterpret_cast<unsigned*>(pMgr + 0xA8) < 0x5DC)
    {
        char* pEvt = static_cast<char*>(sub_82140960(g_AIEventPool_82BACF90, 0x48));
        if (pEvt)
        {
            char* pVehicle = *reinterpret_cast<char**>(pThis + 0x98);
            char* pSource = pVehicle ? pVehicle + 0x20 : 0;
            sub_8213FE38(pEvt, 0x6B, pSource);
            *reinterpret_cast<void***>(pEvt) = Vtbl_8207EC24;
            *reinterpret_cast<void***>(pEvt + 0x14) = Vtbl_8207C2F0;
            *reinterpret_cast<void***>(pEvt + 0x1C) = Vtbl_820C49A0;
            char* pBase = pSource ? pSource - 0x20 : 0;
            int nId = *reinterpret_cast<int*>(*reinterpret_cast<char**>(pBase + 0x9D8) + 0x94);
            *reinterpret_cast<unsigned char*>(pEvt + 0x44) = 1;
            *reinterpret_cast<int*>(pEvt + 0x40) = nId;
        }
        sub_82140A40(pMgr, pEvt);
    }
}

extern int g_n82DEC6BC;                             // retail 82DEC6BC (class id)

// retail 821AAAD0 - PROVISIONAL name: cGenericVehicleAgent: the host's controlled object (+0x128) when it is of
// the class with id 82DEC6BC.
void* sub_821AAAD0(char* pThis)
{
    char* pObject = *(char**)(*(char**)(*(char**)(pThis + 0x58) + 0x14) + 0x128);
    typedef bool (*tIsKindOf)(void*, int);
    if (pObject && (*(tIsKindOf**)(pObject + 0x34))[1](pObject + 0x34, g_n82DEC6BC))
        return pObject;
    return 0;
}
