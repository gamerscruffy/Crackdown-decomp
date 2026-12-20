// Massive ad client SDK (third-party); PROVISIONAL raw model (class name from the "CMassiveClientCore" strings).
extern long long sub_82A9B068(void* pThis, int nCode, const char* pMsg, ...);
extern void sub_82A9FDA8(void* pThis, void* pRequest);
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
extern void sub_82A9C180(void* pReq);       // CRequest::Submit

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
