// XDK static library code: XOnline calls that marshal their parameters into a schema message. The XDK supplied with the
// project has no Xbox headers, so the public signatures are declared here. PROVISIONAL names for the argument list class
// and the XAM buffer calls.
typedef unsigned long DWORD;
typedef long HRESULT;
typedef unsigned __int64 XUID;

struct XONLINE_ARGUMENT
{
    DWORD dwType;
    __int64 qwValue;
};

class cXOnlineArguments
{
public:
    void Add(const void* pValue); // retail 82929820

    XONLINE_ARGUMENT m_Arguments[32];
    DWORD m_Count;
};

extern "C"
{
HRESULT XLookupSchemaIndexFromOrdinal(DWORD dwOrdinal, DWORD* pdwIndex);
HRESULT XOnlinepGetContextSize(DWORD dwSchema, DWORD a, DWORD b, DWORD c, DWORD* pcbContext, DWORD d, DWORD e);
HRESULT XOnlineSetupUserBuffer(DWORD dwOrdinal, DWORD dwSchema, DWORD a, DWORD b, void* pBuffer, DWORD cbBuffer,
                               DWORD c, DWORD d, DWORD e, void** pp1, void** pp2, DWORD f, void** ppContext);
HRESULT XamAlloc(DWORD dwFlags, DWORD cb, void** ppBuffer);                     // retail 82B67CC4 (xam import)
void XamFree(void* pBuffer);                                                    // retail 82B67CB4 (xam import)
HRESULT XMsgInProcessCall(DWORD dwApp, DWORD dwMessage, void* pArg1, void* pArg2); // retail 82B67CA4 (xam import)
void __stdcall SetLastError(DWORD dwError);                                     // retail 82746068
}

// retail 82929850
extern "C" DWORD XFriendsCreateEnumerator(DWORD dwUserIndex, DWORD dwStartingIndex, DWORD cFriends, DWORD* pcbBuffer, void** ph)
{
    DWORD dwResult = 0;
    cXOnlineArguments args;
    args.m_Count = 0;
    void* pBuffer = 0;
    DWORD cbBuffer = 0;
    DWORD dwSchema;
    void* pContext;
    void* pUnused1;
    void* pUnused2;

    HRESULT hr = XLookupSchemaIndexFromOrdinal(0x206, &dwSchema);
    if (hr >= 0)
        hr = XOnlinepGetContextSize(dwSchema, 0, 0, 0, &cbBuffer, 0, 0);
    if (hr >= 0)
        hr = XamAlloc(0, cbBuffer, &pBuffer);
    if (hr >= 0)
        hr = XOnlineSetupUserBuffer(0x206, dwSchema, 0, 0, pBuffer, cbBuffer, 0, 0, 0, &pUnused1, &pUnused2, 0,
                                    &pContext);
    if (hr >= 0)
    {
        args.Add(&dwUserIndex);
        args.Add(&dwStartingIndex);
        args.Add(&cFriends);
        args.Add(pcbBuffer);
        args.Add(ph);
        hr = XMsgInProcessCall(0xFC, 0x00058020, pContext, &args);
    }

    if (hr < 0)
    {
        if (pBuffer != 0)
            XamFree(pBuffer);
        SetLastError(hr);
        dwResult = 0x65B;
    }
    else
        XamFree(pBuffer);
    return dwResult;
}

// retail 829299B0
extern "C" DWORD XInviteGetAcceptedInfo(DWORD dwUserIndex, void* pInfo)
{
    DWORD dwResult = 0;
    cXOnlineArguments args;
    args.m_Count = 0;
    void* pBuffer = 0;
    DWORD cbBuffer = 0;
    DWORD dwSchema;
    void* pContext;
    void* pUnused1;
    void* pUnused2;

    HRESULT hr = XLookupSchemaIndexFromOrdinal(0x586, &dwSchema);
    if (hr >= 0)
        hr = XOnlinepGetContextSize(dwSchema, 0, 0, 0, &cbBuffer, 0, 0);
    if (hr >= 0)
        hr = XamAlloc(0, cbBuffer, &pBuffer);
    if (hr >= 0)
        hr = XOnlineSetupUserBuffer(0x586, dwSchema, 0, 0, pBuffer, cbBuffer, 0, 0, 0, &pUnused1, &pUnused2, 0,
                                    &pContext);
    if (hr >= 0)
    {
        args.Add(&dwUserIndex);
        args.Add(pInfo);
        hr = XMsgInProcessCall(0xFC, 0x00058023, pContext, &args);
    }

    if (hr < 0)
    {
        if (pBuffer != 0)
            XamFree(pBuffer);
        SetLastError(hr);
        dwResult = 0x65B;
    }
    else
        XamFree(pBuffer);
    return dwResult;
}

// retail 82929DE8
extern "C" DWORD XPresenceCreateEnumerator(DWORD dwUserIndex, DWORD cPeers, const XUID* pPeers, DWORD dwStartingIndex, DWORD cPeersToReturn, DWORD* pcbBuffer, void** ph)
{
    DWORD dwResult = 0;
    cXOnlineArguments args;
    args.m_Count = 0;
    void* pBuffer = 0;
    DWORD cbBuffer = 0;
    DWORD dwSchema;
    void* pContext;
    void* pUnused1;
    void* pUnused2;

    HRESULT hr = XLookupSchemaIndexFromOrdinal(0xB, &dwSchema);
    if (hr >= 0)
        hr = XOnlinepGetContextSize(dwSchema, 0, 0, 0, &cbBuffer, 0, 0);
    if (hr >= 0)
        hr = XamAlloc(0, cbBuffer, &pBuffer);
    if (hr >= 0)
        hr = XOnlineSetupUserBuffer(0xB, dwSchema, 0, 0, pBuffer, cbBuffer, 0, 0, 0, &pUnused1, &pUnused2, 0,
                                    &pContext);
    if (hr >= 0)
    {
        args.Add(&dwUserIndex);
        args.Add(&cPeers);
        args.Add(pPeers);
        args.Add(&dwStartingIndex);
        args.Add(&cPeersToReturn);
        args.Add(pcbBuffer);
        args.Add(ph);
        hr = XMsgInProcessCall(0xFC, 0x00058019, pContext, &args);
    }

    if (hr < 0)
    {
        if (pBuffer != 0)
            XamFree(pBuffer);
        SetLastError(hr);
        dwResult = 0x65B;
    }
    else
        XamFree(pBuffer);
    return dwResult;
}

// retail 82929F68
extern "C" DWORD XPresenceInitialize(DWORD cPeerSubscriptions)
{
    DWORD dwResult = 0;
    cXOnlineArguments args;
    args.m_Count = 0;
    void* pBuffer = 0;
    DWORD cbBuffer = 0;
    DWORD dwSchema;
    void* pContext;
    void* pUnused1;
    void* pUnused2;

    HRESULT hr = XLookupSchemaIndexFromOrdinal(0x10, &dwSchema);
    if (hr >= 0)
        hr = XOnlinepGetContextSize(dwSchema, 0, 0, 0, &cbBuffer, 0, 0);
    if (hr >= 0)
        hr = XamAlloc(0, cbBuffer, &pBuffer);
    if (hr >= 0)
        hr = XOnlineSetupUserBuffer(0x10, dwSchema, 0, 0, pBuffer, cbBuffer, 0, 0, 0, &pUnused1, &pUnused2, 0,
                                    &pContext);
    if (hr >= 0)
    {
        args.Add(&cPeerSubscriptions);
        hr = XMsgInProcessCall(0xFC, 0x00058037, pContext, &args);
    }

    if (hr < 0)
    {
        if (pBuffer != 0)
            XamFree(pBuffer);
        SetLastError(hr);
        dwResult = 0x65B;
    }
    else
        XamFree(pBuffer);
    return dwResult;
}

// retail 8292A0A0
extern "C" DWORD XPresenceSubscribe(DWORD dwUserIndex, DWORD cPeers, const XUID* pPeers)
{
    DWORD dwResult = 0;
    cXOnlineArguments args;
    args.m_Count = 0;
    void* pBuffer = 0;
    DWORD cbBuffer = 0;
    DWORD dwSchema;
    void* pContext;
    void* pUnused1;
    void* pUnused2;

    HRESULT hr = XLookupSchemaIndexFromOrdinal(0xD, &dwSchema);
    if (hr >= 0)
        hr = XOnlinepGetContextSize(dwSchema, 0, 0, 0, &cbBuffer, 0, 0);
    if (hr >= 0)
        hr = XamAlloc(0, cbBuffer, &pBuffer);
    if (hr >= 0)
        hr = XOnlineSetupUserBuffer(0xD, dwSchema, 0, 0, pBuffer, cbBuffer, 0, 0, 0, &pUnused1, &pUnused2, 0,
                                    &pContext);
    if (hr >= 0)
    {
        args.Add(&dwUserIndex);
        args.Add(&cPeers);
        args.Add(pPeers);
        hr = XMsgInProcessCall(0xFC, 0x0005801E, pContext, &args);
    }

    if (hr < 0)
    {
        if (pBuffer != 0)
            XamFree(pBuffer);
        SetLastError(hr);
        dwResult = 0x65B;
    }
    else
        XamFree(pBuffer);
    return dwResult;
}

// retail 8292A1E0
extern "C" DWORD XPresenceUnsubscribe(DWORD dwUserIndex, DWORD cPeers, const XUID* pPeers)
{
    DWORD dwResult = 0;
    cXOnlineArguments args;
    args.m_Count = 0;
    void* pBuffer = 0;
    DWORD cbBuffer = 0;
    DWORD dwSchema;
    void* pContext;
    void* pUnused1;
    void* pUnused2;

    HRESULT hr = XLookupSchemaIndexFromOrdinal(0xE, &dwSchema);
    if (hr >= 0)
        hr = XOnlinepGetContextSize(dwSchema, 0, 0, 0, &cbBuffer, 0, 0);
    if (hr >= 0)
        hr = XamAlloc(0, cbBuffer, &pBuffer);
    if (hr >= 0)
        hr = XOnlineSetupUserBuffer(0xE, dwSchema, 0, 0, pBuffer, cbBuffer, 0, 0, 0, &pUnused1, &pUnused2, 0,
                                    &pContext);
    if (hr >= 0)
    {
        args.Add(&dwUserIndex);
        args.Add(&cPeers);
        args.Add(pPeers);
        hr = XMsgInProcessCall(0xFC, 0x00058044, pContext, &args);
    }

    if (hr < 0)
    {
        if (pBuffer != 0)
            XamFree(pBuffer);
        SetLastError(hr);
        dwResult = 0x65B;
    }
    else
        XamFree(pBuffer);
    return dwResult;
}
