// cBackAwayAgent (evidenced by the RetName string "BackAwayAgent"; agent base unmodelled)
#include <xtl.h>
#include <xboxmath.h>
#include "ai/cAiTimeEstimate.h"

// retail 82189A00 (no .pdata): RetName virtual of cBackAwayAgent (PROVISIONAL free-function form)
const char* cBackAwayAgent_RetName_82189A00(void* pThis)
{
    return "BackAwayAgent";
}

extern bool sub_82178CA8(int nA, int nB);                                 // retail 82178CA8
extern void sub_82A13468(void* pObj, int nA, int nB);                     // retail 82A13468
extern void AI_cMoveAgentSub_Slot7_82192018(void* pThis);                 // retail 82192018
extern void AI_cMoveAgent_Reset_82190820(char* pThis);                    // retail 82190820
extern char* g_pUnknown82DE2368;                                          // retail 82DE2368

extern float g_f82072F40;   // retail 82072F40 PROVISIONAL name: back-away distance
extern float g_f820722DC;   // retail 820722DC (0.0f)
extern float g_f82070DD0;   // retail 82070DD0
extern float g_f8207047C;   // retail 8207047C (0.5f)
extern int cPhysicsUniverse_CastBetween_82492A58(const float* pFrom, const float* pTo, int c, int d);

typedef float* (*GetPosition_t)(float* pOut, void* pThis);
struct sFourFloats { float f[4]; };
struct sVecCopy_82189E08 { __int64 a, b; };

// retail 82189CC0 (PROVISIONAL name): the point g_f82072F40 further from the current target than the character is.
// ORIGINAL BUG: with an empty target list the null target is dereferenced.
float* cBackAwayAgent_CalcBackAwayPoint_82189CC0(float* pOut, void* pThis)
{
    char* pChar = *(char**)(*(char**)((char*)pThis + 0x58) + 0xC0);
    char* pList = pChar + 0x994;
    int* pBegin = *(int**)(pList + 0x18);
    char* pTarget = 0;
    if (pBegin != 0)
    {
        int* pEnd = *(int**)(pList + 0x1C);
        if ((unsigned)(pEnd - pBegin) != 0)
            pTarget = (char*)pEnd[-1];
    }
    float afTarget[4];
    float* pTargetPos = ((GetPosition_t)(*(void***)pTarget)[0x30 / 4])(afTarget, pTarget);
    float afMine[4];
    float* pMyPos = ((GetPosition_t)(*(void***)pChar)[0xB8 / 4])(afMine, pChar);
    XMVECTOR vAway = XMVectorSubtract(*(XMVECTOR*)pMyPos, *(XMVECTOR*)pTargetPos);
    XMVECTOR vStep = XMVectorScale(XMVector3Normalize(vAway), g_f82072F40);
    float* pPos = ((GetPosition_t)(*(void***)pChar)[0xB8 / 4])(afMine, pChar);
    XMVECTOR vResult = XMVectorAdd(*(XMVECTOR*)pPos, vStep);
    *(sFourFloats*)pOut = *(sFourFloats*)&vResult;
    return pOut;
}

// retail 82189E08 (PROVISIONAL name): casts the character's box at pPoint (lifted by 82070DD0).
bool cBackAwayAgent_CastAtPoint_82189E08(void* pThis, float* pPoint)
{
    char* pChar = *(char**)(*(char**)((char*)pThis + 0x58) + 0xC0);
    char* pBody = *(char**)(pChar + 0x124);
    if (pBody == 0 || pBody - 0x20 == 0)
        return true;
    AddEstimatedAiTime(6);
    XMFLOAT4A offset;
    offset.x = g_f820722DC;
    offset.z = g_f820722DC;
    offset.y = g_f82070DD0;
    XMVECTOR vFrom = XMVectorAdd(*(XMVECTOR*)pPoint, XMLoadFloat4A(&offset));
    __declspec(align(16)) sVecCopy_82189E08 from;
    from = *(sVecCopy_82189E08*)&vFrom;
    char* pShape = *(char**)(pChar + 0x9D4);
    char* pB = *(char**)(pShape + 0xD0);
    char* pA = *(char**)(pShape + 0xCC);
    float afExtent[4];
    afExtent[1] = *(float*)(pB + 4) * g_f8207047C;
    afExtent[0] = *(float*)(pA + 4) * g_f8207047C;
    afExtent[2] = *(float*)(pA + 4) * g_f8207047C;
    char* pHost = *(char**)(pChar + 0x124);
    pHost = pHost ? pHost - 0x20 : 0;
    int nFilter = ((int (*)(void*))(*(void***)pHost)[0x1A0 / 4])(pHost);
    return cPhysicsUniverse_CastBetween_82492A58((const float*)&from, afExtent, nFilter, -1) != 0;
}

// retail 82189F50 (cBackAwayAgent vtable slot 7) - PROVISIONAL name: picks a point to back away to
void cBackAwayAgent_Slot7_82189F50(char* pThis)
{
    char* pOwner = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pList = pOwner + 0x994;
    int* pBegin = *(int**)(pList + 0x18);
    if (pBegin != 0)
    {
        int* pEnd = *(int**)(pList + 0x1C);
        if ((unsigned)(pEnd - pBegin) != 0 && pEnd[-1] != 0)
        {
            void* pTimer = sub_82A13D68();
            if (sub_82178CA8(*(int*)(g_pUnknown82DE2368 + 0x210), *(int*)(pOwner + 0x9D4)))
            {
                float afPoint[4];
                float afResult[4];
                afPoint[0] = *(const float*)0x820722DC;
                afPoint[1] = *(const float*)0x820722DC;
                afPoint[2] = *(const float*)0x820722DC;
                float* pFound = cBackAwayAgent_CalcBackAwayPoint_82189CC0(afResult, pThis);
                for (int i = 0; i < 4; ++i)
                    afPoint[i] = pFound[i];
                if (cBackAwayAgent_CastAtPoint_82189E08(pThis, afPoint))
                    (*(void (**)(void*, float*, int, int))(*(char**)pThis + 0x40))(pThis, afPoint, 0, 0);
                sub_82A13468(pTimer, *(int*)(g_pUnknown82DE2368 + 0x210), *(int*)(pOwner + 0x9D4));
            }
        }
    }
    AI_cMoveAgentSub_Slot7_82192018(pThis);
}

// retail 8218B0F8 (cBackAwayAgent vtable slot 9) - PROVISIONAL name: resets the move agent and the owner's stance bits
void cBackAwayAgent_Slot9_8218B0F8(char* pThis)
{
    AI_cMoveAgent_Reset_82190820(pThis);
    char* pOwner = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    int nHandle = *(int*)(pOwner + 0x124);
    char* pObject = nHandle != 0 ? (char*)(nHandle - 0x20) : 0;
    unsigned char& nFlags = *(unsigned char*)(pObject + 0x1430 + 0x4A0);
    nFlags = (unsigned char)((nFlags & 0xE7) | 8);
    pOwner[0xA80] = 0;
}
