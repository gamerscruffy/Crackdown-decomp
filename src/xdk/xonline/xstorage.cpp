// XDK static library code: XStorage server path building, forwarded to the Live app through XMsg. The XDK supplied
// with the project has no Xbox headers. PROVISIONAL message layout names.
typedef unsigned long DWORD;
typedef long HRESULT;
typedef unsigned __int64 XUID;
typedef wchar_t WCHAR;

extern "C"
{
HRESULT XMsgInProcessCall(DWORD dwApp, DWORD dwMessage, void* pArg1, void* pArg2); // retail 82B67CA4 (xam import)
}

struct XSTORAGE_PATH_MSG
{
    DWORD dwUserIndex;
    XUID xuid;
    DWORD dwFacility;
    const void* pvFacilityInfo;
    DWORD cbFacilityInfo;
    const WCHAR* pwszItemName;
    WCHAR* pwszServerPath;
    DWORD* pcchServerPath;
};

// retail 8292B8D8
extern "C" DWORD XStorageBuildServerPath(DWORD dwUserIndex, DWORD dwFacility, const void* pvFacilityInfo,
    DWORD cbFacilityInfo, const WCHAR* pwszItemName, WCHAR* pwszServerPath, DWORD* pcchServerPath)
{
    XSTORAGE_PATH_MSG msg;
    msg.dwUserIndex = dwUserIndex;
    msg.xuid = 0;
    msg.dwFacility = dwFacility;
    msg.pvFacilityInfo = pvFacilityInfo;
    msg.cbFacilityInfo = cbFacilityInfo;
    msg.pwszItemName = pwszItemName;
    msg.pwszServerPath = pwszServerPath;
    msg.pcchServerPath = pcchServerPath;
    HRESULT hr = XMsgInProcessCall(0xFC, 0x00058035, &msg, 0);
    if (hr >= 0)
        return 0;
    if (hr == (HRESULT)0x80070057)
        return 0x57;
    if (hr == (HRESULT)0x8007007A)
        return 0x7A;
    return 0x65B;
}

// retail 8292B990
extern "C" DWORD XStorageBuildServerPathByXuid(XUID xuid, DWORD dwFacility, const void* pvFacilityInfo,
    DWORD cbFacilityInfo, const WCHAR* pwszItemName, WCHAR* pwszServerPath, DWORD* pcchServerPath)
{
    XSTORAGE_PATH_MSG msg;
    msg.dwUserIndex = 0xFE;
    msg.xuid = xuid;
    msg.dwFacility = dwFacility;
    msg.pvFacilityInfo = pvFacilityInfo;
    msg.cbFacilityInfo = cbFacilityInfo;
    msg.pwszItemName = pwszItemName;
    msg.pwszServerPath = pwszServerPath;
    msg.pcchServerPath = pcchServerPath;
    HRESULT hr = XMsgInProcessCall(0xFC, 0x00058035, &msg, 0);
    if (hr >= 0)
        return 0;
    if (hr == (HRESULT)0x80070057)
        return 0x57;
    if (hr == (HRESULT)0x8007007A)
        return 0x7A;
    return 0x65B;
}
