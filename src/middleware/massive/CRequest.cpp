// Massive ad client SDK (third-party); PROVISIONAL raw-offset model (CRequest named by the call-graph symbol CRequest::Allocate).
extern void sub_82A9FD38(void* pOwner, void* pRequest);
extern int sub_82A9BCE8(void* pRequest, void* pArg);
extern long long sub_82A9B068(void* pRequest, int nCode, const char* pMsg, ...);
extern const char Glob_820602E4[]; // "Could not allocate raw data buffer."

// retail 82A9C5E8 - PROVISIONAL name: attach a raw data buffer to the request and allocate it
long long AI_CRequest_SetRawData_82A9C5E8(char* pThis, void* pBuffer, void* pArg, int nSize)
{
    if (pBuffer == 0)
    {
        return -1100;
    }
    *(void**)(pThis + 0x2C) = pBuffer;
    *(int*)(pThis + 0x48) = nSize;
    sub_82A9FD38(pBuffer, pThis);
    if (sub_82A9BCE8(pThis, pArg) == 0)
    {
        return 0;
    }
    return sub_82A9B068(pThis, -99, Glob_820602E4);
}

extern void sub_82A9F438(void* pReq, void* pA, void* pB);
extern void sub_82AA0458(void* pReq, void* pA, void* pB, void* pC, void* pD, void* pE);
extern void sub_82A9C0D0(void* pReq, int nStatus); // CRequest::SetStatus
extern void sub_8294EF18(int nLevel, int nTag, const char* pFmt, ...);
extern const char Glob_82060D10[]; // "Created request successfully."
extern const char Glob_82061138[]; // "Created Request successfully."

// retail 82A9F840 - PROVISIONAL name: build a LocateService request (0x100-byte raw buffer, SKU name/version)
long long AI_CRequestLocateService_Create_82A9F840(char* pThis, void* pBuffer, void* pSkuName, void* pSkuVersion)
{
    if (pBuffer == 0 || pSkuName == 0 || pSkuVersion == 0)
    {
        return -1100;
    }
    if (AI_CRequest_SetRawData_82A9C5E8(pThis, pBuffer, (void*)0x100, 0x100) != 0)
    {
        return -1097;
    }
    sub_82A9F438(pThis, pSkuName, pSkuVersion);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82060D10);
    return 0;
}

// retail 82AA0760 - PROVISIONAL name: build an OpenSession request (0x200-byte raw buffer)
long long AI_CRequestOpenSession_Create_82AA0760(char* pThis, void* pBuffer, void* pSkuName, void* pSkuVersion,
                                                 void* pSessionType, void* pArg6, void* pArg7)
{
    if (pBuffer == 0 || pSkuName == 0 || pSkuVersion == 0)
    {
        return -1100;
    }
    // ORIGINAL BUG: the result of the raw-buffer allocation is ignored here (the LocateService variant checks it)
    AI_CRequest_SetRawData_82A9C5E8(pThis, pBuffer, (void*)0x200, 0x200);
    sub_82AA0458(pThis, pSkuName, pSkuVersion, pSessionType, pArg7, pArg6);
    sub_82A9C0D0(pThis, 2);
    sub_8294EF18(5, *(int*)(pThis + 0xC), Glob_82061138);
    return 0;
}
