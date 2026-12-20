// Massive ad client SDK (third-party); PROVISIONAL raw model of the HTTP sub-object constructed by 82AA3538 (embedded in CNetworkManager at +0x60).
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern void* (*g_pfnRequestAlloc)(int); // retail 82BA37F4
extern const char Glob_82061C44[]; // "ALLOCATION Failed, could not allocate HTTP buffer."
extern void sub_82AA3FD8(void* pThis);
extern const char Glob_82061C78[]; // "Can not set null request"

// retail 82AA41F8 - PROVISIONAL name: allocate the HTTP buffer (+0x20 data, +0x24 cursor, +0x28 used, +0x2C capacity)
long long AI_CHttpClient_AllocBuffer_82AA41F8(char* pThis, int nSize)
{
    char* pBuf = (char*)g_pfnRequestAlloc(nSize);
    *(char**)(pThis + 0x20) = pBuf;
    *(char**)(pThis + 0x24) = pBuf;
    if (pBuf == 0)
    {
        *(int*)(pThis + 0x28) = 0;
        *(int*)(pThis + 0x2C) = 0;
        sub_8294EF18(1, *(int*)(pThis + 0x18), Glob_82061C44);
        return -99;
    }
    *(int*)(pThis + 0x2C) = nSize;
    *(int*)(pThis + 0x28) = 0;
    return 0;
}

// retail 82AA42E0 - PROVISIONAL name: set the current request (allocating the HTTP buffer if needed)
long long AI_CHttpClient_SetRequest_82AA42E0(char* pThis, int pRequest)
{
    if (pRequest == 0)
    {
        *(int*)(pThis + 4) = 0;
        sub_8294EF18(1, *(int*)(pThis + 0x18), Glob_82061C78);
        return -900;
    }
    if (pRequest != *(int*)(pThis + 4))
    {
        if (*(int*)(pThis + 0x20) == 0 || *(int*)(pThis + 0x2C) == 0)
        {
            AI_CHttpClient_AllocBuffer_82AA41F8(pThis, 0x400);
        }
        *(int*)(pThis + 4) = pRequest;
        sub_82AA3FD8(pThis);
    }
    return 0;
}

#include <string.h>
extern void (*g_pfnRequestFree)(void*); // retail 82BA37F0
extern const char Glob_82061C94[]; // "ALLOCATION Failed, could not reallocate HTTP buffer."

// retail 82AA4380 - PROVISIONAL name: grow the HTTP buffer to nSize, keeping the used bytes
long long AI_CHttpClient_ReallocBuffer_82AA4380(char* pThis, int nSize)
{
    if (*(int*)(pThis + 0x20) == 0 || *(int*)(pThis + 0x2C) == 0)
    {
        return AI_CHttpClient_AllocBuffer_82AA41F8(pThis, nSize);
    }
    char* pNew = (char*)g_pfnRequestAlloc(nSize);
    if (pNew == 0)
    {
        sub_8294EF18(1, *(int*)(pThis + 0x18), Glob_82061C94);
        return -99;
    }
    memcpy(pNew, *(void**)(pThis + 0x20), *(int*)(pThis + 0x28));
    g_pfnRequestFree(*(void**)(pThis + 0x20));
    *(char**)(pThis + 0x20) = pNew;
    *(int*)(pThis + 0x2C) = nSize;
    *(char**)(pThis + 0x24) = pNew + *(int*)(pThis + 0x28);
    return 0;
}
