#include <xtl.h>
#include <xboxmath.h>
#include "../cCharacterEntityIF.h"
#include "fundamental/Vector.h"
// cFaceAgent (evidenced by the RetName string "FaceAgent"; agent base unmodelled)

// retail 8218C9F0 (no .pdata): RetName virtual of cFaceAgent (PROVISIONAL free-function form)
const char* cFaceAgent_RetName_8218C9F0(void* pThis)
{
    return "FaceAgent";
}

extern void* Linear_8215FF50(void* pThis, int nOwner); // retail 8215FF50 (cAgent base constructor, stores owner at +0x58)
extern char Vtbl_8207D820[];
extern float g_f82BAB360;

// retail 8218DC38 - PROVISIONAL name: cFaceAgent constructor (vtable 8207D820, cAgent base; +0x68/+0x6C default floats, +0x70 = 1).
char* AI_cFaceAgent_Construct_8218DC38(char* pThis, int nOwner)
{
    Linear_8215FF50(pThis, nOwner);
    *(void**)pThis = Vtbl_8207D820;
    *(float*)(pThis + 0x68) = g_f82BAB360;
    pThis[0x70] = 1;
    *(float*)(pThis + 0x6C) = g_f82BAB360;
    return pThis;
}

// retail 8218DC98 (no .pdata) - PROVISIONAL name: cFaceAgent state-checksum virtual (same shape as 8218DF60: bumps the counter at +0x4A
// by 3 and accumulates the byte at +0x70 and the floats at +0x6C/+0x68 into the double at +0x38).
void cFaceAgent_Checksum_8218DC98(char* pThis)
{
    unsigned char b70 = (unsigned char)pThis[0x70];
    *(unsigned short*)(pThis + 0x4A) = *(unsigned short*)(pThis + 0x4A) + 3;
    *(double*)(pThis + 0x38) = (double)b70 + *(float*)(pThis + 0x6C) + *(float*)(pThis + 0x68) + *(double*)(pThis + 0x38);
}

// retail 8218DF60 (no .pdata) - PROVISIONAL name: cFaceAgent state-checksum virtual (slot 19 of vtable 8207D820, also used by
// cFaceAndPrimaryFireAgent). Bumps the counter at +0x4A by 6 and accumulates its state into the double at +0x38.
void cFaceAgent_Checksum_8218DF60(char* pThis)
{
    unsigned char b70 = (unsigned char)pThis[0x70];
    int i80 = *(int*)(pThis + 0x80);
    *(unsigned short*)(pThis + 0x4A) = *(unsigned short*)(pThis + 0x4A) + 6;
    *(double*)(pThis + 0x38) = (double)b70 + (double)i80 + *(float*)(pThis + 0x7C) + *(float*)(pThis + 0x78)
                               + *(float*)(pThis + 0x6C) + *(float*)(pThis + 0x68) + *(double*)(pThis + 0x38);
}

extern void sub_82195D18(void* pThis);              // retail 82195D18 (cNavigationAgent reset)
extern void sub_821FBD60(void* pThis, int nId);     // retail 821FBD60 (RemoveDynamicObject)
extern char* g_pUnknown82DE2368;

// retail 8218E5C0 (vtable 8207D820 slot 41) - PROVISIONAL name: releases the facing target: drops the reference count (+0xAA) of the
// target at +0x1A4, restores the owner's movement flags and removes the dynamic object (+0x160).
void cFaceAgent_Slot41_8218E5C0(char* pThis)
{
    sub_82195D18(pThis);
    char* pTarget = *(char**)(pThis + 0x1A4);
    pTarget[0xAA] += 0xFF;
    char* pEntity = *(char**)(pThis + 0x58);
    *(int*)(pThis + 0x1A4) = 0;
    char* pBrain = *(char**)(pEntity + 0xC0);
    char* pBody = *(char**)(pBrain + 0x124);
    pBody = pBody != 0 ? pBody - 0x20 : 0;
    char* pFlags = pBody + 0x1430;
    pFlags[0x4A0] = (pFlags[0x4A0] & 0xE7) | 8;
    pBrain[0xA80] = 0;
    unsigned short nObject = *(unsigned short*)(pThis + 0x160);
    if (nObject != 0)
    {
        sub_821FBD60(*(void**)(g_pUnknown82DE2368 + 0x160), nObject);
        *(unsigned short*)(pThis + 0x160) = 0;
    }
}

extern char Vtbl_8207CAF4[]; // retail 8207CAF4

// retail 821962E0 - PROVISIONAL name (vtable 8207D820 slot 60): runs the node chain for pKey; false when a node fails
bool cFaceAgent_RunChain_821962E0(char* pThis, char* pKey)
{
    char** ppTable = *(char***)(*(char**)(pKey + 4) + 0x50);
    char* pNode = ppTable != 0 ? ppTable[*(int*)pKey] : 0;
    void* aReport[2];
    aReport[0] = Vtbl_8207CAF4;
    aReport[1] = 0;
    while (pNode != 0) {
        char aOut[8];
        if (!(*(bool (**)(char*, void*, char*, void**, char*))(*(char**)pNode + 0x20))(
                pNode, *(void**)(*(char**)(pThis + 0x58) + 0x14), pKey, aReport, aOut))
            return false;
        unsigned nCount = *(unsigned*)(pNode + 0x70);
        unsigned i = 0;
        char* pEntries = *(char**)(pNode + 0x6C);
        while (i < nCount && *(char**)(pEntries + i * 0x10 + 8) != pKey)
            i++;
        if (i >= nCount)
            return true;
        pNode = *(char**)(pEntries + i * 0x10 + 0xC);
    }
    return true;
}

extern unsigned int g_nKey_8306BC3C;
extern unsigned int g_nRandSeed_8306BC44;
extern unsigned int g_nRandAux_8306BC48;

// retail 8218DFC0 - PROVISIONAL name: if the character's interest object (+0x18A0) passes its
// vslot-1 test, rolls a random int into this+0x80 and a random float into this+0x7C from its data.
void cFaceAgent_RollTimers_8218DFC0(char* pThis)
{
    typedef char (*tTest)(void*, unsigned int);
    int nBrainSub = *(int*)(*(int*)(*(int*)(pThis + 0x58) + 0xC0) + 0x124);
    int nChar = nBrainSub - 0x20;
    if (nBrainSub == 0)
        nChar = 0;
    char* pObj = *(char**)(nChar + 0x18A0);
    if (pObj == 0)
        return;
    if ((*(tTest**)(pObj + 0x34))[1](pObj + 0x34, g_nKey_8306BC3C) == 0)
        return;
    char* pData = *(char**)(pObj + 0x98);
    unsigned int nMin = *(unsigned int*)(pData + 0x2CC);
    unsigned int nRange = *(unsigned int*)(pData + 0x2D0) - nMin + 1;
    g_nRandSeed_8306BC44 = g_nRandSeed_8306BC44 * 0x41C64E6D + 0x3039;
    unsigned int nRand = (g_nRandSeed_8306BC44 >> 16) & 0x7FFF;
    g_nRandAux_8306BC48 = 0;
    *(unsigned int*)(pThis + 0x80) = nRand % nRange + nMin;
    float fMin = *(float*)(pData + 0x2BC);
    g_nRandSeed_8306BC44 = g_nRandSeed_8306BC44 * 0x41C64E6D + 0x3039;
    unsigned int nRand2 = (g_nRandSeed_8306BC44 >> 16) & 0x7FFF;
    g_nRandAux_8306BC48 = 0;
    *(float*)(pThis + 0x7C) = (float)nRand2 * (*(float*)(pData + 0x2C0) - fMin) * 3.051851e-05f + fMin;
}

extern void sub_82195E28(void* pThis); // retail 82195E28

// retail 8218E6C8 - PROVISIONAL name: keeps the upper-body animation in step with the character's
// state, then leaves the state (virtual 0x44) once the target is at least +0x1A0 away.
void cFaceAgent_Update_8218E6C8(char* pThis)
{
    sub_82195E28(pThis);
    char* pChar = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    if (*(unsigned char*)(pThis + 0xED) == 0)
    {
        int nSub = *(int*)(pChar + 0x124);
        int nBody = nSub - 0x20;
        if (nSub == 0)
            nBody = 0;
        if ((*(unsigned char*)(nBody + 0x53C) & 0x08) == 0)
        {
            if (*(unsigned char*)(pChar + 0xA80) == 0)
                ((cCharacterEntityIF*)pChar)->PlayUpperBodyAnimation();
        }
        else if (*(unsigned char*)(pChar + 0xA80) != 0)
        {
            int nSub2 = *(int*)(pChar + 0x124);
            int nBody2 = nSub2 - 0x20;
            if (nSub2 == 0)
                nBody2 = 0;
            unsigned char* pFlags = (unsigned char*)(nBody2 + 0x1430 + 0x4A0);
            *pFlags = (unsigned char)((*pFlags & 0xE7) | 0x08);
            *(unsigned char*)(pChar + 0xA80) = 0;
        }
    }
    if (*(unsigned char*)(pThis + 0x9A) != 0)
        return;
    typedef XMVECTOR* (*tGetPos)(XMVECTOR*, void*);
    XMVECTOR vTarget, vPos;
    void* pTarget = *(void**)(pThis + 0x1A4);
    (*(tGetPos**)pTarget)[0x30 / 4](&vTarget, pTarget);
    (*(tGetPos**)pChar)[0xB8 / 4](&vPos, pChar);
    XMVECTOR vDelta = XMVectorSubtract(vTarget, vPos);
    float fRange = *(float*)(pThis + 0x1A0);
    if (XMVector3LengthSq(vDelta).x >= fRange * fRange)
        (*(void (***)(void*, int))pThis)[0x44 / 4](pThis, 1);
}

extern void sub_8218EC88(XMVECTOR* pOut, void* pThis, void* pTarget); // retail 8218EC88
extern unsigned char sub_8218ED98(void* pThis, XMVECTOR* pPos); // retail 8218ED98
extern void* sub_82A13D68(); // retail 82A13D68 (singleton accessor)
extern char sub_82178CA8(void* pThis, int nKey, int nId); // retail 82178CA8
extern void sub_82A13468(void* pThis, int nKey, int nId); // retail 82A13468
extern void sub_82190908(char* pThis); // retail 82190908

// retail 8218EEC0 - PROVISIONAL name: moves toward the last entry of the character's target
// list (+0x994), choosing the movement type from the distance.
void cFaceAgent_Approach_8218EEC0(char* pThis)
{
    char* pChar = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pList = pChar + 0x994;
    void** pBegin = *(void***)(pList + 0x18);
    if (pBegin != 0)
    {
        void** pEnd = *(void***)(pList + 0x1C);
        if ((unsigned int)(pEnd - pBegin) != 0)
        {
            void* pTarget = pEnd[-1];
            if (pTarget != 0)
            {
                typedef XMVECTOR* (*tGetPos)(XMVECTOR*, void*);
                XMVECTOR vGoal;
                sub_8218EC88(&vGoal, pThis, pTarget);
                void* pMgr = sub_82A13D68();
                if (sub_82178CA8(pMgr, *(int*)(g_pUnknown82DE2368 + 0x21C), *(int*)(pChar + 0x9D4)))
                {
                    *(unsigned char*)(pThis + 0xE0) = sub_8218ED98(pThis, &vGoal);
                    sub_82A13468(pMgr, *(int*)(g_pUnknown82DE2368 + 0x21C), *(int*)(pChar + 0x9D4));
                }
                XMVECTOR vTmp;
                if (*(unsigned char*)(pThis + 0xE0) == 0)
                    vGoal = *(*(tGetPos**)pTarget)[0x30 / 4](&vTmp, pTarget);
                XMVECTOR vPos = *(*(tGetPos**)pChar)[0xB8 / 4](&vTmp, pChar);
                float fFar = *(float*)(pThis + 0xDC);
                float fDist = XMVector3LengthSq(XMVectorSubtract(vPos, vGoal)).x;
                if (fDist > fFar * fFar)
                    ((cCharacterEntityIF*)pChar)->SetMovementType(2);
                else if (fDist < *(float*)(pThis + 0xD8) * *(float*)(pThis + 0xD8))
                    ((cCharacterEntityIF*)pChar)->SetMovementType(1);
                (*(void (***)(char*, XMVECTOR*, int, int))pThis)[0x40 / 4](pThis, &vGoal, 0, 0);
            }
        }
    }
    sub_82190908(pThis);
}

extern float g_f820ED5EC;                           // retail 820ED5EC (360.0f)
extern float g_f820722DC;                           // retail 820722DC (0.0f)
extern float g_f8206F070;                           // retail 8206F070 (pi / 180)

// retail 8218EC88 - PROVISIONAL name: cFaceAgent: the point +0xD0 units away from the target along its heading
// turned by +0xD4 degrees.
void sub_8218EC88(XMVECTOR* pOut, void* pThis, void* pTarget)
{
    typedef float (*tHeading)(void*);
    float fAngle = (*(tHeading**)pTarget)[0x48 / 4](pTarget) + *(float*)((char*)pThis + 0xD4);
    float fTurn = g_f820ED5EC;
    if (fAngle >= fTurn)
    {
        do
            fAngle -= fTurn;
        while (fAngle >= fTurn);
    }
    float fZero = g_f820722DC;
    if (fAngle < fZero)
    {
        do
            fAngle += fTurn;
        while (fAngle < fZero);
    }
    __declspec(align(16)) Fun_Runtime::Vec3 vDir = Fun_Runtime::HeadingFromAngle(fAngle * g_f8206F070);
    XMVECTOR vOffset = XMVectorScale(*(XMVECTOR*)&vDir, *(float*)((char*)pThis + 0xD0));
    XMVECTOR vPos;
    typedef XMVECTOR* (*tPos)(XMVECTOR*, void*);
    *pOut = XMVectorAdd(*(*(tPos**)pTarget)[0x30 / 4](&vPos, pTarget), vOffset);
}

extern int cPhysicsUniverse_CastBetween_82492A58(const float* pFrom, const float* pTo, int c, int d);
extern float g_f82D1FF20;                           // retail 82D1FF20 (running total of the cast lift)
extern char g_Unknown82D30FE8[];
extern float g_f8207047C;
extern float g_f82070DD0;
extern float g_f820722DC;

// retail 8218ED98 - PROVISIONAL name: cFaceAgent: box cast at pPos (lifted by the probe offset) with the
// character's extents and collision filter.
unsigned char sub_8218ED98(void* pThis, XMVECTOR* pPos)
{
    char* pChar = *(char**)(*(char**)((char*)pThis + 0x58) + 0xC0);
    float fLift = *(float*)(g_Unknown82D30FE8 + 0x18);
    sub_82A13D68();
    __declspec(align(16)) float afLift[4];
    afLift[0] = g_f820722DC;
    afLift[1] = g_f82070DD0;
    afLift[2] = g_f820722DC;
    char* pShape = *(char**)(pChar + 0x9D4);
    char* pRadius = *(char**)(pShape + 0xCC);
    char* pHeight = *(char**)(pShape + 0xD0);
    g_f82D1FF20 += fLift;
    XMVECTOR vFrom = XMVectorAdd(*pPos, *(XMVECTOR*)afLift);
    __declspec(align(16)) float afExtent[4];
    afExtent[0] = *(float*)(pRadius + 4) * g_f8207047C;
    afExtent[1] = *(float*)(pHeight + 4) * g_f8207047C;
    afExtent[2] = *(float*)(pRadius + 4) * g_f8207047C;
    char* pOwner = *(char**)(pChar + 0x124) ? *(char**)(pChar + 0x124) - 0x20 : 0;
    typedef int (*tFilter)(void*);
    int nFilter = (*(tFilter**)pOwner)[0x1A0 / 4](pOwner);
    return cPhysicsUniverse_CastBetween_82492A58((const float*)&vFrom, afExtent, nFilter, -1) != 0;
}
