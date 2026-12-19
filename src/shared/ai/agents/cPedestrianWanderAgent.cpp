// z:\rtw\depts\prog\libraries\shared\ai\agents\cPedestrianWanderAgent.cpp (part)
extern char* g_pUnknown82DE2368;     // retail 82DE2368 (cAiManager instance)
extern float g_f82BAB364;            // retail 82BAB364
extern void sub_82190688(void* pThis); // retail 82190688 (cMoveAgent common init)
extern void sub_8215FD00(int nObj, int nArg); // retail 8215FD00
extern void sub_82197528(int pThis); // retail 82197528
extern void sub_821991D0(int pThis); // retail 821991D0

extern void* g_pClass_cAiPlayer;                // retail 82DEC6BC (cAiPlayer class descriptor)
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

extern char* sub_82197BD0(char* pThis);              // retail 82197BD0 (picks the first node)
extern char* sub_82197CD0(char* pThis);              // retail 82197CD0 (picks the next node)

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
    if (pNode == 0)
    {
        *(char**)(pThis + 0x120) = 0;
        ((void (*)(void*, int))VSLOT(pThis, 0x44))(pThis, 0);
        return;
    }
    AI_cPedestrianWanderAgent_SetTargetNode_82198750(pThis, pNode);
}
