// cMoveToAndPickUpItemAgent (evidenced by the RetName string "MoveToAndPickUpItemAgent"; agent base unmodelled)

#include <new>
#include <xtl.h>
#include <xboxmath.h>
#include <ppcintrinsics.h>
#include "ai/cCharacterEntityIF.h"
#include "ai/aieventmanager/cAIEventManager.h"
#include "ai/aieventmanager/cActionFinishedEvents.h"

extern unsigned char sub_822D7B78(char* pOwner, int pHeld, void* pPos);       // retail 822D7B78
extern unsigned char sub_82489D70(char* pTarget, void* pPos, float fRange);   // retail 82489D70
extern unsigned char sub_822D8088(char* pOwner, void* pItem, void* pOutPos); // retail 822D8088
extern float sub_82AB67B0(float fValue);                                     // retail 82AB67B0 (acos)
extern int g_nUnknown830A33AC;
extern int g_nUnknown83098230;

// retail 821928F8 (no .pdata): RetName virtual of cMoveToAndPickUpItemAgent (PROVISIONAL free-function form)
const char* cMoveToAndPickUpItemAgent_RetName_821928F8(void* pThis)
{
    return "MoveToAndPickUpItemAgent";
}

extern void sub_8219C758(); // retail 8219C758 (callback passed to the target's slot 6)

// retail 8219C020 (no .pdata) - PROVISIONAL name: forwards to virtual slot 6 (+0x18) of the object at (+0x68)->+0x1AC,
// passing callback 8219C758 (tail call; the callee's result is returned).
void* cMoveToAndPickUpItemAgent_ForwardSlot6_8219C020(char* pThis)
{
    void* pTarget = *(void**)(*(char**)(pThis + 0x68) + 0x1AC);
    typedef void* (*Fn)(void*, void (*)());
    return (*(Fn**)pTarget)[6](pTarget, sub_8219C758);
}

// retail 82192908 - PROVISIONAL name: true when the XZ offset (pPos - pRef) lies within +-fHalfA along the axis pAxisA and within +-fHalfB along the axis pAxisB.
bool cMoveToAndPickUpItemAgent_IsWithinBox_82192908(void* pUnused, float fHalfA, float fHalfB, const float* pPos, const float* pRef, const float* pAxisA, const float* pAxisB)
{
    float fDX = pPos[0] - pRef[0];
    float fDZ = pPos[2] - pRef[2];
    float fA = pAxisA[0] * fDX + pAxisA[2] * fDZ;
    if (fA > fHalfA)
        return false;
    if (fA < -fHalfA)
        return false;
    float fB = pAxisB[0] * fDX + pAxisB[2] * fDZ;
    if (fB > fHalfB)
        return false;
    if (fB < -fHalfB)
        return false;
    return true;
}

extern int g_nUnknown830A771C;
extern int g_nUnknown8309E218;
extern int g_nUnknown82E523F0;

// PROVISIONAL helper: virtual slot 1 of the target's +0x34 base, a type test
static __forceinline bool IsTargetType(char* pCast, int nType)
{
    typedef bool (*tIsType)(void*, int);
    return (*(tIsType**)pCast)[1](pCast, nType);
}

// retail 8219BE60: vtable 8207DD38 slot 22 (PROVISIONAL name): the id used to match the target item
int cMoveToAndPickUpItemAgent_Slot22_8219BE60(char* pThis, char* pTarget)
{
    char* pCast = pTarget + 0x34;
    if (IsTargetType(pCast, g_nUnknown830A771C) || IsTargetType(pCast, g_nUnknown8309E218))
    {
        return *(int*)(pTarget + 0x488);
    }
    if (IsTargetType(pCast, g_nUnknown82E523F0))
    {
        char* pRef = *(char**)(pTarget + 0x141C);
        if (pRef != 0 && pRef - 0x20 != 0)
        {
            return *(int*)(pRef - 0x20 + 0x9D4);
        }
    }
    else
    {
        typedef void (*tFn)(void*);
        (*(tFn**)pCast)[0](pCast);
    }
    return 0;
}

// retail 8219BF50: vtable 8207DD38 slot 23 (PROVISIONAL name)
int cMoveToAndPickUpItemAgent_Slot23_8219BF50(char* pThis, char* pTarget)
{
    char* pCast = pTarget + 0x34;
    if (IsTargetType(pCast, g_nUnknown830A771C) || IsTargetType(pCast, g_nUnknown8309E218))
    {
        return *(int*)(pTarget + 0x488);
    }
    if (!IsTargetType(pCast, g_nUnknown82E523F0))
    {
        typedef void (*tFn)(void*);
        (*(tFn**)pCast)[0](pCast);
    }
    return 0;
}

// retail 8219BC10: vtable 8207DD38 slot 18 (PROVISIONAL name): when the item is in reach (or on arrival) report the
// pick-up and switch to the matching pick-up agent
void cMoveToAndPickUpItemAgent_Slot18_8219BC10(char* pThis, bool bArrived)
{
    bool bReached = false;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    if (!bArrived)
    {
        char* pHost = pBrain + 0x20;
        __vector4 vPos;
        typedef void (*tPos)(__vector4*, void*);
        (*(tPos**)pHost)[3](&vPos, pHost);

        char* pRef = *(char**)(pThis + 0x1D0);
        char* pTarget = pRef - 0x20;
        if (pRef != 0 && pTarget != 0)
        {
            bool bCheck = true;
            if (!IsTargetType(pBrain + 0x34, g_nUnknown830A33AC))
            {
                bCheck = false;
                if (IsTargetType(pTarget + 0x34, g_nUnknown83098230))
                {
                    char* pLink = *(char**)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x124);
                    char* pCharacter = pLink != 0 ? pLink - 0x20 : 0;
                    typedef float (*tRange)(void*);
                    float fRange = (*(tRange**)pCharacter)[103](pCharacter);
                    bCheck = sub_82489D70(pTarget, &vPos, fRange + *(const float*)0x820EDE10) != 0;
                }
            }
            if (bCheck)
            {
                char* pLink = *(char**)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x124);
                char* pCharacter = pLink != 0 ? pLink - 0x20 : 0;
                if (sub_822D7B78(pCharacter + 0x1430, (int)pTarget, &vPos))
                {
                    bReached = true;
                }
            }
        }

        if (!bReached && !pThis[0x234])
        {
            int nKind = *(int*)(pThis + 0x230);
            if (nKind == 1)
            {
                cAIEventManager* pManager = g_pAIEventManager;
                if (pManager->RetNumQueuedEvents() < cAIEventManager::kMaxQueuedEvents)
                {
                    cPickupItemFinishedEvent* pEvent =
                        (cPickupItemFinishedEvent*)g_AIEventPool.Allocate(sizeof(cPickupItemFinishedEvent));
                    if (pEvent != 0)
                    {
                        ::new (pEvent) cPickupItemFinishedEvent((cScriptHost*)pHost, false);
                    }
                    pManager->Post(pEvent);
                }
            }
            else if (nKind == 2)
            {
                cAIEventManager* pManager = g_pAIEventManager;
                if (pManager->RetNumQueuedEvents() < cAIEventManager::kMaxQueuedEvents)
                {
                    cPickUpFinishedEvent* pEvent =
                        (cPickUpFinishedEvent*)g_AIEventPool.Allocate(sizeof(cPickUpFinishedEvent));
                    if (pEvent != 0)
                    {
                        ::new (pEvent) cPickUpFinishedEvent((cScriptHost*)pHost, false);
                    }
                    pManager->Post(pEvent);
                }
            }
            pThis[0x234] = 1;
        }
    }

    if (bArrived || bReached)
    {
        int nKind = *(int*)(pThis + 0x230);
        if (nKind == 1)
        {
            ((cCharacterEntityIF*)pBrain)->SetActiveAgent(*(AI::cAgent**)(*(char**)(pBrain + 0x9D8) + 0x154));
        }
        else if (nKind == 2)
        {
            ((cCharacterEntityIF*)pBrain)->SetActiveAgent(*(AI::cAgent**)(*(char**)(pBrain + 0x9D8) + 0x150));
        }
    }
}

// retail 8219C040: vtable 8207DD38 slot 21 (PROVISIONAL name): record the approach point for a candidate item and the
// signed yaw, in degrees, that the item faces from it
void cMoveToAndPickUpItemAgent_Slot21_8219C040(char* pThis, char* pItem)
{
    XMVECTOR vPos = XMVectorZero();
    char* pLink = *(char**)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x124);
    char* pCharacter = pLink != 0 ? pLink - 0x20 : 0;
    if (!sub_822D8088(pCharacter + 0x1430, pItem, &vPos))
    {
        return;
    }

    XMVECTOR vFace = XMVectorZero();
    typedef void (*tFacing)(void*, XMVECTOR*);
    (*(tFacing**)pItem)[85](pItem, &vFace);

    XMVECTOR vFlat = XMVectorSubtract(vFace, vPos);
    vFlat.y = 0.0f;
    XMVECTOR vDir = XMVector3Normalize(vFlat);

    XMVECTOR vAxisZ = XMVectorSet(0.0f, 0.0f, 1.0f, 1.0f);
    float fDegrees = sub_82AB67B0(XMVector3Dot(vDir, vAxisZ).x) * 57.295776f;
    XMVECTOR vAxisX = XMVectorSet(1.0f, 0.0f, 0.0f, 1.0f);
    if (XMVector3Dot(vDir, vAxisX).x < 0.0f)
    {
        fDegrees = -fDegrees;
    }

    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    float fHeight = *(float*)(*(char**)(*(char**)(pBrain + 0x9D4) + 0xD0) + 4);
    float* pPoint = (float*)(pThis + 0x17C + *(int*)(pThis + 0x1BC) * 12);
    pPoint[0] = vPos.x;
    pPoint[1] = fHeight * 0.5f + vPos.y;
    pPoint[2] = vPos.z;
    ((float*)(pThis + 0x1AC))[*(int*)(pThis + 0x1BC)] = fDegrees;
    *(int*)(pThis + 0x1BC) = *(int*)(pThis + 0x1BC) + 1;
}
