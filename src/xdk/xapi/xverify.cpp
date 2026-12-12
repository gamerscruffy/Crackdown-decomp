// XDK static library code. The XDK supplied with the project has no Xbox headers. PROVISIONAL parameter names.
typedef unsigned long DWORD;
typedef long NTSTATUS;
typedef void* HANDLE;

struct XEX_EXECUTION_ID
{
    DWORD MediaID;
    DWORD Version;
    DWORD BaseVersion;
    unsigned short PublisherID;
};

extern "C"
{
NTSTATUS XamGetExecutionId(XEX_EXECUTION_ID** ppExecutionId); // retail 82B672B4 (xam import)
}

// retail 82746628
extern "C" DWORD XVerifySameFamily(DWORD dwTitleId)
{
    DWORD dwResult = 0x65B;
    XEX_EXECUTION_ID* pExecutionId;
    if (dwTitleId == 0 ||
        (XamGetExecutionId(&pExecutionId) >= 0 && pExecutionId->PublisherID == dwTitleId >> 16))
    {
        dwResult = 0;
    }
    return dwResult;
}
