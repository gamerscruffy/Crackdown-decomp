// Massive ad client SDK (third-party); PROVISIONAL raw model of the HTTP sub-object constructed by 82AA3538 (embedded in CNetworkManager at +0x60).
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern void sub_82AA41F8(void* pThis, int nSize); // allocate HTTP buffer
extern void sub_82AA3FD8(void* pThis);
extern const char Glob_82061C78[]; // "Can not set null request"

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
            sub_82AA41F8(pThis, 0x400);
        }
        *(int*)(pThis + 4) = pRequest;
        sub_82AA3FD8(pThis);
    }
    return 0;
}
