// XDK static library code: XOnline queries over the XAM message pump.
typedef unsigned long DWORD;
typedef long HRESULT;

extern "C"
{
HRESULT XMsgInProcessCall(DWORD dwApp, DWORD dwMessage, void* pArg1, void* pArg2); // retail 82B67CA4 (xam import)

// retail 8292B460
DWORD XOnlineGetNatType()
{
    DWORD dwNatType;
    HRESULT hr = XMsgInProcessCall(0xFC, 0x00058006, &dwNatType, 0);
    return hr < 0 ? 1 : dwNatType;
}
}
