// z:\rtw\depts\prog\libraries\shared\ai\agents\cPedestrianWanderAgent.cpp (part)
#include <vector>
extern char* g_pUnknown82DE2368;     // retail 82DE2368 (cAiManager instance)
extern float g_f82BAB364;            // retail 82BAB364
extern void sub_82190688(void* pThis); // retail 82190688 (cMoveAgent common init)
extern void sub_8215FD00(int nObj, int nArg); // retail 8215FD00
extern void sub_82197528(int pThis); // retail 82197528
extern void sub_82198598(void* pThis, int nState); // retail 82198598, declared only

// retail 821991D0 - PROVISIONAL name: reset the wander path (+0xD0 vector, +0x130 block) and state
void sub_821991D0(int pThis)
{
    char* p = (char*)pThis;
    *(int*)(p + 0xD8) = *(int*)(p + 0xD4);
    char* q = *(char**)(p + 0x130);
    *(float*)(q + 0x24) = 0.0f;
    *(int*)(q + 8) = 0;
    *(int*)(p + 0x120) = 0;
    *(int*)(p + 0x124) = 0;
    sub_82198598(p, 0);
    p[0x9A] = 1;
}

namespace Fun_Runtime { class cClass; }
extern Fun_Runtime::cClass* g_pClass_cAiPlayer;              // retail 82DEC6BC (cAiPlayer class descriptor)
typedef char (*VFuncIsKindOf)(void* pThis, void* pClass);

// retail 82196F40 - PROVISIONAL name: pedestrian wander agent state reset.
void AI_cPedestrianWanderAgent_Reset_82196F40(char* pThis)
{
    *(int*)(pThis + 0x130) = *(int*)(pThis + 0x68) + 0x70;
    char* pMgr = g_pUnknown82DE2368;
    if (*(int*)(pMgr + 0x158) != 0)
    {
        int* pSrc = *(int**)(*(int*)(pMgr + 0x158) + 0x50);
        *(int**)(pThis + 0xE0) = pSrc;
        if (pSrc != 0)
            *(int*)(pThis + 0xE4) = *pSrc;
    }
    *(int*)(pThis + 0xE8) = *(int*)(pMgr + 0x160);
    *(int*)(pThis + 0x128) = -1;
    sub_82197528((int)pThis);
    sub_821991D0((int)pThis);
    *(int*)(pThis + 0x160) = 0;
    *(char*)(pThis + 0x155) = 1;
    *(char*)(pThis + 0x156) = 1;
    *(char*)(pThis + 0x157) = 1;
    *(char*)(pThis + 0x158) = 1;
    *(char*)(pThis + 0x159) = 1;
    *(char*)(pThis + 0x154) = 0;
    *(int*)(pThis + 0x150) = 0;
    *(char*)(pThis + 0x15A) = 1;
    *(char*)(pThis + 0x164) = 1;
    *(char*)(pThis + 0x15B) = 1;
    *(char*)(pThis + 0x15C) = 1;
}

// retail 82197000 - PROVISIONAL name: pedestrian wander agent restart (rolls a random value into +0x12C from the manager's LCG at +0x23C).
void AI_cPedestrianWanderAgent_Restart_82197000(char* pThis)
{
    *(char*)(pThis + 0x15C) = 1;
    sub_82190688(pThis);
    sub_8215FD00(*(int*)(pThis + 0x58), *(int*)(pThis + 0xE4));
    sub_821991D0((int)pThis);
    char* pMgr = g_pUnknown82DE2368;
    *(int*)(pMgr + 0x240) = 0;
    unsigned nSeed = (unsigned)*(int*)(pMgr + 0x23C) * 0x41C64E6Du + 0x3039;
    *(unsigned*)(pMgr + 0x23C) = nSeed;
    *(float*)(pThis + 300) = (float)((double)((nSeed >> 16) & 0x7FFF) * 6.103701889514923e-05 - (double)g_f82BAB364);
    sub_82197528((int)pThis);
}

extern void sub_82197DC0(void* pThis);  // retail 82197DC0
extern void sub_821975A8(void* pThis);  // retail 821975A8
extern void sub_82190908(void* pThis);  // retail 82190908
typedef void (*VFuncVoid)(void* pThis);
#define VSLOT(obj, off) (*(void***)(obj))[(off) / 4]

// retail 821973B8 - PROVISIONAL name: pedestrian wander agent per-update step (slot 0x5C is invoked when the current node is finished).
void AI_cPedestrianWanderAgent_Update_821973B8(char* pThis)
{
    int* p = (int*)pThis;
    if (*(char*)(pThis + 0x9A) == 0)
    {
        if (p[0x4A] != *(int*)(p[0x1A] + 0x138))
        {
            p[0x4A] = *(int*)(p[0x1A] + 0x138);
            sub_82197DC0(pThis);
        }
        if (*(char*)(pThis + 0x159) == 0 || *(char*)(p + 0x55) == 0)
            goto Done;
        unsigned nCount = *(unsigned*)(p[0x4C] + 8);
        unsigned nIdx = *(unsigned*)(p[0x1A] + 0x138);
        if (nCount <= nIdx || nIdx < 2 || nIdx != nCount - 1)
            goto Done;
        unsigned nNode = *(unsigned*)(*(int*)(p[0x4C] + 0xC) + nIdx * 4);
        if (nNode < *(unsigned*)(p[0x28] + 0xC))
        {
            int* pNode = (int*)(nNode * 0x14 + *(int*)(p[0x28] + 0x18));
            if (*pNode != -1 && pNode != 0)
            {
                int nEnt = *(int*)(*(int*)(*(int*)(*(int*)(g_pUnknown82DE2368 + 0x158) + 0x50) + 0xC) + *pNode * 4);
                if (nEnt != 0 && (*(unsigned*)(nEnt + 4) & 7) == 2)
                    p[0x48] = (int)pNode;
            }
        }
    }
    else if (*(char*)(p + 0x57) == 0)
        goto Done;
    p[0x54] = 0;
    ((VFuncVoid)VSLOT(pThis, 0x5C))(pThis);
Done:
    sub_821975A8(pThis);
    if (*(char*)(p + 0x55) != 0)
        *(char*)(p[0x1A] + 0x1B1) = 0;
    sub_82190908(pThis);
}


extern unsigned sub_82186A98(char* pNode);                 // retail 82186A98, declared only
extern int* sub_82186C88(char* pNode, unsigned nIndex);    // retail 82186C88 (link: {index, node})

// retail 82198268 - PROVISIONAL name: picks a random link of pNode (up to 10 candidates), skipping already visited, flagged and type-2 ones
int* AI_cPedestrianWanderAgent_PickLink_82198268(char* pThis, char* pNode, bool bFlaggedOnly, bool bAllowType2, bool bIgnoreVisited)
{
    unsigned n = 0;
    unsigned nCount = sub_82186A98(pNode);
    if (nCount != 0)
    {
        int* apLinks[10];
        unsigned i = 0;
        do
        {
            if (n >= 10)
                break;
            int* pLink = sub_82186C88(pNode, i);
            bool bSkip = false;
            if (!bIgnoreVisited)
            {
                char* pObj = (char*)pLink[1];
                int nId = *(int*)(*(char**)(pObj + 0x18) + (*(int**)(pObj + 0x3C))[pLink[0]] * 20);
                int* pIt = *(int**)(pThis + 0xD4);
                int* pEnd = *(int**)(pThis + 0xD8);
                while (pIt != pEnd && *pIt != nId)
                    pIt++;
                bSkip = pIt != pEnd;
            }
            if (!bSkip)
            {
                char* pTable = *(char**)(pThis + 0xE0);
                int* pBegin = *(int**)(pTable + 0x1C);
                char* pInfo = (pBegin && (unsigned)pLink[0] < (unsigned)(*(int**)(pTable + 0x20) - pBegin)) ? (char*)pBegin[pLink[0]] : 0;
                unsigned nFlags = *(unsigned*)(pInfo + 4);   // ORIGINAL BUG: pInfo is dereferenced when the index is out of range
                if (((nFlags & 0x10) || !bFlaggedOnly) && (bAllowType2 || (nFlags & 0xF) != 2))
                    apLinks[n++] = pLink;
            }
            i++;
        } while (i < nCount);
        if (n != 0)
        {
            char* pMgr = g_pUnknown82DE2368;
            unsigned nSeed = *(unsigned*)(pMgr + 0x23C);
            *(int*)(pMgr + 0x240) = 0;
            nSeed = nSeed * 0x41C64E6D + 0x3039;
            *(unsigned*)(pMgr + 0x23C) = nSeed;
            return apLinks[((nSeed >> 16) & 0x7FFF) % n];
        }
    }
    return 0;
}

// retail 821992F8 - PROVISIONAL name: returns the brain's +0xB9C flag when +0x158 is set, brain+0xA89 is clear and the brain is a cAiPlayer; else 0.
char AI_cPedestrianWanderAgent_GetPlayerFlag_821992F8(char* pThis)
{
    if (pThis[0x158] != 0)
    {
        char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        void* pSub = pBrain + 0x34;
        if (pBrain[0xA89] == 0 && ((VFuncIsKindOf)VSLOT(pSub, 4))(pSub, g_pClass_cAiPlayer) != 0)
        {
            return pBrain[0xB9C];
        }
    }
    return 0;
}

// retail 82197528 - PROVISIONAL name: pedestrian wander agent setup (sets both +0xB94/+0xB98 speeds to 5.0 on cAiPlayer-class brains, caches sub_821992F8 result in +0x164).
void AI_cPedestrianWanderAgent_Setup_82197528(char* pThis)
{
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    void* pSub = pBrain + 0x34;
    if (((VFuncIsKindOf)VSLOT(pSub, 4))(pSub, g_pClass_cAiPlayer) != 0)
    {
        *(float*)(pBrain + 0xB98) = 5.0f;
        *(float*)(pBrain + 0xB94) = 5.0f;
    }
    pThis[0x164] = AI_cPedestrianWanderAgent_GetPlayerFlag_821992F8(pThis);
}

// retail 82199268 - PROVISIONAL name: returns +0x155; for cAiPlayer brains it additionally requires brain+0xC05.
char AI_cPedestrianWanderAgent_GetFlag155_82199268(char* pThis)
{
    char* pBrain = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    void* pSub = pBrain + 0x34;
    if (((VFuncIsKindOf)VSLOT(pSub, 4))(pSub, g_pClass_cAiPlayer) == 0)
    {
        return pThis[0x155];
    }
    if (pThis[0x155] == 0 || pBrain[0xC05] == 0)
    {
        return 0;
    }
    return 1;
}

#include "fundamental/Vector.h"
typedef void (*VFuncSetDest)(void* pThis, float* pDest, int bForced, int bRemember);

// retail 82198750 - PROVISIONAL name: stores the target node at +0x120 and sets the move destination to node position (+4/+8/+0xC) + the offset at +0x140 via slot 0x40.
void AI_cPedestrianWanderAgent_SetTargetNode_82198750(char* pThis, char* pNode)
{
    *(char**)(pThis + 0x120) = pNode;
    Fun_Runtime::Vec3 vDest = Fun_Runtime::Vec3(*(float*)(pNode + 4), *(float*)(pNode + 8), *(float*)(pNode + 0xC)) + *(Fun_Runtime::Vec3*)(pThis + 0x140);
    ((VFuncSetDest)VSLOT(pThis, 0x40))(pThis, (float*)&vDest, 1, 0);
}

// retail 82197908 - PROVISIONAL name: vtable 8207DED8 slot17. Rebuilds the short wander path from the +0x130 block, then retargets.
void AI_cPedestrianWanderAgent_Repath_82197908(char* pThis, bool bForce)
{
    if (!bForce && *(unsigned int*)(pThis + 0x150) < 2 && *(char**)(pThis + 0x120) != 0)
    {
        if (++*(unsigned int*)(pThis + 0x150) != 1)
        {
            AI_cPedestrianWanderAgent_SetTargetNode_82198750(pThis, *(char**)(pThis + 0x120));
            sub_82198598(pThis, 0);
            return;
        }
        std::vector<int>& path = *(std::vector<int>*)(pThis + 0xD0);
        path.clear();
        char* pBlock = *(char**)(pThis + 0x130);
        if (*(unsigned int*)(pBlock + 8) == 0 || *(unsigned int*)(pBlock + 0x1C) == 0)
            return;
        unsigned int nIndex = *(unsigned int*)(*(char**)(pThis + 0x68) + 0x138);
        if (nIndex > *(unsigned int*)(pBlock + 8) || nIndex > *(unsigned int*)(pBlock + 0x1C))
            return;
        int nNode = (*(int**)(pBlock + 0xC))[nIndex];
        if (nNode == -1)
            return;
        path.push_back(nNode);

        unsigned int nNext = *(unsigned int*)(*(char**)(pThis + 0x68) + 0x138) + 1;
        pBlock = *(char**)(pThis + 0x130);
        if (nNext <= *(unsigned int*)(pBlock + 8) && nNext <= *(unsigned int*)(pBlock + 0x1C))
        {
            nNode = (*(int**)(pBlock + 0xC))[*(unsigned int*)(*(char**)(pThis + 0x68) + 0x138) + 1];
            if (nNode != -1)
                path.push_back(nNode);
        }

        char* pTarget = 0;
        pBlock = *(char**)(pThis + 0x130);
        if (*(unsigned int*)(pBlock + 8) > 1 && *(unsigned int*)(pBlock + 0x1C) > 1)
        {
            nIndex = *(unsigned int*)(*(char**)(pThis + 0x68) + 0x138);
            if (nIndex - 1 <= *(unsigned int*)(pBlock + 8) && nIndex - 1 <= *(unsigned int*)(pBlock + 0x1C))
            {
                nNode = (*(int**)(pBlock + 0xC))[nIndex - 1];
                if (nNode != -1)
                {
                    char* pGraph = *(char**)(pThis + 0xA0);
                    if ((unsigned int)nNode < *(unsigned int*)(pGraph + 0xC))
                    {
                        char* pEntry = *(char**)(pGraph + 0x18) + nNode * 20;
                        if (*(int*)pEntry != -1)
                            pTarget = pEntry;
                    }
                }
            }
        }
        *(char**)(pThis + 0x120) = pTarget;
        char bKeep = pThis[0x15A];
        pThis[0x15A] = 0;
        ((void (*)(char*))VSLOT(pThis, 0x5C))(pThis);
        pThis[0x15A] = bKeep;
        return;
    }
    *(int*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0xAA0) = *(int*)(*(char**)(pThis + 0x68) + 0x134);
    pThis[0x15C] = bForce;
    pThis[0x9A] = 1;
    ((void (*)(char*))VSLOT(pThis, 0x48))(pThis);
}


extern char* sub_82197BD0(char* pThis);              // retail 82197BD0 (picks the first node)
extern char* sub_82198C20(char* pThis);                                  // retail 82198C20
extern char* sub_82197F10(char* pThis, char* pNode, int bFlag, int nArg); // retail 82197F10
extern void sub_82198598(char* pThis, int bFound);                       // retail 82198598

extern float g_aVec_8306F480[4];
typedef void (*VFuncGetPos)(void* pThis, void* pOut);
typedef char (*VFuncTestPos)(void* pThis, void* pPos, void* pNodePos);

// retail 82197BD0 - PROVISIONAL name: picks the first wander node; resets the offset at +0x140 to the default vector.
char* sub_82197BD0(char* pThis)
{
    int bFound = 0;
    char* pResult = 0;
    if (*(int*)(*(char**)(pThis + 0x68) + 0x68) != *(int*)(pThis + 0xA0))
    {
        sub_8215FD00(*(int*)(pThis + 0x58), *(int*)(pThis + 0xA0));
    }
    char* pNode = sub_82198C20(pThis);
    float* pOff = (float*)((unsigned)(pThis + 0x140) & 0xFFFFFFF0);
    pOff[0] = g_aVec_8306F480[0];
    pOff[1] = g_aVec_8306F480[1];
    pOff[2] = g_aVec_8306F480[2];
    pOff[3] = g_aVec_8306F480[3];
    if (pNode)
    {
        float vPos[8];
        void* pMover = *(void**)(*(char**)(pThis + 0x58) + 0xC0);
        ((VFuncGetPos)VSLOT(pMover, 0xB8))(pMover, vPos + 4);
        void* pBrain = *(void**)(pThis + 0x68);
        if (((VFuncTestPos)VSLOT(pBrain, 0xA0))(pBrain, vPos, pNode + 4) != 0)
        {
            pResult = sub_82197F10(pThis, pNode, 1, AI_cPedestrianWanderAgent_GetFlag155_82199268(pThis));
            bFound = pResult != 0;
        }
    }
    sub_82198598(pThis, bFound);
    return pResult;
}

// retail 82197CD0: picks the next node.
char* sub_82197CD0(char* pThis)
{
    char* pNode;
    if (*(int*)(*(char**)(pThis + 0x68) + 0x68) != *(int*)(pThis + 0xA0))
    {
        sub_8215FD00(*(int*)(pThis + 0x58), *(int*)(pThis + 0xA0));
        pNode = sub_82198C20(pThis);
    }
    else
        pNode = *(char**)(pThis + 0x120);
    if (!pNode)
        return 0;
    int bFlag = 1;
    unsigned int* pIndex = *(unsigned int**)(pThis + 0x124);
    if (pIndex)
    {
        char* pList = *(char**)(pThis + 0xE0);
        int* pBegin = *(int**)(pList + 0x1C);
        char* pElem = (pBegin && *pIndex < (unsigned int)(*(int**)(pList + 0x20) - pBegin)) ? (char*)pBegin[*pIndex] : 0;
        bFlag = (*(int*)(pElem + 4) & 0x10) != 0;
    }
    char* pResult = sub_82197F10(pThis, pNode, bFlag, AI_cPedestrianWanderAgent_GetFlag155_82199268(pThis));
    sub_82198598(pThis, pResult != 0);
    return pResult;
}

// retail 82197B48 - PROVISIONAL name: advances to the next wander node; with none left, clears the current node (+0x120) and calls slot 0x44(0).
void AI_cPedestrianWanderAgent_AdvanceNode_82197B48(char* pThis)
{
    char* pNode;
    if (*(char**)(pThis + 0x120) == 0)
    {
        pNode = sub_82197BD0(pThis);
    }
    else
    {
        pNode = sub_82197CD0(pThis);
    }
    if (pNode != 0)
    {
        AI_cPedestrianWanderAgent_SetTargetNode_82198750(pThis, pNode);
    }
    else
    {
        *(char**)(pThis + 0x120) = 0;
        ((void (*)(void*, int))VSLOT(pThis, 0x44))(pThis, 0);
    }
}

// retail 82199380 (PROVISIONAL name): resolves a nav node's entity handle (index at *pNode) through the cAiManager entity table; returns the entity only when its type nibble (+4 & 0xF) is 2, else 0.
char* sub_82199380(void* pNode)
{
    if (pNode != 0)
    {
        char* pTable = *(char**)(*(char**)(g_pUnknown82DE2368 + 0x158) + 0x50);
        unsigned int nIdx = *(unsigned int*)pNode;
        if (*(int*)(pTable + 0x1C) != 0 && nIdx < (unsigned int)((*(int*)(pTable + 0x20) - *(int*)(pTable + 0x1C)) >> 2))
        {
            char* pEnt = *(char**)(*(int*)(pTable + 0x1C) + nIdx * 4);
            if (pEnt != 0 && (*(unsigned int*)(pEnt + 4) & 0xF) == 2)
                return pEnt;
        }
    }
    return 0;
}
extern void sub_821987E0(void* pThis, void* pNode);

class cWanderCheck_
{
public:
    virtual void Slot0();
    virtual bool Check(const Fun_Runtime::cClass* pClass); // +0x04
};

class cWanderStop_
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Stop(); // +0x10
};

class cWanderSelf_
{
public:
#define WS_(n) virtual void Slot##n();
    WS_(0) WS_(1) WS_(2) WS_(3) WS_(4) WS_(5) WS_(6) WS_(7) WS_(8) WS_(9) WS_(10) WS_(11) WS_(12) WS_(13) WS_(14) WS_(15) WS_(16)
#undef WS_
    virtual void SetState(int nState); // +0x44
};

// retail 82198450 (PROVISIONAL name): heads for the saved node +0xA0, or gives up and reports state 0.
char* AI_cPedestrianWanderAgent_HeadForNode_82198450(char* pThis, int nArg)
{
    *(int*)(pThis + 0x150) = 0;
    if (*(int*)(*(char**)(pThis + 0x68) + 0x68) != *(int*)(pThis + 0xA0))
    {
        char* pOwner = *(char**)(pThis + 0x58);
        if (((cWanderCheck_*)(*(char**)(pOwner + 0xC0) + 0x34))->Check(g_pClass_cAiPlayer))
            ((cWanderStop_*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x20))->Stop();
        sub_8215FD00(*(int*)(pThis + 0x58), *(int*)(pThis + 0xA0));
    }
    char* pNode = sub_82198C20(pThis);
    if (pNode == 0)
    {
        *(int*)(pThis + 0x120) = 0;
        ((cWanderSelf_*)pThis)->SetState(0);
        return 0;
    }
    char* pResult = sub_82197F10(pThis, pNode, 0, nArg);
    if (pResult != 0)
    {
        sub_82198598(pThis, 1);
        AI_cPedestrianWanderAgent_SetTargetNode_82198750(pThis, pResult);
    }
    else
    {
        *(int*)(pThis + 0x120) = 0;
        ((cWanderSelf_*)pThis)->SetState(0);
        ((cWanderCheck_*)(*(char**)(*(char**)(pThis + 0x58) + 0xC0) + 0x34))->Check(g_pClass_cAiPlayer);
    }
    return pResult;
}

// retail 82197DC0 - PROVISIONAL name: pick the next wander node from the path at +0x130.
void sub_82197DC0(void* pThis)
{
    char* p = (char*)pThis;
    char* pPath = *(char**)(p + 0x130);
    unsigned int nLimit = *(unsigned int*)(p + 0x128);
    if (*(unsigned int*)(pPath + 8) <= nLimit || *(unsigned int*)(pPath + 0x1C) <= nLimit)
        return;
    int n = *(int*)(*(char**)(p + 0x68) + 0x138);
    if ((unsigned int)n <= 1 || n == -1)
        return;
    unsigned int nIndex = (*(unsigned int**)(pPath + 0x10))[n - 1];
    char* pGraph = *(char**)(p + 0xE4);
    if (nIndex >= *(unsigned int*)(pGraph + 0x28))
        return;
    int* pNode = (int*)(*(char**)(pGraph + 0x34) + nIndex * 8);
    if (*pNode == -1 || pNode == 0 || pNode == *(int**)(p + 0x124))
        return;
    char* pMap = *(char**)(p + 0xE0);
    unsigned int nId = *pNode;
    char** pBegin = *(char***)(pMap + 0x1C);
    char* pLink = pBegin != 0 && nId < (unsigned int)(*(char***)(pMap + 0x20) - pBegin) ? (*(char***)(pMap + 0x1C))[nId] : 0;
    char* pObj = sub_82199380(pNode);
    if (pObj != 0)
    {
        typedef void (*tUpdate)(void*);
        (*(tUpdate**)pObj)[0x10 / 4](pObj);
        if (*(unsigned int*)(pObj + 0x14) >= 3)
        {
            AI_cPedestrianWanderAgent_HeadForNode_82198450(p, 0);
            return;
        }
    }
    if (!(*(int*)(pLink + 4) & 0x10))
        AI_cPedestrianWanderAgent_HeadForNode_82198450(p, 1);
    else
        sub_821987E0(p, pNode);
}

// retail 82196A80 (no .pdata): RetName virtual of cPedestrianWanderAgent (PROVISIONAL free-function form; agent base unmodelled)
const char* cPedestrianWanderAgent_RetName_82196A80(void* pThis)
{
    return "PedestrianWanderAgent";
}

extern char* AI_cMoveAgent_Construct_821901D0(char* pThis, int nOwner);
extern void sub_82213708(void* pThis);            // retail 82213708 (embedded member init, this+0xEC)
extern void sub_82210020(void* pThis, int nArg);  // retail 82210020 (called on this+0xD0 with 4)
extern char Vtbl_8207DED8[];
extern char Vtbl_8207CB08[];
extern float Glob_820722DC;
extern float g_f82BAB360;

// retail 82196A90 - PROVISIONAL name: cPedestrianWanderAgent constructor (vtable 8207DED8, cMoveAgent base; node/path state cleared, +0x155..+0x15C flags default on).
char* AI_cPedestrianWanderAgent_Construct_82196A90(char* pThis, int nOwner)
{
    AI_cMoveAgent_Construct_821901D0(pThis, nOwner);
    *(void**)pThis = Vtbl_8207DED8;
    char* pList = pThis + 0xD0;
    *(int*)(pList + 4) = 0;
    *(int*)(pList + 8) = 0;
    *(int*)(pList + 0xC) = 0;
    *(int*)(pThis + 0xE0) = 0;
    *(int*)(pThis + 0xE4) = 0;
    *(int*)(pThis + 0xE8) = 0;
    sub_82213708(pThis + 0xEC);
    *(int*)(pThis + 0x120) = 0;
    *(int*)(pThis + 0x124) = 0;
    *(int*)(pThis + 0x128) = -1;
    float fZero = Glob_820722DC;
    *(float*)(pThis + 0x12C) = g_f82BAB360;
    *(int*)(pThis + 0x130) = 0;
    *(float*)(pThis + 0x140) = fZero;
    *(int*)(pThis + 0x138) = 0;
    *(float*)(pThis + 0x144) = fZero;
    *(void**)(pThis + 0x134) = Vtbl_8207CB08;
    *(float*)(pThis + 0x148) = fZero;
    *(int*)(pThis + 0x150) = 0;
    *(float*)(pThis + 0x160) = fZero;
    pThis[0x154] = 0;
    pThis[0x155] = 1;
    pThis[0x156] = 1;
    pThis[0x157] = 1;
    pThis[0x158] = 1;
    pThis[0x159] = 1;
    pThis[0x15A] = 1;
    pThis[0x15B] = 0;
    pThis[0x15C] = 1;
    pThis[0x164] = 1;
    sub_82210020(pList, 4);
    return pThis;
}

extern char g_Unknown82D2A314[]; // retail 82D2A314 (data object)

// retail 82185C20: vtable 8207CB08 slot 21 - returns the address of the data object at 82D2A314 (PROVISIONAL name)
void* cPedestrianWanderAgent_Slot21_82185C20()
{
    return g_Unknown82D2A314;
}


extern char g_Unknown82D2A200[]; // retail 82D2A200 (data object)

// retail 82185D30: vtable 8207CB08 slot 7 - returns the address of the data object at 82D2A200 (PROVISIONAL name)
void* cPedestrianWanderAgent_Slot7_82185D30()
{
    return g_Unknown82D2A200;
}


extern char g_Unknown82D2474C[]; // retail 82D2474C (data object)

// retail 82185E80: vtable 8207CB08 slot 3 - returns the address of the data object at 82D2474C (PROVISIONAL name)
void* cPedestrianWanderAgent_Slot3_82185E80()
{
    return g_Unknown82D2474C;
}


extern float g_f820722CC;         // retail 820722CC (1.0f)
extern float g_aVec_82D224A8[3];  // retail 82D224A8 (default direction)

extern char* g_pKynapseTimer_82D1FF2C;  // retail 82D1FF2C (float at +0xC = radius/time step)

// retail 82185D40 - PROVISIONAL name: copies the vec3 *pPos to *pOutPos; when the squared distance from the object position (+0x30) to it is below the squared radius (float at 82D1FF2C+0xC, or 820722DC when unset) sets *pOutFlag = 1. Returns 0.
int cPedestrianWanderAgent_CheckInRange_82185D40(void* pThis, char* pObj, const float* pPos, int nUnused, unsigned char* pOutFlag, float* pOutPos)
{
    pOutPos[0] = pPos[0];
    pOutPos[1] = pPos[1];
    pOutPos[2] = pPos[2];
    float fDx = *(float*)(pObj + 0x30) - pOutPos[0];
    float fDy = *(float*)(pObj + 0x34) - pOutPos[1];
    float fDz = *(float*)(pObj + 0x38) - pPos[2];
    float fRadius = (g_pKynapseTimer_82D1FF2C != 0) ? *(float*)(g_pKynapseTimer_82D1FF2C + 0xC) : Glob_820722DC;
    if (fDx * fDx + fDz * fDz + fDy * fDy >= fRadius * fRadius)
        return 0;
    *pOutFlag = 1;
    return 0;
}

// retail 82185DC0 - PROVISIONAL name: writes the normalized vec3 *pIn to *pOut, or the default vec at 82D224A8 when its length equals the float at 820722DC (zero).
void cPedestrianWanderAgent_NormalizeVec_82185DC0(float* pOut, const float* pIn)
{
    float fLen = sqrtf(pIn[0] * pIn[0] + pIn[1] * pIn[1] + pIn[2] * pIn[2]);
    if (fLen == Glob_820722DC)
    {
        pOut[0] = g_aVec_82D224A8[0];
        pOut[1] = g_aVec_82D224A8[1];
        pOut[2] = g_aVec_82D224A8[2];
        return;
    }
    float fInv = g_f820722CC / fLen;
    pOut[0] = fInv * pIn[0];
    pOut[1] = fInv * pIn[1];
    pOut[2] = fInv * pIn[2];
}

// retail 82185E40: vtable 8207CB08 slot 1 - writes the distance between the two vec3s (at +4 of each) to *pOut and returns true (PROVISIONAL name)
int cPedestrianWanderAgent_Slot1_82185E40(void* pThis, void* pUnused, const float* pA, const float* pB, float* pOut)
{
    float fDx = pA[1] - pB[1];
    float fDy = pA[2] - pB[2];
    float fDz = pA[3] - pB[3];
    *pOut = sqrtf(fDx * fDx + fDy * fDy + fDz * fDz);
    return 1;
}

// retail 821970B0 (PROVISIONAL name; vtable 8207DED8 slot 9): resets the move agent; when the owner character (+0x58 -> +0xC0) is a cAiPlayer, flags its linked object's +0x1430+0x4A0 byte (bits 3 set, 4 clear) and clears +0xA80; then re-applies the stored movement speed (+0x160) if the flag at +0x15B is set and the speed differs from the default.
#include "ai/cCharacterEntityIF.h"
#include "animation/cAnimationParams.h"
extern void AI_cMoveAgent_Reset_82190820(char* pThis); // retail 82190820
void cPedestrianWanderAgent_Slot9_821970B0(char* pThis)
{
    AI_cMoveAgent_Reset_82190820(pThis);
    char* pChar = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    char* pSub = pChar + 0x34;
    if (((char (*)(char*, void*))(*(void***)pSub)[1])(pSub, g_pClass_cAiPlayer))
    {
        char* pLinked = *(char**)(pChar + 0x124);
        pLinked = pLinked ? pLinked - 0x20 : 0;
        pLinked += 0x1430;
        pLinked[0x4A0] = (pLinked[0x4A0] & 0xE7) | 0x8;
        pChar[0xA80] = 0;
    }
    if (pThis[0x15B] != 0 && *(float*)(pThis + 0x160) != Glob_820722DC)
        ((cCharacterEntityIF*)*(char**)(*(char**)(pThis + 0x58) + 0xC0))->SetMovementSpeed(*(float*)(pThis + 0x160));
}

extern void cChaseAgent_Slot3_821903C0(char* pThis);

// retail 82196C88: vtable 8207DED8 slot 3 (PROVISIONAL name): cChaseAgent state checksum plus the wander members.
void cPedestrianWanderAgent_Slot3_82196C88(char* pThis)
{
    cChaseAgent_Slot3_821903C0(pThis);
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    short* pMissing = (short*)(pThis + 0x48);

    double dParams = reinterpret_cast<cAnimationParams*>(pThis + 0xEC)->RetParamSum();
    *pSum = dParams + *pSum;
    *pCount = *pCount + 1;

    for (int i = 0; i < 2; ++i)
    {
        unsigned* pValue = *(unsigned**)(pThis + 0x120 + i * 4);
        if (pValue)
        {
            *pSum = (double)(__int64)*pValue + *pSum;
        }
        else
        {
            *pMissing = *pMissing - 1;
            *pSum = (double)(__int64)*pMissing + *pSum;
        }
        *pCount = *pCount + 1;
    }

    if (*(int*)(pThis + 0x128) != -1)
    {
        *pSum = (double)(__int64)*(unsigned*)(pThis + 0x128) + *pSum;
    }
    else
    {
        *pMissing = *pMissing - 1;
        *pSum = (double)(__int64)*pMissing + *pSum;
    }
    *pCount = *pCount + 1;

    *pSum = *(float*)(pThis + 0x12C) + *pSum;
    *pCount = *pCount + 1;
    for (unsigned n = 0; *(int**)(pThis + 0xD4) && n < (unsigned)(*(int**)(pThis + 0xD8) - *(int**)(pThis + 0xD4)); ++n)
    {
        *pSum = (double)(__int64)(*(int**)(pThis + 0xD4))[n] + *pSum;
        *pCount = *pCount + 1;
    }

    static const int anBytes[] = { 0x164, 0x15C, 0x15B, 0x15A, 0x159, 0x158, 0x157, 0x156, 0x155, 0x154 };
    double dRest = (double)(__int64)*(unsigned char*)(pThis + anBytes[0]);
    for (int k = 1; k < 10; ++k)
        dRest += (double)(__int64)*(unsigned char*)(pThis + anBytes[k]);
    *pCount = *pCount + 12;
    *pSum = dRest + *(float*)(pThis + 0x160) + (double)(__int64)*(unsigned*)(pThis + 0x150) + *pSum;
}

#include <new>
#include "ai/aieventmanager/cPedestrianCrossingRedEvent.h"

extern void sub_8219FF58(void* pList, const int* pValue);  // retail 8219FF58 (push_back)
extern void* sub_82140960(void* pPool, int nSize);         // cAIEvent pool allocate
extern void sub_82140A40(void* pMgr, void* pEvent);        // cAIEventManager::Post
extern char g_AIEventPool_82BACF90[];
extern char* g_pAIEventMgr_82DE23A4;

static inline int* PedestrianRoute(char* pRoutes, unsigned int nRoute)
{
    int* pEntry = 0;
    if (nRoute < *(unsigned int*)(pRoutes + 0x28))
    {
        int* pCandidate = (int*)(*(char**)(pRoutes + 0x34) + nRoute * 8);
        if (*pCandidate != -1)
            pEntry = pCandidate;
    }
    return pEntry;
}

// retail 82197170 - PROVISIONAL name: cPedestrianWander: starts route nRoute: targets its first node, queues both
// of its end points and, when the crossing is closed, posts the crossing-red event.
void cPedestrianWanderAgent_StartRoute_82197170(char* pThis, unsigned int nRoute)
{
    char* pRoutes = **(char***)(*(char**)(g_pUnknown82DE2368 + 0x158) + 0x50);
    *(int*)(pThis + 0x128) = -1;

    // ORIGINAL BUG: an out-of-range route gives a null entry that is still dereferenced.
    int* pEntry = PedestrianRoute(pRoutes, nRoute);
    char* pGraph = (char*)pEntry[1];
    int nNode = (*(int**)(pGraph + 0x3C))[pEntry[0]];
    AI_cPedestrianWanderAgent_SetTargetNode_82198750(pThis, *(char**)(pGraph + 0x18) + nNode * 20);
    sub_821987E0(pThis, PedestrianRoute(pRoutes, nRoute));

    pEntry = PedestrianRoute(pRoutes, nRoute);
    pGraph = (char*)pEntry[1];
    int nValue = *(int*)(*(char**)(pGraph + 0x18) + (*(int**)(pGraph + 0x38))[pEntry[0]] * 20);
    sub_8219FF58(pThis + 0xD0, &nValue);

    pEntry = PedestrianRoute(pRoutes, nRoute);
    pGraph = (char*)pEntry[1];
    nValue = *(int*)(*(char**)(pGraph + 0x18) + (*(int**)(pGraph + 0x3C))[pEntry[0]] * 20);
    sub_8219FF58(pThis + 0xD0, &nValue);

    char* pNode = *(char**)(pThis + 0x124);
    if (pNode && AI_cPedestrianWanderAgent_GetFlag155_82199268(pThis) && sub_82199380(pNode))
    {
        char* pMgr = g_pAIEventMgr_82DE23A4;
        char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        if (*(unsigned int*)(pMgr + 0xA8) < 0x5DC)
        {
            void* pMemory = sub_82140960(g_AIEventPool_82BACF90, 0x40);
            cPedestrianCrossingRedEvent* pEvent = 0;
            if (pMemory)
                pEvent = ::new (pMemory) cPedestrianCrossingRedEvent((cScriptHost*)(pEntity ? pEntity + 0x20 : 0));
            sub_82140A40(pMgr, pEvent);
        }
    }
    *(char*)(pThis + 0x9A) = 1;
}
