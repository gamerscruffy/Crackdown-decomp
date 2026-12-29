// cLocalWanderAgent (evidenced by the RetName string "LocalWanderAgent"; agent base unmodelled)

// retail 8218FEC0 (no .pdata): RetName virtual of cLocalWanderAgent (PROVISIONAL free-function form)
const char* cLocalWanderAgent_RetName_8218FEC0(void* pThis)
{
    return "LocalWanderAgent";
}

extern char* AI_cNavigationAgent_Hash_82195A60(char* pThis); // retail 82195A60 (cNavigationAgent state-hash accumulate; returns pThis)

// retail 8218FED0 (no .pdata) - PROVISIONAL name: cLocalWanderAgent state-hash accumulate (cNavigationAgent base accumulate, then adds each int of the
// list at +0x160 (inline storage from +0x170) into the double at +0x38, +1 to the count at +0x4A per item).
char* AI_cLocalWanderAgent_Hash_8218FED0(char* pThis)
{
    char* p = AI_cNavigationAgent_Hash_82195A60(pThis);
    unsigned int nCount = (unsigned int)(((int)*(int*)(p + 0x160) - (int)(p + 0x160)) - 0x10) >> 2;
    if (nCount != 0)
    {
        int* pItem = (int*)(p + 0x170);
        unsigned int i = 0;
        do
        {
            int nVal = *pItem;
            i++;
            pItem++;
            *(unsigned short*)(p + 0x4A) += 1;
            *(double*)(p + 0x38) = (double)nVal + *(double*)(p + 0x38);
        } while (i < ((unsigned int)((*(int*)(p + 0x160) - (int)(p + 0x160)) - 0x10) >> 2));
    }
    return p;
}

// retail 8218FFA8 (no .pdata) - PROVISIONAL name: if the value *pArg is already in the list [pThis+0x170, *(pThis+0x160)) return 0, otherwise
// tail-call virtual slot 21 (+0x54) of this with the same argument.
void* cLocalWanderAgent_FilterOrForward_8218FFA8(char* pThis, unsigned int* pArg)
{
    unsigned int* pEnd = *(unsigned int**)(pThis + 0x160);
    unsigned int* pIt = (unsigned int*)(pThis + 0x170);
    if (pIt != pEnd)
    {
        unsigned int nVal = *pArg;
        while (pIt != pEnd && *pIt != nVal)
            ++pIt;
        if (pIt != pEnd)
            return 0;
    }
    typedef void* (*Fn)(void*, void*);
    return (*(Fn**)pThis)[0x54 / 4](pThis, pArg);
}

extern void FixedVector_ErasePrefix_823BEDD0(int* pEnd, int nData, int nCount); // cNavigationAgent.cpp
extern void sub_821A09C0();                                // candidate point predicate
extern void sub_821A09F0();                                // fallback candidate point predicate
extern void* sub_8215C2C8(void* pList, void* pPos, float fRadius);
extern void FixedVector_ErasePrefix_823BEDD0(int* pEnd, int nData, int nCount); // cNavigationAgent.cpp

// retail 8218FFF8 - PROVISIONAL name: remembers a visited point in the 10 entry history (+0x160), dropping the oldest when full.
void cLocalWanderAgent_RememberPoint_8218FFF8(char* pThis, void* pPoint)
{
    int** ppEnd = (int**)(pThis + 0x160);
    if ((unsigned)(*ppEnd - (int*)(ppEnd + 4)) >= 10)
    {
        int* pData = (int*)(pThis + 0x170);
        if (pData == *ppEnd)
            --*ppEnd;
        else
            FixedVector_ErasePrefix_823BEDD0((int*)ppEnd, (int)pData, 1);
    }
    if (*ppEnd)
        **ppEnd = *(int*)pPoint;
    ++*ppEnd;
}

// retail 82190090 (vtable slot 27) - PROVISIONAL name: cLocalWanderAgent picks the next wander point, from its candidate list or from the graph.
int cLocalWanderAgent_Slot27_82190090(char* pThis, void** ppPoint, int* pnIndex)
{
    void*** pppEnd = (void***)(pThis + 0xF0);
    if (*pppEnd - (void**)((char*)pppEnd + 0x10))
    {
        void* pLast = (*pppEnd)[-1];
        typedef bool (*tPick)(char*, void*, void**, int*, void (*)());
        if ((*(tPick**)pThis)[0x68 / 4](pThis, pLast, ppPoint, pnIndex, sub_821A09C0)
            || (*(tPick**)pThis)[0x68 / 4](pThis, pLast, ppPoint, pnIndex, sub_821A09F0))
        {
            cLocalWanderAgent_RememberPoint_8218FFF8(pThis, *ppPoint);
            return 1;
        }
    }
    else
    {
        char* pEntity = *(char**)(*(char**)(pThis + 0x58) + 0xC0);
        void* pList = *(void**)(*(char**)(pThis + 0x130) + 8);
        float fRadius = *(float*)(*(char**)(pThis + 0x68) + 0x40);
        typedef void* (*tGetPos)(void*);
        void* pPos = (*(tGetPos**)pEntity)[0xB8 / 4](pEntity);
        *ppPoint = sub_8215C2C8(pList, pPos, fRadius);
        *pnIndex = 0;
        if (*ppPoint)
        {
            cLocalWanderAgent_RememberPoint_8218FFF8(pThis, *ppPoint);
            return 1;
        }
    }
    return 0;
}

extern void AI_cNavigationAgent_CompactLists_82195DD0(char* pThis);
extern void FixedVector_ErasePrefix_823BEDD0(int* pEnd, int nData, int nCount); // cNavigationAgent.cpp

// retail 8218FF60 (vtable slot 25) - PROVISIONAL name: cLocalWanderAgent reset: compacts the navigation lists and empties the visited-point history (+0x160).
void cLocalWanderAgent_Slot25_8218FF60(char* pThis)
{
    AI_cNavigationAgent_CompactLists_82195DD0(pThis);
    int* pEnd = (int*)(pThis + 0x160);
    int nData = (int)(pThis + 0x170);
    FixedVector_ErasePrefix_823BEDD0(pEnd, nData, (*pEnd - nData) >> 2);
}

// retail 82195DC0 (vtable slot 24) - PROVISIONAL name: forwards to virtual slot 29.
void cLocalWanderAgent_Slot24_82195DC0(char* pThis)
{
    typedef void (*tFn)(char*);
    (*(tFn**)pThis)[0x74 / 4](pThis);
}

extern void sub_82192660(char* pThis);                                    // retail 82192660
extern void sub_82A2B340(void* pPath);
extern void sub_82A2B438(void* pPath, int nCount);
extern void sub_82A2B378(void* pPath);
extern void AI_cMoveAgent_SetPath_821919B0(char* pThis, char* pPath, int nTarget);

// retail 82195E28 (vtable slot 7) - PROVISIONAL name: cLocalWander: once the path is nearly used up drops the oldest
// wander point, and when the points changed (+0x155) rebuilds the path from them.
void cLocalWanderAgent_Slot7_82195E28(char* pThis)
{
    sub_82192660(pThis);
    char** ppEnd = (char**)(pThis + 0xF0);
    char** ppEnd2 = (char**)(pThis + 0x110);
    char* pData = pThis + 0x100;
    char* pData2 = pThis + 0x120;

    if (((*ppEnd - pData) >> 2) != 0)
    {
        char* pNav = *(char**)(pThis + 0x68);
        unsigned int nCount = *(unsigned int*)(pNav + 0x78);
        if (nCount != 0 && *(unsigned int*)(pNav + 0x138) >= nCount - 1)
        {
            if (*(int*)(pNav + 0x138) == -1)
            {
                FixedVector_ErasePrefix_823BEDD0((int*)ppEnd, (int)pData, (*ppEnd - pData) >> 2);
                FixedVector_ErasePrefix_823BEDD0((int*)ppEnd2, (int)pData2, (*ppEnd2 - pData2) >> 2);
            }
            else
            {
                if (pData == *ppEnd)
                    *ppEnd -= 4;
                else
                    FixedVector_ErasePrefix_823BEDD0((int*)ppEnd, (int)pData, 1);
                if (pData2 == *ppEnd2)
                    *ppEnd2 -= 4;
                else
                    FixedVector_ErasePrefix_823BEDD0((int*)ppEnd2, (int)pData2, 1);
                (*(void (***)(char*))pThis)[0x74 / 4](pThis);
            }
        }
    }

    if (*(unsigned char*)(pThis + 0x155) == 0)
        return;
    if (((*ppEnd - pData) >> 2) != 0)
    {
        char path[0x30];
        sub_82A2B340(path);
        *(int*)(path + 0x8) = 0;
        *(float*)(path + 0x24) = 0.0f;
        sub_82A2B438(path, (*ppEnd - pData) >> 2);
        int nPoints = (*ppEnd - pData) >> 2;
        *(int*)(path + 0x8) = nPoints;
        if (((*ppEnd - pData) >> 2) != 0)
        {
            for (unsigned int i = 0; i < (unsigned int)((*ppEnd - pData) >> 2); ++i)
            {
                float* pPoint = (float*)(*(char**)(path + 0x14) + i * 0xC);
                char* pNode = ((char**)pData)[i];
                pPoint[0] = *(float*)(pNode + 4);
                pPoint[1] = *(float*)(pNode + 8);
                pPoint[2] = *(float*)(pNode + 0xC);
                (*(int**)(path + 0xC))[i] = *(int*)((char**)pData)[i];
                int* pLink = ((int**)pData2)[i];
                if (pLink)
                {
                    (*(int**)(path + 0x10))[i] = *pLink;
                    pLink = ((int**)pData2)[i];
                    int* pTable = *(int**)(*(char**)((char*)pLink + 4) + 0x50);
                    if (pTable == 0)
                        (*(int**)(path + 0x18))[i] = 0;
                    else
                        (*(int**)(path + 0x18))[i] = pTable[*pLink];
                }
                else
                {
                    (*(int**)(path + 0x10))[i] = -1;
                    (*(int**)(path + 0x18))[i] = 0;
                }
            }
        }
        AI_cMoveAgent_SetPath_821919B0(pThis, path, *(int*)(pThis + 0x130));
        sub_82A2B378(path);
    }
    *(unsigned char*)(pThis + 0x155) = 0;
}
