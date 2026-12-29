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

extern void sub_82A9B3B8(void* pList);
extern void sub_82A9B400(void* pList);
extern void sub_82AA0DC0(void* pThis); // base destructor body ("*REMOVED MAO: %s")
extern void* Vtbl_82061F3C;

// retail 82AA8360 - PROVISIONAL name: MAO destructor body; deletes every queued sub-object (list at +0x70, driven by +0x50) then the base
void AI_MAO_Destruct_82AA8360(char* pThis)
{
    *(void***)pThis = &Vtbl_82061F3C;
    sub_82A9B290(pThis + 0x50);
    while (*(unsigned*)(pThis + 0x58) != 0)
    {
        void** pSub = (void**)sub_82A9B2C8(pThis + 0x70);
        if (pSub != 0)
        {
            ((void(*)(void*, int))(*(void***)pSub)[0])(pSub, 1);
        }
        sub_82A9B2A0(pThis + 0x50);
    }
    sub_82A9B3B8(pThis + 0x70);
    sub_82A9B400(pThis + 0x70);
    sub_82AA0DC0(pThis);
}

extern int sub_82AA1688(void* pThis, int nAssetId); // remove asset ("Only Asset for MAO, not removing")

// retail 82AA85E0 - PROVISIONAL name: remove an asset; drops the asset count (+0x6C) and clears the current asset id (+0x68) if it was that one
int AI_MAO_RemoveAsset_82AA85E0(char* pThis, int nAssetId)
{
    if (sub_82AA1688(pThis, nAssetId) == 0)
    {
        return 0;
    }
    if (*(unsigned short*)(pThis + 0x6C) == 0)
    {
        *(unsigned short*)(pThis + 0x6C) = 0;
    }
    else
    {
        *(unsigned short*)(pThis + 0x6C) = *(unsigned short*)(pThis + 0x6C) - 1;
    }
    if (*(int*)(pThis + 0x68) == nAssetId)
    {
        *(int*)(pThis + 0x68) = 0;
    }
    return 1;
}

extern void* Vtbl_82061F64;

// retail 82AA8870 - PROVISIONAL name: MAO subclass destructor body (list at +0x6C, driven by +0x50)
void AI_MAO_Destruct_82AA8870(char* pThis)
{
    *(void***)pThis = &Vtbl_82061F64;
    sub_82A9B290(pThis + 0x50);
    while (*(unsigned*)(pThis + 0x58) != 0)
    {
        void** pSub = (void**)sub_82A9B2C8(pThis + 0x6C);
        if (pSub != 0)
        {
            ((void(*)(void*, int))(*(void***)pSub)[0])(pSub, 1);
        }
        sub_82A9B2A0(pThis + 0x50);
    }
    sub_82A9B3B8(pThis + 0x6C);
    sub_82A9B400(pThis + 0x6C);
    sub_82AA0DC0(pThis);
}

extern void* Vtbl_82061F8C;

// retail 82AA8BB8 - PROVISIONAL name: MAO subclass destructor body (list at +0x74, driven by +0x50)
void AI_MAO_Destruct_82AA8BB8(char* pThis)
{
    *(void***)pThis = &Vtbl_82061F8C;
    sub_82A9B290(pThis + 0x50);
    while (*(unsigned*)(pThis + 0x58) != 0)
    {
        void** pSub = (void**)sub_82A9B2C8(pThis + 0x74);
        if (pSub != 0)
        {
            ((void(*)(void*, int))(*(void***)pSub)[0])(pSub, 1);
        }
        sub_82A9B2A0(pThis + 0x50);
    }
    sub_82A9B3B8(pThis + 0x74);
    sub_82A9B400(pThis + 0x74);
    sub_82AA0DC0(pThis);
}

// retail 82AA8E38 - PROVISIONAL name: remove an asset (count at +0x70, current id at +0x6C)
int AI_MAO_RemoveAsset_82AA8E38(char* pThis, int nAssetId)
{
    if (sub_82AA1688(pThis, nAssetId) == 0)
    {
        return 0;
    }
    if (*(unsigned short*)(pThis + 0x70) == 0)
    {
        *(unsigned short*)(pThis + 0x70) = 0;
    }
    else
    {
        *(unsigned short*)(pThis + 0x70) = *(unsigned short*)(pThis + 0x70) - 1;
    }
    if (*(int*)(pThis + 0x6C) == nAssetId)
    {
        *(int*)(pThis + 0x6C) = 0;
    }
    return 1;
}

// retail 82AA9368 - PROVISIONAL name: remove an asset (count at +0x68, current id at +0x64)
int AI_MAO_RemoveAsset_82AA9368(char* pThis, int nAssetId)
{
    if (sub_82AA1688(pThis, nAssetId) == 0)
    {
        return 0;
    }
    if (*(unsigned short*)(pThis + 0x68) == 0)
    {
        *(unsigned short*)(pThis + 0x68) = 0;
    }
    else
    {
        *(unsigned short*)(pThis + 0x68) = *(unsigned short*)(pThis + 0x68) - 1;
    }
    if (*(int*)(pThis + 0x64) == nAssetId)
    {
        *(int*)(pThis + 0x64) = 0;
    }
    return 1;
}

extern void* Vtbl_82061FB4;

// retail 82AA90C8 - PROVISIONAL name: MAO subclass destructor body (list at +0x6C, driven by +0x50)
void AI_MAO_Destruct_82AA90C8(char* pThis)
{
    *(void***)pThis = &Vtbl_82061FB4;
    sub_82A9B290(pThis + 0x50);
    while (*(unsigned*)(pThis + 0x58) != 0)
    {
        void** pSub = (void**)sub_82A9B2C8(pThis + 0x6C);
        if (pSub != 0)
        {
            ((void(*)(void*, int))(*(void***)pSub)[0])(pSub, 1);
        }
        sub_82A9B2A0(pThis + 0x50);
    }
    sub_82A9B3B8(pThis + 0x6C);
    sub_82A9B400(pThis + 0x6C);
    sub_82AA0DC0(pThis);
}

extern void* sub_82A99598(void* pCore); // PROVISIONAL: the core's per-session asset table (list at +0x28, count at +0x30)
extern unsigned sub_82AC3D40(const char* pStr); // strlen
extern int sub_82A9ECD0(const char* pName, int nKey);
extern void sub_82AA83F8(void* pThis, int pAsset); // "ALLOCATION Failed for CMassiveAdObjectTexture.  MAO: %s"

// retail 82AA9580 - PROVISIONAL name: state handler; walks the core's asset table and creates textures for assets not yet present
void AI_MAO_StateBuildTextures_82AA9580(char* pThis)
{
    char* pTable = (char*)sub_82A99598(sub_82A99228());
    *(char**)(pThis + 0x18) = pTable;
    if (pTable != 0)
    {
        sub_82A9B290(pTable + 0x28);
        // ORIGINAL BUG: the strlen result is discarded
        sub_82AC3D40(*(const char**)(pThis + 0x14));
        while (*(int*)(*(char**)(pThis + 0x18) + 0x30) != 0)
        {
            int pAsset = (int)sub_82A9B2C8(*(char**)(pThis + 0x18) + 0x28);
            if (sub_82A9ECD0(*(const char**)(pThis + 0x14), *(int*)(pAsset + 4)) == 0)
            {
                sub_82AA83F8(pThis, pAsset);
            }
            sub_82A9B2A0(*(char**)(pThis + 0x18) + 0x28);
        }
    }
    *(int*)(pThis + 0x10) = 2;
}

extern void sub_82AA8908(void* pThis, int pAsset); // "ALLOCATION Failed for CMassiveAdObjectAudio.  MAO: %s"

// retail 82AA9630 - PROVISIONAL name: state handler; walks the core's asset table and creates Audio objects for assets not yet present
void AI_MAO_StateBuildAudio_82AA9630(char* pThis)
{
    char* pTable = (char*)sub_82A99598(sub_82A99228());
    *(char**)(pThis + 0x18) = pTable;
    if (pTable != 0)
    {
        sub_82A9B290(pTable + 0x28);
        // ORIGINAL BUG: the strlen result is discarded
        sub_82AC3D40(*(const char**)(pThis + 0x14));
        while (*(int*)(*(char**)(pThis + 0x18) + 0x30) != 0)
        {
            int pAsset = (int)sub_82A9B2C8(*(char**)(pThis + 0x18) + 0x28);
            if (sub_82A9ECD0(*(const char**)(pThis + 0x14), *(int*)(pAsset + 4)) == 0)
            {
                sub_82AA8908(pThis, pAsset);
            }
            sub_82A9B2A0(*(char**)(pThis + 0x18) + 0x28);
        }
    }
    *(int*)(pThis + 0x10) = 2;
}

extern void sub_82AA8C50(void* pThis, int pAsset); // "ALLOCATION Failed for CMassiveAdObjectVideo.  MAO: %s"

// retail 82AA96E0 - PROVISIONAL name: state handler; walks the core's asset table and creates Video objects for assets not yet present
void AI_MAO_StateBuildVideo_82AA96E0(char* pThis)
{
    char* pTable = (char*)sub_82A99598(sub_82A99228());
    *(char**)(pThis + 0x18) = pTable;
    if (pTable != 0)
    {
        sub_82A9B290(pTable + 0x28);
        // ORIGINAL BUG: the strlen result is discarded
        sub_82AC3D40(*(const char**)(pThis + 0x14));
        while (*(int*)(*(char**)(pThis + 0x18) + 0x30) != 0)
        {
            int pAsset = (int)sub_82A9B2C8(*(char**)(pThis + 0x18) + 0x28);
            if (sub_82A9ECD0(*(const char**)(pThis + 0x14), *(int*)(pAsset + 4)) == 0)
            {
                sub_82AA8C50(pThis, pAsset);
            }
            sub_82A9B2A0(*(char**)(pThis + 0x18) + 0x28);
        }
    }
    *(int*)(pThis + 0x10) = 2;
}

extern void sub_82AA9160(void* pThis, int pAsset); // "ALLOCATION Failed for CMassiveAdObjectModel.  MAO: %s"

// retail 82AA9790 - PROVISIONAL name: state handler; walks the core's asset table and creates Model objects for assets not yet present
void AI_MAO_StateBuildModel_82AA9790(char* pThis)
{
    char* pTable = (char*)sub_82A99598(sub_82A99228());
    *(char**)(pThis + 0x18) = pTable;
    if (pTable != 0)
    {
        sub_82A9B290(pTable + 0x28);
        // ORIGINAL BUG: the strlen result is discarded
        sub_82AC3D40(*(const char**)(pThis + 0x14));
        while (*(int*)(*(char**)(pThis + 0x18) + 0x30) != 0)
        {
            int pAsset = (int)sub_82A9B2C8(*(char**)(pThis + 0x18) + 0x28);
            if (sub_82A9ECD0(*(const char**)(pThis + 0x14), *(int*)(pAsset + 4)) == 0)
            {
                sub_82AA9160(pThis, pAsset);
            }
            sub_82A9B2A0(*(char**)(pThis + 0x18) + 0x28);
        }
    }
    *(int*)(pThis + 0x10) = 2;
}

extern long long AI_CZone_MoveSubscribersToMAO_82A9E950(char* pThis, void** pMAO, const char* pName);

// retail 82AA0EB0 - PROVISIONAL name: hand the subscribers named like this MAO (+0x14) to pMAO
void AI_MAO_MoveSubscribers_82AA0EB0(char* pThis, void** pMAO)
{
    if (sub_82A99598(sub_82A99228()) != 0)
    {
        char* pTable = (char*)sub_82A99598(sub_82A99228());
        AI_CZone_MoveSubscribersToMAO_82A9E950(pTable, pMAO, *(const char**)(pThis + 0x14));
    }
}

extern int sub_82A9E148(int pZone, unsigned nKey);   // PROVISIONAL: find the zone-side record for a key (todo)

// retail 82AA0F08 - PROVISIONAL name: remove nKey from the MAO's key list (+0x50, count +0x58); drop the zone record's reference count (+0x70)
int AI_MAO_RemoveKey_82AA0F08(char* pThis, unsigned nKey)
{
    if (nKey == 0)
    {
        sub_82A9B068(pThis, -600, "");
        return 0;
    }
    char* pList = pThis + 0x50;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x58) != 0)
    {
        unsigned* pItem = (unsigned*)sub_82A9B2C8(pList);
        if (*pItem == nKey)
        {
            sub_82A9B2E8(pList, *(int*)(pThis + 0x58), 1);
            int pRec = sub_82A9E148(*(int*)(pThis + 0x18), nKey);
            if (pRec != 0)
            {
                int nCount = 0;
                if (*(int*)(pRec + 0x70) != 0)
                {
                    nCount = *(int*)(pRec + 0x70) - 1;
                    *(int*)(pRec + 0x70) = nCount;
                }
                *(int*)(pRec + 0x70) = nCount;
            }
            return 1;
        }
        sub_82A9B2A0(pList);
    }
    return 0;
}

extern int sub_82AA54C0(int pRecord, int nArg);   // PROVISIONAL: todo

// retail 82AA1390 - PROVISIONAL name: resolve the MAO's current asset record (+0x2C or zone default) and cache its result at +0x40
int AI_MAO_ResolveAsset_82AA1390(char* pThis, int bForceDefault)
{
    int pRec = *(int*)(pThis + 0x2C);
    if ((pRec == 0 || bForceDefault != 0) && (pRec = sub_82A9E148(*(int*)(pThis + 0x18), 0)) == 0)
        return 0;
    *(int*)(pThis + 0x40) = sub_82AA54C0(pRec, *(int*)(pThis + 0x48));
    return 1;
}

// retail 82AA1878 - PROVISIONAL name: find a subscriber in the MAO's subscriber list (+0x1C, count +0x24); returns it or 0
unsigned AI_MAO_FindSubscriber_82AA1878(char* pThis, unsigned pSubscriber)
{
    if (pSubscriber == 0)
    {
        sub_82A9B068(pThis, -500, "");
        return 0;
    }
    char* pList = pThis + 0x1C;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x24) != 0)
    {
        if (pSubscriber == sub_82A9B2C8(pList))
            return sub_82A9B2C8(pList);
        sub_82A9B2A0(pList);
    }
    return 0;
}

extern char* sub_82A9AE30(int pObj, int nArg);                          // PROVISIONAL: fetch the object's 0x14-byte impression record (todo)
extern void sub_82AB6918(void* pDst, const void* pSrc, unsigned nSize); // memcpy

// retail 82AA1D08 - PROVISIONAL name: evaluate an impression against the record's threshold (float variant)
int AI_MAO_EvalImpressionF_82AA1D08(char* pThis, char* pEntry, char* pImpr)
{
    if (*(float*)(pImpr + 0x10) < 1e-06)
        *(unsigned*)(pImpr + 0x10) = 0x3F800000;
    int pObj = *(int*)(pEntry + 8);
    char* pRec = sub_82A9AE30(pObj, 1);
    float fLimit;
    if (*(int*)(pThis + 0x2C) == 0)
        fLimit = *(float*)(pThis + 0x60);
    else
        fLimit = *(float*)(*(int*)(pThis + 0x2C) + 0x6C);
    double dLimit = fLimit;
    *(int*)(pObj + 0x3C) = 3;
    if (*(pRec + 0xC) != 0 && *(float*)(pRec + 0x10) <= *(float*)(pImpr + 0x10) && -1e-06 < *(float*)(pRec + 0x10))
    {
        *(int*)(pObj + 0x3C) = 1;
        sub_82AB6918(pImpr, pRec, 0x14);
        if ((double)*(float*)(pRec + 0x10) <= dLimit)
        {
            *(int*)(pObj + 0x3C) = 2;
            return 1;
        }
    }
    return 0;
}

// retail 82AA1F20 - PROVISIONAL name: evaluate an impression against the record's threshold (integer variant)
int AI_MAO_EvalImpressionI_82AA1F20(char* pThis, char* pEntry, char* pImpr)
{
    int pObj = *(int*)(pEntry + 8);
    char* pRec = sub_82A9AE30(pObj, 1);
    unsigned nLimit;
    if (*(int*)(pThis + 0x2C) == 0)
        nLimit = *(unsigned*)(pThis + 0x60);
    else
        nLimit = *(unsigned short*)(*(int*)(pThis + 0x2C) + 0x66);
    *(int*)(pObj + 0x3C) = 3;
    if (pRec == 0 || *pRec == 0)
        return 0;
    *(int*)(pObj + 0x3C) = 1;
    if (*(short*)(pRec + 2) <= *(short*)(pImpr + 2))
        return 0;
    sub_82AB6918(pImpr, pRec, 0x14);
    if ((int)*(short*)(pRec + 2) < (int)(nLimit & 0xFFFF))
        return 0;
    *(int*)(pObj + 0x3C) = 2;
    return 1;
}

extern const char Glob_82061640[]; // "MAO Resume: %s"

// retail 82AA1FD0 - MAO resume: clears per-asset timestamps of every subscribed key, logs
void AI_MAO_Resume_82AA1FD0(char* pThis)
{
    if (*(char*)(pThis + 0x44) != 0)
    {
        char* pKeys = pThis + 0x50;
        sub_82A9B290(pKeys);
        while (*(int*)(pThis + 0x58) != 0)
        {
            unsigned* pKey = (unsigned*)sub_82A9B2C8(pKeys);
            int pRec = sub_82A9E148(*(int*)(pThis + 0x18), *pKey);
            if (pRec != 0)
            {
                char* pAssets = (char*)pRec + 0x30;
                sub_82A9B290(pAssets);
                while (*(int*)(pRec + 0x38) != 0)
                {
                    int pA = (int)sub_82A9B2C8(pAssets);
                    *(long long*)(pA + 0xD0) = 0;
                    pA = (int)sub_82A9B2C8(pAssets);
                    *(long long*)(pA + 0x70) = 0;
                    sub_82A9B2A0(pAssets);
                }
            }
            sub_82A9B2A0(pKeys);
        }
    }
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061640, *(int*)(pThis + 0x14));
    *(char*)(pThis + 0x44) = 0;
}

extern const char Glob_82061544[]; // "Only Asset for MAO, not removing"
extern const char Glob_82061520[]; // "%s - Asset Expired: %d Inv ID: %d"

// retail 82AA1688 - PROVISIONAL name: expire an asset key from the MAO unless it is the only one
int AI_MAO_ExpireAsset_82AA1688(char* pThis, unsigned nKey)
{
    if (*(int*)(pThis + 0x5C) == 1)
    {
        sub_8294EF18(6, *(int*)(pThis + 0xC), Glob_82061544);
    }
    else
    {
        char* pKeys = pThis + 0x50;
        sub_82A9B290(pKeys);
        unsigned nIdx = 0;
        while (*(int*)(pThis + 0x58) != 0 && nIdx < *(unsigned short*)(pThis + 0x4C))
        {
            unsigned* pKey = (unsigned*)sub_82A9B2C8(pKeys);
            if (*pKey == nKey)
            {
                AI_MAO_RemoveKey_82AA0F08(pThis, nKey);
                sub_8294EF18(6, *(int*)(pThis + 0xC), Glob_82061520, *(int*)(pThis + 0x14), nKey, *(int*)(pThis + 0x48));
                return 1;
            }
            sub_82A9B2A0(pKeys);
            nIdx++;
        }
    }
    return 0;
}

extern const char Glob_820615B8[], Glob_820615FC[]; // "New Subscriber Added To MAO, Forcing a Media Download State Change", duplicate-subscriber error

// retail 82AA18F0 - PROVISIONAL name: add a subscriber to the MAO's list
long long AI_MAO_AddSubscriber_82AA18F0(char* pThis, char* pSubscriber)
{
    if (pSubscriber == 0)
        return sub_82A9B068(pThis, -500, Glob_8207CAA8);
    if (AI_MAO_FindSubscriber_82AA1878(pThis, (unsigned)pSubscriber) != 0)
        return sub_82A9B068(pThis, -499, Glob_820615FC, *(int*)(pSubscriber + 4));
    void* pNode = sub_82ABB658(0xC);
    void* pEntry;
    if (pNode == 0)
        pEntry = 0;
    else
        pEntry = sub_82A9EF68(pNode, pSubscriber);
    sub_82A9B218(pThis + 0x1C, pEntry);
    *(char**)(pSubscriber + 8) = pThis;
    if (*(int*)(pThis + 0x10) != 0 && *(int*)(pThis + 0x10) != 1)
    {
        *(int*)(pThis + 0x10) = 0x12;
        sub_8294EF18(4, *(int*)(pThis + 0xC), Glob_820615B8);
    }
    return 0;
}

extern const char Glob_820613F4[], Glob_820613D8[]; // "No Assets for MAO: %s", "MAO: %s -> Next AssetID: %d"

// retail 82AA1070 - PROVISIONAL name: pick the next asset id after the current one (wraps to first)
int AI_MAO_NextAssetID_82AA1070(char* pThis)
{
    if (*(int*)(pThis + 0x5C) == 0)
    {
        sub_82A9B068(pThis, -397, Glob_820613F4, *(int*)(pThis + 0x14));
        *(int*)(pThis + 0x10) = 0;
        return 0;
    }
    int nCurrent = *(int*)(pThis + 0x30);
    int nResult = 0;
    if (nCurrent == 0)
    {
        nCurrent = *(int*)(pThis + 0x2C);
        if (nCurrent == 0)
            nCurrent = 0;
        else
            nCurrent = *(int*)(nCurrent + 0x40);
    }
    else
    {
        nCurrent = *(int*)(nCurrent + 0x40);
    }
    char* pList = pThis + 0x50;
    sub_82A9B290(pList);
    unsigned nIdx = 1;
    if (*(int*)(pThis + 0x2C) == 0 && *(int*)(pThis + 0x30) == 0)
    {
        if (*(int*)(pThis + 0x5C) == 0)
            goto done;
    }
    else
    {
        for (;;)
        {
            if (*(int*)(pThis + 0x58) == 0 || *(unsigned short*)(pThis + 0x4C) <= nIdx)
                goto wrap;
            int* pId = (int*)sub_82A9B2C8(pList);
            if (*pId == nCurrent)
                break;
            sub_82A9B2A0(pList);
            nIdx++;
        }
        if (**(int**)(pThis + 0x58) == 0)
            sub_82A9B290(pList);
        else
            sub_82A9B2A0(pList);
        nResult = *(int*)sub_82A9B2C8(pList);
        if (nResult != 0)
            goto done;
    wrap:
        if (*(int*)(pThis + 0x5C) == 0)
            goto done;
        sub_82A9B290(pList);
    }
    nResult = *(int*)sub_82A9B2C8(pList);
done:
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_820613D8, *(int*)(pThis + 0x14), nResult);
    return nResult;
}

extern void sub_82ABDF90(void* pDst, const void* pSrc, unsigned nSize); // memcpy
extern const char Glob_82061618[]; // "Valid Impression State for MAO: %s %d"

// retail 82AA1B80 - PROVISIONAL name: evaluate an impression, scaling its size by screen ratio
int AI_MAO_EvalImpressionScaled_82AA1B80(char* pThis, char* pEntry, char* pImpr)
{
    unsigned short nMinSize;
    float fMinCover;
    int pOwner = *(int*)(pThis + 0x2C);
    if (pOwner == 0)
    {
        nMinSize = *(unsigned short*)(pThis + 0x60);
        fMinCover = *(float*)(pThis + 0x64);
    }
    else
    {
        nMinSize = *(unsigned short*)(pOwner + 0x66);
        fMinCover = *(float*)(pOwner + 0x68);
    }
    double dMinCover = fMinCover;
    int pObj = *(int*)(pEntry + 8);
    char* pRec = sub_82A9AE30(pObj, 1);
    *(int*)(pObj + 0x3C) = 3;
    if (pRec != 0 && *pRec != 0)
    {
        int nValid = 0;
        *(int*)(pObj + 0x3C) = 1;
        double dScale = AI_MAO_GetScreenScale_82AA17D0(pThis, *(unsigned short*)(pRec + 8), *(unsigned short*)(pRec + 10));
        *(short*)(pRec + 2) = (short)(int)((double)*(short*)(pRec + 2) * dScale);
        int nLog;
        if (*(int*)(pThis + 0x2C) == 0)
            nLog = 0;
        else
            nLog = *(int*)(*(int*)(pThis + 0x2C) + 0x44);
        sub_8294EF18(7, *(int*)(pThis + 0xC), Glob_82061618, *(int*)(pThis + 0x14), nLog);
        if (dMinCover <= (double)*(float*)(pRec + 4) && (int)nMinSize <= (int)*(short*)(pRec + 2)
            && (double)*(float*)(pRec + 4) < 1.0010000467300415)
        {
            nValid = 1;
            *(int*)(pObj + 0x3C) = 2;
        }
        if ((float)*(short*)(pImpr + 2) * *(float*)(pImpr + 4) <= (float)*(short*)(pRec + 2) * *(float*)(pRec + 4))
        {
            sub_82ABDF90(pImpr, pRec, 0x14);
            return nValid;
        }
    }
    return 0;
}

// retail 82AA1DE8 - PROVISIONAL name: evaluate an impression by area (size * coverage), no screen scaling
int AI_MAO_EvalImpressionArea_82AA1DE8(char* pThis, char* pEntry, char* pImpr)
{
    unsigned short nMinSize;
    float fMinCover;
    int pOwner = *(int*)(pThis + 0x2C);
    if (pOwner == 0)
    {
        nMinSize = *(unsigned short*)(pThis + 0x64);
        fMinCover = *(float*)(pThis + 0x68);
    }
    else
    {
        nMinSize = *(unsigned short*)(pOwner + 0x66);
        fMinCover = *(float*)(pOwner + 0x68);
    }
    double dMinCover = fMinCover;
    int pObj = *(int*)(pEntry + 8);
    char* pRec = sub_82A9AE30(pObj, 1);
    *(int*)(pObj + 0x3C) = 3;
    if (pRec != 0 && *pRec != 0)
    {
        int nLog;
        if (*(int*)(pThis + 0x2C) == 0)
            nLog = 0;
        else
            nLog = *(int*)(*(int*)(pThis + 0x2C) + 0x44);
        sub_8294EF18(7, *(int*)(pThis + 0xC), Glob_82061618, *(int*)(pThis + 0x14), nLog);
        *(int*)(pObj + 0x3C) = 1;
        if ((float)*(short*)(pImpr + 2) * *(float*)(pImpr + 4) <= (float)*(short*)(pRec + 2) * *(float*)(pRec + 4))
        {
            sub_82ABDF90(pImpr, pRec, 0x14);
            if (dMinCover <= (double)*(float*)(pRec + 4) && (int)nMinSize <= (int)*(short*)(pRec + 2))
            {
                *(int*)(pObj + 0x3C) = 2;
                return 1;
            }
        }
    }
    return 0;
}

extern void* sub_82A99228();                       // (declared above in this file as well)
extern long long sub_82A99588(void* pCore);        // PROVISIONAL: current SDK time (64-bit)
extern void* sub_82ABDE40(void* pDst, int nVal, unsigned nSize); // memset
extern void sub_82AA1758(char* pThis, int nState); // PROVISIONAL: set view state
extern int AI_MAO_ReportImpressions_82AA2460(char* pThis, void* pRecord);

// retail 82AA27E8 - PROVISIONAL name: evaluate every subscriber's impression and update the MAO view state
int AI_MAO_EvaluateSubscribers_82AA27E8(char* pThis, int nForce)
{
    if (*(unsigned*)(pThis + 0x28) == 0)
        return 0;
    void* pCore = sub_82A99228();
    long long nTime = sub_82A99588(pCore);
    int pObj = *(int*)(pThis + 0x40);
    int bAny = 0;
    if (pObj != 0)
    {
        long long* pA = (long long*)(pObj + 0x70);
        if (*pA > 0 && *pA != nTime)
            *pA = 0;
        long long* pB = (long long*)(*(int*)(pThis + 0x40) + 0xD0);
        if (*pB > 0 && *pB != nTime)
            *pB = 0;
    }
    char record[0x14];
    sub_82ABDE40(record, 0, 0x14);
    char* pList = pThis + 0x1C;
    sub_82A9B290(pList);
    while (*(unsigned*)(pThis + 0x24) != 0)
    {
        if (*(char*)(pThis + 0x45) == 0 || *(int*)(sub_82A9B2C8(pList) + 0x10) != 0)
        {
            int (*pfnEval)(char*, unsigned, void*) = *(int (**)(char*, unsigned, void*))(*(int*)pThis + 0x24);
            if (pfnEval(pThis, *(unsigned*)(pThis + 0x24), record) != 0)
                bAny = 1;
        }
        sub_82A9B2A0(pList);
    }
    int nState;
    if (nForce == 0 && (record[0] != 0 || record[0xC] != 0))
        nState = (bAny != 0 ? 1 : 0) + 1;
    else
        nState = 3;
    if (nState != *(int*)(pThis + 0x3C))
        sub_82AA1758(pThis, nState);
    return AI_MAO_ReportImpressions_82AA2460(pThis, record);
}

extern int sub_82A99560(void* pCore, int nFlag);   // PROVISIONAL: query server-config flag
extern int sub_82AA1A80(char* pThis, int nArg);    // PROVISIONAL: begin asset media download (0 = will not download)
long long AI_MAOAsset_StartDownload_82AA51A8(char* pThis);  // PROVISIONAL: start download on the record
extern const char Glob_820616F4[], Glob_820616C0[], Glob_820616B0[], Glob_8206168C[], Glob_82061650[];

// retail 82AA20A8 - PROVISIONAL name: pick the asset to report and set the MAO state (0x13 downloading / 0x14 no media / 2 error)
long long AI_MAO_PrepareAsset_82AA20A8(char* pThis)
{
    void* pCore = sub_82A99228();
    if (sub_82A99560(pCore, 2) != 0)
    {
        AI_MAO_ResolveAsset_82AA1390(pThis, 1);
        *(int*)(pThis + 0x10) = 2;
        sub_8294EF18(4, *(int*)(pThis + 0xC), Glob_820616F4); // "Server Configuration: Media Download Disabled"
        return 0;
    }
    unsigned nKey = (*(unsigned (**)(char*))(*(int*)pThis + 0x20))(pThis);
    if (nKey == 0)
    {
        AI_MAO_ResolveAsset_82AA1390(pThis, 1);
        *(int*)(pThis + 0x10) = 2;
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_820616C0, *(int*)(pThis + 0x14));
        return sub_82A9B068(pThis, -397, Glob_8207CAA8);
    }
    if (*(int*)(pThis + 0x2C) == 0 && *(int*)(pThis + 0x40) == 0)
        AI_MAO_ResolveAsset_82AA1390(pThis, 1);
    if (*(int*)(pThis + 0x18) != 0)
        *(int*)(pThis + 0x30) = sub_82A9E148(*(int*)(pThis + 0x18), nKey);
    if (*(int*)(pThis + 0x30) == 0)
    {
        *(int*)(pThis + 0x10) = 2;
        // ORIGINAL BUG: tag argument missing - the format string is passed as the log tag and the MAO name as the format
        sub_8294EF18(2, (int)Glob_820616B0, (const char*)*(int*)(pThis + 0x14));
        return sub_82A9B068(pThis, -397, Glob_8206168C, nKey, *(int*)(pThis + 0x14));
    }
    int nState;
    if (sub_82AA1A80(pThis, *(int*)(*(int*)(pThis + 0x30) + 0x40)) == 0)
    {
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061650, *(int*)(*(int*)(pThis + 0x30) + 0x74), *(int*)(pThis + 0x14));
        nState = 0x14;
    }
    else
    {
        AI_MAOAsset_StartDownload_82AA51A8(*(char**)(pThis + 0x30));
        nState = 0x13;
    }
    *(int*)(pThis + 0x10) = nState;
    return 0;
}

extern int sub_82AA1AF8(char* pThis, int a, int b, int c, int d);  // PROVISIONAL: apply downloaded-media URL/size/etc. to the MAO
extern int sub_82AA54C0(int pRecord, int nArg);                    // PROVISIONAL
extern int sub_82A99540(void* pCore, int nFlag);                   // PROVISIONAL: query server-config flag
extern const char Glob_820617A0[], Glob_82061750[], Glob_82061724[], Glob_8200C490[]; // 8200C490 = "NULL"

// retail 82AA2248 - PROVISIONAL name: media download complete - promote the pending asset to current and report it
int AI_MAO_MediaDownloadComplete_82AA2248(char* pThis)
{
    char* pList = pThis + 0x1C;
    *(char*)(pThis + 0x45) = 1;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x24) != 0)
    {
        *(int*)(sub_82A9B2C8(pList) + 0x10) = 1;
        sub_82A9B2A0(pList);
    }
    if (*(int*)(pThis + 0x38) == 4 || *(int*)(pThis + 0x38) == 0x20)
    {
        sub_82A9B290(pList);
        while (*(int*)(pThis + 0x24) != 0)
        {
            char* pRec = sub_82A9AE30((int)sub_82A9B2C8(pList), 0);
            if (*pRec != 0)
                return 0;
            sub_82A9B2A0(pList);
        }
    }
    int pAsset = *(int*)(pThis + 0x30);
    *(int*)(pThis + 0x2C) = pAsset;
    *(int*)(pThis + 0x30) = 0;
    if (pAsset == 0 || *(int*)(pAsset + 0x7C) == 0)
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_820617A0, *(int*)(pThis + 0x14));
    pAsset = *(int*)(pThis + 0x2C);
    // ORIGINAL BUG: pAsset (+0x2C) may be null here; the fields are read without a check
    if (sub_82AA1AF8(pThis, *(int*)(pAsset + 0x7C), *(int*)(pAsset + 0x4C), *(int*)(pAsset + 0x48), *(int*)(pAsset + 0x40)) == 0)
    {
        sub_82A9B068(pThis, -396, Glob_8207CAA8);
        const char* pName;
        if (*(int*)(pThis + 0x2C) == 0)
            pName = Glob_8200C490;
        else
            pName = (const char*)*(int*)(*(int*)(pThis + 0x2C) + 0x74);
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061750, *(int*)(pThis + 0x14), pName);
        *(int*)(pThis + 0x2C) = 0;
        *(int*)(pThis + 0x30) = 0;
        *(int*)(pThis + 0x10) = 2;
    }
    else
    {
        int pCur = *(int*)(pThis + 0x2C);
        if (pCur != 0 || (pCur = sub_82A9E148(*(int*)(pThis + 0x18), 0)) != 0)
            *(int*)(pThis + 0x40) = sub_82AA54C0(pCur, *(int*)(pThis + 0x48));
        sub_82AA1758(pThis, 3);
        void* pCore = sub_82A99228();
        *(int*)(pThis + 0x10) = (sub_82A99540(pCore, 1) != 0) ? 2 : 0x15;
        int nAsset;
        if (*(int*)(pThis + 0x2C) == 0)
            nAsset = 0;
        else
            nAsset = *(int*)(*(int*)(pThis + 0x2C) + 0x44);
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061724, *(int*)(pThis + 0x14), nAsset);
    }
    return 0;
}

extern __int64 sub_82A99590(void* pCore);              // PROVISIONAL: core clock (64-bit ms)
extern int sub_82A99560(void* pCore, int nMask);       // PROVISIONAL: core flag test
extern void sub_82AA78C0(void* pMao, __int64 nDuration);
extern void sub_82AA5430(void* pObj, int nTime);
extern void sub_82AA1758(void* pThis, int nArg);
extern const char Glob_8206183C[]; // "Record Duration: %d"
extern const char Glob_82061834[]; // "IMPR"
extern const char Glob_8206182C[]; // "VIEW"
extern const char Glob_820E86D8[];
extern const char Glob_820617C8[]; // "%s %s ID: %d Crex: %d Ang: %1.2f Size: %d Fall: %1.2f Tran: %d Dur: [C: %d T: %d S: %d] - %I64d\n"

// retail 82AA2460 - PROVISIONAL name: accumulate one impression/view record into the MAO's stats block (+0xE0 of the object at +0x40)
long long AI_MAO_RecordImpression_82AA2460(char* pThis, char* pEvent)
{
    if (pEvent == 0)
        return sub_82A9B068(pThis, -393, Glob_8207CAA8);
    if (*(int*)(pThis + 0x40) == 0 || *(int*)(*(int*)(pThis + 0x40) + 0xE0) == 0)
        return -393;

    void* pCore = sub_82A99228();
    __int64 nNow = sub_82A99590(pCore);
    if (sub_82A99560(sub_82A99228(), 0x400) != 0)
    {
        char* pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
        *(int*)(pStats + 0x18) = 0;
        pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
        *(float*)(pStats + 0x20) = 0.0f;
        pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
        *(float*)(pStats + 0x28) = 0.0f;
        pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
        *(short*)(pStats + 0x24) = 0;
        pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
        *(short*)(pStats + 0x1C) = 0;
        pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
        *(short*)(pStats + 0x2C) = 0;
        pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
        *(int*)(pStats + 0x30) = 0;
        pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
        *(__int64*)(pStats + 0x50) = 0;
        return 0;
    }

    __int64 nDuration = 0;
    char* pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(float*)(pStats + 0x20) = *(float*)(pEvent + 4) + *(float*)(pStats + 0x20);
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(int*)(pStats + 0x18) = (int)*(short*)(pEvent + 2) + *(int*)(pStats + 0x18);
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(float*)(pStats + 0x28) = *(float*)(pEvent + 0x10) + *(float*)(pStats + 0x28);
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(short*)(pStats + 0x24) = *(short*)(pStats + 0x24) + 1;
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(short*)(pStats + 0x1C) = *(short*)(pStats + 0x1C) + 1;
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(short*)(pStats + 0x2C) = *(short*)(pStats + 0x2C) + 1;
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    if (*(__int64*)(pStats + 0x40) == 0)
        *(__int64*)(pStats + 0x40) = nNow;
    __int64 nPrev = *(__int64*)(*(char**)(*(char**)(pThis + 0x40) + 0xE0) + 0x50);
    if (nPrev != 0)
        nDuration = nNow - nPrev;
    int nDur32 = (int)nDuration;
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(int*)(pStats + 0x30) = nDur32 + *(int*)(pStats + 0x30);
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(int*)(pStats + 0x34) = *(int*)(pStats + 0x34) + nDur32;
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    *(int*)(pStats + 0x38) = nDur32 + *(int*)(pStats + 0x38);
    if (*(int*)(*(char**)(*(char**)(pThis + 0x40) + 0xE0) + 0x14) == 1)
        sub_82AA78C0(*(void**)(pThis + 0x40), nDuration);
    sub_8294EF18(7, *(int*)(pThis + 0xC), Glob_8206183C, nDuration);
    *(__int64*)(*(char**)(*(char**)(pThis + 0x40) + 0xE0) + 0x50) = nNow;
    *(__int64*)(*(char**)(*(char**)(pThis + 0x40) + 0xE0) + 0x48) = nNow;

    int nCrex = 0;
    if (*(int*)(pThis + 0x2C) != 0)
        nCrex = *(int*)(*(char**)(pThis + 0x2C) + 0x44);
    int nType = *(int*)(*(char**)(*(char**)(pThis + 0x40) + 0xE0) + 0x14);
    const char* pType;
    if (nType == 1)
        pType = Glob_82061834;
    else if (nType == 2)
        pType = Glob_8206182C;
    else
        pType = Glob_820E86D8;
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    sub_8294EF18(6, *(int*)(pThis + 0xC), Glob_820617C8, pType, *(int*)(pThis + 0x14), *(int*)(pThis + 0x48), nCrex,
                 (double)(*(float*)(pStats + 0x20) / (float)*(unsigned short*)(pStats + 0x24)),
                 *(unsigned*)(pStats + 0x18) / *(unsigned short*)(pStats + 0x1C),
                 (double)(*(float*)(pStats + 0x28) / (float)*(unsigned short*)(pStats + 0x2C)),
                 (int)*(unsigned short*)(pStats + 0x58), *(int*)(pStats + 0x30), *(int*)(pStats + 0x34),
                 *(int*)(pStats + 0x38), nDuration);
    pStats = *(char**)(*(char**)(pThis + 0x40) + 0xE0);
    if ((*(unsigned short*)(pStats + 0x1C) > 40000 || *(unsigned short*)(pStats + 0x24) > 40000
         || *(unsigned short*)(pStats + 0x2C) > 40000) && *(int*)(pThis + 0x2C) != 0)
    {
        sub_82AA5430(*(void**)(pThis + 0x2C), *(int*)(pThis + 0x48));
        sub_82AA1758(pThis, *(int*)(pThis + 0x3C));
    }
    return 0;
}

#include <string.h>
// retail 82A9AE30 - PROVISIONAL name: save the 0x14-byte impression state block (+0x14) to the backup copy (+0x28), optionally clearing the original
void AI_MAO_SaveImpressionState_82A9AE30(char* pThis, int bClear)
{
    memcpy(pThis + 0x28, pThis + 0x14, 0x14);
    if (bClear != 0)
        memset(pThis + 0x14, 0, 0x14);
}

extern void (*g_pfnRequestFree)(void*); // retail 82BA37F0

// retail 82AA5120 - PROVISIONAL name: drop one reference (+0x70); free the cached buffer (+0x7C) on zero or when forced
void AI_MAO_ReleaseCachedBuffer_82AA5120(char* pThis, int bForce)
{
    if (*(int*)(pThis + 0x70) == 0)
        *(int*)(pThis + 0x70) = 0;
    else
        *(int*)(pThis + 0x70) = *(int*)(pThis + 0x70) - 1;
    if ((bForce != 0 || *(int*)(pThis + 0x70) == 0) && *(void**)(pThis + 0x7C) != 0) {
        g_pfnRequestFree(*(void**)(pThis + 0x7C));
        *(int*)(pThis + 0x7C) = 0;
    }
}

extern void* sub_82AA79E0(void* pRecord, void* pOwner, int nValue, void* pArg); // CMassiveRecord ctor

// retail 82AA5430 - PROVISIONAL name: create a CMassiveRecord (0xF8) for this MAO and append it to the record list at +0x30
void* AI_MAO_CreateRecord_82AA5430(char* pThis, void* pArg)
{
    void* pRecord = 0;
    void* pMem = sub_82ABB658(0xF8);
    if (pMem != 0)
        pRecord = sub_82AA79E0(pMem, pThis, *(int*)(pThis + 0x44), pArg);
    void* pNode = 0;
    pMem = sub_82ABB658(0xC);
    if (pMem != 0)
        pNode = sub_82A9EF68(pMem, pRecord);
    sub_82A9B218(pThis + 0x30, pNode);
    return pRecord;
}

// retail 82AA6A30 - PROVISIONAL name: append every entry of the list at +0x64 to the caller-supplied list
void AI_Massive_CopyListInto_82AA6A30(char* pThis, void* pDestList)
{
    if (pDestList != 0) {
        sub_82A9B290(pDestList);
        char* pSrc = pThis + 0x64;
        sub_82A9B290(pSrc);
        while (*(int*)(pThis + 0x6C) != 0) {
            void* pNode = 0;
            void* pMem = sub_82ABB658(0xC);
            if (pMem != 0) {
                unsigned nItem = sub_82A9B2C8(pSrc);
                pNode = sub_82A9EF68(pMem, (void*)nItem);
            }
            sub_82A9B218(pDestList, pNode);
            sub_82A9B2A0(pSrc);
        }
    }
}

// retail 82AA6AB8 - PROVISIONAL name: append every entry of the list at +0x50 to the caller-supplied list, stamping +0x18 of the current entry
void AI_Massive_CopyListInto_82AA6AB8(char* pThis, void* pDestList, int nValue)
{
    if (pDestList != 0) {
        sub_82A9B290(pDestList);
        char* pSrc = pThis + 0x50;
        sub_82A9B290(pSrc);
        while (*(int*)(pThis + 0x58) != 0) {
            void* pNode = 0;
            void* pMem = sub_82ABB658(0xC);
            if (pMem != 0) {
                unsigned nItem = sub_82A9B2C8(pSrc);
                pNode = sub_82A9EF68(pMem, (void*)nItem);
            }
            sub_82A9B218(pDestList, pNode);
            *(int*)(sub_82A9B2C8(pDestList) + 0x18) = nValue;
            sub_82A9B2A0(pSrc);
        }
    }
}

extern void* Vtbl_82061E10;
extern void sub_82A9FCA8(void* pThis);

// retail 82AA5798 - PROVISIONAL name: destructor body of the CMassiveAsset-derived object (vtable 82061E10)
void AI_MassiveAsset_Destruct_82AA5798(int* pThis)
{
    *(void***)pThis = &Vtbl_82061E10;
    sub_8294EF18(5, pThis[3], "*REMOVED ASSET: %d", pThis[0x10]);
    if (pThis[0x1D] != 0) {
        g_pfnRequestFree((void*)pThis[0x1D]);
        pThis[0x1D] = 0;
    }
    if (pThis[0x1E] != 0) {
        g_pfnRequestFree((void*)pThis[0x1E]);
        pThis[0x1E] = 0;
    }
    char* pList = (char*)(pThis + 0xC);
    sub_82A9B290(pList);
    while (pThis[0xE] != 0) {
        int** pItem = (int**)sub_82A9B2C8(pList);
        if (pItem != 0)
            ((void(*)(void*, int))(*(void***)pItem)[0])(pItem, 1);
        sub_82A9B2A0(pList);
    }
    sub_82A9B3B8(pList);
    AI_MAO_ReleaseCachedBuffer_82AA5120((char*)pThis, 1);
    sub_82A9B400(pList);
    sub_82A9FCA8(pThis);
}

extern void* Vtbl_82061368;
extern void AI_CMassiveObject_Destruct_82A9AFD0(char* pThis);

// retail 82AA0DC0 - PROVISIONAL name: CMassiveAdObject (MAO) destructor body (vtable 82061368)
void AI_MAO_DestructBody_82AA0DC0(int* pThis)
{
    *(void***)pThis = &Vtbl_82061368;
    sub_8294EF18(5, pThis[3], "*REMOVED MAO: %s", pThis[5]);
    if (pThis[5] != 0) {
        g_pfnRequestFree((void*)pThis[5]);
        pThis[5] = 0;
    }
    char* pKeys = (char*)(pThis + 0x14);
    sub_82A9B290(pKeys);
    while (pThis[0x16] != 0) {
        g_pfnRequestFree((void*)sub_82A9B2C8(pKeys));
        sub_82A9B2A0(pKeys);
    }
    sub_82A9B3B8(pKeys);
    char* pAssets = (char*)(pThis + 7);
    sub_82A9B290(pAssets);
    while (pThis[9] != 0) {
        *(int*)(sub_82A9B2C8(pAssets) + 8) = 0;
        sub_82A9B2A0(pAssets);
    }
    sub_82A9B3B8(pAssets);
    sub_82A9B400(pKeys);
    sub_82A9B400(pAssets);
    AI_CMassiveObject_Destruct_82A9AFD0((char*)pThis);
}

extern const char Glob_8205FE68[], Glob_8205FF04[], Glob_8205FECC[], Glob_8205FEF0[];
// 8205FE68 "CMassiveAdObjectSubscriber", 8205FF04 "*REMOVED MAO SUB: %s", 8205FECC "Removing From ZoneManager (presub)", 8205FEF0 "Removing From MAO"
extern void* Vtbl_8205FEC0;
extern long long AI_MAO_RemoveSubscriber_82AA19D0(char* pThis, unsigned nSubscriber);
extern long long AI_CZone_RemoveSubscriber_82A9E030(char* pThis, unsigned pSubscriber);

// retail 82A9ACF8 - PROVISIONAL name: CMassiveAdObjectSubscriber destructor body (vtable 8205FEC0): unsubscribe from its MAO or the zone manager, free the name
void AI_MAOSubscriber_DestructBody_82A9ACF8(int* pThis)
{
    *(void***)pThis = &Vtbl_8205FEC0;
    sub_8294EF18(5, (int)Glob_8205FE68, Glob_8205FF04, pThis[1]);
    char* pMao = (char*)pThis[2];
    if (pMao == 0) {
        if (sub_82A99228() != 0) {
            if (sub_82A99598(sub_82A99228()) != 0) {
                sub_8294EF18(5, (int)Glob_8205FE68, Glob_8205FECC);
                char* pSession = (char*)sub_82A99598(sub_82A99228());
                AI_CZone_RemoveSubscriber_82A9E030(pSession, (unsigned)pThis);
            }
        }
    } else {
        sub_8294EF18(5, (int)Glob_8205FE68, Glob_8205FEF0);
        AI_MAO_RemoveSubscriber_82AA19D0(pMao, (unsigned)pThis);
    }
    if (pThis[1] != 0) {
        g_pfnRequestFree((void*)pThis[1]);
        pThis[1] = 0;
    }
}

// retail 82AA8D50 - PROVISIONAL name: advance the cycling ad-slot iterator (+0x4C count, +0x50 list, +0x6C current, +0x70 index)
int AI_MAO_AdvanceSlot_82AA8D50(char* pThis)
{
    if (*(unsigned short*)(pThis + 0x4C) == 0 || *(int*)(pThis + 0x5C) == 0)
        return 0;
    char* pList = pThis + 0x50;
    sub_82A9B290(pList);
    if (*(int*)(pThis + 0x6C) != 0 && *(unsigned short*)(pThis + 0x4C) >= 2)
    {
        unsigned nIdx = 1;
        bool bWrap = true;
        while (*(int*)(pThis + 0x58) != 0 && nIdx < *(unsigned short*)(pThis + 0x4C))
        {
            int* pItem = (int*)sub_82A9B2C8(pList);
            if (*pItem == *(int*)(pThis + 0x6C))
            {
                sub_82A9B2A0(pList);
                *(short*)(pThis + 0x70) = *(short*)(pThis + 0x70) + 1;
                if (*(int*)(pThis + 0x58) != 0)
                    bWrap = false;
                break;
            }
            sub_82A9B2A0(pList);
            nIdx = (unsigned short)(nIdx + 1);
        }
        if (bWrap)
        {
            sub_82A9B290(pList);
            *(short*)(pThis + 0x70) = 0;
        }
    }
    int* pCur = (int*)sub_82A9B2C8(pList);
    *(int*)(pThis + 0x6C) = *pCur;
    return *pCur;
}

// retail 82AA84F8 - PROVISIONAL name: advance the cycling ad-slot iterator (+0x4C count, +0x50 list, +0x68 current, +0x6C index)
int AI_MAO_AdvanceSlot_82AA84F8(char* pThis)
{
    if (*(unsigned short*)(pThis + 0x4C) == 0 || *(int*)(pThis + 0x5C) == 0)
        return 0;
    char* pList = pThis + 0x50;
    sub_82A9B290(pList);
    if (*(int*)(pThis + 0x68) != 0 && *(unsigned short*)(pThis + 0x4C) >= 2)
    {
        unsigned nIdx = 1;
        bool bWrap = true;
        while (*(int*)(pThis + 0x58) != 0 && nIdx < *(unsigned short*)(pThis + 0x4C))
        {
            int* pItem = (int*)sub_82A9B2C8(pList);
            if (*pItem == *(int*)(pThis + 0x68))
            {
                sub_82A9B2A0(pList);
                *(short*)(pThis + 0x6C) = *(short*)(pThis + 0x6C) + 1;
                if (*(int*)(pThis + 0x58) != 0)
                    bWrap = false;
                break;
            }
            sub_82A9B2A0(pList);
            nIdx = (unsigned short)(nIdx + 1);
        }
        if (bWrap)
        {
            sub_82A9B290(pList);
            *(short*)(pThis + 0x6C) = 0;
        }
    }
    int* pCur = (int*)sub_82A9B2C8(pList);
    *(int*)(pThis + 0x68) = *pCur;
    return *pCur;
}

// retail 82AA8A18 - PROVISIONAL name: advance the cycling ad-slot iterator (+0x4C count, +0x50 list, +0x64 current, +0x68 index)
int AI_MAO_AdvanceSlot_82AA8A18(char* pThis)
{
    if (*(unsigned short*)(pThis + 0x4C) == 0 || *(int*)(pThis + 0x5C) == 0)
        return 0;
    char* pList = pThis + 0x50;
    sub_82A9B290(pList);
    if (*(int*)(pThis + 0x64) != 0 && *(unsigned short*)(pThis + 0x4C) >= 2)
    {
        unsigned nIdx = 1;
        bool bWrap = true;
        while (*(int*)(pThis + 0x58) != 0 && nIdx < *(unsigned short*)(pThis + 0x4C))
        {
            int* pItem = (int*)sub_82A9B2C8(pList);
            if (*pItem == *(int*)(pThis + 0x64))
            {
                sub_82A9B2A0(pList);
                *(short*)(pThis + 0x68) = *(short*)(pThis + 0x68) + 1;
                if (*(int*)(pThis + 0x58) != 0)
                    bWrap = false;
                break;
            }
            sub_82A9B2A0(pList);
            nIdx = (unsigned short)(nIdx + 1);
        }
        if (bWrap)
        {
            sub_82A9B290(pList);
            *(short*)(pThis + 0x68) = 0;
        }
    }
    int* pCur = (int*)sub_82A9B2C8(pList);
    *(int*)(pThis + 0x64) = *pCur;
    return *pCur;
}

// retail 82AA9270 - PROVISIONAL name: CMAO vtable 82061FB4 slot 8; advance the cycling iterator (+0x4C count, +0x50 list, +0x64 current, +0x68 index)
int AI_MAO_AdvanceSlot_82AA9270(char* pThis)
{
    if (*(unsigned short*)(pThis + 0x4C) == 0)
        return 0;
    char* pList = pThis + 0x50;
    sub_82A9B290(pList);
    if (*(int*)(pThis + 0x64) != 0 && *(unsigned short*)(pThis + 0x4C) >= 2)
    {
        unsigned nIdx = 1;
        for (;;)
        {
            if (*(int*)(pThis + 0x58) == 0 || nIdx >= *(unsigned short*)(pThis + 0x4C))
            {
                sub_82A9B290(pList);
                break;
            }
            nIdx = (unsigned short)(nIdx + 1);
            if (*(int*)sub_82A9B2C8(pList) == *(int*)(pThis + 0x64))
            {
                sub_82A9B2A0(pList);
                if ((++*(short*)(pThis + 0x68), *(int*)(pThis + 0x58)) == 0)
                {
                    sub_82A9B290(pList);
                    *(short*)(pThis + 0x68) = 0;
                }
                break;
            }
            sub_82A9B2A0(pList);
        }
    }
    else if (*(int*)(pThis + 0x5C) == 0)
        return 0;
    int* pCur = (int*)sub_82A9B2C8(pList);
    *(int*)(pThis + 0x64) = *pCur;
    return *pCur;
}

// retail 82A9ABB0 - PROVISIONAL name: CMassiveAdObjectSubscriber constructor (vtable 8205FEC0); registers with the MAO or the session's zone manager
extern int AI_CZone_FindMAO_82A9E0B8(char* pThis, const char* pName);
extern long long AI_CZone_AddSubscriber_82A9DFB0(char* pThis, unsigned pSubscriber);
extern const char Glob_8205FE84[], Glob_8205FEAC[]; // "ALLOCATION Failed for Subscriber name.", "*ADDED MAO SUB: %s"
extern void* (*g_pfnRequestAlloc)(int);              // retail 82BA37F4
extern void sub_82AB6918(void* pDst, const void* pSrc, unsigned nSize); // memcpy
#include <string.h>

int* AI_MAOSubscriber_Construct_82A9ABB0(int* pThis, const char* pName)
{
    *(void***)pThis = &Vtbl_8205FEC0;
    pThis[2] = 0;
    pThis[4] = 0;
    pThis[0xF] = 0;
    pThis[1] = 0;
    pThis[3] = 0;
    if (sub_82A99228() == 0)
    {
        pThis[3] = -200;
        return pThis;
    }
    if (pName == 0 || sub_82AC3D40(pName) < 2)
    {
        pThis[3] = -500;
        return pThis;
    }
    int nLen = (int)sub_82AC3D40(pName) + 1;
    char* pBuf = (char*)g_pfnRequestAlloc(nLen);
    pThis[1] = (int)pBuf;
    int nLevel;
    const char* pFmt;
    if (pBuf == 0)
    {
        pThis[3] = -99;
        nLevel = 2;
        pFmt = Glob_8205FE84;
    }
    else
    {
        sub_82AB6918(pBuf, pName, nLen);
        memset(pThis + 5, 0, 0x14);
        char* pSession = (char*)sub_82A99598(sub_82A99228());
        if (pSession == 0)
        {
            pThis[3] = -191;
            return pThis;
        }
        char* pMao = (char*)AI_CZone_FindMAO_82A9E0B8(pSession, pName);
        if (pMao != 0)
            (*(void (**)(char*, int*))(*(int*)pMao + 0x1C))(pMao, pThis);
        else
        {
            AI_CZone_AddSubscriber_82A9DFB0((char*)sub_82A99598(sub_82A99228()), (unsigned)pThis);
        }
        nLevel = 5;
        pFmt = Glob_8205FEAC;
    }
    sub_8294EF18(nLevel, (int)Glob_8205FE68, pFmt, pName);
    return pThis;
}

// retail 82A9AE80 - PROVISIONAL name: write a downloaded asset blob to "<game path><id>_<name><ext>" (name = string at +4) (ext chosen from the asset type)
extern int sub_82ABD620(char* pBuf, int nSize, const char* pFmt, ...); // _snprintf
#include <stdio.h>
// retail 82A9ED80 (PROVISIONAL name): fopen that tolerates a null path
void* sub_82A9ED80(const char* pPath, const char* pMode)
{
    if (pPath == 0)
        return 0;
    return fopen(pPath, pMode);
}
// retail 82A9EDB0 (PROVISIONAL name): fwrite that tolerates a null file (returns 0)
unsigned sub_82A9EDB0(const void* pData, unsigned nElem, unsigned nCount, void* pFile)
{
    if (pFile == 0)
        return 0;
    return fwrite(pData, nElem, nCount, (FILE*)pFile);
}
// retail 82A9EDA0 (PROVISIONAL name): fflush that tolerates a null file
int sub_82A9EDA0(void* pFile)
{
    if (pFile == 0)
        return 0;
    return fflush((FILE*)pFile);
}
// retail 82A9ED90 (PROVISIONAL name): fclose that tolerates a null file
int sub_82A9ED90(void* pFile)
{
    if (pFile == 0)
        return 0;
    return fclose((FILE*)pFile);
}
extern const char* g_pszGamePath_82BA36D8;                             // retail 82BA36D8
extern const char Glob_8205FF1C[], Glob_8205FF28[], Glob_8205FF30[], Glob_8205FF38[], Glob_8205FF40[], Glob_8205FF48[], Glob_8205FF50[];
extern const char Glob_8207EF94[], Glob_820A3AD0[], Glob_820A3EE0[], Glob_820C7788[];
// 8205FF1C "%s%d_%s%s", FF28 ".wav", FF30 ".3ds", FF38 ".tga", FF40 ".jpg", FF48 ".gif", FF50 ".png", 8207EF94 ".bin", 820A3AD0 ".bmp", 820A3EE0 ".dds", 820C7788 "wb"

int AI_MAOAsset_WriteCacheFile_82A9AE80(char* pThis, const void* pData, unsigned nSize, unsigned nType, int nId)
{
    char szPath[0x100];
    if (pData == 0)
        return 1;
    const char* pExt = 0;
    if (nType <= 5)
    {
        if (nType == 5)
            pExt = Glob_8205FF38;
        else if (nType == 0)
            pExt = 0;
        else if (nType == 1)
            pExt = Glob_8205FF40;
        else if (nType < 3)
            pExt = Glob_8205FF48;
        else if (nType == 3)
            pExt = Glob_8205FF50;
        else
            pExt = Glob_820A3AD0;
    }
    else if (nType == 6 || nType == 7)
        pExt = Glob_820A3EE0;
    else if (nType > 0x14 && nType < 0x18)
        pExt = Glob_820A3AD0;
    else if (nType == 0x801)
        pExt = Glob_8205FF28;
    else if (nType == 0x1002)
        pExt = Glob_8205FF30;
    else
        pExt = Glob_8207EF94;
    sub_82ABD620(szPath, 0x100, Glob_8205FF1C, g_pszGamePath_82BA36D8, nId, *(const char**)(pThis + 4), pExt);
    void* pFile = sub_82A9ED80(szPath, Glob_820C7788);
    if (pFile != 0)
    {
        sub_82A9EDB0(pData, 1, nSize, pFile);
        sub_82A9EDA0(pFile);
        sub_82A9ED90(pFile);
    }
    return 1;
}

// retail 82AA51A8 - PROVISIONAL name: submit the asset download request for this record
extern void* sub_82A9EF90(unsigned nSize); // node/object allocator
extern int sub_82A9B028(void* pThis, int nName);
extern void* sub_82AA8078(void* pMem);
extern long long AI_CRequestAsset_Create_82AA81A0(char* pThis, void* pBuffer, const char* pUrl, const void* pKey, int nSize);
extern long long sub_82A9C180(void* pRequest);
long long AI_MAOAsset_StartDownload_82AA51A8(char* pThis)
{
    long long nResult;
    if (*(int*)(pThis + 0x10) == 0x13 || *(int*)(pThis + 0x7C) != 0 || *(int*)(pThis + 0x70) != 0)
    {
        nResult = 0;
        *(int*)(pThis + 0x10) = 0x13;
        *(int*)(pThis + 0x70) = *(int*)(pThis + 0x70) + 1;
        return nResult;
    }
    if (*(int*)(pThis + 0x4C) == 0)
    {
        nResult = -595;
    }
    else if (sub_82A9B028(pThis, *(int*)(pThis + 0x74)) == 0)
    {
        nResult = -597;
    }
    else if (*(int*)(pThis + 0x78) != 0)
    {
        void* pMem = sub_82A9EF90(0x58);
        void* pReq = pMem ? sub_82AA8078(pMem) : 0;
        if (pReq == 0)
        {
            *(int*)(pThis + 0x10) = 0;
            return -99;
        }
        AI_CRequestAsset_Create_82AA81A0((char*)pReq, pThis, *(const char**)(pThis + 0x74), *(const void**)(pThis + 0x78), *(int*)(pThis + 0x4C));
        nResult = sub_82A9C180(pReq);
        if ((int)nResult != 0)
        {
            *(int*)(pThis + 0x10) = 0;
            return nResult;
        }
        *(int*)(pThis + 0x10) = 0x13;
        *(int*)(pThis + 0x70) = *(int*)(pThis + 0x70) + 1;
        return nResult;
    }
    else
    {
        nResult = -596;
    }
    return sub_82A9B068(pThis, (int)nResult, Glob_8207CAA8);
}

// retail 82AA0C78 - CMassiveAsset::CMassiveAsset(name, id, type, session) (base of the texture/audio/video/model asset ctors)
extern void AI_CMassiveBaseObject_Construct_82A9B0C0(int* pThis, const char* pName);
extern const char Glob_82061390[], Glob_8206132C[], Glob_82061358[];
extern void* (*g_pfnRequestAlloc)(int);      // retail 82BA37F4
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
char* AI_CMassiveAsset_Construct_82AA0C78(char* pThis, const char* pName, int nId, int nType, int pSession)
{
    AI_CMassiveBaseObject_Construct_82A9B0C0((int*)pThis, Glob_82061390);
    *(int*)(pThis + 0x18) = pSession;
    *(int*)(pThis + 0x14) = 0;
    *(void***)pThis = &Vtbl_82061368;
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    *(int*)(pThis + 0x28) = 0;
    *(int*)(pThis + 0x2C) = 0;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x38) = nType;
    *(int*)(pThis + 0x3C) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(char*)(pThis + 0x44) = 0;
    *(char*)(pThis + 0x45) = 0;
    *(int*)(pThis + 0x48) = nId;
    *(short*)(pThis + 0x4C) = 0;
    *(int*)(pThis + 0x50) = 0;
    *(int*)(pThis + 0x54) = 0;
    *(int*)(pThis + 0x58) = 0;
    *(int*)(pThis + 0x5C) = 0;
    if (sub_82A9B028(pThis, (int)pName) == 0)
    {
        sub_82A9B068(pThis, -400, Glob_8207CAA8);
    }
    else
    {
        unsigned nLen = sub_82AC3D40(pName) + 1;
        char* pCopy = (char*)g_pfnRequestAlloc((int)nLen);
        *(char**)(pThis + 0x14) = pCopy;
        if (pCopy == 0)
        {
            sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_8206132C);
            *(int*)(pThis + 0x10) = 0;
        }
        else
        {
            sub_82AB6918(pCopy, pName, nLen);
            if (pSession == 0)
            {
                *(void**)(pThis + 0x18) = (void*)sub_82A99598(sub_82A99228());
            }
            sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061358, pName);
        }
    }
    return pThis;
}

// retail 82AA5A18 - PROVISIONAL name: CMassiveAdObjectTexture ctor (caller: texture factory 82AA83F8)
extern const char Glob_820627E0[];
extern char Vtbl_82061E9C[], Vtbl_82061EEC[];
char* AI_CMassiveAdObjectTexture_Construct_82AA5A18(char* pThis, const char* pName, int nId, unsigned short nValue, float fValue, int nType, int nSession)
{
    AI_CMassiveAsset_Construct_82AA0C78(pThis, pName, nId, nType, nSession);
    *(float*)(pThis + 0x64) = fValue;
    *(unsigned short*)(pThis + 0x60) = nValue;
    *(char**)pThis = Vtbl_82061E9C;
    return pThis;
}

// retail 82AA5A80 - PROVISIONAL name: CMassiveAdObjectVideo ctor (caller: video factory 82AA8C50)
char* AI_CMassiveAdObjectVideo_Construct_82AA5A80(char* pThis, const char* pName, int nId, unsigned short nValue, float fValue1, float fValue2, int nType, int nSession)
{
    AI_CMassiveAsset_Construct_82AA0C78(pThis, pName, nId, nType, nSession);
    *(float*)(pThis + 0x60) = fValue2;
    *(float*)(pThis + 0x68) = fValue1;
    *(unsigned short*)(pThis + 0x64) = nValue;
    *(char**)pThis = Vtbl_82061EEC;
    return pThis;
}

// retail 82AA5B48 - PROVISIONAL name: CMassiveAsset subtype ctor (vtable 82061F64)
// ORIGINAL BUG: the float at +0x60 is read before the base ctor runs (uninitialised) and written back; the unused arg is ignored
char* AI_CMassiveAsset_ConstructSubtypeA_82AA5B48(char* pThis, const char* pName, int nId, int nUnused, int nType, int nSession)
{
    float fOld = *(float*)(pThis + 0x60);
    AI_CMassiveAsset_Construct_82AA0C78(pThis, pName, nId, nType, nSession);
    *(float*)(pThis + 0x60) = fOld;
    *(void***)pThis = &Vtbl_82061F64;
    *(int*)(pThis + 0x64) = 0;
    *(short*)(pThis + 0x68) = 0;
    *(int*)(pThis + 0x6C) = 0;
    *(int*)(pThis + 0x70) = 0;
    *(int*)(pThis + 0x74) = 0;
    *(int*)(pThis + 0x78) = 0;
    return pThis;
}

// retail 82AA5C58 - PROVISIONAL name: CMassiveAsset subtype ctor (vtable 82061FB4)
// ORIGINAL BUG: the word at +0x60 is read before the base ctor runs (uninitialised); its low 16 bits are written back
char* AI_CMassiveAsset_ConstructSubtypeB_82AA5C58(char* pThis, const char* pName, int nId, int nUnused, int nType, int nSession)
{
    unsigned nOld = *(unsigned*)(pThis + 0x60);
    AI_CMassiveAsset_Construct_82AA0C78(pThis, pName, nId, nType, nSession);
    *(unsigned*)(pThis + 0x60) = nOld & 0xFFFF;
    *(void***)pThis = &Vtbl_82061FB4;
    *(int*)(pThis + 0x64) = 0;
    *(short*)(pThis + 0x68) = 0;
    *(int*)(pThis + 0x6C) = 0;
    *(int*)(pThis + 0x70) = 0;
    *(int*)(pThis + 0x74) = 0;
    *(int*)(pThis + 0x78) = 0;
    return pThis;
}

// retail 82AA83F8 - PROVISIONAL name: clone this texture asset into a new CMassiveAdObjectTexture and register it
extern int AI_MAO_AssetIDAdd_82AA0FC8(char* pThis, unsigned nAssetId);
char* AI_CMassiveAdObjectTexture_Create_82AA83F8(char* pThis, void* pData)
{
    char* pNew;
    void* pMem = sub_82A9EF90(0x68);
    if (pMem != 0)
        pNew = AI_CMassiveAdObjectTexture_Construct_82AA5A18((char*)pMem, *(const char**)(pThis + 0x14), *(int*)(pThis + 0x48),
                                                              *(unsigned short*)(pThis + 0x60), *(float*)(pThis + 0x64), *(int*)(pThis + 0x38), 0);
    else
        pNew = 0;
    if (pNew == 0)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_820627E0, *(int*)(pThis + 0x14));
        *(int*)(pThis + 0x10) = 0;
        return 0;
    }
    *(char**)(pNew + 0x34) = pThis;
    int nId = ((int (*)(char*))(*(void***)pThis)[8])(pThis);
    *(int*)(pThis + 0x68) = nId;
    AI_MAO_AssetIDAdd_82AA0FC8(pNew, (unsigned)nId);
    if (pData != 0)
        ((void (*)(char*, void*))(*(void***)pNew)[7])(pNew, pData);
    void* pListMem = sub_82A9EF90(0xC);
    void* pEntry = pListMem ? sub_82A9EF68(pListMem, pNew) : 0;
    sub_82A9B218(pThis + 0x70, pEntry);
    return pNew;
}

// retail 82AA8C50 - PROVISIONAL name: clone this video asset into a new CMassiveAdObjectVideo and register it
extern const char Glob_82062850[];
char* AI_CMassiveAdObjectVideo_Create_82AA8C50(char* pThis, void* pData)
{
    char* pNew;
    void* pMem = sub_82A9EF90(0x6C);
    if (pMem != 0)
        pNew = AI_CMassiveAdObjectVideo_Construct_82AA5A80((char*)pMem, *(const char**)(pThis + 0x14), *(int*)(pThis + 0x48),
                                                            *(unsigned short*)(pThis + 0x64), *(float*)(pThis + 0x68), *(float*)(pThis + 0x60), *(int*)(pThis + 0x38), 0);
    else
        pNew = 0;
    if (pNew == 0)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82062850, *(int*)(pThis + 0x14));
        *(int*)(pThis + 0x10) = 0;
        return 0;
    }
    *(char**)(pNew + 0x34) = pThis;
    int nId = ((int (*)(char*))(*(void***)pThis)[8])(pThis);
    *(int*)(pThis + 0x6C) = nId;
    AI_MAO_AssetIDAdd_82AA0FC8(pNew, (unsigned)nId);
    if (pData != 0)
        ((void (*)(char*, void*))(*(void***)pNew)[7])(pNew, pData);
    void* pListMem = sub_82A9EF90(0xC);
    void* pEntry = pListMem ? sub_82A9EF68(pListMem, pNew) : 0;
    sub_82A9B218(pThis + 0x74, pEntry);
    return pNew;
}

// retail 82AA8908 - PROVISIONAL name: clone this audio asset into a new CMassiveAdObjectAudio (ctor inlined) and register it
extern const char Glob_82062818[];
extern char Vtbl_82061EC4[];
char* AI_CMassiveAdObjectAudio_Create_82AA8908(char* pThis, void* pData)
{
    char* pNew = (char*)sub_82A9EF90(0x64);
    if (pNew != 0)
    {
        float fValue = *(float*)(pThis + 0x60);
        AI_CMassiveAsset_Construct_82AA0C78(pNew, *(const char**)(pThis + 0x14), *(int*)(pThis + 0x48), *(int*)(pThis + 0x38), 0);
        *(float*)(pNew + 0x60) = fValue;
        *(char**)pNew = Vtbl_82061EC4;
    }
    if (pNew == 0)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82062818, *(int*)(pThis + 0x14));
        *(int*)(pThis + 0x10) = 0;
        return 0;
    }
    *(char**)(pNew + 0x34) = pThis;
    int nId = ((int (*)(char*))(*(void***)pThis)[8])(pThis);
    *(int*)(pThis + 0x64) = nId;
    AI_MAO_AssetIDAdd_82AA0FC8(pNew, (unsigned)nId);
    if (pData != 0)
        ((void (*)(char*, void*))(*(void***)pNew)[7])(pNew, pData);
    void* pListMem = sub_82A9EF90(0xC);
    void* pEntry = pListMem ? sub_82A9EF68(pListMem, pNew) : 0;
    sub_82A9B218(pThis + 0x6C, pEntry);
    return pNew;
}

// retail 82AA9160 - PROVISIONAL name: clone this model asset into a new CMassiveAdObjectModel (ctor inlined) and register it
extern const char Glob_82062888[];
extern char Vtbl_82061F14[];
char* AI_CMassiveAdObjectModel_Create_82AA9160(char* pThis, void* pData)
{
    char* pNew = (char*)sub_82A9EF90(0x64);
    if (pNew != 0)
    {
        unsigned nValue = *(unsigned*)(pThis + 0x60);
        AI_CMassiveAsset_Construct_82AA0C78(pNew, *(const char**)(pThis + 0x14), *(int*)(pThis + 0x48), *(int*)(pThis + 0x38), 0);
        *(unsigned*)(pNew + 0x60) = nValue & 0xFFFF;
        *(char**)pNew = Vtbl_82061F14;
    }
    if (pNew == 0)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_82062888, *(int*)(pThis + 0x14));
        *(int*)(pThis + 0x10) = 0;
        return 0;
    }
    *(char**)(pNew + 0x34) = pThis;
    int nId = ((int (*)(char*))(*(void***)pThis)[8])(pThis);
    *(int*)(pThis + 0x64) = nId;
    AI_MAO_AssetIDAdd_82AA0FC8(pNew, (unsigned)nId);
    if (pData != 0)
        ((void (*)(char*, void*))(*(void***)pNew)[7])(pNew, pData);
    void* pListMem = sub_82A9EF90(0xC);
    void* pEntry = pListMem ? sub_82A9EF68(pListMem, pNew) : 0;
    sub_82A9B218(pThis + 0x6C, pEntry);
    return pNew;
}

// retail 82AA4F00 - PROVISIONAL name: CMassiveAssetInfo ctor (asset id, size/threshold values, URL copy, 0x20-byte hash copy)
extern void* sub_82A9FC50(void* pThis, const char* pName);
extern const char Glob_82061E1C[], Glob_82061DF0[], Glob_82061DD0[];
extern void sub_82AB6918(void* pDst, const void* pSrc, unsigned n);
extern double cos(double);
char* AI_CMassiveAssetInfo_Construct_82AA4F00(char* pThis, int nAssetId, int nFlag, int nArg3, int nArg4, int nArg5, long long nArg6, int nArg7,
                                              unsigned short nShort0, unsigned short nShort1, float fValue1, float fValue2, const char* pUrl, const void* pHash)
{
    sub_82A9FC50(pThis, Glob_82061E1C);
    *(int*)(pThis + 0x28) = 0;
    *(void***)pThis = &Vtbl_82061E10;
    *(int*)(pThis + 0x2C) = 0;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x38) = 0;
    *(int*)(pThis + 0x3C) = 0;
    *(float*)(pThis + 0x68) = fValue1;
    *(float*)(pThis + 0x6C) = fValue2;
    *(int*)(pThis + 0x40) = nAssetId;
    *(int*)(pThis + 0x44) = nFlag;
    *(int*)(pThis + 0x48) = nArg3;
    *(int*)(pThis + 0x4C) = nArg4;
    *(int*)(pThis + 0x50) = nArg5;
    *(long long*)(pThis + 0x58) = nArg6;
    *(int*)(pThis + 0x60) = nArg7;
    *(unsigned short*)(pThis + 0x64) = nShort0;
    *(unsigned short*)(pThis + 0x66) = nShort1;
    *(int*)(pThis + 0x70) = 0;
    *(int*)(pThis + 0x74) = 0;
    *(int*)(pThis + 0x78) = 0;
    *(int*)(pThis + 0x7C) = 0;
    if (nFlag != 0)
    {
        if (nAssetId == 0)
            sub_82A9B068(pThis, -600, Glob_8207CAA8);
        if (nArg4 == 0)
            sub_82A9B068(pThis, -595, Glob_8207CAA8);
        if (nArg5 == 0 || nArg6 == 0)
            sub_82A9B068(pThis, -594, Glob_8207CAA8);
        if (sub_82A9B028(pThis, (int)pUrl) == 0)
        {
            sub_82A9B068(pThis, -597, Glob_82061DF0, *(int*)(pThis + 0x40));
            *(int*)(pThis + 0x74) = 0;
        }
        else
        {
            unsigned nLen = sub_82AC3D40(pUrl) + 1;
            char* pCopy = (char*)g_pfnRequestAlloc((int)nLen);
            *(char**)(pThis + 0x74) = pCopy;
            if (pCopy == 0)
            {
                sub_82A9B068(pThis, -99, Glob_8207CAA8);
                *(int*)(pThis + 0x10) = 0;
                return pThis;
            }
            sub_82AB6918(pCopy, pUrl, nLen);
        }
        if (pHash == 0)
        {
            sub_82A9B068(pThis, -596, Glob_82061DD0, *(int*)(pThis + 0x40));
            *(int*)(pThis + 0x78) = 0;
        }
        else
        {
            char* pHashCopy = (char*)g_pfnRequestAlloc(0x20);
            *(char**)(pThis + 0x78) = pHashCopy;
            if (pHashCopy == 0)
            {
                sub_82A9B068(pThis, -99, Glob_8207CAA8);
                return pThis;
            }
            sub_82AB6918(pHashCopy, pHash, 0x20);
        }
        cos(fValue1); // ORIGINAL BUG: result discarded
    }
    return pThis;
}
