#include <math.h>
#include "fundamental/Vector.h"
#include <xtl.h>
#include <xboxmath.h>
#include "../cCharacterEntityIF.h"
#include "fundamental/cRandGen.h"
// cCircleAgent (evidenced by the RetName string "CircleAgent"; agent base unmodelled)

// retail 8218AA48 (no .pdata): RetName virtual of cCircleAgent (PROVISIONAL free-function form)
const char* cCircleAgent_RetName_8218AA48(void* pThis)
{
    return "CircleAgent";
}

extern char* AI_cMoveAgentSub1_Hash_82191FC0(char* pThis); // retail 82191FC0 (cMoveAgentSub1 state-hash accumulate; returns pThis)

// retail 8218AA58 (no .pdata) - PROVISIONAL name: cCircleAgent state-hash accumulate (cMoveAgentSub1 base accumulate, +5 to the count at +0x4A;
// adds the bytes at +0xED/+0xEC (signed) and the floats at +0xE8/+0xE4/+0xE0 into the double at +0x38).
char* AI_cCircleAgent_Hash_8218AA58(char* pThis)
{
    char* p = AI_cMoveAgentSub1_Hash_82191FC0(pThis);
    *(unsigned short*)(p + 0x4A) += 5;
    *(double*)(p + 0x38) = (double)(unsigned char)p[0xED] + (double)(signed char)p[0xEC] + *(float*)(p + 0xE8) + *(float*)(p + 0xE4) + *(float*)(p + 0xE0) + *(double*)(p + 0x38);
    return p;
}

extern void AI_cMoveAgent_Init_82190688(char* pThis);
extern char* g_pUnknown82DE2368;                          // cAiManager instance (cRandGen at +0x23C)
extern float g_f82BAB360;

// retail 8218AAD0 (vtable slot 8) - PROVISIONAL name: cCircleAgent init: picks a circling direction (-1..1) and a 2..5 s time.
void cCircleAgent_Slot8_8218AAD0(char* pThis)
{
    AI_cMoveAgent_Init_82190688(pThis);
    cRandGen* pRand = reinterpret_cast<cRandGen*>(g_pUnknown82DE2368 + 0x23C);
    pThis[0xEC] = (char)(pRand->Rand(3) - 1);
    *(float*)(pThis + 0xE4) = pRand->FRand() * 3.0f + 2.0f;
    *(float*)(pThis + 0xE0) = g_f82BAB360;
    pThis[0x9A] = 1;
    if (*(unsigned char*)(pThis + 0xED))
        (*(cCharacterEntityIF**)(*(char**)(pThis + 0x58) + 0xC0))->PlayUpperBodyAnimation();
}

extern float sub_8254C568();                              // retail 8254C568 (frame time)
extern void* sub_82A13D68();                              // retail 82A13D68 (singleton accessor)
extern char sub_82178CA8(void* pThis, int nKey, int nId); // retail 82178CA8
extern void sub_82A13468(void* pThis, int nKey, int nId);
extern float g_f82BAAE84;
extern float g_f82BAAEB4;                                     // 2 pi
extern float g_f82BAB37C;                                     // 2 pi
extern float g_f82BAB3B4;

struct CircleAgentPos { XMVECTOR v; };                        // returned through a hidden pointer

// retail 8218ABC8 - PROVISIONAL name: cCircleAgent: the point on the circle round the target, one step on from the owner's current bearing.
CircleAgentPos cCircleAgent_CirclePoint_8218ABC8(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pList = pEntity + 0x994;
    void** ppBegin = *(void***)(pList + 0x18);
    char* pTarget = 0;
    if (ppBegin)
    {
        void** ppEnd = *(void***)(pList + 0x1C);
        if (ppEnd - ppBegin)
            pTarget = (char*)ppEnd[-1];
    }
    typedef CircleAgentPos (*tGetPos)(char*);
    CircleAgentPos vCentre = (*(tGetPos**)pTarget)[0x30 / 4](pTarget);
    CircleAgentPos vSelf = (*(tGetPos**)pEntity)[0xB8 / 4](pEntity);
    XMVECTOR vDelta = XMVectorSubtract(vSelf.v, vCentre.v);
    float fAngle = (float)atan2(vDelta.x, vDelta.z);
    if (fAngle < g_f82BAAE84)
        fAngle = g_f82BAAEB4 + fAngle;
    float fNext = (float)(signed char)pThis[0xEC] * g_f82BAB3B4 + fAngle;
    if (fNext > g_f82BAB37C)
        fNext -= g_f82BAB37C;
    if (fNext < g_f82BAB360)
        fNext = g_f82BAB37C + fNext;
    Fun_Runtime::Vec3 vHeading = Fun_Runtime::HeadingFromAngle(fNext);
    CircleAgentPos vResult;
    float fRadius = *(float*)(pThis + 0xE8);
    vResult.v = XMVectorAdd(vCentre.v, XMVectorMultiply(*(XMVECTOR*)&vHeading, XMVectorReplicate(fRadius)));
    return vResult;
}
bool sub_8218AD48(char* pThis, XMVECTOR* pTarget);           // point validity test

// retail 8218AE48 - PROVISIONAL name: cCircleAgent picks the next circle point, reversing the circling direction when the first one is rejected.
bool cCircleAgent_PickTarget_8218AE48(char* pThis, XMVECTOR* pTarget)
{
    *pTarget = cCircleAgent_CirclePoint_8218ABC8(pThis).v;
    if (!sub_8218AD48(pThis, pTarget))
    {
        pThis[0xEC] = -(signed char)pThis[0xEC];
        cRandGen* pRand = reinterpret_cast<cRandGen*>(g_pUnknown82DE2368 + 0x23C);
        *(float*)(pThis + 0xE4) = pRand->FRand() * 3.0f + 2.0f;
        *(float*)(pThis + 0xE0) = g_f82BAB360;
        *pTarget = cCircleAgent_CirclePoint_8218ABC8(pThis).v;
        if (!sub_8218AD48(pThis, pTarget))
            return false;
    }
    return true;
}
extern void AI_cMoveAgentSub_Slot7_82192018(char* pThis);

// retail 8218AF60 (vtable slot 7) - PROVISIONAL name: cCircleAgent update: re-rolls the circling direction when its time runs out, then moves to the next circle point.
void cCircleAgent_Slot7_8218AF60(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pList = pEntity + 0x994;
    void** ppBegin = *(void***)(pList + 0x18);
    if (ppBegin)
    {
        void** ppEnd = *(void***)(pList + 0x1C);
        if (ppEnd - ppBegin)
        {
            if (ppEnd[-1])
            {
                float fTime = sub_8254C568() + *(float*)(pThis + 0xE0);
                *(float*)(pThis + 0xE0) = fTime;
                if (!(fTime < *(float*)(pThis + 0xE4)))
                {
                    cRandGen* pRand = reinterpret_cast<cRandGen*>(g_pUnknown82DE2368 + 0x23C);
                    pThis[0xEC] = pRand->Rand(2) ? 1 : -1;
                    *(float*)(pThis + 0xE4) = pRand->FRand() * 3.0f + 2.0f;
                    *(float*)(pThis + 0xE0) = g_f82BAB360;
                }
                void* pTimer = sub_82A13D68();
                if (sub_82178CA8(pTimer, *(int*)(g_pUnknown82DE2368 + 0x214), *(int*)(pEntity + 0x9D4)))
                {
                    __declspec(align(16)) float afTarget[4];
                    afTarget[0] = 0.0f;
                    afTarget[1] = 0.0f;
                    afTarget[2] = 0.0f;
                    if (cCircleAgent_PickTarget_8218AE48(pThis, (XMVECTOR*)afTarget))
                    {
                        typedef void (*tMoveTo)(void*, float*, int, int);
                        (*(tMoveTo**)pThis)[0x40 / 4](pThis, afTarget, 0, 0);
                    }
                    sub_82A13468(pTimer, *(int*)(g_pUnknown82DE2368 + 0x214), *(int*)(pEntity + 0x9D4));
                }
            }
        }
    }
    AI_cMoveAgentSub_Slot7_82192018(pThis);
}

extern void AddEstimatedAiTimeForJob(int nJob);              // retail 82163F88
extern int cPhysicsUniverse_CastBetween_82492A58(const float* pFrom, const float* pTo, int c, int d);

// retail 8218AD48 - PROVISIONAL name: true when the box above pTarget is clear (or the agent is not in a
// physics-active vehicle).
bool sub_8218AD48(char* pThis, XMVECTOR* pTarget)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    if (*(char**)(pEntity + 0x124))
    {
        char* pVehicle = *(char**)(pEntity + 0x124) - 0x20;
        if (pVehicle && (*(unsigned char*)(pVehicle + 0xBB) & 1))
        {
            AddEstimatedAiTimeForJob(6);
            char* pBounds = *(char**)(pEntity + 0x9D4);
            const float* pWidth = *(float**)(pBounds + 0xCC);
            const float* pHeight = *(float**)(pBounds + 0xD0);
            float afExtent[4];
            XMVECTOR vCentre = XMVectorAdd(*pTarget, XMVectorSet(0.0f, 0.3f, 0.0f, 0.0f));
            afExtent[1] = pHeight[1] * 0.5f;
            afExtent[0] = pWidth[1] * 0.5f;
            afExtent[2] = pWidth[1] * 0.5f;
            return cPhysicsUniverse_CastBetween_82492A58((const float*)&vCentre, afExtent, 0, 0x28701) == 0;
        }
    }
    return true;
}
