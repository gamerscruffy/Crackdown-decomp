#include <xtl.h>
#include <xboxmath.h>
#include <math.h>
#include <string.h>
// z:\rtw\depts\prog\libraries\shared\ai\agents\cMoveAgent.cpp (part)
#include "fundamental/Memory.h"
#include "fundamental/Vector.h"
#include "character/cCharacterInterface.h"

extern void* Linear_8215FF50(void* pThis, int nOwner); // retail 8215FF50 (cAgent base constructor, stores owner at +0x58)
extern int sub_82A1B228(int nOwner, void* pKey);        // retail 82A1B228
extern void sub_821911D8();                              // retail 821911D8 (callback stored in the delegate object)
extern char Vtbl_8207DB70[];
extern char Vtbl_8207E570[];
extern char g_Data_82DECFAC[];
extern float g_f82BAB360; // retail 82BAB360

// retail 821901D0 - PROVISIONAL name: cMoveAgent constructor (vtable 8207DB70; owner passed through to the base at +0x58).
void* AI_cMoveAgent_Construct_821901D0(char* pThis, int nOwner)
{
    int* p = (int*)pThis;
    Linear_8215FF50(pThis, nOwner);
    p[0x1A] = 0;
    ((void**)p)[0] = Vtbl_8207DB70;
    ((float*)p)[0x1C] = g_vZero8306F480.X();
    ((float*)p)[0x1D] = g_vZero8306F480.Y();
    ((float*)p)[0x1E] = g_vZero8306F480.Z();
    ((float*)p)[0x1F] = 1.0f;
    ((float*)p)[0x20] = g_vZero8306F480.X();
    ((float*)p)[0x21] = g_vZero8306F480.Y();
    ((float*)p)[0x22] = g_vZero8306F480.Z();
    ((float*)p)[0x23] = 1.0f;
    float fVal = g_f82BAB360;
    *(char*)(p + 0x26) = 0;
    ((float*)p)[0x24] = fVal;
    *(pThis + 0x99) = 0;
    ((float*)p)[0x25] = 3.0f;
    *(pThis + 0x9A) = 1;
    *(pThis + 0x9B) = 1;
    p[0x27] = 0;
    p[0x28] = 0;
    p[0x29] = 0;
    *(char*)(p + 0x2A) = 1;
    p[0x2C] = 0;
    p[0x2D] = 0;
    p[0x2E] = 0;
    p[0x2F] = 0;
    p[0x31] = 0;
    p[0x32] = 0;
    int* pDelegate = (int*)new((eMemType)0x26, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\agents\\cMoveAgent.cpp", 0x43) char[0x10];
    if (pDelegate != 0)
    {
        pDelegate[1] = 0;
        pDelegate[3] = (int)pThis;
        ((void**)pDelegate)[2] = (void*)sub_821911D8;
        ((void**)pDelegate)[0] = Vtbl_8207E570;
    }
    p[0x30] = (int)pDelegate;
    p[0x1A] = sub_82A1B228(p[0x16], g_Data_82DECFAC);
    return pThis;
}

extern void* g_p82DE2368;                                               // retail 82DE2368
extern void sub_82A44130(void* pWorld, void* pOwner, float* pPos);             // retail 82A44130
extern void sub_82A44E30(void* pWorld, void* pOwner, float* pPos, float fArg); // retail 82A44E30

void sub_82160940(void* pObj);

// retail 821602C0 (PROVISIONAL name): clears the agent's current path/target state.
void sub_821602C0(char* pThis)
{
    void** pObj = *reinterpret_cast<void***>(pThis + 0x18);
    if (pObj != 0)
    {
        (*reinterpret_cast<void(**)(void*)>(reinterpret_cast<char*>(*pObj) + 0x24))(pObj);
    }
    if (pThis[0x140] != 0)
    {
        pThis[0x140] = 0;
        if (*reinterpret_cast<int*>(pThis + 0x12C) == 0)
        {
            sub_82160940(pThis);
        }
    }
    *reinterpret_cast<int*>(pThis + 0x20) = 0;
    *reinterpret_cast<int*>(pThis + 0x128) = 0;
    *reinterpret_cast<int*>(*reinterpret_cast<char**>(pThis + 0x18) + 0xC0) = 0;
}

void AI_cMoveAgent_SetPosition_82160878(char* pThis, const void* pPos, int n);

// retail 821605A0 (PROVISIONAL name): starts or stops following the owner depending on the character's state bits.
void sub_821605A0(char* pThis)
{
    char* pOwner = *reinterpret_cast<char**>(pThis + 0x128);
    int nLink = *reinterpret_cast<int*>(pOwner + 0x124);
    char* pChar = nLink ? reinterpret_cast<char*>(nLink - 0x20) : 0;
    unsigned char c1 = (unsigned char)pChar[0x53C];
    unsigned char c2 = (unsigned char)pChar[0x1551];
    unsigned char c3 = (unsigned char)pChar[0xBB];
    unsigned char bQuery = reinterpret_cast<unsigned char(**)(void*)>(*reinterpret_cast<char**>(pOwner))[0xC4 / 4](pOwner);
    unsigned char bCond = bQuery & (((c2 >> 4) & 1) == 0) & ((c1 >> 3) & 1) & (c3 & 1);
    unsigned char bFlag = (unsigned char)pThis[0x140];
    if ((bFlag == 0) & bCond)
    {
        char aBuf[16];
        void* pPos = reinterpret_cast<void*(**)(void*, void*)>(*reinterpret_cast<char**>(pOwner))[0xB8 / 4](aBuf, pOwner);
        AI_cMoveAgent_SetPosition_82160878(pThis, pPos, 0);
        return;
    }
    if ((bCond == 0) & bFlag)
    {
        pThis[0x140] = 0;
        if (*reinterpret_cast<int*>(pThis + 0x12C) == 0)
        {
            sub_82160940(pThis);
        }
    }
}

// retail 82160940: pops inactive entries off the stack at +0x130 and reports the old and new tops.
void sub_82160940(void* pObj)
{
    char* p = (char*)pObj;
    float aPos[3];
    float* pTop = (float*)(p + 0x130 + *(int*)(p + 0x12C) * 0x20);
    aPos[0] = pTop[0];
    aPos[1] = pTop[1];
    aPos[2] = pTop[2];
    sub_82A44130(*(void**)((char*)g_p82DE2368 + 0x1C4), p, aPos);
    int n = *(int*)(p + 0x12C);
    do
    {
        --n;
        *(int*)(p + 0x12C) = n;
    } while (!p[(n + 10) * 0x20] && n != -1);
    if (n > -1)
    {
        float aNew[3];
        float* pNew = (float*)(p + 0x130 + n * 0x20);
        aNew[0] = pNew[0];
        aNew[1] = pNew[1];
        aNew[2] = pNew[2];
        sub_82A44E30(*(void**)((char*)g_p82DE2368 + 0x1C4), p, aNew, 0.0f);
    }
}

typedef char (*VFuncRetChar)(void* pThis);
typedef void (*VFuncVoidInt)(void* pThis, int nArg);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void SetTargetAndNotify(char* p, char* q);   // retail 8215FDE8
extern void sub_82599610(void* pObj);                // retail 82599610
extern bool sub_821904D8(void* pA, void* pB);                          // retail 821904D8 (callback passed to the path object's slot 6)
extern char* g_pUnknown82DE2368;                     // cAiManager instance
extern void sub_82A44130(void* pSystem, void* pObj, float* pPos);          // retail 82A44130
extern void sub_82A44E30(void* pSystem, void* pObj, float* pPos, float f); // retail 82A44E30

// retail 82160878 - PROVISIONAL name: stores position n (32-byte entries at +0x130, valid flag at +0x140) and, if it is past the
// current one (+0x12C), moves this object from the current position to it.
void AI_cMoveAgent_SetPosition_82160878(char* pThis, const void* pPos, int n)
{
    char* pEntry = pThis + 0x130 + n * 0x20;
    memcpy(pEntry, pPos, 0x10);
    pThis[(n + 0xA) * 0x20] = 1;
    int nCur = *(int*)(pThis + 0x12C);
    if (nCur >= n)
        return;
    float v[3];
    if (nCur > -1)
    {
        const float* pOld = (const float*)(pThis + 0x130 + nCur * 0x20);
        v[0] = pOld[0];
        v[1] = pOld[1];
        v[2] = pOld[2];
        sub_82A44130(*(void**)(g_pUnknown82DE2368 + 0x1C4), pThis, v);
    }
    *(int*)(pThis + 0x12C) = n;
    const float* pNew = (const float*)pEntry;
    float w[3];
    w[0] = pNew[0];
    w[1] = pNew[1];
    w[2] = pNew[2];
    sub_82A44E30(*(void**)(g_pUnknown82DE2368 + 0x1C4), pThis, w, 0.0f);
}
typedef void (*VFuncVoid)(void* pThis);
typedef void (*VFuncVoidPtr)(void* pThis, void* pArg);
typedef void* (*VFuncRetPtrBuf)(void* pThis, void* pBuf);
typedef void* (*VFuncRetPtr)(void* pThis);

// retail 82190688 - PROVISIONAL name: cMoveAgent common init (clears state, notifies the target, snapshots the owner position into +0x80, resets path settings).
void AI_cMoveAgent_Init_82190688(char* pThis)
{
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    *(int*)(pThis + 0xC4) = 0;
    ((VFuncVoid)VSLOT(pThis, 0x50))(pThis);
    char* pTarget = (char*)((VFuncRetPtr)VSLOT(*(void**)(pThis + 0x58), 0x34))(*(void**)(pThis + 0x58));
    if (pTarget != 0 && *(int*)(pTarget + 0x14) == 4)
    {
        SetTargetAndNotify(*(char**)(pThis + 0x58), pTarget);
    }
    void* pPath = *(void**)(*(char**)(pThis + 0x68) + 0x1AC);
    ((VFuncVoidPtr)VSLOT(pPath, 0x18))(pPath, (void*)sub_821904D8);
    char aBuf[16];
    void* pSrc = *(void**)(pBrain + 0x20);
    Fun_Runtime::Vec3* pPos = (Fun_Runtime::Vec3*)((VFuncRetPtrBuf)VSLOT(pSrc, 0xC))(pSrc, aBuf);
    *(Fun_Runtime::Vec3*)(pThis + 0x80) = *pPos;
    pThis[0x99] = 0;
    *(float*)(pThis + 0x90) = g_f82BAB360;
    pThis[0x9A] = 0;
    *(int*)(pThis + 0xC8) = 0;
    sub_82599610(pThis + 0xAC);
    int* pList = *(int**)(*(char**)(g_pUnknown82DE2368 + 0x158) + 0x50);
    *(int**)(pThis + 0x9C) = pList;
    if (pList != 0)
    {
        *(int*)(pThis + 0xA0) = pList[0];
        *(int*)(pThis + 0xA4) = pList[1];
    }
    if (((VFuncRetChar)VSLOT(pThis, 0x4C))(pThis) != 0 && *(char*)(*(char**)(*(char**)(pThis + 0x58) + 0x14) + 0x180) == 0)
    {
        AI_cMoveAgent_SetPosition_82160878(*(char**)(*(char**)(pThis + 0x58) + 0x14), pThis + 0x70, 2);
    }
    *(int*)(*(char**)(pThis + 0x68) + 0x50) = 5;
    *(float*)(*(char**)(pThis + 0x68) + 0x48) = 100.0f;
    *(float*)(*(char**)(pThis + 0x68) + 0x34) = 0.5f;
    pThis[0x9B] = (*(char*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xA90) == 0);
}

// retail 82190820 - PROVISIONAL name: cMoveAgent state reset helper (slot 0x4C query, delegate at +0xC0 slot 0x10/0xC).
void AI_cMoveAgent_Reset_82190820(char* pThis)
{
    int* p = (int*)pThis;
    if (((VFuncRetChar)VSLOT(pThis, 0x4C))(pThis) != 0)
    {
        char* pObj = *(char**)(p[0x16] + 0x14);
        if (pObj[0x180] != 0)
        {
            pObj[0x180] = 0;
            if (*(int*)(pObj + 300) == 2)
                sub_82160940(pObj);
        }
    }
    void* pDelegate = (void*)p[0x30];
    if (((VFuncRetChar)VSLOT(pDelegate, 0x10))(pDelegate) != 0)
        ((VFuncVoidInt)VSLOT(pDelegate, 0xC))(pDelegate, 1);
    int nVal = *(int*)(*(int*)(p[0x16] + 0xC0) + 0x124);
    if (nVal != 0 && nVal != 0x20)
    {
        int nBase = *(int*)(*(int*)(p[0x16] + 0xC0) + 0x124);
        int nObj = nBase - 0x20;
        if (nBase == 0)
            nObj = 0;
        *(char*)(nObj + 0x10E4) = 0;
    }
}

extern void* g_p82DE2368; // retail 82DE2368
extern void sub_8215BDB8(); // retail 8215BDB8
extern void sub_8215C290(); // retail 8215C290

extern char* sub_821E92A0(int nA, int nB); // retail 821E92A0, declared only

// retail 8215FCB0 - PROVISIONAL name: looks up the object for the id at graph-tracker +0x54 and returns its field +0x10 (0 when none)
int AI_cMoveAgent_RetTrackedObjectField_8215FCB0()
{
    char* pObj = sub_821E92A0(*(int*)(*(char**)((char*)g_p82DE2368 + 0x158) + 0x54), 0);
    if (pObj == 0)
        return 0;
    return *(int*)(pObj + 0x10);
}

// retail 8215FD00: switches the agent to a new target node and picks its update callback.
void sub_8215FD00(int nObj, int nArg)
{
    typedef char (*tQuery)(void*);
    typedef void (*tSetInt)(void*, int);
    typedef void (*tVirtual)(void*);
    char* p = (char*)nObj;
    void* pBehaviour = *(void**)(p + 0x80);
    if ((*(tQuery**)pBehaviour)[0x10 / 4](pBehaviour))
    {
        pBehaviour = *(void**)(p + 0x80);
        (*(tSetInt**)pBehaviour)[0xC / 4](pBehaviour, 1);
    }
    char* pMover = *(char**)(p + 0x78);
    if (*(int*)(pMover + 0x68) == nArg)
        return;
    (*(tSetInt**)pMover)[0x58 / 4](pMover, nArg);
    pMover = *(char**)(p + 0x78);
    int nPlayerTarget = ***(int***)(*(char**)((char*)g_p82DE2368 + 0x158) + 0x50);
    if (nArg == nPlayerTarget)
    {
        *(void**)(pMover + 0x9C) = (void*)&sub_8215BDB8;
        *(int*)(p + 0x84) = 0;
    }
    else
        *(void**)(pMover + 0x9C) = (void*)&sub_8215C290;
    pMover = *(char**)(p + 0x78);
    (*(tVirtual**)pMover)[0x68 / 4](pMover);
}
typedef void (*VFuncSetDest)(void* pThis, float* pDest, int bForced, int bRemember);

// retail 821919B0 - PROVISIONAL name: cMoveAgent loads a path (pPath: count at +8, arrays at +0xC/+0x10/+0x14/+0x18) into the agent's path
// state at +0x68 and sets the final waypoint as destination.
void AI_cMoveAgent_SetPath_821919B0(char* pThis, char* pPath, int nTarget)
{
    int* p = (int*)pThis;
    unsigned i = 0;
    int nState = p[0x1A];
    *(int*)(nState + 0x94) = 0;
    *(int*)(nState + 0x78) = 0;
    if (*(int*)(pPath + 8) != 0)
    {
        nState = p[0x1A];
        int nOff12 = 0;
        int nOff4 = 0;
        do
        {
            i++;
            *(int*)(*(int*)(nState + 0x7C) + nOff4) = *(int*)(nOff4 + *(int*)(pPath + 0xC));
            *(int*)(*(int*)(p[0x1A] + 0x80) + nOff4) = *(int*)(nOff4 + *(int*)(pPath + 0x10));
            *(int*)(*(int*)(p[0x1A] + 0x88) + nOff4) = *(int*)(nOff4 + *(int*)(pPath + 0x18));
            nOff4 += 4;
            nState = p[0x1A];
            int* pSrc = (int*)(nOff12 + *(int*)(pPath + 0x14));
            int* pDst = (int*)(*(int*)(nState + 0x84) + nOff12);
            nOff12 += 0xC;
            pDst[0] = pSrc[0];
            pDst[1] = pSrc[1];
            pDst[2] = pSrc[2];
        } while (i < *(unsigned*)(pPath + 8));
    }
    *(int*)(p[0x1A] + 0x78) = *(int*)(pPath + 8);
    *(char*)(p[0x1A] + 0x90) = 0;
    *(float*)(p[0x1A] + 0x94) = g_f82BAB360;
    *(char*)(p[0x1A] + 0x1B1) = 0;
    nState = p[0x1A];
    int* pFirst = (int*)(nState + 0xDC);
    int nLast = *(int*)(nState + 0x78) * 0xC + *(int*)(nState + 0x84);
    *pFirst = *(int*)(nLast - 0xC);
    *(int*)(nState + 0xE0) = *(int*)(nLast - 8);
    *(int*)(nState + 0xE4) = *(int*)(nLast - 4);
    *(int*)(nState + 0xE8) = *pFirst;
    *(int*)(nState + 0xEC) = *(int*)(nState + 0xE0);
    *(int*)(nState + 0xF0) = *(int*)(nState + 0xE4);
    *(int*)(nState + 0x140) = *pFirst;
    *(int*)(nState + 0x144) = *(int*)(nState + 0xE0);
    *(int*)(nState + 0x148) = *(int*)(nState + 0xE4);
    *(int*)(nState + 0x138) = 0;
    nState = p[0x1A];
    int* pStart = *(int**)(nState + 0x84);
    *(int*)(nState + 0xF4) = pStart[0];
    *(int*)(nState + 0xF8) = pStart[1];
    *(int*)(nState + 0xFC) = pStart[2];
    *(char*)(nState + 0xB9) = 1;
    *(char*)(p[0x1A] + 0xB8) = 0;
    *(int*)(p[0x1A] + 0x68) = 0;
    *(int*)(p[0x1A] + 0x174) = 0;
    *(char*)(p[0x1A] + 0xBA) = 0;
    *(char*)(p[0x1A] + 0xBB) = 0;
    *(char*)(p[0x1A] + 0x1CC) = 0;
    ((VFuncVoid)VSLOT((void*)p[0x1A], 0x88))((void*)p[0x1A]);
    if (nTarget != 0)
    {
        int nOwner = p[0x16];
        *(int*)(nOwner + 0x84) = nTarget;
        sub_8215FD00(nOwner, *(int*)(nTarget + 4));
        void* pObj80 = *(void**)(nOwner + 0x80);
        ((VFuncVoidPtr)VSLOT(pObj80, 8))(pObj80, (void*)nTarget);
    }
    int nEnd = p[0x1A];
    float vDest[4];
    vDest[0] = *(float*)(nEnd + 0xDC);
    vDest[1] = *(float*)(nEnd + 0xE0);
    vDest[2] = *(float*)(nEnd + 0xE4);
    ((VFuncSetDest)VSLOT(pThis, 0x40))(pThis, vDest, 1, 0);
}

extern char Vtbl_8207DBC8[];
extern char Vtbl_8207DC20[];
extern int g_i82BAB350;                              // retail 82BAB350

// retail 82191F60 - PROVISIONAL name: constructor of the first cMoveAgent subclass (vtable 8207DBC8, owner passed through to cMoveAgent).
char* AI_cMoveAgentSub1_Construct_82191F60(char* pThis, int nOwner)
{
    AI_cMoveAgent_Construct_821901D0(pThis, nOwner);
    *(void**)pThis = Vtbl_8207DBC8;
    *(float*)(pThis + 0xD0) = g_f82BAB360;
    pThis[0xD8] = 1;
    *(float*)(pThis + 0xD4) = g_f82BAB360;
    return pThis;
}

// retail 82192430 - PROVISIONAL name: constructor of the second-level cMoveAgent subclass (vtable 8207DC20; base of cNavigationAgent).
char* AI_cMoveAgentSub2_Construct_82192430(char* pThis, int nOwner)
{
    AI_cMoveAgentSub1_Construct_82191F60(pThis, nOwner);
    *(void**)pThis = Vtbl_8207DC20;
    *(float*)(pThis + 0xE0) = g_f82BAB360;
    *(float*)(pThis + 0xE4) = g_f82BAB360;
    int nVal = g_i82BAB350;
    pThis[0xEC] = 0;
    pThis[0xED] = 1;
    *(int*)(pThis + 0xE8) = nVal;
    return pThis;
}

extern char* sub_821903C0(char* pThis);              // retail 821903C0 (cMoveAgent state-hash accumulate; returns pThis)
extern char* AI_cMoveAgentSub1_Hash_82191FC0(char* pThis);

// retail 82191FC0 - PROVISIONAL name: first subclass state-hash accumulate (adds its fields into the double accumulator at +0x38, bumps count at +0x4A by 3).
char* AI_cMoveAgentSub1_Hash_82191FC0(char* pThis)
{
    char* p = sub_821903C0(pThis);
    *(unsigned short*)(p + 0x4A) += 3;
    *(double*)(p + 0x38) = (double)(unsigned char)p[0xD8] + *(float*)(p + 0xD4) + *(float*)(p + 0xD0) + *(double*)(p + 0x38);
    return p;
}

// retail 821924A0 - PROVISIONAL name: second subclass state-hash accumulate (base accumulate, +5 to count at +0x4A).
char* AI_cMoveAgentSub2_Hash_821924A0(char* pThis)
{
    char* p = AI_cMoveAgentSub1_Hash_82191FC0(pThis);
    *(unsigned short*)(p + 0x4A) += 5;
    *(double*)(p + 0x38) = (double)(unsigned char)p[0xED] + (double)(unsigned char)p[0xEC] + (double)*(unsigned int*)(p + 0xE8) + *(float*)(p + 0xE4) + *(float*)(p + 0xE0) + *(double*)(p + 0x38);
    return p;
}

typedef Fun_Runtime::Vec3 (*VFuncRetVec3)(void* pThis);

// retail 82191BF8 - PROVISIONAL name: true if pPos is within the move radius (+0x18 of the object at +0x68) of the owner's position (brain slot 0xB8).
bool AI_cMoveAgent_IsWithinRadius_82191BF8(char* pThis, const Fun_Runtime::Vec3* pPos)
{
    void* pBrain = *(void**)(*(char**)(pThis + 0x58) + 0xC0);
    Fun_Runtime::Vec3 vOwner = ((VFuncRetVec3)VSLOT(pBrain, 0xB8))(pBrain);
    Fun_Runtime::Vec3 vDelta = *pPos - vOwner;
    float fRadius = *(float*)(*(char**)(pThis + 0x68) + 0x18);
    __vector4 vDot = XMVector3Dot(vDelta.m_Vector, vDelta.m_Vector);
    return vDot.x <= fRadius * fRadius;
}

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_82189AD8(void* pEvent, void* pSubject, int nArg); // cReachedDestinationEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 82190E88 - PROVISIONAL name: post a cReachedDestinationEvent for the brain object.
void AI_cMoveAgent_PostReachedDestination_82190E88(char* pThis, int nArg)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
    {
        void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
        if (pEvt)
            sub_82189AD8(pEvt, pBrain ? pBrain + 0x20 : 0, nArg);
        sub_82140A40(pMgr, pEvt);
    }
}

extern void sub_8218A278(void* pEvent, void* pSubject, int bFlag); // cReloadFinishedEvent ctor

// retail 82192398 - PROVISIONAL name: cMoveAgentSub2 state-change handler; on (2,0xC,3) posts cReloadFinishedEvent and sets done flag +0xD0.
void AI_cMoveAgentSub2_OnStateChange_82192398(char* pThis, int nA, int nB, int nC)
{
    if (nA == 2 && nB == 0xC && nC == 3)
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A278(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0xD0] = 1;
    }
}

extern void sub_82190908(char* pThis);
extern bool sub_822B7408(char* p);
extern char* sub_82A11B20(void* pObj, void* pKey);
extern void sub_8213E580(void* p);
extern void* g_pClass_8306BC78;
extern char g_AIComponentKey_82DED2DC[];

// retail 82192200 - PROVISIONAL name: cMoveAgentSub2 update (cReloadAgent 8218A818 twin, done flag at +0xD0).
void AI_cMoveAgentSub2_Update_82192200(char* pThis)
{
    sub_82190908(pThis);
    if (pThis[0xD0] != 0)
        return;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pVeh = *(char**)(pBrain + 0x124);
    pVeh = pVeh ? pVeh - 0x20 : 0;
    char* pWeapon = *(char**)(pVeh + 0x18A0);
    if (pWeapon == 0 ||
        ((char(*)(void*, void*))VSLOT(pWeapon + 0x34, 4))(pWeapon + 0x34, g_pClass_8306BC78) == 0 ||
        ((char(*)(void*))VSLOT(pWeapon, 0x4F4))(pWeapon) == 0 ||
        sub_822B7408(pBrain) == 0)
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A278(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0xD0] = 1;
    }
    else
    {
        char* pVeh2 = *(char**)(pBrain + 0x124);
        pVeh2 = pVeh2 ? pVeh2 - 0x20 : 0;
        if ((((unsigned char)pVeh2[0x18C4] >> 5 & 1 ^ 1) & ((unsigned char)pVeh[0x1550] >> 4 & 1 ^ 1)) != 0)
        {
            char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
            sub_8213E580(pComp + 0x10);
            *(int*)(pComp + 0x9C) = 0xB;
            pComp[4] = 1;
        }
    }
}

// retail 8219A530 - PROVISIONAL name: sibling of 82192398 (done flag at +0x78)
void AI_cMoveAgentSub3_OnStateChange_8219A530(char* pThis, int nA, int nB, int nC)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (nA == 2 && nB == 0xC && nC == 3)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A278(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0x78] = 1;
    }
}

extern int sub_823577A0(void* pObj);
extern void sub_8218A400(void* pEvt, void* pSubject, int nItem); // cPickupItemFinishedEvent ctor
extern void sub_8218DCD8(char* pThis);                      // base agent update (retail 8218DCD8)
extern void sub_821644A8(void* pObj, int nItem);            // retail 821644A8

// retail 82199828 - PROVISIONAL name (sibling of 821999A8, no state-change arguments): runs the base update, then, while
// the done flag +0x78 is clear, queries the vehicle slot +0x1420 for an item; when 823577A0 accepts it posts
// PickupItemFinished (flag 1) and sets +0x78, when there is none posts PickupItemFinished (flag 0) and clears +0x78,
// otherwise forwards the item to 821644A8 through the +0x18 component lookup.
void AI_cMoveAgentSub4_Update_82199828(char* pThis)
{
    sub_8218DCD8(pThis);
    if (pThis[0x78] != 0)
        return;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pVeh = *(char**)(pBrain + 0x124);
    pVeh = pVeh ? pVeh - 0x20 : 0;
    int nItem = ((int(*)(void*))VSLOT(*(void**)(pVeh + 0x1420), 0x40))(*(void**)(pVeh + 0x1420));
    if (nItem == 0)
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A400(pEvt, pBrain ? pBrain + 0x20 : 0, 0);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0x78] = 0;
        return;
    }
    char* pVeh2 = *(char**)(pBrain + 0x124);
    pVeh2 = pVeh2 ? pVeh2 - 0x20 : 0;
    if (sub_823577A0(pVeh2 + 0x15F0) != 0)
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A400(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0x78] = 1;
        return;
    }
    sub_821644A8(sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC), nItem);
}

// retail 821999A8 - PROVISIONAL name: on (2,4,3) posts PickupItemFinished (item id from vehicle slot +0x15F0), sets done flag +0x78
void AI_cMoveAgentSub4_OnStateChange_821999A8(char* pThis, int nA, int nB, int nC)
{
    if (nA == 2 && nB == 4 && nC == 3)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pVeh = *(char**)(pBrain + 0x124);
        pVeh = pVeh ? pVeh - 0x20 : 0;
        int nItem = 0;
        if (((int(*)(void*))VSLOT(*(void**)(pVeh + 0x1420), 0x40))(*(void**)(pVeh + 0x1420)) != 0)
        {
            char* pVeh2 = *(char**)(pBrain + 0x124);
            pVeh2 = pVeh2 ? pVeh2 - 0x20 : 0;
            nItem = sub_823577A0(pVeh2 + 0x15F0);
        }
        char* pMgr = g_pAIEventMgr_82DE23A4;
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (pEvt)
                sub_8218A400(pEvt, pBrain ? pBrain + 0x20 : 0, nItem);
            sub_82140A40(pMgr, pEvt);
        }
        pThis[0x78] = 1;
    }
}

extern void sub_8218DCD8(char* pThis);                      // base agent update (retail 8218DCD8)
extern char sub_824F4B80(void* pObj);                         // retail 824F4B80
extern void* g_pClass_8306BC28;                               // retail 8306BC28
extern void* g_pClass_82E523F0;                               // retail 82E523F0
extern void* g_pClass_830A33AC;                               // retail 830A33AC
extern float g_f82BAAE94;                                     // retail 82BAAE94

// retail 82199AF8 - PROVISIONAL name (sibling of 821999A8; no state-change arguments): runs the base update, then, while the
// done flag +0x78 is clear, picks the next component state: 9 when the brain's character holds a weapon of the 8306BC28
// class and its last queued target (+0x9AC vector) is a 82E523F0 object whose +0x141C holder is a 830A33AC object that
// 824F4B80 accepts, else 10 (which also starts the +0x74 timer).
void AI_cMoveAgentSub4_Unknown_82199AF8(char* pThis)
{
    typedef char (__fastcall* QueryFn)(void* pThis, void* pClass);
    sub_8218DCD8(pThis);
    if (pThis[0x78] == 0)
    {
        bool bFlag = true;
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pChar = *(char**)(pBrain + 0x124);
        pChar = pChar ? pChar - 0x20 : 0;
        char* pWeapon = *(char**)(pChar + 0x18A0);
        if (pWeapon != 0 && (*(QueryFn*)(*(char**)(pWeapon + 0x34) + 4))(pWeapon + 0x34, g_pClass_8306BC28) != 0
            && *(int*)(pBrain + 0x9AC) != 0)
        {
            if (((*(int*)(pBrain + 0x9B0) - *(int*)(pBrain + 0x9AC)) >> 2) != 0)
            {
                void* pLast = *(void**)(*(char**)(pBrain + 0x9B0) - 4);
                if (pLast != 0)
                {
                    char* pTarget = ((char* (__fastcall*)(void*))VSLOT(pLast, 0x50))(pLast);
                    if (pTarget != 0 && (*(QueryFn*)(*(char**)(pTarget + 0x34) + 4))(pTarget + 0x34, g_pClass_82E523F0) != 0)
                    {
                        char* pHolder = *(char**)(pTarget + 0x141C);
                        if (pHolder != 0 && pHolder != (char*)0x20
                            && (*(QueryFn*)(*(char**)(pHolder + 0x14) + 4))(pHolder + 0x14, g_pClass_830A33AC) != 0
                            && sub_824F4B80(pHolder - 0x20) != 0)
                        {
                            bFlag = false;
                        }
                    }
                }
            }
        }
        char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
        if (bFlag)
        {
            sub_8213E580(pComp + 0x10);
            *(int*)(pComp + 0x9C) = 10;
            *(float*)(pComp + 0x74) = g_f82BAAE94;
            pComp[4] = 1;
            return;
        }
        sub_8213E580(pComp + 0x10);
        pComp[4] = 1;
        *(int*)(pComp + 0x9C) = 9;
    }
}

extern void sub_8213FE38(void* pEvt, int nType, void* pSubject);
extern char Vtbl_8207E468[], Vtbl_8207C2F0[], Vtbl_820C49A0[];

// retail 82199CA8 - PROVISIONAL name: on (2,9,4) posts event type 0x2C carrying brain+0x9D8 value +0x94, sets done flag +0x78
void AI_cMoveAgentSub4_OnStateChange_82199CA8(char* pThis, int* pA, int nB, short nC)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*pA == 2 && nB == 9 && nC == 4)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            int* p = (int*)sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (p)
            {
                char* pSubj = pBrain ? pBrain + 0x20 : 0;
                sub_8213FE38(p, 0x2C, pSubj);
                p[0] = (int)Vtbl_8207E468;
                char* pObj = pSubj ? pSubj - 0x20 : 0;
                p[5] = (int)Vtbl_8207C2F0;
                p[7] = (int)Vtbl_820C49A0;
                int nVal = *(int*)(*(char**)(pObj + 0x9D8) + 0x94);
                *(char*)(p + 0x11) = 1;
                p[0x10] = nVal;
            }
            sub_82140A40(pMgr, p);
        }
        pThis[0x78] = 1;
    }
}

extern char Vtbl_8207E3FC[];

// retail 8218D3C8 - PROVISIONAL name: on (3,5,3) posts event type 0x26 carrying brain+0x9D8 value +0x94, sets done flag +0x78
void AI_cMoveAgentSub5_OnStateChange_8218D3C8(char* pThis, int nA, int nB, int nC)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (nA == 3 && nB == 5 && nC == 3)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
        {
            int* p = (int*)sub_82140960(g_AIEventPool_82BACF90, 0x48);
            if (p)
            {
                char* pSubj = pBrain ? pBrain + 0x20 : 0;
                sub_8213FE38(p, 0x26, pSubj);
                p[0] = (int)Vtbl_8207E3FC;
                char* pObj = pSubj ? pSubj - 0x20 : 0;
                p[5] = (int)Vtbl_8207C2F0;
                p[7] = (int)Vtbl_820C49A0;
                int nVal = *(int*)(*(char**)(pObj + 0x9D8) + 0x94);
                *(char*)(p + 0x11) = 1;
                p[0x10] = nVal;
            }
            sub_82140A40(pMgr, p);
        }
        pThis[0x78] = 1;
    }
}

extern void sub_8218A318(void* pEvt, void* pSubject, int bFlag); // cEquipItemFinishedEvent ctor
extern void cActionManager_EquipItem_822D8D28(char* pThis, char* pItem);

static void Post8218D738_EquipFinished(char* pBrain, int bFlag)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
    {
        void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
        if (pEvt)
            sub_8218A318(pEvt, pBrain ? pBrain + 0x20 : 0, bFlag);
        sub_82140A40(pMgr, pEvt);
    }
}

// retail 8218D738 - PROVISIONAL name (sibling of 8218DB40, no state-change arguments): runs the base update, then, while
// the done flag +0x78 is clear, drives the equip of the target item at +0x88: posts EquipItemFinished(0) at once when
// there is no target or it is not the brain's own (+0xA0 owner), otherwise (re)issues the equip through the +0x18
// component lookup / cActionManager::EquipItem until the equipped weapon (+0x18A0) is the target.
void AI_cMoveAgentSub5_Update_8218D738(char* pThis)
{
    sub_8218DCD8(pThis);
    if (pThis[0x78] != 0)
        return;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pTgt = *(char**)(pThis + 0x88);
    if (pTgt == 0)
    {
        Post8218D738_EquipFinished(pBrain, 0);
        pThis[0x78] = 1;
        return;
    }
    char* pTgtObj = pTgt - 0x20;
    char* pVeh = *(char**)(pBrain + 0x124);
    pVeh = pVeh ? pVeh - 0x20 : 0;
    if (*(char**)(pTgtObj + 0xA0) != pVeh)
    {
        Post8218D738_EquipFinished(pBrain, 0);
        pThis[0x78] = 1;
        return;
    }
    char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
    char* pVeh2 = *(char**)(pBrain + 0x124);
    pVeh2 = pVeh2 ? pVeh2 - 0x20 : 0;
    if ((*(unsigned char*)(pVeh2 + 0x1550) & 0x80) == 0)
    {
        if ((*(unsigned char*)(pBrain + 0xBB) & 1) != 0)
        {
            sub_8213E580(pComp + 0x10);
            *(int*)(pComp + 0x9C) = 0xF;
            pComp[4] = 1;
            return;
        }
        char* pTgtB = *(char**)(pThis + 0x88);
        pTgtB = pTgtB ? pTgtB - 0x20 : 0;
        char* pVeh3 = *(char**)(pBrain + 0x124);
        pVeh3 = pVeh3 ? pVeh3 - 0x20 : 0;
        cActionManager_EquipItem_822D8D28(pVeh3 + 0x1430, pTgtB);
        char* pVeh4 = *(char**)(pBrain + 0x124);
        pVeh4 = pVeh4 ? pVeh4 - 0x20 : 0;
        char* pTgtC = *(char**)(pThis + 0x88);
        pTgtC = pTgtC ? pTgtC - 0x20 : 0;
        if (*(char**)(pVeh4 + 0x18A0) == pTgtC)
        {
            pThis[0x78] = 1;
            Post8218D738_EquipFinished(pBrain, 1);
            return;
        }
        pThis[0x78] = 0;
        Post8218D738_EquipFinished(pBrain, 0);
        return;
    }
    char* pVeh5 = *(char**)(pBrain + 0x124);
    pVeh5 = pVeh5 ? pVeh5 - 0x20 : 0;
    char* pTgtD = *(char**)(pThis + 0x88);
    pTgtD = pTgtD ? pTgtD - 0x20 : 0;
    if (*(char**)(pVeh5 + 0x18A0) != pTgtD)
    {
        if ((*(unsigned char*)(pBrain + 0xBB) & 1) != 0)
        {
            sub_8213E580(pComp + 0x10);
            *(int*)(pComp + 0x9C) = 0xC;
            pComp[4] = 1;
            return;
        }
        char* pTgtE = *(char**)(pThis + 0x88);
        pTgtE = pTgtE ? pTgtE - 0x20 : 0;
        char* pVeh6 = *(char**)(pBrain + 0x124);
        pVeh6 = pVeh6 ? pVeh6 - 0x20 : 0;
        cActionManager_EquipItem_822D8D28(pVeh6 + 0x1430, pTgtE);
        pThis[0x78] = 1;
        char* pVeh7 = *(char**)(pBrain + 0x124);
        pVeh7 = pVeh7 ? pVeh7 - 0x20 : 0;
        char* pTgtF = *(char**)(pThis + 0x88);
        pTgtF = pTgtF ? pTgtF - 0x20 : 0;
        if (*(char**)(pVeh7 + 0x18A0) == pTgtF)
        {
            pThis[0x78] = 1;
            Post8218D738_EquipFinished(pBrain, 1);
            return;
        }
        pThis[0x78] = 0;
        Post8218D738_EquipFinished(pBrain, 0);
        return;
    }
    Post8218D738_EquipFinished(pBrain, 1);
    pThis[0x78] = 1;
}

// retail 8218DB40 - PROVISIONAL name: on (2,8|9|10,3) posts EquipItemFinished once the equipped weapon matches the target at +0x88
void AI_cMoveAgentSub5_OnStateChange_8218DB40(char* pThis, int nA, int nB, int nC)
{
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (pThis[0x78] == 0 && nA == 2 && (nB == 8 || nB == 10 || nB == 9) && nC == 3)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        char* pVeh = *(char**)(pBrain + 0x124);
        pVeh = pVeh ? pVeh - 0x20 : 0;
        char* pTarget = *(char**)(pThis + 0x88);
        pTarget = pTarget ? pTarget - 0x20 : 0;
        if (*(char**)(pVeh + 0x18A0) == pTarget)
        {
            if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
            {
                void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
                if (pEvt)
                    sub_8218A318(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
                sub_82140A40(pMgr, pEvt);
            }
            pThis[0x78] = 1;
            return;
        }
        pThis[0x78] = 0;
    }
}

extern char g_Unknown82DECB5C[]; // retail 82DECB5C (type info)
extern char g_Unknown82DECC70[]; // retail 82DECC70 (type info)

// retail 821904D8: path filter callback.
bool sub_821904D8(void* pA, void* pB)
{
    typedef void* (*tGetType)(void*);
    typedef char (*tBlocks)(void*, void*);
    if ((*(tGetType**)pA)[0x10 / 4](pA) == g_Unknown82DECB5C)
    {
        char* pOwner = *(char**)((char*)pA + 0x128);
        char* pLink = *(char**)(pOwner + 0x124);
        if (*(void**)((pLink ? pLink - 0x20 : 0) + 0x15D4))
        {
            pLink = *(char**)(pOwner + 0x124);
            void* pItem = *(void**)((pLink ? pLink - 0x20 : 0) + 0x15D4);
            if ((*(tBlocks**)pItem)[0xFC / 4](pItem, pB))
                return false;
        }
    }
    if ((*(tGetType**)pB)[0x10 / 4](pB) == g_Unknown82DECC70)
        return true;
    return (*(tGetType**)pB)[0x10 / 4](pB) == g_Unknown82DECB5C;
}

extern char g_Unknown82DECB5C[]; // retail 82DECB5C (agent type descriptor)

// retail 821905C8 - PROVISIONAL name: path filter callback; rejects what the reload agent's weapon rejects.
bool sub_821905C8(void* pAgent, void* pArg)
{
    char* p = (char*)pAgent;
    typedef void* (*tGet)(void*);
    if (g_Unknown82DECB5C == (*(tGet**)p)[0x10 / 4](p))
    {
        char* q = *(char**)(*(char**)(p + 0x128) + 0x124);
        char* pChar = q ? q - 0x20 : 0;
        void* pInv = *(void**)(pChar + 0x1420);
        void* pItem = (*(tGet**)pInv)[0x20 / 4](pInv);
        typedef bool (*tTest)(void*, void*);
        if (pItem != 0 && (*(tTest**)pItem)[0xFC / 4](pItem, pArg))
            return false;
    }
    return sub_821904D8(pAgent, pArg);
}

extern bool sub_821A0AC0(void* pBuf, const void* pPos, float fTolerance);
extern void sub_82191230(char* pThis);
extern float g_f82070428;

// retail 82190FB0 - PROVISIONAL name: when the target position (+0x70) is non-zero and the brain's position is not within tolerance of it, clears +0x9A and re-issues the move if +0xA8 is set.
void AI_cMoveAgent_CheckPositionReached_82190FB0(char* pThis)
{
    const float* pPos = reinterpret_cast<const float*>(pThis + 0x70);
    if (pPos[0] == g_vZero8306F480.X() && pPos[1] == g_vZero8306F480.Y() && pPos[2] == g_vZero8306F480.Z())
        return;
    void* pBrain = *reinterpret_cast<void**>(*reinterpret_cast<char**>(pThis + 0x58) + 0xC0);
    float buf[4];
    ((void(*)(void*, void*))(*reinterpret_cast<void***>(pBrain))[0xB8 / 4])(buf, pBrain);
    if (!sub_821A0AC0(buf, pPos, g_f82070428))
    {
        unsigned char bFlag = *reinterpret_cast<unsigned char*>(pThis + 0xA8);
        *reinterpret_cast<unsigned char*>(pThis + 0x9A) = 0;
        if (bFlag)
            sub_82191230(pThis);
    }
}

// retail 821899A8 (no .pdata): RetName virtual of cMoveAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cMoveAgent_RetName_821899A8(void* pThis)
{
    return "MoveAgent";
}

extern float g_f8206F394; // retail 8206F394
extern bool sub_821A0A18(const void* pA, const void* pB, float fTolerance); // retail 821A0A18 (row compare with tolerance, unmodelled)
extern void sub_8219FD40(void* pObj, float* pPos); // retail 8219FD40

// retail 82190F00 - PROVISIONAL name (vtable 8207DB70 slot 16): set the move target position (+0x70) unless it is already within tolerance
// of pPos (and bForce is clear); resets the path state at +0xAC (from the old target when bKeep is set), clears the flags and re-arms the timer at +0x90.
void cMoveAgent_Slot16_82190F00(char* pThis, Fun_Runtime::Vec3* pPos, unsigned char bForce, unsigned char bKeep)
{
    if (bForce == 0 && sub_821A0A18(pThis + 0x70, pPos, g_f8206F394) != 0)
        return;
    if (bKeep != 0)
    {
        float aOld[3];
        aOld[0] = *(float*)(pThis + 0x70);
        aOld[1] = *(float*)(pThis + 0x74);
        aOld[2] = *(float*)(pThis + 0x78);
        sub_8219FD40(pThis + 0xAC, aOld);
    }
    else
    {
        sub_82599610(pThis + 0xAC);
    }
    *(Fun_Runtime::Vec3*)(pThis + 0x70) = *pPos;
    *(char*)(*(char**)(pThis + 0x68) + 0x1CC) = 0;
    pThis[0x9A] = 0;
    *(int*)(pThis + 0xC8) = 0;
    *(float*)(pThis + 0x90) = g_f82BAB360;
}

extern char g_AIComponentKey_82D1D914[];
extern unsigned char sub_82186568(float fEpsilon, float* pA, float* pB);
extern void sub_82A117B0(float* pOut, float* pIn);
extern float sub_82189908(float fA, float fB);
extern "C" double fabs(double);

// retail 82192018: vtable 8207DBC8 slot 7 (PROVISIONAL name): measures how far the character still has to turn towards the last
// tracked object and, once the angle stops shrinking, passes the target heading to the AI component.
void AI_cMoveAgentSub_Slot7_82192018(char* pThis)
{
    sub_82190908(pThis);
    *(float*)(pThis + 0xD4) = g_f82BAB360;
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pList = pBrain + 0x994;
    void** ppBegin = *(void***)(pList + 0x18);
    if (!ppBegin)
        return;
    void** ppEnd = *(void***)(pList + 0x1C);
    if (!(ppEnd - ppBegin))
        return;
    void* pObj = ppEnd[-1];
    if (!pObj)
        return;
    typedef void (*tGetPos)(float*, void*);
    __declspec(align(16)) float afSelf[4];
    __declspec(align(16)) float afOther[4];
    void* pSelf = pBrain + 0x20;
    (*(tGetPos**)pSelf)[0xC / 4](afSelf, pSelf);
    (*(tGetPos**)pObj)[0x40 / 4](afOther, pObj);
    if (sub_82186568(0.0001f, afSelf, afOther))
        return;
    float afDelta[3];
    afDelta[0] = afOther[0] - afSelf[0];
    afDelta[1] = afOther[1] - afSelf[1];
    afDelta[2] = afOther[2] - afSelf[2];
    float afAngles[4];
    sub_82A117B0(afAngles, afDelta);
    float fHeading = reinterpret_cast<cCharacterInterface*>(pBrain)->RetHeading();
    float fTurn = (float)fabs(sub_82189908(afAngles[1], fHeading));
    *(float*)(pThis + 0xD4) = fTurn;
    if (!(fTurn < *(float*)(pThis + 0xD0) - 0.0001f) && *(unsigned char*)(pThis + 0xD8))
    {
        char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82D1D914);
        *(float*)(pComp + 0xC) = afAngles[1];
        pComp[4] = 1;
    }
}

extern void sub_82A13D68();   // retail 82A13D68
extern float sub_8254C568();  // retail 8254C568 (frame time)
extern void cCharacter_GetConcatMatrix_822A34E0(char* pCharacter, float* pOut);
extern float g_Unknown82D30FF4; // retail 82D30FF4
extern float g_Unknown82D1FF20; // retail 82D1FF20

// retail 82160348 - PROVISIONAL name: tracks the followed character's position, facing and speed.
int cMoveAgent_UpdateFollow_82160348(char* pThis)
{
    float fStep = g_Unknown82D30FF4;
    sub_82A13D68();
    char* pOwner = *(char**)(pThis + 0x128);
    g_Unknown82D1FF20 += fStep;
    char* pHandle = *(char**)(pOwner + 0x124);
    char* pCharacter = pHandle != 0 ? pHandle - 0x20 : 0;
    *(int*)(pThis + 0x124) = *(unsigned char*)(pCharacter + 0x234B);

    float aPos[4];
    void* pBase = pCharacter + 0x20;
    typedef void (*tGetPosition)(float*, void*);
    (*(tGetPosition**)pBase)[0xC / 4](aPos, pBase);
    typedef float (*tGetSpeed)(char*);
    float fSpeed = (*(tGetSpeed**)pCharacter)[0x2A0 / 4](pCharacter);
    *(float*)(pThis + 0x3C) = 0.0f;
    *(float*)(pThis + 0x44) = 0.0f;
    *(float*)(pThis + 0x40) = fSpeed * 57.2957763671875f;
    typedef char* (*tGetBody)(char*);
    char* pVec = (*(tGetBody**)pCharacter)[0xA0 / 4](pCharacter);
    __declspec(align(16)) float aVel[4];
    memcpy(aVel, pVec + 0x20, 16);
    *(float*)(pThis + 0x48) = aVel[0];
    *(float*)(pThis + 0x4C) = aVel[1];
    *(float*)(pThis + 0x50) = aVel[2];

    if (*(int*)(pThis + 0x124) != 5 && (*(unsigned char*)(pOwner + 0xBB) & 1) != 0)
    {
        __declspec(align(16)) float m[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0 };
        cCharacter_GetConcatMatrix_822A34E0(pCharacter, m);
        *(XMVECTOR*)(pThis + 0x100) = XMVectorSet(-m[8], -m[9], -m[10], 0.0f);
        *(XMVECTOR*)(pThis + 0x110) = *(XMVECTOR*)&m[12];
    }
    else
    {
        float* pDir = (float*)(pThis + 0x48);
        float* pOld = (float*)(pThis + 0x30);
        *(XMVECTOR*)(pThis + 0x100) = XMVectorSet(pDir[0], pDir[1], pDir[2], 0.0f);
        *(XMVECTOR*)(pThis + 0x110) = XMVectorSet(pOld[0], pOld[1], pOld[2], 0.0f);
    }

    aPos[1] += 0.8999999761581421f;
    *(float*)(pThis + 0xD4) = *(float*)(pThis + 0x30);
    *(float*)(pThis + 0xD8) = *(float*)(pThis + 0x34);
    *(float*)(pThis + 0xDC) = *(float*)(pThis + 0x38);
    *(float*)(pThis + 0x30) = aPos[0];
    *(float*)(pThis + 0x34) = aPos[1];
    *(float*)(pThis + 0x38) = aPos[2];
    float dz = aPos[2] - *(float*)(pThis + 0xDC);
    float dx = *(float*)(pThis + 0x30) - *(float*)(pThis + 0xD4);
    float fDist = sqrtf(dz * dz + dx * dx);
    *(float*)(pThis + 0x54) = fDist / sub_8254C568();
    sub_821605A0(pThis);
    return 1;
}
