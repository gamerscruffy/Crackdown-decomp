#include "../cCharacterEntityIF.h"
#include <xtl.h>
#include <xboxmath.h>
#include <math.h>
#include "character/cCharacterInterface.h"
// cFullBodyAnimateAgent (evidenced by the RetName string "FullBodyAnimateAgent"; agent base unmodelled)

// retail 8218F960 (no .pdata): RetName virtual of cFullBodyAnimateAgent (PROVISIONAL free-function form)
const char* cFullBodyAnimateAgent_RetName_8218F960(void* pThis)
{
    return "FullBodyAnimateAgent";
}

// retail 8218FA10 - PROVISIONAL name: cFullBodyAnimateAgent stop handler (when +0x78 is set: switches the entity's animation mode field to 1 and clears its +0xA81, as cCharacterEntityIF::StopFullBodyAnimation does).
void AI_cFullBodyAnimateAgent_Stop_8218FA10(char* pThis)
{
    if (pThis[0x78] == 0)
        return;
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pHost = *(char**)(pEntity + 0x124);
    unsigned char* pByte = (unsigned char*)((pHost ? pHost - 0x20 : (char*)0) + 0x1430 + 0x4A0);
    *pByte = (*pByte & 0x1F) | 0x20;
    pEntity[0xA81] = 0;
}

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_8218A660(void* pEvent, void* pSubject, int bFlag); // cAnimationFinishedEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 8218FA58 - PROVISIONAL name: state-change handler; on (1,2,3|4) posts a cAnimationFinishedEvent for the brain (flag 0 only when brain+0xA79 is set and the new state is 4).
void AI_cFullBodyAnimateAgent_OnStateChange_8218FA58(char* pThis, int nA, int nB, int nC)
{
    if (nA == 1 && nB == 2 && (nC == 3 || nC == 4))
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        int bFlag = 1;
        if (*(unsigned char*)(pBrain + 0xA79) != 0 && nC == 4)
            bFlag = 0;
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A660(pEvt, pBrain + 0x20, bFlag);
            sub_82140A40(pMgr, pEvt);
        }
    }
}

// retail 8218F970 (vtable slot 8) - PROVISIONAL name: cFullBodyAnimateAgent init: plays the full body animation when the entity can, otherwise posts the finished event at once.
void cFullBodyAnimateAgent_Slot8_8218F970(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pPart = pEntity + 0xA4C;
    if ((pPart && *(unsigned char*)(pPart + 0x2C) == 1) || (*(unsigned char*)(pEntity + 0xBB) & 1))
    {
        ((cCharacterEntityIF*)pEntity)->PlayFullBodyAnimation();
        return;
    }
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
    {
        void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
        if (pEvt)
            sub_8218A660(pEvt, pEntity + 0x20, 1);
        sub_82140A40(pMgr, pEvt);
    }
}

extern unsigned char sub_82186568(float fEpsilon, float* pA, float* pB);
extern void sub_82A117B0(float* pOut, float* pIn);
extern float sub_82189908(float fA, float fB);
extern char* sub_82A11B20(void* pHost, void* pKey);      // component lookup
extern char g_AIComponentKey_82D1D800[];
extern float g_f82070428;
extern float g_f820722CC;
extern float g_f820722DC;                               // 0.0f

// retail 8218DCD8 (vtable slot 7) - PROVISIONAL name: cFullBodyAnimate: measures the angle (+0x6C) to the last
// look-at target and, past the limit (+0x68) and when allowed (+0x70), turns toward it.
void cFullBodyAnimateAgent_Slot7_8218DCD8(char* pThis)
{
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    *(float*)(pThis + 0x6C) = 0.0f;
    char* pList = pEntity + 0x994;
    char** ppBegin = *(char***)(pList + 0x18);
    if (ppBegin == 0)
        return;
    char** ppEnd = *(char***)(pList + 0x1C);
    if (ppEnd - ppBegin == 0)
        return;
    char* pTarget = ppEnd[-1];
    if (pTarget == 0)
        return;

    __declspec(align(16)) float afSelf[4];
    __declspec(align(16)) float afOther[4];
    typedef void (*tSelfPos)(float*, void*);
    char* pNode = pEntity + 0x20;
    (*(tSelfPos**)pNode)[0xC / 4](afSelf, pNode);
    typedef void (*tOtherPos)(float*, void*);
    (*(tOtherPos**)pTarget)[0x40 / 4](afOther, pTarget);
    if (sub_82186568(g_f82070428, afSelf, afOther))
        return;

    XMVECTOR vDelta = XMVectorSubtract(*(XMVECTOR*)afOther, *(XMVECTOR*)afSelf);
    __declspec(align(16)) float afDelta[4];
    XMStoreFloat4((XMFLOAT4*)afDelta, vDelta);
    __declspec(align(16)) float afDirection[3];
    afDirection[0] = afDelta[0];
    afDirection[1] = afDelta[1];
    afDirection[2] = afDelta[2];
    __declspec(align(16)) float afAngles[4];
    sub_82A117B0(afAngles, afDirection);
    float fHeading = reinterpret_cast<cCharacterInterface*>(pEntity)->RetHeading();
    float fTurn = sub_82189908(afAngles[1], fHeading);
    float fLimit = *(float*)(pThis + 0x68) - g_f82070428;
    *(float*)(pThis + 0x6C) = (float)fabs(fTurn);
    if ((float)fabs(fTurn) < fLimit)
        return;
    if (*(unsigned char*)(pThis + 0x70) == 0)
        return;

    if (*(unsigned char*)(pEntity + 0xBB) & 1)
    {
        char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82D1D800);
        *(float*)(pComp + 8) = afAngles[1];
        *(unsigned char*)(pComp + 4) = 1;
        return;
    }

    XMVECTOR vUp = XMVectorSet(g_f820722DC, g_f820722CC, g_f820722DC, g_f820722DC);
    XMVECTOR vForward = XMVectorSet(afDelta[0], g_f820722DC, afDelta[2], g_f820722CC);
    XMVECTOR vAxis = XMVector3Cross(vUp, XMVector3Normalize(vForward));
    __declspec(align(16)) float afAxis[4];
    XMStoreFloat4((XMFLOAT4*)afAxis, vAxis);
    __declspec(align(16)) float afOut[3];
    afOut[0] = afAxis[0];
    afOut[1] = afAxis[1];
    afOut[2] = afAxis[2];
    typedef void (*tTurn)(void*, float*);
    (*(tTurn**)pEntity)[0xAC / 4](pEntity, afOut);
}
