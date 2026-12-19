// Massive ad client SDK (third-party); PROVISIONAL raw model. MAO = the SDK's ad object (log strings "MAO Suspend: %s").
extern void sub_82AA27E8(void* pThis, int nFlag);
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern const char Glob_82061850[]; // "MAO Suspend: %s"

// retail 82AA2948 - PROVISIONAL name: suspend the MAO (if not already) and log its name
void AI_MAO_Suspend_82AA2948(char* pThis)
{
    if (pThis[0x44] == 0)
    {
        sub_82AA27E8(pThis, 1);
    }
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061850, *(int*)(pThis + 0x14));
    pThis[0x44] = 1;
}

extern long long sub_82A9B068(void* pRequest, int nCode, const char* pMsg, ...);
extern void sub_82A9B290(void* pList);
extern unsigned sub_82A9B2C8(void* pList);
extern void sub_82A9B2A0(void* pList);
extern void sub_82A9B2E8(void* pList, int nNode, int nFlag);
extern const char Glob_82061608[];

// retail 82AA19D0 - PROVISIONAL name: remove a subscriber from the MAO's subscriber list (list at +0x1C, head at +0x24)
long long AI_MAO_RemoveSubscriber_82AA19D0(char* pThis, unsigned nSubscriber)
{
    if (nSubscriber == 0)
    {
        return sub_82A9B068(pThis, -500, Glob_82061608);
    }
    char* pList = pThis + 0x1C;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x24) != 0)
    {
        if (nSubscriber == sub_82A9B2C8(pList))
        {
            sub_82A9B2E8(pList, *(int*)(pThis + 0x24), 1);
            if (*(int*)(pThis + 0x28) == 0)
            {
                *(int*)(pThis + 0x30) = 0;
                *(int*)(pThis + 0x10) = 1;
                *(int*)(pThis + 0x2C) = 0;
                *(int*)(pThis + 0x40) = 0;
                *(int*)(pThis + 0x3C) = 0;
            }
            break;
        }
        sub_82A9B2A0(pList);
    }
    return 0;
}

extern void* (*g_f82BA37F4)(unsigned nSize); // SDK allocator hook
extern void* sub_82ABB658(unsigned nSize);   // SDK allocator
extern void* sub_82A9EF68(void* pNode, void* pValue);
extern void sub_82A9B218(void* pList, void* pNode);
extern const char Glob_8207CAA8[], Glob_820613B8[]; // 82061 3B8 = "ALLOCATION Failed in AssetIDAdd"

// retail 82AA0FC8 - PROVISIONAL name: append an asset id to the MAO's asset list (list at +0x50)
int AI_MAO_AssetIDAdd_82AA0FC8(char* pThis, unsigned nAssetId)
{
    if (nAssetId == 0)
    {
        sub_82A9B068(pThis, -600, Glob_8207CAA8);
        return 0;
    }
    unsigned* pValue = (unsigned*)g_f82BA37F4(4);
    if (pValue != 0)
    {
        *pValue = nAssetId;
        void* pNode = sub_82ABB658(0xC);
        void* pEntry;
        if (pNode == 0)
        {
            pEntry = 0;
        }
        else
        {
            pEntry = sub_82A9EF68(pNode, pValue);
        }
        sub_82A9B218(pThis + 0x50, pEntry);
        return 1;
    }
    sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_820613B8);
    return 0;
}

#include <math.h>
extern unsigned short g_f82D2B2D0; // cached screen width
extern float g_f82D2B2CC;          // cached scale for that width
extern const char Glob_8206158C[]; // "Invalid ScreenSize width: %d  height %d"

// retail 82AA17D0 - PROVISIONAL name: scale factor 1280 / diagonal for the given screen size (cached by width)
double AI_MAO_GetScreenScale_82AA17D0(void* pThis, unsigned short nWidth, unsigned short nHeight)
{
    if (nWidth < 2 || nHeight < 2)
    {
        sub_82A9B068(pThis, -390, Glob_8206158C, nWidth, nHeight);
        return 0.0;
    }
    if (nWidth == g_f82D2B2D0)
    {
        return (double)g_f82D2B2CC;
    }
    g_f82D2B2CC = 1280.0f / sqrtf((float)(long long)(int)((unsigned)nHeight * nHeight + (unsigned)nWidth * nWidth));
    g_f82D2B2D0 = nWidth;
    return (double)g_f82D2B2CC;
}

extern const char Glob_8206144C[]; // "Rotate failed for MAO: %s Type: %d Assets: %d"

// retail 82AA13F8 - PROVISIONAL name: try to rotate to the next asset; sets state 0x12 on success, 2 on failure
long long AI_MAO_Rotate_82AA13F8(char* pThis)
{
    if (*(int*)(pThis + 0x38) == 1 || *(unsigned*)(pThis + 0x5C) < 2)
    {
        sub_82A9B290(pThis + 0x50);
        if (*(int*)(pThis + 0x58) == 0 || *(int*)(pThis + 0x2C) == 0 ||
            *(int*)sub_82A9B2C8(pThis + 0x50) == *(int*)(*(int*)(pThis + 0x2C) + 0x40))
        {
            sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_8206144C, *(int*)(pThis + 0x14), *(int*)(pThis + 0x38), *(int*)(pThis + 0x5C));
            *(int*)(pThis + 0x10) = 2;
            return -395;
        }
    }
    *(int*)(pThis + 0x10) = 0x12;
    return 0;
}

extern void sub_82AA11D0(void* pThis);
extern void sub_82AA1270(void* pThis);
extern void sub_82AA1348(void* pThis);
extern void sub_82AA14B8(void* pThis);
extern void sub_82AA20A8(void* pThis);
extern void sub_82AA2248(void* pThis);

// retail 82AA29A8 - PROVISIONAL name: per-frame update; runs the handler for the current state (+0x10), then updates subscribers
long long AI_MAO_Update_82AA29A8(char* pThis)
{
    if (pThis[0x44] != 0)
    {
        return -392;
    }
    unsigned nState = *(unsigned*)(pThis + 0x10);
    *(int*)(pThis + 4) = 0;
    if ((int)nState < 0x14)
    {
        if (nState == 0x13)
        {
            sub_82AA1270(pThis);
        }
        else if (nState != 0)
        {
            if (nState == 1)
            {
                sub_82AA11D0(pThis);
            }
            else if (2 < nState && nState == 0x12)
            {
                sub_82AA20A8(pThis);
            }
        }
    }
    else if (nState == 0x14)
    {
        sub_82AA2248(pThis);
    }
    else if (nState == 0x15)
    {
        sub_82AA1348(pThis);
    }
    else if (nState != 0x17 && nState == 0x18)
    {
        AI_MAO_Rotate_82AA13F8(pThis);
    }
    if (*(int*)(pThis + 0x10) == 2 || 0x12 < *(int*)(pThis + 0x10))
    {
        sub_82AA27E8(pThis, 0);
        sub_82AA14B8(pThis);
    }
    char* pList = pThis + 0x1C;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x24) != 0)
    {
        int* pSub = (int*)sub_82A9B2C8(pList);
        ((void(*)(void*))(*(void***)pSub)[2])(pSub);
        int nSub = (int)sub_82A9B2C8(pList);
        if (*(int*)(nSub + 0xC) == 0 && *(int*)(pThis + 4) != 0)
        {
            nSub = (int)sub_82A9B2C8(pList);
            *(int*)(nSub + 0xC) = *(int*)(pThis + 4);
        }
        sub_82A9B2A0(pList);
    }
    return 0;
}

extern unsigned sub_82A9E148(int nArg, int nIdx);
extern unsigned sub_82AA54C0(unsigned nArg, int nVal);
extern void* sub_82A99228();
extern int sub_82A99540(void* pCore, int nFlag);

// retail 82AA11D0 - PROVISIONAL name: state 1 handler; resolves the crex object, then moves to state 0x12 when ready
long long AI_MAO_StateInit_82AA11D0(char* pThis)
{
    if (*(int*)(pThis + 0x40) == 0 && *(int*)(pThis + 0x18) != 0)
    {
        unsigned nObj = sub_82A9E148(*(int*)(pThis + 0x18), 0);
        if (nObj != 0)
        {
            *(unsigned*)(pThis + 0x40) = sub_82AA54C0(nObj, *(int*)(pThis + 0x48));
        }
    }
    void* pCore = sub_82A99228();
    int nRes = sub_82A99540(pCore, 2);
    if ((nRes != 0 || *(int*)(pThis + 0x28) != 0) && *(int*)(pThis + 0x2C) == 0 && *(int*)(pThis + 0x30) == 0)
    {
        *(int*)(pThis + 0x10) = 0x12;
    }
    return 0;
}

extern const char Glob_8206140C[], Glob_82061424[];

// retail 82AA1270 - PROVISIONAL name: state 0x13 handler; tracks the download asset (+0x30) state
long long AI_MAO_StateDownload_82AA1270(char* pThis)
{
    int nAsset = *(int*)(pThis + 0x30);
    if (nAsset == 0)
    {
        *(int*)(pThis + 0x10) = 1;
        return sub_82A9B068(pThis, -397, Glob_8206140C);
    }
    int nAssetState = *(int*)(nAsset + 0x10);
    if (nAssetState != 0x13)
    {
        int nNew;
        if (nAssetState == 0x14)
        {
            nNew = 0x14;
        }
        else
        {
            if (nAssetState != 0x17)
            {
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061424, *(int*)(nAsset + 0x4C));
                return 0;
            }
            if (*(int*)(pThis + 0x38) == 1)
            {
                sub_82A9B068(pThis, -396, Glob_8207CAA8);
                nNew = 0x17;
                *(int*)(pThis + 0x30) = 0;
            }
            else
            {
                sub_82A9B068(pThis, -396, Glob_8207CAA8);
                nNew = 0x18;
            }
        }
        *(int*)(pThis + 0x10) = nNew;
    }
    return 0;
}

extern void sub_82AA5120(int nObj, int nArg);

// retail 82AA1348 - PROVISIONAL name: state 0x15 handler; releases the current asset and returns to state 2
long long AI_MAO_StateRelease_82AA1348(char* pThis)
{
    if (*(int*)(pThis + 0x2C) != 0)
    {
        sub_82AA5120(*(int*)(pThis + 0x2C), 0);
    }
    *(int*)(pThis + 0x10) = 2;
    return 0;
}

extern void sub_82A9E1A8(int nArg, int nVal);
extern const char Glob_820614E4[], Glob_820614B8[], Glob_8206147C[];

// retail 82AA14B8 - PROVISIONAL name: check the rotation limits (minimum time / frequency caps); returns 1 and enters state 0x18 when rotating
int AI_MAO_CheckRotate_82AA14B8(char* pThis)
{
    int nAsset = *(int*)(pThis + 0x2C);
    int nResult;
    if (*(int*)(pThis + 0x38) == 1 || nAsset == 0 || *(int*)(pThis + 0x40) == 0 ||
        *(short*)(*(int*)(pThis + 0x40) + 0xD8) == 0)
    {
        return 0;
    }
    nResult = 0;
    if (*(int*)(pThis + 0x10) == 2 && 1 < *(unsigned*)(pThis + 0x5C) &&
        *(unsigned*)(nAsset + 0x50) < *(unsigned*)(nAsset + 0x28))
    {
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_820614E4, *(int*)(pThis + 0x14), *(int*)(pThis + 0x48), *(int*)(nAsset + 0x44));
        nResult = 1;
    }
    int nState = *(int*)(pThis + 0x10);
    if ((nState == 2 || nState == 0x13 || nState == 0x14 || nState == 0x15) &&
        (1 < *(unsigned*)(pThis + 0x5C) || *(int*)(pThis + 0x38) == 0x10))
    {
        nAsset = *(int*)(pThis + 0x2C);
        if (*(unsigned*)(nAsset + 0x60) != 0 && *(unsigned*)(nAsset + 0x60) < *(unsigned*)(nAsset + 0x2C))
        {
            int nId = (nAsset == 0) ? 0 : *(int*)(nAsset + 0x44);
            sub_8294EF18(6, *(int*)(pThis + 0xC), Glob_820614B8, nId);
            sub_82A9E1A8(*(int*)(pThis + 0x18), *(int*)(*(int*)(pThis + 0x2C) + 0x40));
            int* pSub = *(int**)(pThis + 0x34);
            if (pSub != 0 &&
                ((int(*)(void*, int))(*(void***)pSub)[2])(pSub, *(int*)(*(int*)(pThis + 0x2C) + 0x40)) != 0)
            {
                int nId2 = (*(int*)(pThis + 0x2C) == 0) ? 0 : *(int*)(*(int*)(pThis + 0x2C) + 0x44);
                sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_8206147C, *(int*)(pThis + 0x14), *(int*)(pThis + 0x48), nId2);
            }
            if (*(int*)(pThis + 0x10) == 2)
            {
                nResult = 1;
            }
        }
    }
    if (nResult != 0)
    {
        *(int*)(pThis + 0x10) = 0x18;
    }
    return nResult;
}
