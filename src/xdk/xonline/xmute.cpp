// XDK static library code: mute list query. The XDK supplied with the project has no Xbox headers, so the public
// signature is declared here. PROVISIONAL names for the message struct and the XAM call.
extern "C"
{
typedef unsigned long DWORD;
typedef long HRESULT;
typedef unsigned __int64 XUID;

void XMsgInProcessCall(DWORD dwApp, DWORD dwMessage, void* pArg1, void* pArg2); // retail 82B67CA4 (xam import)

struct XUSER_MUTELISTQUERY_MSG
{
    DWORD dwUserIndex;
    XUID xuidRemoteTalker;
    HRESULT hr;
};

// retail 829297D0
HRESULT XUserMuteListQuery(DWORD dwUserIndex, XUID xuidRemoteTalker, int* pfOnMutelist)
{
    XUSER_MUTELISTQUERY_MSG msg;
    msg.dwUserIndex = dwUserIndex;
    msg.xuidRemoteTalker = xuidRemoteTalker;
    msg.hr = 0;
    XMsgInProcessCall(0xFC, 0x0005800E, &msg, pfOnMutelist);
    return msg.hr;
}
}
