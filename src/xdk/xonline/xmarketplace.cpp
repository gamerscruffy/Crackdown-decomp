// XDK static library code: marketplace content counts, forwarded to the Live app through XMsg. The XDK supplied with
// the project has no Xbox headers. PROVISIONAL message layout and helper names.
typedef unsigned long DWORD;
typedef long HRESULT;

extern "C"
{
int XamUserGetSigninState(DWORD dwUserIndex);   // retail 82B670E4 (xam import)
DWORD XamGetMarketplaceContext(DWORD dwType);   // retail 82B67CD4 (xam import), PROVISIONAL name
HRESULT XMsgStartIORequest(DWORD dwApp, DWORD dwMessage, void* pOverlapped, void* pBuffer,
    DWORD cbBuffer); // retail 82B670C4 (xam import)
DWORD XapiGetLastOverlappedStatus(void); // retail 82746048, PROVISIONAL name
}

struct XMARKETPLACE_COUNTS_MSG
{
    DWORD dwUserIndex;
    DWORD dwContext;
    DWORD dwContentCategories;
    DWORD* pResults;
};

// retail 8292B808
extern "C" DWORD XContentGetMarketplaceCounts(DWORD dwUserIndex, DWORD dwContentCategories, DWORD cbResults,
    DWORD* pResults, void* pOverlapped)
{
    if (cbResults < 8)
        return 0x7A;
    if (pResults == 0)
        return 0x57;
    pResults[0] = 0;
    pResults[1] = 0;
    if (XamUserGetSigninState(dwUserIndex) != 2)
        return 0x4DD;

    XMARKETPLACE_COUNTS_MSG msg;
    msg.dwUserIndex = dwUserIndex;
    msg.dwContext = XamGetMarketplaceContext(9);
    msg.dwContentCategories = dwContentCategories;
    msg.pResults = pResults;
    if (XMsgStartIORequest(0xFC, 0x00058009, pOverlapped, &msg, sizeof(msg)) < 0)
        return 0x65B;
    if (pOverlapped == 0)
        return XapiGetLastOverlappedStatus() != 0 ? 0x65B : 0;
    return 0x3E5;
}
