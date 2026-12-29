// cFleeAgent (evidenced by the RetName string "FleeAgent"; agent base unmodelled)

extern char* AI_cNavigationAgent_Hash_82195A60(char* pThis); // retail 82195A60 (cNavigationAgent state-hash accumulate; returns pThis)

// retail 8218E458 (no .pdata): RetName virtual of cFleeAgent (PROVISIONAL free-function form)
const char* cFleeAgent_RetName_8218E458(void* pThis)
{
    return "FleeAgent";
}

#include <xtl.h>
#include <xboxmath.h>

extern unsigned sub_82186A98(void* pSet);                        // retail 82186A98 (count)
extern int* sub_82186C88(void* pSet, unsigned nIndex);           // retail 82186C88 (link: {index, graph})
extern int* sub_8215C2C8(void* pList, void* pPos, float fRadius);
extern void FixedVector_ErasePrefix_823BEDD0(int* pEnd, int nData, int nCount); // cNavigationAgent.cpp
void cFleeAgent_RememberNode_8218EAD0(void* pThis, int* pNode);

typedef XMVECTOR* (*tGetPos)(XMVECTOR*, void*);
typedef bool (*tAccepts)(void*, int*);

__forceinline bool IsVisited(char* pThis, int nKey)
{
    int* pEnd = *(int**)(pThis + 0x170);
    int* p = (int*)(pThis + 0x180);
    for (; p != pEnd && *p != nKey; ++p)
    {
    }
    return p != pEnd;
}

// retail 8218E810 (vtable 8207D8A0 slot 27) - PROVISIONAL name: picks the unvisited neighbouring node furthest from the
// threat; with no history it asks the node list for the nearest point instead.
bool cFleeAgent_Slot27_8218E810(char* pThis, int** ppNode, int** ppLink)
{
    char* pBegin = pThis + 0xF0;
    if (((*(char**)pBegin - pBegin - 0x10) & ~3) != 0)
    {
        void* pSet = (*(void***)pBegin)[-1];
        void* pNav = *(void**)(pThis + 0x1A4);
        XMVECTOR vThreat, vPos;
        XMVECTOR* pThreat = (*(tGetPos**)pNav)[0x30 / 4](&vThreat, pNav);
        char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        XMVECTOR* pPos = (*(tGetPos**)pEntity)[0xB8 / 4](&vPos, pEntity);
        XMVECTOR vDelta = XMVectorSubtract(*pPos, *pThreat);
        float fBest = XMVector3Dot(vDelta, vDelta).x;
        int* pBestNode = 0;
        int* pBestLink = 0;
        if (sub_82186A98(pSet) == 0)
            return false;
        unsigned i = 0;
        do
        {
            int* pLink = sub_82186C88(pSet, i);
            char* pGraph = (char*)pLink[1];
            int nIndex = (*(int**)(pGraph + 0x3C))[pLink[0]];
            int* pNode = (int*)(*(char**)(pGraph + 0x18) + nIndex * 0x14);
            if (!IsVisited(pThis, *pNode) && (*(tAccepts**)pThis)[0x54 / 4](pThis, pNode))
            {
                XMVECTOR vNode, vOther;
                vNode.x = *(float*)(pNode + 1);
                vNode.y = *(float*)(pNode + 2);
                vNode.z = *(float*)(pNode + 3);
                void* pNav2 = *(void**)(pThis + 0x1A4);
                XMVECTOR* pFrom = (*(tGetPos**)pNav2)[0x30 / 4](&vOther, pNav2);
                XMVECTOR vAway = XMVectorSubtract(vNode, *pFrom);
                float fDist = XMVector3Dot(vAway, vAway).x;
                if (fDist > fBest)
                {
                    pBestNode = pNode;
                    fBest = fDist;
                    pBestLink = pLink;
                }
            }
            ++i;
        } while (i < sub_82186A98(pSet));
        if (!pBestNode)
            return false;
        *ppNode = pBestNode;
        *ppLink = pBestLink;
        cFleeAgent_RememberNode_8218EAD0(pThis, *ppNode);
        return true;
    }
    char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
    void* pList = *(void**)(*(char**)(pThis + 0x130) + 8);
    float fRadius = *(float*)(*(char**)(pThis + 0x68) + 0x40);
    XMVECTOR vPos;
    *ppNode = sub_8215C2C8(pList, (*(tGetPos**)pEntity)[0xB8 / 4](&vPos, pEntity), fRadius);
    *ppLink = 0;
    if (*ppNode && !IsVisited(pThis, **ppNode))
    {
        cFleeAgent_RememberNode_8218EAD0(pThis, *ppNode);
        return true;
    }
    return false;
}

// retail 8218EAD0 - PROVISIONAL name: pushes the node key on the six-entry visited history (+0x170 vector).
void cFleeAgent_RememberNode_8218EAD0(void* pThis, int* pNode)
{
    int** ppEnd = (int**)((char*)pThis + 0x170);
    if ((int)(((char*)*ppEnd - (char*)ppEnd - 0x10) >> 2) >= 6u)
    {
        int* pData = (int*)((char*)pThis + 0x180);
        if (pData == *ppEnd)
            --*ppEnd;
        else
            FixedVector_ErasePrefix_823BEDD0((int*)ppEnd, (int)pData, 1);
    }
    if (*ppEnd)
        **ppEnd = *pNode;
    ++*ppEnd;
}

// retail 8218E468 - PROVISIONAL name: cFleeAgent state-hash accumulate (vtable 8207D8A0 slot 3): cNavigationAgent base accumulate, then the float
// at +0x1A0 and each int of the visited history at +0x170 (inline storage from +0x180) into the double at +0x38, +1 to the count at +0x4A per item.
char* AI_cFleeAgent_Hash_8218E468(char* pThis)
{
    char* p = AI_cNavigationAgent_Hash_82195A60(pThis);
    *(unsigned short*)(p + 0x4A) += 1;
    *(double*)(p + 0x38) = *(float*)(p + 0x1A0) + *(double*)(p + 0x38);
    unsigned int nCount = (unsigned int)(((int)*(int*)(p + 0x170) - (int)(p + 0x170)) - 0x10) >> 2;
    if (nCount != 0)
    {
        int* pItem = (int*)(p + 0x180);
        unsigned int i = 0;
        do
        {
            int nVal = *pItem;
            i++;
            pItem++;
            *(unsigned short*)(p + 0x4A) += 1;
            *(double*)(p + 0x38) = (double)nVal + *(double*)(p + 0x38);
        } while (i < ((unsigned int)((*(int*)(p + 0x170) - (int)(p + 0x170)) - 0x10) >> 2));
    }
    return p;
}
