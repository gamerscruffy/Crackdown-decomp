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

extern void* sub_82A99598(); // PROVISIONAL: the core's per-session asset table (list at +0x28, count at +0x30)
extern unsigned sub_82AC3D40(const char* pStr); // strlen
extern int sub_82A9ECD0(const char* pName, int nKey);
extern void sub_82AA83F8(void* pThis, int pAsset); // "ALLOCATION Failed for CMassiveAdObjectTexture.  MAO: %s"

// retail 82AA9580 - PROVISIONAL name: state handler; walks the core's asset table and creates textures for assets not yet present
void AI_MAO_StateBuildTextures_82AA9580(char* pThis)
{
    sub_82A99228();
    char* pTable = (char*)sub_82A99598();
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
    sub_82A99228();
    char* pTable = (char*)sub_82A99598();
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
    sub_82A99228();
    char* pTable = (char*)sub_82A99598();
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
    sub_82A99228();
    char* pTable = (char*)sub_82A99598();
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
    sub_82A99228();
    if (sub_82A99598() != 0)
    {
        sub_82A99228();
        char* pTable = (char*)sub_82A99598();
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
extern void sub_82AA51A8(int pRecord);             // PROVISIONAL: start download on the record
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
        sub_82AA51A8(*(int*)(pThis + 0x30));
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
