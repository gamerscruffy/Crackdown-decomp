// cFollowPatrolAgent (evidenced by the RetName string "FollowPatrolAgent"; agent base unmodelled)

// retail 8218F038 (no .pdata): RetName virtual of cFollowPatrolAgent (PROVISIONAL free-function form)
const char* cFollowPatrolAgent_RetName_8218F038(void* pThis)
{
    return "FollowPatrolAgent";
}

#include "ai/agents/cMoveToAndActivateAgents.h"
#include "fundamental/Memory.h"

extern char Vtbl_8207B734[]; // retail 8207B734: vtable of the stack link record

// retail 8218F890 (PROVISIONAL name): re-points the safe pointer at +0xD0 to pObject (+0x20 link node), via a stack link record.
void AI::cFollowPatrolAgent::SetTargetObject(cGameBase* pObject)
{
    struct sRecord
    {
        void* m_pVtbl; // +0x00
        char* m_pNext; // +0x04
        char* m_pLink; // +0x08
        char* m_pNode; // +0x0C
    } rec;
    char* pNode = pObject ? (char*)pObject + 0x20 : 0;
    rec.m_pVtbl = Vtbl_8207B734;
    rec.m_pNode = pNode;
    if (pNode != 0)
    {
        char* pLink = pNode + 4;
        rec.m_pLink = pLink;
        rec.m_pNext = *(char**)(pLink + 4);
        *(void**)(pLink + 4) = &rec;
        *(void**)(rec.m_pNext + 8) = &rec;
    }
    // unlink the slot from its current ring
    char* pSlot = (char*)this + 0xD0;
    if (*(char**)(pSlot + 0xC) != 0)
    {
        *(char**)(*(char**)(pSlot + 8) + 4) = *(char**)(pSlot + 4);
        *(char**)(*(char**)(pSlot + 4) + 8) = *(char**)(pSlot + 8);
    }
    *(char**)(pSlot + 0xC) = rec.m_pNode;
    if (rec.m_pNode == 0)
        return;
    char* pNewLink = rec.m_pNode + 4;
    *(char**)(pSlot + 8) = pNewLink;
    *(char**)(pSlot + 4) = *(char**)(pNewLink + 4);
    *(char**)(pNewLink + 4) = pSlot;
    *(char**)(*(char**)(pSlot + 4) + 8) = pSlot;
    if (rec.m_pNode != 0)
    {
        *(char**)(rec.m_pLink + 4) = rec.m_pNext;
        *(char**)(rec.m_pNext + 8) = rec.m_pLink;
    }
}

extern void AI_cMoveAgent_Reset_82190820(char* pThis);

// retail 8218F6F0 (vtable 8207D970 slot 9; PROVISIONAL name Reset, overrides cMoveAgent's 82190820): resets the base, then
// detaches the two safe pointers at +0xD0 and +0xE0 from their target's ring and nulls the node. Retail builds a null
// stack link record (vtable 8207B734 / 820E5958) for each assignment; that record is not modelled here.
void AI_cFollowPatrolAgent_Reset_8218F6F0(char* pThis)
{
    AI_cMoveAgent_Reset_82190820(pThis);
    for (int nOff = 0xD0; nOff <= 0xE0; nOff += 0x10)
    {
        char* pSlot = pThis + nOff;
        if (*(char**)(pSlot + 0xC) != 0)
        {
            *(char**)(*(char**)(pSlot + 8) + 4) = *(char**)(pSlot + 4);
            *(char**)(*(char**)(pSlot + 4) + 8) = *(char**)(pSlot + 8);
        }
        *(char**)(pSlot + 0xC) = 0;
    }
}

extern void sub_82190328(void* pThis); // retail 82190328 (cMoveAgent destructor body)
// retail 8218F048 (PROVISIONAL name): cFollowPatrolAgent scalar deleting destructor
void* cFollowPatrolAgent_DeletingDtor_8218F048(char* pThis, unsigned nFlags)
{
    char* pNodeA = pThis + 0xE0;
    *(int*)pNodeA = (int)Vtbl_8207B734;
    if (*(int*)(pNodeA + 0xC))
    {
        *(int*)(*(char**)(pNodeA + 8) + 4) = *(int*)(pNodeA + 4);
        *(int*)(*(char**)(pNodeA + 4) + 8) = *(int*)(pNodeA + 8);
    }
    *(int*)pNodeA = 0x820E5958;
    char* pNodeB = pThis + 0xD0;
    *(int*)pNodeB = (int)Vtbl_8207B734;
    if (*(int*)(pNodeB + 0xC))
    {
        *(int*)(*(char**)(pNodeB + 8) + 4) = *(int*)(pNodeB + 4);
        *(int*)(*(char**)(pNodeB + 4) + 8) = *(int*)(pNodeB + 8);
    }
    *(int*)pNodeB = 0x820E5958;
    sub_82190328(pThis);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

extern void cChaseAgent_Slot3_821903C0(char* pThis);

// retail 8218F130: vtable 8207D970 slot 3 (PROVISIONAL name): cChaseAgent state checksum plus the patrol members.
void cFollowPatrolAgent_Slot3_8218F130(char* pThis)
{
    cChaseAgent_Slot3_821903C0(pThis);
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    short* pMissing = (short*)(pThis + 0x48);

    char* pTarget = *(char**)(pThis + 0xDC);
    if (pTarget && pTarget - 0x20)
    {
        pTarget = *(char**)(pThis + 0xDC);
        char* pObj = (pTarget ? pTarget - 0x20 : 0) + 0x18;
        typedef int (*tId)(void*);
        int nId = (*(tId**)pObj)[1](pObj);
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)nId + *pSum;
    }
    else
    {
        *pCount = *pCount + 1;
        *pMissing = *pMissing - 1;
        *pSum = (double)(__int64)*pMissing + *pSum;
    }

    void* pRoute = *(void**)(pThis + 0xEC);
    if (pRoute)
    {
        typedef unsigned (*tValue)(void*);
        unsigned nValue = (*(tValue**)pRoute)[0x48 / 4](pRoute);
        *pCount = *pCount + 1;
        *pSum = (double)(__int64)nValue + *pSum;
    }
    else
    {
        *pCount = *pCount + 1;
        *pMissing = *pMissing - 1;
        *pSum = (double)(__int64)*pMissing + *pSum;
    }

    double dRest = (double)(__int64)*(unsigned*)(pThis + 0xFC) + (double)(__int64)*(int*)(pThis + 0xF8)
        + (double)(__int64)*(int*)(pThis + 0xF4);
    *pCount = *pCount + 4;
    *pSum = (dRest + *(float*)(pThis + 0xF0)) + *pSum;
}

#include <xtl.h>
#include <xboxmath.h>
#include <ppcintrinsics.h>

// retail 8218F610 - PROVISIONAL name: fraction of the way along pFrom->pTo that pPoint projects to
float cFollowPatrolAgent_ProjectOnSegment_8218F610(void* pThis, const XMVECTOR* pPoint, const XMVECTOR* pFrom,
                                                   const XMVECTOR* pTo)
{
    XMVECTOR vSeg = XMVectorSubtract(*pTo, *pFrom);
    XMVECTOR vRel = XMVectorSubtract(*pPoint, *pFrom);
    XMVECTOR vLenSq = XMVector3Dot(vSeg, vSeg);
    float fInv = 1.0f / __fsqrts(vLenSq.x);
    XMVECTOR vDir = XMVectorMultiply(vSeg, XMVectorReplicate(fInv));
    XMVECTOR vDot = XMVector3Dot(vRel, vDir);
    return fInv * vDot.x;
}

#include "ai/cCharacterEntityIF.h"

extern void sub_82190908(char* pThis);

typedef XMVECTOR* (*tGetPos)(XMVECTOR*, void*);
typedef void (*tSetDest)(void*, const XMVECTOR*, int, int);

__forceinline void PatrolPoint(XMVECTOR& v, const char* pNode)
{
    v.x = *(const float*)(pNode + 0xC);
    v.y = *(const float*)(pNode + 0x10);
    v.z = *(const float*)(pNode + 0x14);
}

// retail 8218F2C0 (vtable 8207D970 slot 7) - PROVISIONAL name: keeps level with the followed entity on the patrol
// route: aims ahead on the current segment and sets the speed from the distance left.
void cFollowPatrolAgent_Slot7_8218F2C0(char* pThis)
{
    char* pRoute = *(char**)(pThis + 0xEC);
    if (pRoute && *(char**)(pThis + 0xDC) && *(char**)(pThis + 0xDC) - 0x20)
    {
        char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pVehicle = *(char**)(pEntity + 0x124) ? *(char**)(pEntity + 0x124) - 0x20 : 0;
        XMVECTOR vAim = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
        float fSpeed;
        if (*(int*)(pThis + 0xF4) >= 0)
        {
            char* pTarget = *(char**)(pThis + 0xDC) ? *(char**)(pThis + 0xDC) - 0x20 : 0;
            char* pSegments = *(char**)(pRoute + 0x54);
            XMVECTOR vFrom, vTo, vPos;
            PatrolPoint(vTo, pSegments + *(int*)(pThis + 0xF4) * 0x5C);
            PatrolPoint(vFrom, pSegments + *(int*)(pThis + 0xF8) * 0x5C);
            XMVECTOR* pPos = (*(tGetPos**)pTarget)[0xB8 / 4](&vPos, pTarget);
            float fTargetAt = cFollowPatrolAgent_ProjectOnSegment_8218F610(pThis, pPos, &vTo, &vFrom);

            pSegments = *(char**)(*(char**)(pThis + 0xEC) + 0x54);
            int nSub = *(int*)(pThis + 0xFC);
            PatrolPoint(vFrom, *(char**)(pSegments + *(int*)(pThis + 0xF4) * 0x5C + 0x50) + nSub * 0x54);
            PatrolPoint(vTo, *(char**)(pSegments + *(int*)(pThis + 0xF8) * 0x5C + 0x50) + nSub * 0x54);
            pPos = (*(tGetPos**)pEntity)[0xB8 / 4](&vPos, pEntity);
            float fSelfAt = cFollowPatrolAgent_ProjectOnSegment_8218F610(pThis, pPos, &vFrom, &vTo);

            if (fTargetAt > fSelfAt)
            {
                XMVECTOR vGoal = XMVectorMultiplyAdd(XMVectorSubtract(vTo, vFrom), XMVectorReplicate(fTargetAt), vFrom);
                vAim = vGoal;
                (*(tSetDest**)pThis)[0x40 / 4](pThis, &vAim, 0, 0);
                pPos = (*(tGetPos**)pEntity)[0xB8 / 4](&vPos, pEntity);
                float fMax = *(float*)(*(char**)(pVehicle + 0x4D0) + 0x110) - 0.1f;
                XMVECTOR vLeft = XMVectorSubtract(vAim, *pPos);
                float fWanted = __fsqrts(XMVector3Dot(vLeft, vLeft).x) * *(float*)(pThis + 0xF0);
                if (fWanted > fMax)
                    fSpeed = fMax;
                else
                    fSpeed = fWanted < 0.0f ? 0.0f : fWanted;
            }
            else
                fSpeed = 0.0f;
        }
        else
        {
            char* pSegments = *(char**)(pRoute + 0x54);
            XMVECTOR vGoal;
            PatrolPoint(vGoal, *(char**)(pSegments + *(int*)(pThis + 0xF8) * 0x5C + 0x50) +
                                   *(int*)(pThis + 0xFC) * 0x54);
            vAim = vGoal;
            (*(tSetDest**)pThis)[0x40 / 4](pThis, &vAim, 0, 0);
            fSpeed = *(float*)(*(char**)(pVehicle + 0x4D0) + 0x110) - 0.1f;
        }
        ((cCharacterEntityIF*)pEntity)->SetMovementSpeed(fSpeed);
    }
    sub_82190908(pThis);
}
