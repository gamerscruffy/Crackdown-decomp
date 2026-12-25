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
