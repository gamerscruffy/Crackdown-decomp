// Live utility address registry (raw-offset pass; class not modelled)

extern void sub_8244BFE8(char** ppNode); // std::map iterator increment
extern void sub_829293F0(void* pThis);

// retail 8243AFE8: PROVISIONAL name; finds the entry whose 0x24-byte key equals pKey+8, fires its callbacks and clears it
void XL_U_cAddress_Dispatch_8243AFE8(char* pThis, char* pKey)
{
    char* pHead = *(char**)(pThis + 8);
    char* pNode = *(char**)pHead;
    while (pHead != pNode)
    {
        bool bEqual;
        if (*(char*)(pNode + 0x10) == 0)
            bEqual = false;
        else
        {
            const unsigned char* pA = (const unsigned char*)(pNode + 0x11);
            const unsigned char* pB = (const unsigned char*)(pKey + 8);
            int nDiff;
            do
            {
                nDiff = *pA - *pB;
                if (nDiff != 0)
                    break;
                ++pA;
                ++pB;
            } while (pA != (const unsigned char*)(pNode + 0x35));
            bEqual = nDiff == 0;
        }
        if (bEqual)
            break;
        sub_8244BFE8(&pNode);
    }
    if (pHead != pNode && *(int*)(pNode + 0x54) == 1)
    {
        void*** pCallback = *(void****)(pNode + 0x48);
        if (*(void****)(pNode + 0x4C) != pCallback)
        {
            do
            {
                void* pObj = *pCallback;
                ((void (*)(void*))(**(void***)pObj))(pObj);
                ++pCallback;
            } while (*(void****)(pNode + 0x4C) != pCallback);
        }
        sub_829293F0(pNode + 0x35);
        *(int*)(pNode + 0x54) = 0;
    }
}
