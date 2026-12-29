// PROVISIONAL file/class: cReloadAgent (evidence: posts cReloadFinishedEvent, retail ctor 8218A278; class name unconfirmed).

#include "fundamental/Vector.h"
using namespace Fun_Runtime;
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

extern void* sub_82140960(void* pPool, int nSize);      // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);     // cAIEventManager::Post
extern void sub_8218A278(void* pEvent, void* pSubject, int bFlag); // cReloadFinishedEvent ctor
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

// retail 8218A9B0 - PROVISIONAL name: on state change (2,0xC,3) post a cReloadFinishedEvent and set done flag +0x110.
void AI_cReloadAgent_OnStateChange_8218A9B0(char* pThis, int nA, int nB, int nC)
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
        pThis[0x110] = 1;
    }
}

extern void sub_821910A8(char* pThis);
extern bool sub_821905C8(void* pAgent, void* pArg);
extern void sub_82190908(char* pThis);
extern void sub_82189AD8(void* pEvent, void* pSubject, int nArg); // cReachedDestinationEvent ctor
typedef Vec3 (*VFuncRetVec3)(void* pThis);

// retail 8218A108 - PROVISIONAL name: per-update: while active (+0xD0), refresh the anchor position (+0xF0) from the object at +0xE0 and,
// once the brain has moved further than the radius (+0x100) from it, post cReachedDestinationEvent and deactivate.
void AI_cReloadAgent_Update_8218A108(char* pThis)
{
    sub_821910A8(pThis);
    if (pThis[0xD0] != 0)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        void* pAnchor = *(void**)(pThis + 0xE0);
        if (pAnchor != 0)
            *(Vec3*)(pThis + 0xF0) = ((VFuncRetVec3)VSLOT(pAnchor, 0xC))(pAnchor);
        Vec3 vPos = ((VFuncRetVec3)VSLOT(pBrain, 0xB8))(pBrain);
        Vec3 vDelta = vPos - *(Vec3*)(pThis + 0xF0);
        __vector4 vDot = XMVector3Dot(vDelta.m_Vector, vDelta.m_Vector);
        float fRadius = *(float*)(pThis + 0x100);
        if (fRadius * fRadius < vDot.x)
        {
            char* pMgr = g_pAIEventMgr_82DE23A4;
            if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
            {
                void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
                if (pEvt)
                    sub_82189AD8(pEvt, pBrain + 0x20, 0);
                sub_82140A40(pMgr, pEvt);
            }
            pThis[0xD0] = 0;
        }
    }
    sub_82190908(pThis);
}

extern char* sub_821903C0(char* pThis);              // retail 821903C0 (cMoveAgent state-hash accumulate; returns pThis)

// retail 8218A798 - PROVISIONAL name: state-hash accumulate (base accumulate, adds done flag +0x110 into the double at +0x38, count +0x4A += 1).
char* AI_cReloadAgent_Hash_8218A798(char* pThis)
{
    char* p = sub_821903C0(pThis);
    *(unsigned short*)(p + 0x4A) += 1;
    *(double*)(p + 0x38) = (double)(unsigned char)p[0x110] + *(double*)(p + 0x38);
    return p;
}

extern char* sub_82A11B20(void* pOwner, void* pTypeKey); // find/create component by type key
extern void sub_8213E580(void* p);
extern bool sub_822B7408(char* p);
extern char g_AIComponentKey_82DED2DC[];
extern void* g_pClass_8306BC78;

// retail 8218A818 - PROVISIONAL name: per-update after the base update: if the weapon object at vehicle+0x18A0 can no longer be used
// (class check, vslot 0x4F4, 822B7408) finish with a cReloadFinishedEvent; otherwise publish code 0xB while the vehicle flags allow it.
void AI_cReloadAgent_UpdateReload_8218A818(char* pThis)
{
    AI_cReloadAgent_Update_8218A108(pThis);
    if (pThis[0x110] != 0)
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
        pThis[0x110] = 1;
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

// retail 821910A8 - PROVISIONAL name: move toward the last object of the brain's target list, then install the path filter.
void sub_821910A8(char* pThis)
{
    char* pList = *(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x994;
    void** pBegin = *(void***)(pList + 0x18);
    if (pBegin != 0 && *(void***)(pList + 0x1C) - pBegin != 0 && (*(void***)(pList + 0x1C))[-1] != 0)
    {
        void* pTarget = *(void***)(pList + 0x18) != 0 && *(void***)(pList + 0x1C) - *(void***)(pList + 0x18) != 0
                            ? (*(void***)(pList + 0x1C))[-1] : 0;
        typedef Vec3 (*tGetPos)(void*);
        Vec3 vPos = ((tGetPos)VSLOT(pTarget, 0x44))(pTarget);
        char* pFirst = *(char**)(pThis + 0xB0);
        if (pFirst == 0 || (*(char**)(pThis + 0xB4) - pFirst) >> 4 == 0)
        {
            typedef void (*tMoveTo)(void*, Vec3*, int, int);
            ((tMoveTo)VSLOT(pThis, 0x40))(pThis, &vPos, 0, 0);
        }
        else
        {
            float* pOut = *(float**)(pThis + 0xB0);
            pOut[0] = ((float*)&vPos)[0];
            pOut[1] = ((float*)&vPos)[1];
            pOut[2] = ((float*)&vPos)[2];
        }
    }
    void* pPath = *(void**)(*(char**)(pThis + 0x68) + 0x1AC);
    typedef void (*tSetFilter)(void*, bool (*)(void*, void*));
    ((tSetFilter)VSLOT(pPath, 0x18))(pPath, sub_821905C8);
}

// retail 8219A2B0 (no .pdata): RetName virtual of cReloadAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cReloadAgent_RetName_8219A2B0(void* pThis)
{
    return "ReloadAgent";
}

// retail 8219A2C0 (no .pdata) - PROVISIONAL name: state-checksum virtual shared (folded) with cProtectAgent. Bumps the counter at +0x4A by 5 and
// accumulates the state into the double at +0x38.
void cReloadAgent_Checksum_8219A2C0(char* pThis)
{
    unsigned char b78 = (unsigned char)pThis[0x78];
    unsigned char b70 = (unsigned char)pThis[0x70];
    *(unsigned short*)(pThis + 0x4A) = *(unsigned short*)(pThis + 0x4A) + 5;
    *(double*)(pThis + 0x38) = (double)b78 + (double)b70 + *(float*)(pThis + 0x7C) + *(float*)(pThis + 0x6C) + *(float*)(pThis + 0x68)
                               + *(double*)(pThis + 0x38);
}

extern unsigned char* g_pUnknown82DE2368; // retail 82DE2368
extern float g_f820EDE04;                 // retail 820EDE04 (scale for the 15-bit random value)

// retail 8219A318 (no .pdata) - PROVISIONAL name: clears +0x78 and picks a random float for +0x7C from the global LCG at 82DE2368+0x23C
// (seed = seed * 0x41C64E6D + 0x3039; uses bits 16..30), also zeroing the word at +0x240.
void cReloadAgent_PickRandom_8219A318(char* pThis)
{
    pThis[0x78] = 0;
    unsigned char* pG = g_pUnknown82DE2368;
    unsigned int nSeed = *(unsigned int*)(pG + 0x23C);
    *(unsigned int*)(pG + 0x240) = 0;
    nSeed = nSeed * 0x41C64E6D + 0x3039;
    *(unsigned int*)(pG + 0x23C) = nSeed;
    *(float*)(pThis + 0x7C) = (float)((nSeed >> 16) & 0x7FFF) * g_f820EDE04;
}

extern void sub_8218DCD8(char* pThis);      // retail 8218DCD8, declared only
extern float sub_8254C568();                 // retail 8254C568 (frame delta time), declared only
extern float g_afReload_82BAB350[];          // retail 82BAB350 (tuning values)

// retail 8219A370 - PROVISIONAL name: per-update: counts down +0x7C, then either publishes code 0xB or posts
// cReloadFinishedEvent and sets done flag +0x78 when the weapon can no longer be used.
void cReloadAgent_Update_8219A370(char* pThis)
{
    sub_8218DCD8(pThis);
    if (pThis[0x78] != 0)
        return;
    float fTime = *(float*)(pThis + 0x7C);
    if (fTime > g_afReload_82BAB350[0x10 / 4])
    {
        *(float*)(pThis + 0x7C) = fTime - sub_8254C568();
        return;
    }
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pVeh = *(char**)(pBrain + 0x124);
    pVeh = pVeh ? pVeh - 0x20 : 0;
    char* pWeapon = *(char**)(pVeh + 0x18A0);
    if (pWeapon != 0 &&
        ((char(*)(void*, void*))VSLOT(pWeapon + 0x34, 4))(pWeapon + 0x34, g_pClass_8306BC78) != 0 &&
        ((char(*)(void*))VSLOT(pWeapon, 0x4F4))(pWeapon) != 0 &&
        sub_822B7408(pBrain) != 0)
    {
        char* pVeh1 = *(char**)(pBrain + 0x124);
        pVeh1 = pVeh1 ? pVeh1 - 0x20 : 0;
        char* pVeh2 = *(char**)(pBrain + 0x124);
        pVeh2 = pVeh2 ? pVeh2 - 0x20 : 0;
        if ((((unsigned char)pVeh2[0x18C4] >> 5 & 1 ^ 1) & ((unsigned char)pVeh1[0x1550] >> 4 & 1 ^ 1)) != 0)
        {
            char* pComp = sub_82A11B20(*(void**)(*(char**)(pThis + 0x58) + 0x18), g_AIComponentKey_82DED2DC);
            sub_8213E580(pComp + 0x10);
            *(int*)(pComp + 0x9C) = 0xB;
            pComp[4] = 1;
        }
        return;
    }
    char* pMgr = g_pAIEventMgr_82DE23A4;
    if (*(unsigned*)(pMgr + 0xA8) < 0x5DC)
    {
        void* pEvt = sub_82140960(g_AIEventPool_82BACF90, 0x48);
        if (pEvt)
            sub_8218A278(pEvt, pBrain ? pBrain + 0x20 : 0, 1);
        sub_82140A40(pMgr, pEvt);
    }
    pThis[0x78] = 1;
}

