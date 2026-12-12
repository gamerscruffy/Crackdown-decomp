// XDK static library code: XSession wrappers over the XAM message pump. The XDK supplied with the project has no Xbox
// headers, so the public XOnline signatures are declared here.
extern "C"
{
typedef unsigned long DWORD;
typedef long HRESULT;
typedef void* HANDLE;
struct XOVERLAPPED;

DWORD __stdcall GetLastError();                                          // retail 82746048
int XamSessionRefObjByHandle(HANDLE hSession, void** ppSession);         // retail 82B67D04 (xam import)
void ObDereferenceObject(void* pObject);                                 // retail 82B673F4 (xboxkrnl import)
HRESULT XMsgStartIORequest(DWORD dwApp, DWORD dwMessage, XOVERLAPPED* pOverlapped, void* pBuffer,
                           DWORD cbBuffer);                              // retail 82B670C4 (xam import)

int XamSessionCreateHandle(HANDLE* phSession);                             // retail 82B67D14 (xam import)
int __stdcall CloseHandle(HANDLE hObject);

struct XNKID
{
    unsigned char ab[8];
};

struct XSESSION_SEARCHRESULT_HEADER
{
    DWORD dwSearchResults;
    void* pResults;
};

struct XSESSION_CREATE_MSG // PROVISIONAL names for this and the two search messages
{
    void* pSession;
    DWORD dwFlags;
    DWORD dwMaxPublicSlots;
    DWORD dwMaxPrivateSlots;
    DWORD dwUserIndex;
    void* pSessionInfo;
    unsigned __int64* pqwSessionNonce;
};

struct XSESSION_SEARCH_MSG
{
    DWORD dwProcedureIndex;
    DWORD dwUserIndex;
    DWORD dwNumResults;
    unsigned short wNumProperties;
    unsigned short wNumContexts;
    void* pSearchProperties;
    void* pSearchContexts;
    DWORD cbResultsBuffer;
    XSESSION_SEARCHRESULT_HEADER* pSearchResults;
    DWORD dwNumUsers;
};

struct XSESSION_SEARCHBYID_MSG
{
    DWORD dwUserIndex;
    XNKID sessionID;
    DWORD cbResultsBuffer;
    XSESSION_SEARCHRESULT_HEADER* pSearchResults;
};

struct XSESSION_START_MSG // PROVISIONAL name: message built by XSessionStart
{
    void* pSession;
    DWORD dwFlags;
    unsigned __int64 qwReserved;
};

struct XSESSION_MEMBERS_MSG // PROVISIONAL name: message built by the join and leave wrappers
{
    void* pSession;
    DWORD dwUserCount;
    const unsigned __int64* pXuids;
    const DWORD* pdwUserIndexes;
    const int* pfPrivateSlots;
};

typedef unsigned __int64 XUID;

struct XSESSION_FLUSH_MSG // PROVISIONAL names for this and the two messages below
{
    void* pSession;
    DWORD adwUnused[5];
};

struct XSESSION_WRITESTATS_MSG
{
    void* pSession;
    XUID xuid;
    DWORD dwNumViews;
    const void* pViews;
};

struct XSESSION_ARBITRATION_MSG
{
    void* pSession;
    DWORD dwFlags;
    unsigned __int64 qwSessionNonce;
    DWORD dwTimeout;
    DWORD cbResultsBuffer;
    void* pRegistrationResults;
};

// retail 8292AF70
DWORD XSessionStart(HANDLE hSession, DWORD dwFlags, XOVERLAPPED* pOverlapped)
{
    void* pSession;
    DWORD dwError = XamSessionRefObjByHandle(hSession, &pSession);
    if (dwError == 0)
    {
        XSESSION_START_MSG msg;
        msg.pSession = pSession;
        msg.dwFlags = dwFlags;
        msg.qwReserved = 0;
        if (XMsgStartIORequest(0xFB, 0x000B0014, pOverlapped, &msg, sizeof(msg)) < 0)
            dwError = 0x65B;
        else if (pOverlapped == 0)
            dwError = GetLastError() != 0 ? 0x65B : 0;
        else
            dwError = 0x3E5;
        ObDereferenceObject(pSession);
    }
    return dwError;
}

// retail 8292AB48
DWORD XSessionDelete(HANDLE hSession, XOVERLAPPED* pOverlapped)
{
    void* pSession;
    DWORD dwError = XamSessionRefObjByHandle(hSession, &pSession);
    if (dwError == 0)
    {
        XSESSION_START_MSG msg;
        msg.pSession = pSession;
        msg.dwFlags = 0;
        msg.qwReserved = 0;
        if (XMsgStartIORequest(0xFB, 0x000B0011, pOverlapped, &msg, sizeof(msg)) < 0)
            dwError = 0x65B;
        else if (pOverlapped == 0)
            dwError = GetLastError() != 0 ? 0x65B : 0;
        else
            dwError = 0x3E5;
        ObDereferenceObject(pSession);
    }
    return dwError;
}

// retail 8292ABF8
DWORD XSessionJoinLocal(HANDLE hSession, DWORD dwUserCount, const DWORD* pdwUserIndexes,
                        const int* pfPrivateSlots, XOVERLAPPED* pOverlapped)
{
    void* pSession;
    DWORD dwError = XamSessionRefObjByHandle(hSession, &pSession);
    if (dwError == 0)
    {
        XSESSION_MEMBERS_MSG msg;
        msg.pSession = pSession;
        msg.dwUserCount = dwUserCount;
        msg.pXuids = 0;
        msg.pdwUserIndexes = pdwUserIndexes;
        msg.pfPrivateSlots = pfPrivateSlots;
        if (XMsgStartIORequest(0xFB, 0x000B0012, pOverlapped, &msg, sizeof(msg)) < 0)
            dwError = 0x65B;
        else if (pOverlapped == 0)
            dwError = GetLastError() != 0 ? 0x65B : 0;
        else
            dwError = 0x3E5;
        ObDereferenceObject(pSession);
    }
    return dwError;
}

// retail 8292ACA0
DWORD XSessionJoinRemote(HANDLE hSession, DWORD dwUserCount, const XUID* pXuids,
                         const int* pfPrivateSlots, XOVERLAPPED* pOverlapped)
{
    void* pSession;
    DWORD dwError = XamSessionRefObjByHandle(hSession, &pSession);
    if (dwError == 0)
    {
        XSESSION_MEMBERS_MSG msg;
        msg.pSession = pSession;
        msg.dwUserCount = dwUserCount;
        msg.pXuids = pXuids;
        msg.pdwUserIndexes = 0;
        msg.pfPrivateSlots = pfPrivateSlots;
        if (XMsgStartIORequest(0xFB, 0x000B0012, pOverlapped, &msg, sizeof(msg)) < 0)
            dwError = 0x65B;
        else if (pOverlapped == 0)
            dwError = GetLastError() != 0 ? 0x65B : 0;
        else
            dwError = 0x3E5;
        ObDereferenceObject(pSession);
    }
    return dwError;
}

// retail 8292AD48
DWORD XSessionLeaveLocal(HANDLE hSession, DWORD dwUserCount, const DWORD* pdwUserIndexes,
                         XOVERLAPPED* pOverlapped)
{
    void* pSession;
    DWORD dwError = XamSessionRefObjByHandle(hSession, &pSession);
    if (dwError == 0)
    {
        XSESSION_MEMBERS_MSG msg;
        msg.pSession = pSession;
        msg.dwUserCount = dwUserCount;
        msg.pXuids = 0;
        msg.pdwUserIndexes = pdwUserIndexes;
        msg.pfPrivateSlots = 0;
        if (XMsgStartIORequest(0xFB, 0x000B0013, pOverlapped, &msg, sizeof(msg)) < 0)
            dwError = 0x65B;
        else if (pOverlapped == 0)
            dwError = GetLastError() != 0 ? 0x65B : 0;
        else
            dwError = 0x3E5;
        ObDereferenceObject(pSession);
    }
    return dwError;
}

// retail 8292ADF0
DWORD XSessionLeaveRemote(HANDLE hSession, DWORD dwUserCount, const XUID* pXuids,
                          XOVERLAPPED* pOverlapped)
{
    void* pSession;
    DWORD dwError = XamSessionRefObjByHandle(hSession, &pSession);
    if (dwError == 0)
    {
        XSESSION_MEMBERS_MSG msg;
        msg.pSession = pSession;
        msg.dwUserCount = dwUserCount;
        msg.pXuids = pXuids;
        msg.pdwUserIndexes = 0;
        msg.pfPrivateSlots = 0;
        if (XMsgStartIORequest(0xFB, 0x000B0013, pOverlapped, &msg, sizeof(msg)) < 0)
            dwError = 0x65B;
        else if (pOverlapped == 0)
            dwError = GetLastError() != 0 ? 0x65B : 0;
        else
            dwError = 0x3E5;
        ObDereferenceObject(pSession);
    }
    return dwError;
}

// retail 8292B008
DWORD XSessionEnd(HANDLE hSession, XOVERLAPPED* pOverlapped)
{
    void* pSession;
    DWORD dwError = XamSessionRefObjByHandle(hSession, &pSession);
    if (dwError == 0)
    {
        XSESSION_START_MSG msg;
        msg.pSession = pSession;
        msg.dwFlags = 0;
        msg.qwReserved = 0;
        if (XMsgStartIORequest(0xFB, 0x000B0015, pOverlapped, &msg, sizeof(msg)) < 0)
            dwError = 0x65B;
        else if (pOverlapped == 0)
            dwError = GetLastError() != 0 ? 0x65B : 0;
        else
            dwError = 0x3E5;
        ObDereferenceObject(pSession);
    }
    return dwError;
}

// retail 8292B290. Only the session object is filled in; the rest of the message is left as it was.
DWORD XSessionFlushStats(HANDLE hSession, XOVERLAPPED* pOverlapped)
{
    void* pSession;
    DWORD dwError = XamSessionRefObjByHandle(hSession, &pSession);
    if (dwError == 0)
    {
        XSESSION_FLUSH_MSG msg;
        msg.pSession = pSession;
        if (XMsgStartIORequest(0xFB, 0x000B0026, pOverlapped, &msg, sizeof(msg)) < 0)
            dwError = 0x65B;
        else if (pOverlapped == 0)
            dwError = GetLastError() != 0 ? 0x65B : 0;
        else
            dwError = 0x3E5;
        ObDereferenceObject(pSession);
    }
    return dwError;
}

// retail 8292B330
DWORD XSessionWriteStats(HANDLE hSession, XUID xuid, DWORD dwNumViews, const void* pViews, XOVERLAPPED* pOverlapped)
{
    DWORD dwError = 0;
    DWORD dwXuidKind = (DWORD)(xuid >> 48);
    if ((dwXuidKind & 0xF) != 9 || (dwXuidKind & 0xC0) == 0)
    {
        void* pSession;
        dwError = XamSessionRefObjByHandle(hSession, &pSession);
        if (dwError == 0)
        {
            XSESSION_WRITESTATS_MSG msg;
            msg.pSession = pSession;
            msg.xuid = xuid;
            msg.dwNumViews = dwNumViews;
            msg.pViews = pViews;
            if (XMsgStartIORequest(0xFB, 0x000B0025, pOverlapped, &msg, sizeof(msg)) < 0)
                dwError = 0x65B;
            else if (pOverlapped == 0)
                dwError = GetLastError() != 0 ? 0x65B : 0;
            else
                dwError = 0x3E5;
            ObDereferenceObject(pSession);
        }
    }
    return dwError;
}

// retail 8292AE98
DWORD XSessionArbitrationRegister(HANDLE hSession, DWORD dwFlags, unsigned __int64 qwSessionNonce,
                                  DWORD* pcbResultsBuffer, void* pRegistrationResults, XOVERLAPPED* pOverlapped)
{
    DWORD dwError;
    if (pRegistrationResults != 0 && *pcbResultsBuffer >= 0xE08)
    {
        void* pSession;
        dwError = XamSessionRefObjByHandle(hSession, &pSession);
        if (dwError == 0)
        {
            XSESSION_ARBITRATION_MSG msg;
            msg.pSession = pSession;
            msg.dwFlags = dwFlags;
            msg.qwSessionNonce = qwSessionNonce;
            msg.dwTimeout = 300;
            msg.cbResultsBuffer = *pcbResultsBuffer;
            msg.pRegistrationResults = pRegistrationResults;
            if (XMsgStartIORequest(0xFB, 0x000B001A, pOverlapped, &msg, sizeof(msg)) < 0)
                dwError = 0x65B;
            else if (pOverlapped == 0)
                dwError = GetLastError() != 0 ? 0x65B : 0;
            else
                dwError = 0x3E5;
            ObDereferenceObject(pSession);
        }
    }
    else
    {
        *pcbResultsBuffer = 0xE08;
        dwError = 0x7A;
    }
    return dwError;
}

// retail 8292A9B8
DWORD XSessionCreate(DWORD dwFlags, DWORD dwUserIndex, DWORD dwMaxPublicSlots, DWORD dwMaxPrivateSlots,
                     unsigned __int64* pqwSessionNonce, void* pSessionInfo, XOVERLAPPED* pOverlapped, HANDLE* phSession)
{
    DWORD dwError;
    if (dwUserIndex < 4 && pSessionInfo != 0 && pqwSessionNonce != 0 && phSession != 0)
    {
        *phSession = (HANDLE)-1;
        if ((dwFlags & 0xFFFFE8C0) == 0 && (!(dwFlags & 0x8) || (dwFlags & 0x20))
            && (!(dwFlags & 0x10) || (dwFlags & 0x4)) && (!(dwFlags & 0x1) || (dwFlags & 0x2C))
            && (!(dwFlags & 0x700)
                || ((dwFlags & 0xA)
                    && ((dwFlags & 0x2) || !(dwFlags & 0x8) || (dwFlags & 0x700) == (dwFlags & 0x400)))))
        {
            dwError = XamSessionCreateHandle(phSession);
            if (dwError == 0)
            {
                void* pSession = 0;
                dwError = XamSessionRefObjByHandle(*phSession, &pSession);
                if (dwError == 0)
                {
                    XSESSION_CREATE_MSG msg;
                    msg.pSession = pSession;
                    msg.dwFlags = dwFlags;
                    msg.dwMaxPublicSlots = dwMaxPublicSlots;
                    msg.dwMaxPrivateSlots = dwMaxPrivateSlots;
                    msg.dwUserIndex = dwUserIndex;
                    msg.pSessionInfo = pSessionInfo;
                    msg.pqwSessionNonce = pqwSessionNonce;
                    if (XMsgStartIORequest(0xFB, 0x000B0010, pOverlapped, &msg, sizeof(msg)) < 0)
                        dwError = 0x65B;
                    else if (pOverlapped == 0)
                        dwError = GetLastError() != 0 ? 0x65B : 0;
                    else
                        dwError = 0x3E5;
                    if (dwError != 0x3E5 && dwError != 0)
                    {
                        CloseHandle(*phSession);
                        *phSession = 0;
                    }
                }
            }
        }
        else
            dwError = 0x57;
    }
    else
        dwError = 0x57;
    return dwError;
}

// retail 8292B0B8
DWORD XSessionSearchEx(DWORD dwProcedureIndex, DWORD dwUserIndex, DWORD dwNumResults, DWORD dwNumUsers,
                       unsigned short wNumProperties, unsigned short wNumContexts, void* pSearchProperties,
                       void* pSearchContexts, DWORD* pcbResultsBuffer, XSESSION_SEARCHRESULT_HEADER* pSearchResults,
                       XOVERLAPPED* pOverlapped)
{
    DWORD cbRequired = dwNumResults * 0x52E + 8;
    if (*pcbResultsBuffer >= cbRequired && pSearchResults != 0)
    {
        XSESSION_SEARCH_MSG msg;
        msg.dwProcedureIndex = dwProcedureIndex;
        msg.dwUserIndex = dwUserIndex;
        msg.dwNumResults = dwNumResults;
        msg.dwNumUsers = dwNumUsers;
        msg.wNumProperties = wNumProperties;
        msg.wNumContexts = wNumContexts;
        msg.pSearchProperties = pSearchProperties;
        msg.pSearchContexts = pSearchContexts;
        msg.pSearchResults = pSearchResults;
        pSearchResults->dwSearchResults = 0;
        pSearchResults->pResults = 0;
        msg.cbResultsBuffer = *pcbResultsBuffer;
        HRESULT hr = XMsgStartIORequest(0xFB, 0x000B001C, pOverlapped, &msg, sizeof(msg));
        if (hr < 0)
        {
            if (hr != (HRESULT)0x80155207)
                return 0x65B;
        }
        else if (pOverlapped == 0)
            return GetLastError() != 0 ? 0x65B : 0;
        else
            return 0x3E5;
    }
    *pcbResultsBuffer = cbRequired;
    return 0x7A;
}

// retail 8292B1A8
DWORD XSessionSearchByID(XNKID sessionID, DWORD dwUserIndex, DWORD* pcbResultsBuffer,
                         XSESSION_SEARCHRESULT_HEADER* pSearchResults, XOVERLAPPED* pOverlapped)
{
    if (*pcbResultsBuffer >= 0x536 && pSearchResults != 0)
    {
        XSESSION_SEARCHBYID_MSG msg;
        msg.dwUserIndex = dwUserIndex;
        msg.pSearchResults = pSearchResults;
        msg.sessionID = sessionID;
        pSearchResults->dwSearchResults = 0;
        pSearchResults->pResults = 0;
        msg.cbResultsBuffer = *pcbResultsBuffer;
        HRESULT hr = XMsgStartIORequest(0xFB, 0x000B001B, pOverlapped, &msg, sizeof(msg));
        if (hr < 0)
        {
            if (hr != (HRESULT)0x80155207)
                return 0x65B;
        }
        else if (pOverlapped == 0)
            return GetLastError() != 0 ? 0x65B : 0;
        else
            return 0x3E5;
    }
    *pcbResultsBuffer = 0x536;
    return 0x7A;
}
}
