// Massive ad client SDK (third-party); PROVISIONAL raw model (class name from the "CMassiveClientCore" strings).
extern long long sub_82A9B068(void* pThis, int nCode, const char* pMsg, ...);
extern void sub_82A9FDA8(void* pThis, void* pRequest);
// ---- CMassiveClientCore small accessors (82A99540..82A995A0); this = client core ----
extern long long AI_CMassiveTime_GetAdjusted_82A9EFC8(char* pThis);
extern void sub_82A9F008(void* pThis, int nData, unsigned long long nSize);

// retail 82A99540 - PROVISIONAL: test a server-config flag mask (+0x9C)
int sub_82A99540(void* pCore, int nFlag)
{
    return (*(unsigned short*)((char*)pCore + 0x9C) & (unsigned short)nFlag) != 0;
}

// retail 82A99560 - PROVISIONAL: test a core flag mask (+0x84)
int sub_82A99560(void* pCore, int nFlag)
{
    return (*(unsigned short*)((char*)pCore + 0x84) & (unsigned short)nFlag) != 0;
}

// retail 82A99580 - PROVISIONAL: adjusted SDK time of the core's clock (+0x48)
__int64 sub_82A99580(void* pCore)
{
    return AI_CMassiveTime_GetAdjusted_82A9EFC8((char*)pCore + 0x48);
}

// retail 82A99588 - PROVISIONAL: current SDK time (64-bit)
long long sub_82A99588(void* pCore)
{
    return *(long long*)((char*)pCore + 0xB0);
}

// retail 82A99590 - PROVISIONAL: core clock (64-bit ms)
__int64 sub_82A99590(void* pCore)
{
    return *(__int64*)((char*)pCore + 0xB8);
}

// retail 82A99598 - PROVISIONAL: the core's current session object (+0xEC; +0x5C of it = impression request)
char* sub_82A99598(void* pCore)
{
    return *(char**)((char*)pCore + 0xEC);
}

// retail 82A995A0 - PROVISIONAL: forward to the sub-object at +0x28
void sub_82A995A0(void* pCore, int pData, unsigned long long nSize)
{
    sub_82A9F008((char*)pCore + 0x28, pData, nSize);
}

extern const char Glob_82061E2C[]; // "Asset Failed To Download: %s"

// retail 82AA52E0 - PROVISIONAL name: an asset request finished; report failure if its status is 0x54 and drop the pending count
void AI_CMassiveClientCore_OnAssetDone_82AA52E0(char* pThis, int* pRequest)
{
    if (pRequest[5] == 0x54)
    {
        int nName = ((int(*)(void*))(*(void***)pRequest)[2])(pRequest);
        sub_82A9B068(pThis, -598, Glob_82061E2C, nName);
        *(int*)(pThis + 0x10) = 0x17;
    }
    int nPending = *(int*)(pThis + 0x70) - 1;
    if (*(int*)(pThis + 0x70) == 0)
    {
        nPending = 0;
    }
    *(int*)(pThis + 0x70) = nPending;
    sub_82A9FDA8(pThis, pRequest);
}

extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern const char Glob_8205FA54[], Glob_8205FA7C[], Glob_8205FAA0[], Glob_8207CAA8[];

// retail 82A99A38 - PROVISIONAL name: session request finished; log and report a failure code for status 0x11/0x23/0x73
void AI_CMassiveClientCore_OnSessionDone_82A99A38(char* pThis, int* pRequest)
{
    int nStatus = pRequest[5];
    int nCode;
    if (nStatus == 0x11)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_8205FA54); // "Failed To Close Session with Server!"
        nCode = -190;
    }
    else if (nStatus == 0x23)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_8205FA7C); // "Failed To Open Session with Server!"
        nCode = -189;
    }
    else
    {
        if (nStatus != 0x73)
        {
            sub_82A9FDA8(pThis, pRequest);
            return;
        }
        sub_8294EF18(2, *(int*)(pThis + 0xC), Glob_8205FAA0); // "Failed To Locate Service with Server!"
        nCode = -188;
    }
    sub_82A9B068(pThis, nCode, Glob_8207CAA8);
    *(int*)(pThis + 0x10) = 0;
    sub_82A9FDA8(pThis, pRequest);
}

extern const char Glob_82060A90[], Glob_82060AB8[], Glob_82060AD0[];

// retail 82A9E698 - PROVISIONAL name: zone request finished; log a failure for status 0x33/0x43/0x65 (zone name at +0x38)
void AI_CMassiveClientCore_OnZoneDone_82A9E698(char* pThis, int* pRequest)
{
    int nStatus = pRequest[5];
    if (nStatus == 0x33)
    {
        sub_82A9B068(pThis, -298, Glob_82060AD0, *(int*)(pThis + 0x38)); // "Impression Updated failed for Zone: %s"
        *(int*)(pThis + 0x10) = 0;
    }
    else
    {
        int nCode;
        const char* pMsg;
        if (nStatus == 0x43)
        {
            nCode = -297;
            pMsg = Glob_82060AB8; // "Exit Zone Failed: %s"
        }
        else
        {
            if (nStatus != 0x65)
            {
                sub_82A9FDA8(pThis, pRequest);
                return;
            }
            nCode = -391;
            pMsg = Glob_82060A90; // "Enter Zone Failed: %s"
        }
        sub_82A9B068(pThis, nCode, pMsg, *(int*)(pThis + 0x38));
    }
    sub_82A9FDA8(pThis, pRequest);
}

extern void* Vtbl_82060948;
extern void (*g_pfnRequestFree)(void*); // retail 82BA37F0
extern void sub_82A9DED8(void* pThis);
extern void sub_82A9B3B8(void* pMember);
extern void sub_82A9FCA8(void* pThis);
extern const char Glob_82060B10[]; // "*REMOVED ZONE: %s"

// retail 82A9E8A8 - PROVISIONAL name: zone object destructor body (name string at +0x38; three embedded members at +0x28/+0x3C/+0x4C)
void AI_CZone_Destruct_82A9E8A8(char* pThis)
{
    *(void***)pThis = &Vtbl_82060948;
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060B10, *(int*)(pThis + 0x38));
    sub_82A9DED8(pThis);
    if (*(void**)(pThis + 0x38) != 0)
    {
        g_pfnRequestFree(*(void**)(pThis + 0x38));
        *(int*)(pThis + 0x38) = 0;
    }
    *(int*)(pThis + 0x5C) = 0;
    sub_82A9B3B8(pThis + 0x4C);
    sub_82A9B3B8(pThis + 0x3C);
    sub_82A9B3B8(pThis + 0x28);
    sub_82A9FCA8(pThis);
}

extern const int* sub_82ABCC00(const __int64* pTime); // localtime64-style: {sec,min,hour,mday,mon,year,...}
extern int sub_82ABD620(char* pBuf, int nSize, const char* pFmt, ...); // _snprintf
extern const char Glob_82060B38[], Glob_82060B4C[], Glob_82060B60[], Glob_8207EF58[];

// retail 82A9EB70 - PROVISIONAL name: format a millisecond timestamp as "YYYY-MM-DD HH:MM:SS,mmm" (first arg unused)
void AI_Massive_FormatTimestamp_82A9EB70(void* pUnused, unsigned __int64 nMillis, char* pBuf, int nSize)
{
    char szTime[32];
    char szDate[32];
    __int64 nSeconds = nMillis / 1000;
    const int* pTm = sub_82ABCC00(&nSeconds);
    if (pTm == 0)
    {
        sub_82ABD620(pBuf, nSize, Glob_82060B38); // "Time Unavailable"
    }
    else
    {
        sub_82ABD620(szDate, 0x20, Glob_82060B60, pTm[5] + 0x76C, pTm[4] + 1, pTm[3]);
        sub_82ABD620(szTime, 0x20, Glob_82060B4C, pTm[2], pTm[1], pTm[0], (int)(nMillis % 1000));
        sub_82ABD620(pBuf, nSize, Glob_8207EF58, szDate, szTime);
    }
}

#include <string.h>
extern void* (*g_pfnRequestAlloc)(int); // retail 82BA37F4
extern void sub_82AD6D40(void* pSystemTime); // GetSystemTime
extern unsigned sub_82744558();              // GetTickCount
extern const char Glob_82060B90[]; // "%8.8x-%I64d-%d"

// retail 82A9EE90 - PROVISIONAL name: allocate a 0x25-byte id string at *pThis and format it from the pointer, tick count and time
void AI_Massive_MakeUniqueId_82A9EE90(char** pThis)
{
    unsigned short st[8]; // SYSTEMTIME
    *pThis = (char*)g_pfnRequestAlloc(0x25);
    if (*pThis != 0)
    {
        memset(*pThis, 0, 0x25);
        sub_82AD6D40(st);
        unsigned nTick = sub_82744558();
        sub_82ABD620(*pThis, 0x25, Glob_82060B90, pThis, nTick, (__int64)(int)st[7] * (__int64)(int)st[6]);
    }
}

extern unsigned sub_82AC3D40(const char* pStr); // strlen
extern int sub_82A9B028(void* pThis); // PROVISIONAL: is the client core usable
extern int sub_82A9ECD0(const char* pName, int nKey);
extern void sub_82A9B290(void* pList);
extern unsigned sub_82A9B2C8(void* pList);
extern void sub_82A9B2A0(void* pList);

// retail 82A99310 - PROVISIONAL name: find a zone by name in the zone list (+0xDC, count at +0xE4); returns 0 if absent
unsigned AI_CMassiveClientCore_FindZone_82A99310(char* pThis, const char* pName)
{
    if (sub_82A9B028(pThis) == 0)
    {
        sub_82A9B068(pThis, -300, Glob_8207CAA8);
        return 0;
    }
    sub_82AC3D40(pName);
    char* pList = pThis + 0xDC;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0xE4) != 0)
    {
        int pZone = (int)sub_82A9B2C8(pList);
        if (sub_82A9ECD0(pName, *(int*)(pZone + 0x38)) == 0)
        {
            return sub_82A9B2C8(pList);
        }
        sub_82A9B2A0(pList);
    }
    return 0;
}

extern int sub_82A9B270(void* pList, unsigned pItem); // PROVISIONAL: locate the list node for an item
extern int sub_82A9B2E8(void* pList, int pNode, int bDelete); // CRequestList::Remove

// retail 82A99480 - PROVISIONAL name: remove a zone from the zone list (+0xDC) and delete it; returns 0, or the error result if not found
long long AI_CMassiveClientCore_RemoveZone_82A99480(char* pThis, unsigned pZone)
{
    if (pZone != 0)
    {
        if (pZone == *(unsigned*)(pThis + 0xEC))
        {
            *(unsigned*)(pThis + 0xEC) = 0;
        }
        char* pList = pThis + 0xDC;
        sub_82A9B290(pList);
        while (*(int*)(pThis + 0xE4) != 0)
        {
            if (sub_82A9B2C8(pList) == pZone)
            {
                int pNode = sub_82A9B270(pList, sub_82A9B2C8(pList));
                sub_82A9B2E8(pList, pNode, 1);
                ((void(*)(unsigned, int))(*(void***)pZone)[0])(pZone, 1);
                return 0;
            }
            sub_82A9B2A0(pList);
        }
    }
    return sub_82A9B068(pThis, -300, Glob_8207CAA8);
}

// retail 82A995A8 - PROVISIONAL name: find a name in the name list (+0xCC, count at +0xD4); returns the stored string or 0
unsigned AI_CMassiveClientCore_FindName_82A995A8(char* pThis, const char* pName)
{
    if (pName != 0)
    {
        sub_82AC3D40(pName);
        char* pList = pThis + 0xCC;
        sub_82A9B290(pList);
        while (*(int*)(pThis + 0xD4) != 0)
        {
            unsigned pItem = sub_82A9B2C8(pList);
            if (sub_82A9ECD0(pName, (int)pItem) == 0)
            {
                return sub_82A9B2C8(pList);
            }
            sub_82A9B2A0(pList);
        }
    }
    return 0;
}

extern void sub_82AB6918(void* pDst, const void* pSrc, unsigned n); // memcpy
extern void* (*g_f82BA37F4)(unsigned nSize);                        // SDK allocator hook
extern char* g_f82D2B1DC;                                           // PROVISIONAL: heap copy of a string set by the client config

// retail 82A9B530 - PROVISIONAL name: store a heap copy of pStr in the global string at 82D2B1DC
void AI_CMassiveClientCore_SetGlobalString_82A9B530(const char* pStr)
{
    if (pStr != 0)
    {
        unsigned nLen = sub_82AC3D40(pStr);
        if (nLen != 0)
        {
            g_f82D2B1DC = (char*)g_f82BA37F4(nLen + 1);
            if (g_f82D2B1DC != 0)
            {
                sub_82AB6918(g_f82D2B1DC, pStr, nLen + 1);
            }
        }
    }
}

extern void (*g_f82BA37F0)(void* p); // SDK free hook

// retail 82A9B5A8 - PROVISIONAL name: free the global string at 82D2B1DC
void AI_CMassiveClientCore_FreeGlobalString_82A9B5A8()
{
    if (g_f82D2B1DC != 0)
    {
        g_f82BA37F0(g_f82D2B1DC);
        g_f82D2B1DC = 0;
    }
}

extern char* g_f82D2B1E0; // PROVISIONAL: second heap string set by the client config

// retail 82A9B5F8 - PROVISIONAL name: store a heap copy of pStr in the global string at 82D2B1E0
void AI_CMassiveClientCore_SetGlobalString2_82A9B5F8(const char* pStr)
{
    if (pStr != 0)
    {
        unsigned nLen = sub_82AC3D40(pStr);
        if (nLen != 0)
        {
            g_f82D2B1E0 = (char*)g_f82BA37F4(nLen + 1);
            if (g_f82D2B1E0 != 0)
            {
                sub_82AB6918(g_f82D2B1E0, pStr, nLen + 1);
            }
        }
    }
}

// retail 82A9B670 - PROVISIONAL name: free the global string at 82D2B1E0
void AI_CMassiveClientCore_FreeGlobalString2_82A9B670()
{
    if (g_f82D2B1E0 != 0)
    {
        g_f82BA37F0(g_f82D2B1E0);
        g_f82D2B1E0 = 0;
    }
}

#include <string.h>
extern char g_f82D2B1F0[0x90]; // PROVISIONAL: client config block

// retail 82A9B6C0 - PROVISIONAL name: copy a 0x90-byte config block into the global at 82D2B1F0
int AI_CMassiveClientCore_SetConfigBlock_82A9B6C0(const void* pSrc)
{
    if (pSrc != 0)
    {
        memcpy(g_f82D2B1F0, pSrc, 0x90);
        return 1;
    }
    return 0;
}

// retail 82A9C9F8
extern int g_f82D2B1E8;   // PROVISIONAL
extern int g_f82D2B1E4;   // PROVISIONAL
extern void** g_f82D2B280;  // PROVISIONAL: polymorphic global object, deleted via vtable slot 0 (deleting dtor)
void AI_CMassiveClientCore_ShutdownGlobals_82A9C9F8()
{
    AI_CMassiveClientCore_FreeGlobalString_82A9B5A8();
    AI_CMassiveClientCore_FreeGlobalString2_82A9B670();
    g_f82D2B1E8 = 0;
    g_f82D2B1E4 = 0;
    if (g_f82D2B280 != 0)
    {
        typedef void (*PfnDtor)(void*, int);
        (*(PfnDtor*)(*g_f82D2B280))(g_f82D2B280, 1);
    }
    g_f82D2B280 = 0;
}

// Zone object (AI_CZone_Destruct_82A9E8A8 owner): subscriber list at +0x28 (count +0x30), MAO list at +0x3C (count +0x44).
extern void* sub_82A9EF90(unsigned nSize);                  // CRequestNode::operator new
extern void* sub_82A9EF68(void* pNode, unsigned pItem);     // CRequestNode ctor
extern int sub_82A9B218(void* pList, void* pNode);          // CRequestList::Add

// retail 82A9DFB0 - PROVISIONAL name: add a subscriber to the zone's list
long long AI_CZone_AddSubscriber_82A9DFB0(char* pThis, unsigned pSubscriber)
{
    if (pSubscriber == 0)
        return sub_82A9B068(pThis, -500, "");
    void* pNode = sub_82A9EF90(0xC);
    void* pInit = 0;
    if (pNode != 0)
        pInit = sub_82A9EF68(pNode, pSubscriber);
    sub_82A9B218(pThis + 0x28, pInit);
    return 0;
}

// retail 82A9E030 - PROVISIONAL name: remove a subscriber from the zone's list
long long AI_CZone_RemoveSubscriber_82A9E030(char* pThis, unsigned pSubscriber)
{
    if (pSubscriber == 0)
        return sub_82A9B068(pThis, -500, "");
    char* pList = pThis + 0x28;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x30) != 0)
    {
        if (sub_82A9B2C8(pList) == pSubscriber)
        {
            sub_82A9B2E8(pList, *(int*)(pThis + 0x30), 1);
            return 0;
        }
        sub_82A9B2A0(pList);
    }
    return -500;
}

// retail 82A9E0B8 - PROVISIONAL name: find a MAO by name in the zone's MAO list
int AI_CZone_FindMAO_82A9E0B8(char* pThis, const char* pName)
{
    if (sub_82A9B028(pThis) == 0)
    {
        sub_82A9B068(pThis, -300, "");
        return 0;
    }
    char* pList = pThis + 0x3C;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x44) != 0)
    {
        int pItem = (int)sub_82A9B2C8(pList);
        if (sub_82A9ECD0(pName, *(int*)(pItem + 0x14)) == 0)
            return (int)sub_82A9B2C8(pList);
        sub_82A9B2A0(pList);
    }
    return 0;
}

extern void* (*g_f82BA37F4)(unsigned nSize);                      // SDK alloc hook
extern void* sub_82AA46E8(void* pMem);                            // CRequestImpressionUpdate ctor
extern int sub_82AA4750(void* pReq, void* pZone);                 // CRequestImpressionUpdate init

// retail 82A9E208 - PROVISIONAL name: lazily create the zone's impression-update request (at +0x5C)
long long AI_CZone_CreateImpressionRequest_82A9E208(char* pThis)
{
    if (*(int*)(pThis + 0x5C) != 0)
        return 0;
    void* pMem = g_f82BA37F4(0x58);
    void* pReq = 0;
    if (pMem != 0)
        pReq = sub_82AA46E8(pMem);
    *(void**)(pThis + 0x5C) = pReq;
    int nCode;
    if (pReq == 0)
    {
        sub_8294EF18(2, *(int*)(pThis + 0xC), "ALLOCATION Failed for CRequestImpressionUpdate");
        nCode = -99;
        *(int*)(pThis + 0x10) = 0;
    }
    else
    {
        if (sub_82AA4750(pReq, pThis) == 0)
            return 0;
        void** pObj = *(void***)(pThis + 0x5C);
        if (pObj != 0)
        {
            typedef void (*PfnDtor)(void*, int);
            (*(PfnDtor*)(*pObj))(pObj, 1);
        }
        nCode = -299;
        *(int*)(pThis + 0x5C) = 0;
    }
    return sub_82A9B068(pThis, nCode, "");
}

extern void sub_82AA5880(unsigned pItem);   // per-subscriber flush
extern void sub_82AA4D40(void* pReq);       // CRequestImpressionUpdate: write impression block
extern long long sub_82A9C180(void* pReq);       // CRequest::Submit

// retail 82A9E2E0 - PROVISIONAL name: flush the zone's impressions (subscribers at +0x4C, MAOs at +0x3C) via the impression request
long long AI_CZone_FlushImpressions_82A9E2E0(char* pThis)
{
    if (*(int*)(pThis + 0x5C) == 0)
    {
        long long nResult = AI_CZone_CreateImpressionRequest_82A9E208(pThis);
        if ((int)nResult != 0)
            return nResult;
    }
    char* pList = pThis + 0x4C;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x54) != 0)
    {
        sub_82AA5880(sub_82A9B2C8(pList));
        sub_82A9B2A0(pList);
    }
    pList = pThis + 0x3C;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x44) != 0)
    {
        void** pObj = (void**)sub_82A9B2C8(pList);
        typedef void (*PfnFlush)(void*);
        (*(PfnFlush*)((char*)*pObj + 0x10))(pObj);
        sub_82A9B2A0(pList);
    }
    sub_82AA4D40(*(void**)(pThis + 0x5C));
    sub_82A9C180(*(void**)(pThis + 0x5C));
    *(int*)(pThis + 0x5C) = 0;
    AI_CZone_CreateImpressionRequest_82A9E208(pThis);
    return 0;
}

// retail 82A9E950 - PROVISIONAL name: hand every subscriber matching pName over to pMAO and remove it from the zone
long long AI_CZone_MoveSubscribersToMAO_82A9E950(char* pThis, void** pMAO, const char* pName)
{
    int nCode;
    const char* pMsg;
    if (sub_82A9B028(pThis) == 0)
    {
        nCode = -300;
        pMsg = "";
    }
    else
    {
        if (pMAO != 0)
        {
            char* pList = pThis + 0x28;
            for (;;)
            {
                sub_82A9B290(pList);
                for (;;)
                {
                    if (*(int*)(pThis + 0x30) == 0)
                        return 0;
                    unsigned pItem = sub_82A9B2C8(pList);
                    if (sub_82A9ECD0(pName, *(int*)(pItem + 4)) == 0)
                        break;
                    sub_82A9B2A0(pList);
                }
                typedef void (*PfnAdd)(void*, unsigned);
                (*(PfnAdd*)((char*)*pMAO + 0x1C))(pMAO, sub_82A9B2C8(pList));
                AI_CZone_RemoveSubscriber_82A9E030(pThis, sub_82A9B2C8(pList));
            }
        }
        nCode = -400;
        pMsg = "MAO is not valid";
    }
    return sub_82A9B068(pThis, nCode, pMsg);
}

extern const char Glob_82061E60[], Glob_82061E4C[]; // "Invalid Size: %d", "ASSET SUCCESS: %s"
// retail 82A9B508 - PROVISIONAL: take (and clear) the pending value at +0x44, return the value at +0x1C (0 if none)
unsigned sub_82A9B508(void* pRequest)
{
    char* p = (char*)pRequest;
    if (*(int*)(p + 0x44) == 0)
        return 0;
    *(int*)(p + 0x44) = 0;
    return *(unsigned*)(p + 0x1C);
}
extern void* sub_82A99228();

// retail 82AA5378 - PROVISIONAL name: an asset data request finished; on status 0x54 store the result or report an invalid size
void AI_CMassiveClientCore_OnAssetData_82AA5378(char* pThis, int* pRequest)
{
    if (pRequest[5] == 0x54)
    {
        int nData = pRequest[9];
        if (nData == 0)
        {
            *(int*)(pThis + 0x10) = 0x17;
            sub_82A9B068(pThis, -593, Glob_82061E60, 0);
        }
        else
        {
            *(unsigned*)(pThis + 0x7C) = sub_82A9B508(pRequest);
            int nName = ((int(*)(void*))(*(void***)pRequest)[2])(pRequest);
            sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061E4C, nName);
            *(int*)(pThis + 0x10) = 0x14;
            unsigned long long nSize = *(unsigned long long*)(pRequest + 0xE);
            sub_82A995A0(sub_82A99228(), nData, nSize);
        }
    }
    sub_82A9FDA8(pThis, pRequest);
}


extern void AI_CRequestImpressionUpdate_WriteRecord_82AA47F0(char* pThis, unsigned char nA, unsigned nB, unsigned nC, unsigned nD,
    unsigned __int64 nE, unsigned __int64 nF, unsigned short nG, float fH, unsigned short nI);
extern void AI_CRequestImpressionUpdate_WriteRecord_82AA4980(char* pThis, unsigned char nA, unsigned nB, unsigned nC, unsigned nD,
    unsigned __int64 nE, unsigned __int64 nF, float fH, unsigned short nI);
extern void AI_CRequestImpressionUpdate_WriteRecord_82AA4AE8(char* pThis, unsigned char nA, unsigned nB, unsigned nC, unsigned nD,
    unsigned __int64 nE, unsigned __int64 nF, unsigned short nG, unsigned short nI);

// retail 82AA5588 - PROVISIONAL name: write one impression record for pStats into the impression request, picking the record layout by the zone-size class (+0x48)
void AI_CMassiveClientCore_WriteImpressionRecord_82AA5588(char* pThis, unsigned nZoneId, int bFlag, char* pStats)
{
    char* pSession = sub_82A99598(sub_82A99228());
    char* pRequest;
    if (pStats == 0 || pSession == 0 || (pRequest = *(char**)(pSession + 0x5C)) == 0)
    {
        sub_82A9B068(pThis, -591, Glob_8207CAA8);
        return;
    }
    unsigned nClass = *(unsigned*)(pThis + 0x48);
    unsigned char nFlag = (unsigned char)((bFlag != 0) + 1);
    if (nClass < 0x400)
    {
        if (*(unsigned*)(pStats + 0x18) != 0)
            AI_CRequestImpressionUpdate_WriteRecord_82AA47F0(pRequest, nFlag, nZoneId, *(unsigned*)(pThis + 0x44),
                *(unsigned*)(pStats + 0x34), *(unsigned __int64*)(pStats + 0x40), *(unsigned __int64*)(pStats + 0x48),
                (unsigned short)(*(unsigned*)(pStats + 0x18) / *(unsigned short*)(pStats + 0x1C)),
                *(float*)(pStats + 0x20) / (float)*(unsigned short*)(pStats + 0x24), *(unsigned short*)(pStats + 0x58));
    }
    else if (nClass < 0x800)
    {
        if (*(unsigned*)(pStats + 0x18) != 0)
            AI_CRequestImpressionUpdate_WriteRecord_82AA47F0(pRequest, nFlag, nZoneId, *(unsigned*)(pThis + 0x44),
                *(unsigned*)(pStats + 0x34), *(unsigned __int64*)(pStats + 0x40), *(unsigned __int64*)(pStats + 0x48),
                (unsigned short)(*(unsigned*)(pStats + 0x18) / *(unsigned short*)(pStats + 0x1C)),
                *(float*)(pStats + 0x20) / (float)*(unsigned short*)(pStats + 0x24), *(unsigned short*)(pStats + 0x58));
    }
    else if (nClass < 0x1000)
    {
        if (*(unsigned short*)(pStats + 0x2C) != 0)
            AI_CRequestImpressionUpdate_WriteRecord_82AA4980(pRequest, nFlag, nZoneId, *(unsigned*)(pThis + 0x44),
                *(unsigned*)(pStats + 0x34), *(unsigned __int64*)(pStats + 0x40), *(unsigned __int64*)(pStats + 0x48),
                *(float*)(pStats + 0x28) / (float)*(unsigned short*)(pStats + 0x2C), *(unsigned short*)(pStats + 0x58));
    }
    else if (nClass < 0x2000 && *(unsigned*)(pStats + 0x18) != 0)
    {
        AI_CRequestImpressionUpdate_WriteRecord_82AA4AE8(pRequest, nFlag, nZoneId, *(unsigned*)(pThis + 0x44),
            *(unsigned*)(pStats + 0x34), *(unsigned __int64*)(pStats + 0x40), *(unsigned __int64*)(pStats + 0x48),
            (unsigned short)(*(unsigned*)(pStats + 0x18) / *(unsigned short*)(pStats + 0x1C)), *(unsigned short*)(pStats + 0x58));
    }
}

extern void AI_CRequestImpressionUpdate_WriteRecord_82AA4C48(char* pThis, unsigned char nA, unsigned nB, unsigned nC, unsigned __int64 nE, unsigned short nG);
extern void sub_82A9B290(void* pList);
extern unsigned sub_82A9B2C8(void* pList);
extern void sub_82A9B2A0(void* pList);
extern void sub_82AA7838(void* pRecord);

// retail 82AA5880 - PROVISIONAL name: write the impression records of every entry in the list at +0x30 into the impression request
long long AI_CMassiveClientCore_WriteAllImpressions_82AA5880(char* pThis)
{
    char* pSession = sub_82A99598(sub_82A99228());
    if (pSession == 0)
        return sub_82A9B068(pThis, -592, Glob_8207CAA8);
    char* pList = pThis + 0x30;
    sub_82A9B290(pList);
    while (*(int*)(pThis + 0x38) != 0)
    {
        char* pEntry = (char*)sub_82A9B2C8(pList);
        if (*(short*)(pEntry + 0x78) != 0 && *(int*)(pEntry + 0x54) != 0)
            AI_CMassiveClientCore_WriteImpressionRecord_82AA5588(pThis, *(unsigned*)(pEntry + 0x18), 1, pEntry + 0x20);
        if (*(short*)(pEntry + 0xD8) != 0 && *(int*)(pEntry + 0xB4) != 0)
            AI_CMassiveClientCore_WriteImpressionRecord_82AA5588(pThis, *(unsigned*)(pEntry + 0x18), 0, pEntry + 0x80);
        if (*(int*)(pEntry + 0xF0) != 0)
        {
            char* pSub = pEntry + 0xE4;
            sub_82A9B290(pSub);
            while (*(int*)(pEntry + 0xEC) != 0)
            {
                char* pA = (char*)sub_82A9B2C8(pSub);
                char* pB = (char*)sub_82A9B2C8(pSub);
                char* pC = (char*)sub_82A9B2C8(pSub);
                AI_CRequestImpressionUpdate_WriteRecord_82AA4C48(*(char**)(pSession + 0x5C), (unsigned char)*(unsigned*)(pC + 0x14),
                    *(unsigned*)(pEntry + 0x18), *(unsigned*)(pEntry + 0x14), *(unsigned __int64*)(pB + 0x18), *(unsigned short*)(pA + 0x20));
                sub_82A9B2A0(pSub);
            }
        }
        sub_82AA7838(pEntry);
        sub_82A9B2A0(pList);
    }
    return 0;
}

extern void* sub_82ABB658(unsigned nSize);              // SDK allocator
extern int Linear_82A9F0A0(int pThis);                  // CRequestCloseSession ctor
extern int AI_CRequestCloseSession_Create_82A9F2B0(void* pThis, unsigned pListener);
extern char* g_pMassiveCore_82D2B1B0;                   // PROVISIONAL: the global core object
extern const char Glob_8205F9A4[], Glob_8205F94C[], Glob_8205F978[];
// 8205F9A4 "ALLOCATION Failed for CRequestCloseSession", 8205F94C "Failed To Submit CloseSession Request: %d", 8205F978 "Failed To Create CloseSession Request: %d"

// retail 82A99868 - PROVISIONAL name: create and submit a CloseSession request on behalf of pListener
long long AI_CMassiveClientCore_CloseSession_82A99868(char* pListener)
{
    int pReq = 0;
    void* pMem = sub_82ABB658(0x50);
    if (pMem != 0)
        pReq = Linear_82A9F0A0((int)pMem);
    if (pReq == 0)
    {
        sub_8294EF18(2, *(int*)(g_pMassiveCore_82D2B1B0 + 0xC), Glob_8205F9A4);
        *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = 0;
        return sub_82A9B068(g_pMassiveCore_82D2B1B0, -99, Glob_8207CAA8);
    }
    long long nRes = AI_CRequestCloseSession_Create_82A9F2B0((void*)pReq, (unsigned)pListener);
    const char* pFmt;
    if (nRes == 0)
    {
        nRes = sub_82A9C180((void*)pReq);
        if (nRes == 0)
            return 0;
        pFmt = Glob_8205F94C;
    }
    else
    {
        pFmt = Glob_8205F978;
    }
    return sub_82A9B068(pListener, (int)nRes, pFmt);
}

extern int* AI_CRequestLocateService_Construct_82A9F310(int* pThis);
extern int AI_CRequestLocateService_Create_82A9F840(char* pThis, unsigned pListener, unsigned pSkuName, unsigned pSkuVersion);
extern const char Glob_8205FA28[], Glob_8205F9D0[], Glob_8205F9FC[];
// 8205FA28 "ALLOCATION Failed for CRequestLocateService", 8205F9D0 "Failed To Submit LocateService Request: %d", 8205F9FC "Failed To Create LocateService Request: %d"

// retail 82A99948 - PROVISIONAL name: create and submit a LocateService request for pThis (SKU name/version at +0xC0/+0xC4)
long long AI_CMassiveClientCore_LocateService_82A99948(char* pThis)
{
    int* pReq = 0;
    void* pMem = sub_82ABB658(0x80);
    if (pMem != 0)
        pReq = AI_CRequestLocateService_Construct_82A9F310((int*)pMem);
    if (pReq == 0)
    {
        sub_8294EF18(2, *(int*)(g_pMassiveCore_82D2B1B0 + 0xC), Glob_8205FA28);
        *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = 0;
        return sub_82A9B068(g_pMassiveCore_82D2B1B0, -99, Glob_8207CAA8);
    }
    long long nRes = AI_CRequestLocateService_Create_82A9F840((char*)pReq, (unsigned)pThis, *(unsigned*)(pThis + 0xC0), *(unsigned*)(pThis + 0xC4));
    const char* pFmt;
    if (nRes == 0)
    {
        nRes = sub_82A9C180(pReq);
        if (nRes == 0)
        {
            *(int*)(pThis + 0x10) = 8;
            return 0;
        }
        pFmt = Glob_8205F9D0;
    }
    else
    {
        pFmt = Glob_8205F9FC;
    }
    return sub_82A9B068(pThis, (int)nRes, pFmt);
}

extern const char Glob_8205F8C4[], Glob_8205F87C[], Glob_8205F894[], Glob_8205F8EC[], Glob_8205F920[];
// 8205F8C4 "Failed Impression Flush: Invalid Zone", 8205F87C "Flushing Impressions", 8205F894 "...Invalid Zone State: %d",
// 8205F8EC "...Invalid Client State: %d", 8205F920 "Server Configuration: Impressions Disabled"

// retail 82A99788 - PROVISIONAL name: flush the current zone's impressions if the client and zone are in a valid state
int AI_CMassiveClientCore_FlushImpressions_82A99788()
{
    char* pCore = g_pMassiveCore_82D2B1B0;
    if (pCore == 0)
        return 0;
    if ((*(unsigned short*)(pCore + 0x84) & 4) == 0)
    {
        if (*(int*)(pCore + 0x10) == 2)
        {
            if (*(int*)(pCore + 0xEC) == 0)
            {
                sub_8294EF18(2, *(int*)(pCore + 0xC), Glob_8205F8C4);
                return 0;
            }
            char* pZone = *(char**)(pCore + 0xEC);
            int nTag = *(int*)(pCore + 0xC);
            if (*(int*)(pZone + 0x10) == 2)
            {
                sub_8294EF18(4, nTag, Glob_8205F87C);
                AI_CZone_FlushImpressions_82A9E2E0(pZone);
                return 1;
            }
            sub_8294EF18(2, nTag, Glob_8205F894, *(int*)(pZone + 0x10));
        }
        else
        {
            sub_8294EF18(3, *(int*)(pCore + 0xC), Glob_8205F8EC, *(int*)(pCore + 0x10));
        }
    }
    else
    {
        sub_8294EF18(4, *(int*)(pCore + 0xC), Glob_8205F920);
    }
    return 0;
}

#include <string.h>
extern const char Glob_8205F860[]; // "ALLOCATION Failed for pName"

// retail 82A99620 - PROVISIONAL name: add a zone name to the list at +0xCC unless it is already present
int AI_CMassiveClientCore_AddName_82A99620(char* pThis, const char* pName)
{
    if (AI_CMassiveClientCore_FindName_82A995A8(pThis, pName) != 0)
        return 0;
    unsigned nLen = sub_82AC3D40(pName);
    char* pCopy = (char*)g_pfnRequestAlloc(nLen + 1);
    if (pCopy == 0)
    {
        sub_8294EF18(2, 0, Glob_8205F860);
        sub_82A9B068(pThis, -99, Glob_8207CAA8);
        *(int*)(pThis + 0x10) = 0;
        return 0;
    }
    memcpy(pCopy, pName, nLen + 1);
    void* pNode = 0;
    void* pMem = sub_82ABB658(0xC);
    if (pMem != 0)
        pNode = sub_82A9EF68(pMem, (unsigned)pCopy);
    sub_82A9B218(pThis + 0xCC, pNode);
    return 1;
}

extern int sub_82A9B028(void* pThis, const char* pStr);  // string validity check
extern const char Glob_8205F808[], Glob_8205F7D0[], Glob_8205F7EC[];
// 8205F808 "InitStruct: NULL", 8205F7D0 "InitStruct: Invalid SKU", 8205F7EC "InitStruct: Invalid SKU ID"

// retail 82A99238 - PROVISIONAL name: validate the init struct (SKU name at +0, SKU ID at +4; each non-null and at most 0x100 chars)
bool AI_CMassiveClientCore_ValidateInitStruct_82A99238(char* pThis, char** pInit)
{
    int nCode;
    const char* pMsg;
    if (pInit == 0)
    {
        nCode = -198;
        pMsg = Glob_8205F808;
    }
    else if (pInit[0] == 0 || sub_82A9B028(pThis, pInit[0]) == 0 || sub_82AC3D40(pInit[0]) > 0x100)
    {
        nCode = -197;
        pMsg = Glob_8205F7D0;
    }
    else
    {
        if (pInit[1] != 0 && sub_82A9B028(pThis, pInit[1]) != 0 && sub_82AC3D40(pInit[1]) < 0x101)
            return true;
        nCode = -196;
        pMsg = Glob_8205F7EC;
    }
    return sub_82A9B068(pThis, nCode, pMsg) == 0;
}

extern void* AI_CZone_Construct_82A9DDC8(int* pThis, const char* pName);
extern const char Glob_8205F81C[]; // "ALLOCATION Failed for CMassiveZoneManager.  Zone: %s"

// retail 82A993A8 - PROVISIONAL name: create a zone for pName, append it to the zone list (+0xDC) and make it current (+0xEC)
long long AI_CMassiveClientCore_AddZone_82A993A8(char* pThis, const char* pName)
{
    if (sub_82A9B028(pThis, pName) == 0)
    {
        sub_82A9B068(pThis, -300, Glob_8207CAA8);
        return -300;
    }
    void* pZone = 0;
    void* pMem = sub_82ABB658(0x60);
    if (pMem != 0)
        pZone = AI_CZone_Construct_82A9DDC8((int*)pMem, pName);
    if (pZone == 0)
    {
        sub_8294EF18(2, *(int*)(g_pMassiveCore_82D2B1B0 + 0xC), Glob_8205F81C, pName);
        *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = 0;
        return -99;
    }
    void* pNode = 0;
    pMem = sub_82ABB658(0xC);
    if (pMem != 0)
        pNode = sub_82A9EF68(pMem, (unsigned)pZone);
    sub_82A9B218(pThis + 0xDC, pNode);
    *(void**)(pThis + 0xEC) = pZone;
    return 0;
}

extern char** AI_Massive_EnsureIdState_82A9EE28();
extern void AI_Massive_MakeUniqueId_82A9EE90(char** pThis);
extern int g_f82D2B1E4; // PROVISIONAL

// retail 82A9A260 - PROVISIONAL name: begin shutting the session down (close it if one is open); returns the unique id pointer
char* AI_CMassiveClientCore_BeginClose_82A9A260()
{
    if (g_pMassiveCore_82D2B1B0 == 0)
        return 0;
    char** ppId = AI_Massive_EnsureIdState_82A9EE28();
    if (*ppId == 0)
        AI_Massive_MakeUniqueId_82A9EE90(AI_Massive_EnsureIdState_82A9EE28());
    if (g_f82D2B1E4 != 0)
    {
        long long nRes = AI_CMassiveClientCore_CloseSession_82A99868(g_pMassiveCore_82D2B1B0);
        if (nRes != 0)
        {
            sub_82A9B068(g_pMassiveCore_82D2B1B0, (int)nRes, Glob_8207CAA8);
            return 0;
        }
        *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = 0xB;
    }
    else
    {
        int nNew;
        if (g_pMassiveCore_82D2B1B0 == 0)
        {
            nNew = 10;
        }
        else
        {
            int nState = *(int*)(g_pMassiveCore_82D2B1B0 + 0x10);
            if (nState != 5)
            {
                if (nState > 6 && nState < 9)
                    return *AI_Massive_EnsureIdState_82A9EE28();
                nNew = 10;
            }
            else
            {
                nNew = 8;
            }
        }
        *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = nNew;
    }
    return *AI_Massive_EnsureIdState_82A9EE28();
}

extern void AI_CMassiveUniqueId_Set_82A9EAD0(int* pThis, const void* pSrc);

// retail 82A9A338 - PROVISIONAL name: store pId as the unique id and begin shutting the session down
int AI_CMassiveClientCore_SetIdAndClose_82A9A338(const char* pId)
{
    if (g_pMassiveCore_82D2B1B0 == 0)
        return 0;
    if (sub_82A9B028(g_pMassiveCore_82D2B1B0, pId) == 0)
    {
        sub_82A9B068(g_pMassiveCore_82D2B1B0, -194, Glob_8207CAA8);
        return 0;
    }
    AI_CMassiveUniqueId_Set_82A9EAD0((int*)AI_Massive_EnsureIdState_82A9EE28(), pId);
    if (g_f82D2B1E4 != 0)
    {
        long long nRes = AI_CMassiveClientCore_CloseSession_82A99868(g_pMassiveCore_82D2B1B0);
        if (nRes == 0)
        {
            *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = 0xC;
            return 1;
        }
        sub_82A9B068(g_pMassiveCore_82D2B1B0, (int)nRes, Glob_8207CAA8);
        return 0;
    }
    int nNew = 10;
    if (g_pMassiveCore_82D2B1B0 != 0)
    {
        int nState = *(int*)(g_pMassiveCore_82D2B1B0 + 0x10);
        if (nState == 5)
            nNew = 8;
        else if (nState > 6 && nState < 9)
            return 1;
    }
    *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = nNew;
    return 1;
}

extern int AI_CZone_Update_82A9E460(char* pThis);
extern void sub_82A9F030(void* pThis);
extern const char Glob_8205FC7C[]; // "Exit Zone Failed, Zone is in an Error State"

// retail 82A9A180 - PROVISIONAL name: leave the zone named pName (flushes impressions first)
int AI_CMassiveClientCore_ExitZone_82A9A180(const char* pName)
{
    if (g_pMassiveCore_82D2B1B0 == 0)
        return 0;
    int nCode;
    if (sub_82A9B028(g_pMassiveCore_82D2B1B0, pName) == 0)
    {
        nCode = -300;
    }
    else
    {
        AI_CMassiveClientCore_FlushImpressions_82A99788();
        char* pZone = (char*)AI_CMassiveClientCore_FindZone_82A99310(g_pMassiveCore_82D2B1B0, pName);
        if (pZone != 0)
        {
            if (*(int*)(pZone + 0x10) != 0)
            {
                *(int*)(pZone + 0x10) = 0x11;
                int nRes = AI_CZone_Update_82A9E460(pZone);
                sub_82A9F030(g_pMassiveCore_82D2B1B0 + 0x28);
                return nRes;
            }
            sub_8294EF18(2, *(int*)(g_pMassiveCore_82D2B1B0 + 0xC), Glob_8205FC7C);
        }
        nCode = -297;
    }
    sub_82A9B068(g_pMassiveCore_82D2B1B0, nCode, Glob_8207CAA8);
    return 0;
}

// retail 82AA76D0 - PROVISIONAL name: build a 32-char hex session token from the timestamp string
extern __int64 sub_82A99580(void* pCore);
void AI_MT_InitByArray_82AA7460(const unsigned* pKey, int nKeyLen);
extern void sub_82AA7408(unsigned nSeed); // MT init_genrand
unsigned AI_MT_GenRandInt32_82AA7580();
extern const char Glob_820624BC[]; // "%x%x%x%x"

void AI_Massive_GenerateToken_82AA76D0(char* pOut)
{
    char szTime[0x80];
    char state[0x50];
    char szToken[0x21];
    sub_82A99228();
    unsigned __int64 nNow = sub_82A99580(sub_82A99228());
    void* pId = AI_Massive_EnsureIdState_82A9EE28();
    AI_Massive_FormatTimestamp_82A9EB70(pId, nNow, szTime, 0x80);
    memcpy(state, szTime, strlen(szTime));
    AI_MT_InitByArray_82AA7460((const unsigned*)state, (int)strlen(szTime) / 4);
    unsigned a = AI_MT_GenRandInt32_82AA7580();
    unsigned b = AI_MT_GenRandInt32_82AA7580();
    unsigned c = AI_MT_GenRandInt32_82AA7580();
    unsigned d = AI_MT_GenRandInt32_82AA7580();
    sub_82ABD620(szToken, 0x21, Glob_820624BC, a, b, c, d);
    sub_82AB6918(pOut, szToken, 0x21);
}

// retail 82A9A048 - PROVISIONAL name: enter (or create) a zone by name on the global core object
extern void sub_82A9E3B8(void* pZone);
extern const char Glob_8205FC5C[]; // "Cannot Find Zone in List: %s"

int AI_CMassiveClientCore_EnterZone_82A9A048(const char* pName)
{
    if (g_pMassiveCore_82D2B1B0 == 0)
        return 0;
    if (sub_82A9B028(g_pMassiveCore_82D2B1B0, pName) == 0)
    {
        sub_82A9B068(g_pMassiveCore_82D2B1B0, -300, Glob_8207CAA8);
        *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = 0;
        return 0;
    }
    if (*(unsigned*)(g_pMassiveCore_82D2B1B0 + 0xD8) != 0
        && AI_CMassiveClientCore_FindName_82A995A8(g_pMassiveCore_82D2B1B0, pName) == 0)
    {
        sub_82A9B068(g_pMassiveCore_82D2B1B0, -300, Glob_8205FC5C, pName);
        return 0;
    }
    unsigned nZone = AI_CMassiveClientCore_FindZone_82A99310(g_pMassiveCore_82D2B1B0, pName);
    if (nZone != 0 && *(int*)(nZone + 0x10) != 0x10)
    {
        *(unsigned*)(g_pMassiveCore_82D2B1B0 + 0xEC) = nZone;
        sub_82A9E3B8((void*)nZone);
    }
    else
    {
        AI_CMassiveClientCore_AddZone_82A993A8(g_pMassiveCore_82D2B1B0, pName);
        if (*(int*)(g_pMassiveCore_82D2B1B0 + 0x10) == 5)
            *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = 8;
        if (g_f82D2B1E4 == 0 && *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) == 0xD)
            *(int*)(g_pMassiveCore_82D2B1B0 + 0x10) = 10;
    }
    return 1;
}

// retail 82A9A878 - PROVISIONAL name: state-machine step - issue OpenSession / LocateService / shutdown according to state at +0x10
long long AI_CMassiveClientCore_OpenSession_82A9A420(char* pThis);
extern void sub_82A99F10(int nArg);
extern const char Glob_8205FDD0[], Glob_8205FDF0[]; // "Failed to Locate Service: %d", "Open Session Failed: %d"

long long AI_CMassiveClientCore_StepConnect_82A9A878(char* pThis)
{
    char szMsg[0x40];
    long long nRes = 0;
    memset(szMsg, 0, 0x40);
    int nState = *(int*)(pThis + 0x10);
    const char* pFmt;
    if (nState == 5 || nState == 8)
    {
        nRes = AI_CMassiveClientCore_LocateService_82A99948(pThis);
        *(int*)(pThis + 0x10) = 7;
        if (nRes == 0)
            return 0;
        pFmt = Glob_8205FDD0;
    }
    else if (nState == 6)
    {
        sub_82A99F10(0);
        return -200;
    }
    else if (nState == 10)
    {
        nRes = AI_CMassiveClientCore_OpenSession_82A9A420(pThis);
        *(int*)(pThis + 0x10) = 9;
        if (nRes == 0)
            return 0;
        pFmt = Glob_8205FDF0;
    }
    else if (nState == 0xE)
    {
        *(int*)(pThis + 0x10) = 2;
        return nRes;
    }
    else
        return 0;
    sub_82ABD620(szMsg, 0x40, pFmt, (int)nRes);
    sub_82A9B068(pThis, (int)nRes, Glob_8207CAA8);
    sub_8294EF18(2, *(int*)(pThis + 0xC), szMsg);
    *(int*)(pThis + 0x10) = 0;
    return nRes;
}

// retail 82A9A420 - PROVISIONAL name: create and submit an OpenSession request (closes any existing session first)
extern int Linear_82AA0150(int p0); // CRequestOpenSession ctor (0x58 bytes)
extern int AI_CRequestOpenSession_Create_82AA0760(char* pThis, unsigned pListener, unsigned pSkuName, unsigned pSkuVersion, int nArg4, int nArg5, int nArg6);
extern const char Glob_8205FD2C[], Glob_8205FD00[], Glob_8205FCD4[], Glob_8205FCA8[];
// 8205FD2C "MP Create Session: %s", 8205FD00 "ALLOCATION Failed for CRequestOpenSession", 8205FCD4 "Failed To Create OpenSession Request: %d", 8205FCA8 "Failed To Submit OpenSession Request: %d"

long long AI_CMassiveClientCore_OpenSession_82A9A420(char* pThis)
{
    if (g_f82D2B1E4 != 0)
    {
        long long nClose = AI_CMassiveClientCore_CloseSession_82A99868(pThis);
        if (nClose != 0)
            return sub_82A9B068(pThis, (int)nClose, Glob_8207CAA8);
    }
    int nType = 1;
    if (*AI_Massive_EnsureIdState_82A9EE28() != 0)
    {
        sub_8294EF18(4, *(int*)(g_pMassiveCore_82D2B1B0 + 0xC), Glob_8205FD2C, *AI_Massive_EnsureIdState_82A9EE28());
        nType = 2;
    }
    int pReq = 0;
    void* pMem = sub_82ABB658(0x58);
    if (pMem != 0)
        pReq = Linear_82AA0150((int)pMem);
    if (pReq == 0)
    {
        char* pCore = g_pMassiveCore_82D2B1B0;
        sub_8294EF18(2, *(int*)(pCore + 0xC), Glob_8205FD00);
        *(int*)(pCore + 0x10) = 0;
        return sub_82A9B068(g_pMassiveCore_82D2B1B0, -99, Glob_8207CAA8);
    }
    char* pIdState = *AI_Massive_EnsureIdState_82A9EE28();
    long long nRes = AI_CRequestOpenSession_Create_82AA0760((char*)pReq, (unsigned)pThis, *(unsigned*)(pThis + 0xC0), *(unsigned*)(pThis + 0xC4), nType, (int)pIdState, 1);
    const char* pFmt;
    if (nRes == 0)
    {
        nRes = sub_82A9C180((void*)pReq);
        if (nRes == 0)
            return 0;
        pFmt = Glob_8205FCA8;
    }
    else
        pFmt = Glob_8205FCD4;
    return sub_82A9B068(pThis, (int)nRes, pFmt);
}

// retail 82A9A570 - PROVISIONAL name: handle a response request (type at +0x14): 0x11 server config, 0x23 connected, 0x73 disconnect
extern void AI_CRequestLocateService_CopyAddressList_82A9F730(char* pThis, char* pDest);
extern void AI_CRequestLocateService_CopyPortList_82A9F7B8(char* pThis, char* pDest);
extern int Linear_82AA07F8(int p0);
extern long long sub_82A9EFA0(void* pTime);
extern long long AI_CMassiveTime_GetAdjusted_82A9EFC8(char* pThis);
extern void sub_82A9B400(void* pList);
extern void sub_82A9B0A0(void* pList);
extern const char Glob_8205FB58[], Glob_8205FDA0[], Glob_8205FD78[], Glob_8205FD6C[], Glob_8205FD5C[], Glob_8205FD44[];
// 8205FB58 "ALLOCATION Failed for CAddressIndexPair List", FDA0 "Server Configuration: Impression Flush: %I64d", FD78 "Server Configuration: Shutdown Client",
// FD6C "Multiplayer", FD5C "Singleplayer", FD44 "Connected to Server %s"

void AI_CMassiveClientCore_OnResponse_82A9A570(char* pThis, char* pReq)
{
    int nType = *(int*)(pReq + 0x14);
    if (nType == 0x11)
    {
        int* pAddrList = 0;
        void* pMem = sub_82A9EF90(0x10);
        if (pMem != 0)
        {
            pAddrList = (int*)pMem;
            pAddrList[0] = 0;
            pAddrList[1] = 0;
            pAddrList[2] = 0;
            pAddrList[3] = 0;
        }
        if (pAddrList == 0)
        {
            sub_82A9FDA8(pThis, pReq);
            char* pCore = g_pMassiveCore_82D2B1B0;
            sub_8294EF18(2, *(int*)(pCore + 0xC), Glob_8205FB58);
            *(int*)(pCore + 0x10) = 0;
            sub_82A9B068(g_pMassiveCore_82D2B1B0, -99, Glob_8207CAA8);
            return;
        }
        AI_CRequestLocateService_CopyAddressList_82A9F730(pReq, (char*)pAddrList);
        int* pPortList = 0;
        pMem = sub_82A9EF90(0x10);
        if (pMem != 0)
        {
            pPortList = (int*)pMem;
            pPortList[0] = 0;
            pPortList[1] = 0;
            pPortList[2] = 0;
            pPortList[3] = 0;
        }
        AI_CRequestLocateService_CopyPortList_82A9F7B8(pReq, (char*)pPortList);
        Linear_82AA07F8((int)pPortList);
        sub_82A9B290(pAddrList);
        while (pAddrList[2] != 0)
        {
            int** pItem = (int**)sub_82A9B2C8(pAddrList);
            if (pItem != 0)
                (*(void (**)(int**, int))(*pItem))(pItem, 1);
            sub_82A9B2A0(pAddrList);
        }
        sub_82A9B3B8(pAddrList);
        sub_82A9B400(pAddrList);
        sub_82A9B0A0(pAddrList);
        *(long long*)(pThis + 0x60) = *(long long*)(pReq + 0x70);
        *(long long*)(pThis + 0x68) = sub_82A9EFA0(pThis + 0x48);
        long long nNow = AI_CMassiveTime_GetAdjusted_82A9EFC8(pThis + 0x48);
        *(long long*)(pThis + 0xA8) = nNow;
        *(long long*)(pThis + 0xB0) = nNow;
        unsigned nFlushMin = *(unsigned char*)(pReq + 0x7A);
        if (nFlushMin != 0)
        {
            long long nFlushMs = (long long)(int)(nFlushMin * 60000);
            *(long long*)(pThis + 0xA0) = nFlushMs;
            sub_8294EF18(4, *(int*)(g_pMassiveCore_82D2B1B0 + 0xC), Glob_8205FDA0, nFlushMs);
        }
        *(int*)(pThis + 0x10) = 10;
        *(unsigned short*)(pThis + 0x84) = *(unsigned short*)(pReq + 0x78) | *(unsigned short*)(pThis + 0x84);
        unsigned short nFlags = *(unsigned short*)(pThis + 0x84);
        if (nFlags & 1)
        {
            sub_8294EF18(4, *(int*)(pThis + 0xC), Glob_8205FD78);
            *(int*)(pThis + 0x10) = 6;
        }
        if (nFlags & 4)
            *(long long*)(g_pMassiveCore_82D2B1B0 + 0xA0) = 0;
    }
    else if (nType == 0x23)
    {
        g_f82D2B1E8 = *(int*)(pReq + 0x50);
        g_f82D2B1E4 = *(int*)(pReq + 0x54);
        *(int*)(pThis + 0x10) = 0xD;
        const char* pMode = (*AI_Massive_EnsureIdState_82A9EE28() != 0) ? Glob_8205FD6C : Glob_8205FD5C;
        sub_8294EF18(4, *(int*)(pThis + 0xC), Glob_8205FD44, pMode);
    }
    else if (nType == 0x73)
    {
        g_f82D2B1E4 = 0;
        if (*(int*)(pThis + 0x10) == 0xB)
            AI_CMassiveClientCore_BeginClose_82A9A260();
        else if (*(int*)(pThis + 0x10) == 0xC)
            AI_CMassiveClientCore_SetIdAndClose_82A9A338(*AI_Massive_EnsureIdState_82A9EE28());
    }
    sub_82A9FDA8(pThis, pReq);
}

// retail 82AA7408 - Mersenne Twister init_genrand (state at 82D2B320, index at 82BA38F4)
extern unsigned g_MTState_82D2B320[0x270];
extern int g_MTIndex_82BA38F4;
void sub_82AA7408(unsigned nSeed)
{
    int i = 1;
    g_MTState_82D2B320[0] = nSeed;
    unsigned* p = g_MTState_82D2B320;
    do
    {
        unsigned x = *p;
        p++;
        *p = x ^ (x >> 30);
        *p = *p * 1812433253u + i;
        i++;
    } while (p != g_MTState_82D2B320 + 0x26F);
    g_MTIndex_82BA38F4 = i;
}

// retail 82AA7460 - Mersenne Twister init_by_array (state at 82D2B320, 0x270 words)
void AI_MT_InitByArray_82AA7460(const unsigned* pKey, int nKeyLen)
{
    sub_82AA7408(19650218);
    int i = 1;
    int j = 0;
    int k = 0x270;
    if (nKeyLen >= 0x270)
        k = nKeyLen;
    else if (nKeyLen == 0)
        goto second;
    do
    {
        unsigned prev = g_MTState_82D2B320[i - 1];
        g_MTState_82D2B320[i] = ((prev ^ (prev >> 30)) * 1664525u ^ g_MTState_82D2B320[i]) + pKey[j] + j;
        i++;
        j++;
        if (i > 0x26F)
            i = 1;
        if (j >= nKeyLen)
            j = 0;
        k--;
    } while (k != 0);
second:
    for (int m = 0x26F; m != 0; m--)
    {
        unsigned prev = g_MTState_82D2B320[i - 1];
        g_MTState_82D2B320[i] = ((prev ^ (prev >> 30)) * 1566083941u ^ g_MTState_82D2B320[i]) - i;
        i++;
        if (i > 0x26F)
            i = 1;
    }
    g_MTState_82D2B320[0] = 0x80000000;
}

// retail 82AA7580 - Mersenne Twister genrand_int32 (N=624, M=397)
extern int g_MTIndex_82BA38F4;
extern const unsigned g_MTMag01_82BA38F8[2];
unsigned AI_MT_GenRandInt32_82AA7580()
{
    unsigned* mt = g_MTState_82D2B320;
    int idx = g_MTIndex_82BA38F4;
    if (idx > 0x26F)
    {
        if (idx == 0x271)
            sub_82AA7408(5489);
        int kk;
        unsigned y;
        for (kk = 0; kk < 227; kk++)
        {
            y = (mt[kk] & 0x80000000) | (mt[kk + 1] & 0x7FFFFFFF);
            mt[kk] = g_MTMag01_82BA38F8[y & 1] ^ (y >> 1) ^ mt[kk + 397];
        }
        for (; kk < 0x26F; kk++)
        {
            y = (mt[kk] & 0x80000000) | (mt[kk + 1] & 0x7FFFFFFF);
            mt[kk] = g_MTMag01_82BA38F8[y & 1] ^ (y >> 1) ^ mt[kk - 227];
        }
        y = (mt[0x26F] & 0x80000000) | (mt[0] & 0x7FFFFFFF);
        mt[0x26F] = g_MTMag01_82BA38F8[y & 1] ^ (y >> 1) ^ mt[396];
        idx = 0;
    }
    g_MTIndex_82BA38F4 = idx + 1;
    unsigned y = mt[idx];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    return y ^ (y >> 18);
}

// retail 82A99B00 - CMassiveClientCore::CMassiveClientCore(const SInitStruct*)
extern void* sub_82A9FC50(void* pThis, const char* pName);
extern void sub_82A9F048(void* pThis);      // CMassiveBenchMark::CMassiveBenchMark
extern void* AI_CMassiveTime_Construct_82A991D8(char* pThis);
extern void AI_CMassiveBaseObject_Construct_82A9B0C0(int* pThis, const char* pName);
extern int AI_CLog_CreateSingleton_82A9FF80(int nInitTag, const char* pLogPath);
extern const char* g_pszAdClientLogPath_82BA36C0;
extern const char Glob_8205FAF8[], Glob_8205F7C8[], Glob_8205FAC8[];
extern char Const_8205FAEC[];
extern void* Vtbl_82060EDC;
char* AI_CMassiveClientCore_Construct_82A99B00(char* pThis, int* pInit)
{
    sub_82A9FC50(pThis, Glob_8205FAF8);
    *(char**)pThis = Const_8205FAEC;
    sub_82A9F048(pThis + 0x28);
    AI_CMassiveTime_Construct_82A991D8(pThis + 0x48);
    AI_CMassiveBaseObject_Construct_82A9B0C0((int*)(pThis + 0x70), Glob_8205F7C8);
    *(void***)(pThis + 0x70) = &Vtbl_82060EDC;
    AI_CMassiveBaseObject_Construct_82A9B0C0((int*)(pThis + 0x88), Glob_8205F7C8);
    *(void***)(pThis + 0x88) = &Vtbl_82060EDC;
    *(long long*)(pThis + 0xA8) = 0;
    *(long long*)(pThis + 0xB0) = 0;
    *(long long*)(pThis + 0xB8) = 0;
    *(int*)(pThis + 0xC8) = 0;
    *(long long*)(pThis + 0xA0) = 0;
    *(int*)(pThis + 0xC0) = 0;
    *(int*)(pThis + 0xC4) = 0;
    *(int*)(pThis + 0xCC) = 0;
    *(int*)(pThis + 0xD0) = 0;
    *(int*)(pThis + 0xD4) = 0;
    *(int*)(pThis + 0xD8) = 0;
    *(int*)(pThis + 0xDC) = 0;
    *(int*)(pThis + 0xE0) = 0;
    *(int*)(pThis + 0xE4) = 0;
    *(int*)(pThis + 0xE8) = 0;
    *(int*)(pThis + 0xEC) = 0;
    g_pMassiveCore_82D2B1B0 = pThis;
    *(unsigned short*)(pThis + 0x84) = 0;
    *(unsigned short*)(pThis + 0x9C) = 0;
    AI_CLog_CreateSingleton_82A9FF80(pInit[4], g_pszAdClientLogPath_82BA36C0);
    if (AI_CMassiveClientCore_ValidateInitStruct_82A99238(pThis, (char**)pInit) == 0)
    {
        *(int*)(pThis + 0x10) = 0;
    }
    else
    {
        *(unsigned short*)(pThis + 0x9C) = (unsigned short)(*(unsigned short*)(pInit + 3) | *(unsigned short*)(pThis + 0x9C));
        *(int*)(pThis + 0xC0) = pInit[0];
        *(int*)(pThis + 0xC4) = pInit[1];
        *(long long*)(pThis + 0xA0) = (unsigned)pInit[5];
        if (pInit[5] == 0)
            sub_8294EF18(4, *(int*)(pThis + 0xC), Glob_8205FAC8);
        AI_CMassiveClientCore_SetGlobalString_82A9B530((const char*)pInit[6]);
        AI_CMassiveClientCore_SetGlobalString2_82A9B5F8((const char*)pInit[7]);
        AI_CMassiveClientCore_SetConfigBlock_82A9B6C0((const void*)pInit[2]);
        *(long long*)(pThis + 0x60) = 0;
        *(long long*)(pThis + 0x68) = sub_82A9EFA0(pThis + 0x48);
        *(int*)(pThis + 0x10) = 5;
    }
    return pThis;
}

// retail 82A9E740 - PROVISIONAL name: CZone response handler (0x33 impression update ok, 0x43 -> state 4, 0x65 log)
extern char* AI_CMassiveAssetInfo_Construct_82AA4F00(char* pThis, int nAssetId, int nFlag, int nArg3, int nArg4, int nArg5, long long nArg6, int nArg7,
                                                     unsigned short nShort0, unsigned short nShort1, float fValue1, float fValue2, const char* pUrl, const void* pHash);
extern void AI_Massive_CopyListInto_82AA6A30(char* pThis, void* pDestList);
extern void AI_Massive_CopyListInto_82AA6AB8(char* pThis, void* pDestList, int nValue);
extern void sub_82A9FDA8(void* pThis, void* pRequest);
extern const char Glob_82060AE8[];
void AI_CZone_OnResponse_82A9E740(char* pThis, char* pReq)
{
    int nType = *(int*)(pReq + 0x14);
    if (nType == 0x33)
    {
        AI_Massive_CopyListInto_82AA6AB8(pReq, pThis + 0x3C, (int)pThis);
        void* pMem = sub_82A9EF90(0x80);
        void* pInfo = pMem ? AI_CMassiveAssetInfo_Construct_82AA4F00((char*)pMem, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0, 0) : 0;
        void* pListMem = sub_82A9EF90(0xC);
        void* pEntry = pListMem ? sub_82A9EF68(pListMem, (unsigned)pInfo) : 0;
        sub_82A9B218(pThis + 0x4C, pEntry);
        AI_Massive_CopyListInto_82AA6A30(pReq, pThis + 0x4C);
        AI_CZone_CreateImpressionRequest_82A9E208(pThis);
        *(int*)(pThis + 0x10) = 2;
        char* pCore = (char*)sub_82A99228();
        if (*(int*)(pCore + 0x10) == 0xD || *(int*)((char*)sub_82A99228() + 0x10) == 0xF)
            *(int*)((char*)sub_82A99228() + 0x10) = 0xE;
    }
    else if (nType == 0x43)
    {
        *(int*)(pThis + 0x10) = 4;
    }
    else if (nType == 0x65)
    {
        sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060AE8);
    }
    sub_82A9FDA8(pThis, pReq);
    if (*(int*)(pThis + 0x10) == 4)
        AI_CMassiveClientCore_RemoveZone_82A99480((char*)sub_82A99228(), (unsigned)pThis);
}
