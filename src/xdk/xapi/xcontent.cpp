// XDK static library code: XContent creation, forwarded to xam. The XDK supplied with the project has no Xbox
// headers. PROVISIONAL parameter names.
typedef unsigned long DWORD;

union XULARGE_INTEGER
{
    struct
    {
        DWORD HighPart;
        DWORD LowPart;
    } u;
    unsigned __int64 QuadPart;
};

struct XCONTENT_DATA
{
    DWORD DeviceID;
    DWORD dwContentType;
};

extern "C"
{
DWORD XamContentCreateEx(DWORD dwUserIndex, const char* szRootName, const XCONTENT_DATA* pContentData,
    DWORD dwContentFlags, DWORD* pdwDisposition, DWORD* pdwLicenseMask, DWORD dwFileCacheSize,
    XULARGE_INTEGER liContentSize, void* pOverlapped); // retail 82B67204 (xam import)
DWORD XamContentClose(const char* szRootName, void* pOverlapped);
DWORD XamContentDelete(DWORD dwUserIndex, const XCONTENT_DATA* pContentData, void* pOverlapped);
DWORD XamContentCreateEnumerator(DWORD dwUserIndex, DWORD DeviceID, DWORD dwContentType, DWORD dwContentFlags,
    DWORD cItem, DWORD* pcbBuffer, void** phEnum);
}

// Unnamed in retail; defined, like XContentClose, so xapilib's xcontent object is not linked in.
extern "C" DWORD XContentDelete(DWORD dwUserIndex, const XCONTENT_DATA* pContentData, void* pOverlapped)
{
    return XamContentDelete(dwUserIndex, pContentData, pOverlapped);
}

extern "C" DWORD XContentCreateEnumerator(DWORD dwUserIndex, DWORD DeviceID, DWORD dwContentType,
    DWORD dwContentFlags, DWORD cItem, DWORD* pcbBuffer, void** phEnum)
{
    return XamContentCreateEnumerator(dwUserIndex, DeviceID, dwContentType, dwContentFlags, cItem, pcbBuffer, phEnum);
}

// Retail folds this thunk into the import; defined so xapilib's xcontent object is not linked in.
extern "C" DWORD XContentClose(const char* szRootName, void* pOverlapped)
{
    return XamContentClose(szRootName, pOverlapped);
}

// retail 827458E0
extern "C" DWORD XContentCreateEx(DWORD dwUserIndex, const char* szRootName, const XCONTENT_DATA* pContentData,
    DWORD dwContentFlags, DWORD* pdwDisposition, DWORD* pdwLicenseMask, DWORD dwFileCacheSize,
    XULARGE_INTEGER liContentSize, void* pOverlapped)
{
    if (pContentData == 0 || pContentData->DeviceID == 0 || (dwContentFlags & 0x90) == 0x90)
        return 0x57;
    if (pContentData->dwContentType == 1 && (dwContentFlags & 0x80) == 0)
        dwContentFlags |= 0x10;
    return XamContentCreateEx(dwUserIndex, szRootName, pContentData, dwContentFlags, pdwDisposition, pdwLicenseMask,
        dwFileCacheSize, liContentSize, pOverlapped);
}

// retail 827459F0
extern "C" DWORD XContentCreate(DWORD dwUserIndex, const char* szRootName, const XCONTENT_DATA* pContentData,
    DWORD dwContentFlags, DWORD* pdwDisposition, DWORD* pdwLicenseMask, void* pOverlapped)
{
    XULARGE_INTEGER liContentSize = { 0, 0 };
    return XContentCreateEx(dwUserIndex, szRootName, pContentData, dwContentFlags, pdwDisposition, pdwLicenseMask, 0,
        liContentSize, pOverlapped);
}
