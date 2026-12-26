// z:\rtw\depts\prog\libraries\shared\live\XL_cPlayer.cpp
#include "live/XL_cPlayer.h"
#include "live/XL_cFriend.h"
#include "fundamental/Timers.h"
#include "fundamental/Memory.h"
#include <string>

// retail 82744B50: XUserGetXUID. Not called by that name: the library's xuser.obj would clash with our replica.
extern DWORD RetUserXUID(DWORD dwUserIndex, XUID* pXuid);

namespace Live
{

cLocalPlayer::cLocalPlayer()
{
    m_hNotification = 0;
    m_bSignInAllowed = true;
    m_SignIn = eSignIn_None;
    m_nConnectionChanged = 1;
    m_bMultiplayerPrivilege = true;
    m_bOnlineCheckDone = true;
    m_bOnlineCheckFailed = false;
    m_bActive = false;
    m_CheckStartTime.QuadPart = 0;
}

cLocalPlayer::~cLocalPlayer()
{
    if (m_hNotification != 0)
    {
        CloseHandle(m_hNotification);
    }
}

Fun_Runtime::cString cLocalPlayer::Name() const
{
    const unsigned int nNameMultibyteLength = 16;
    char* sNameMultibyte = new(eMem_Default, __FILE__, 99) char[nNameMultibyteLength];
    if (XUserGetName(LocalConsoleID(), sNameMultibyte, nNameMultibyteLength) != ERROR_SUCCESS)
    {
        // ORIGINAL BUG: sNameMultibyte leaks on this path.
        return Fun_Runtime::cString(L"<No Name>");
    }
    sNameMultibyte[nNameMultibyteLength - 1] = 0;

    wchar_t* sName = new(eMem_Default, __FILE__, 110) wchar_t[nNameMultibyteLength];
    MultiByteToWideChar(CP_ACP, 0, sNameMultibyte, -1, sName, nNameMultibyteLength);
    delete[] sNameMultibyte;
    Fun_Runtime::cString::MyBase Name(sName);
    delete[] sName;
    return Fun_Runtime::cString(Name);
}

// retail 82418600: polls the system notifications, then finishes the online check of a Live sign-in (ban list
// lookup, given up after 2 s).
void cLocalPlayer::Update()
{
    if (!m_bActive)
        return;
    if (m_hNotification == 0)
        m_hNotification = XNotifyCreateListener(XNOTIFY_SYSTEM | XNOTIFY_LIVE);

    DWORD dwId;
    ULONG_PTR param = 0;
    bool bChanged = false;
    while (XNotifyGetNext(m_hNotification, XN_SYS_PROFILESETTINGCHANGED, &dwId, &(param = 0)))
        bChanged = true;
    while (XNotifyGetNext(m_hNotification, XN_SYS_SIGNINCHANGED, &dwId, &(param = 0)))
        bChanged = true;
    if (bChanged)
        RefreshSignIn();

    while (XNotifyGetNext(m_hNotification, XN_LIVE_CONNECTIONCHANGED, &dwId, &(param = 0)))
    {
        m_nConnectionChanged = param == XONLINE_S_LOGON_CONNECTION_ESTABLISHED ? 0 : 1;
        m_ConnectionChanged.Emit();
    }

    if (m_SignIn == eSignIn_Live && !m_bOnlineCheckDone)
    {
        XUID xuid;
        if (RetUserXUID(m_LocalConsoleID, &xuid) == 0 && xuid != 0)
        {
            bool bBanned;
            if (cFriendBanList::Instance().Lookup(&bBanned, xuid))
            {
                m_bOnlineCheckDone = true;
                m_bOnlineCheckFailed = bBanned;
            }
            else
            {
                QueryPerformanceCounter(&m_CheckStartTime);
            }
        }
        else
        {
            m_bOnlineCheckFailed = true;
            m_bOnlineCheckDone = true;
            m_CheckStartTime.QuadPart = 0;
            m_SignInChanged.Emit();
        }
    }

    if (m_CheckStartTime.QuadPart != 0
        && Fun_Runtime::cTimer::Ticks2Secs(Fun_Runtime::cTimer::GetTicks() - m_CheckStartTime.QuadPart) > 2.0f)
    {
        m_CheckStartTime.QuadPart = 0;
        m_SignInChanged.Emit();
    }
}

void cLocalPlayer::RefreshSignIn()
{
    m_SignIn = eSignIn_None;
    XUSER_SIGNIN_STATE State = XUserGetSigninState(m_LocalConsoleID);
    if (State == eXUserSigninState_SignedInLocally)
    {
        m_SignIn = eSignIn_Local;
    }
    else if (State == eXUserSigninState_SignedInToLive)
    {
        m_SignIn = eSignIn_Live;
    }

    if (m_SignIn == eSignIn_Live)
    {
        BOOL bResult = FALSE;
        if (XUserCheckPrivilege(m_LocalConsoleID, XPRIVILEGE_MULTIPLAYER_SESSIONS, &bResult) == ERROR_SUCCESS && bResult)
        {
            m_bMultiplayerPrivilege = true;
            m_bOnlineCheckDone = false;
        }
        else
        {
            m_bMultiplayerPrivilege = false;
            m_bOnlineCheckDone = false;
        }
    }
    else
    {
        m_bOnlineCheckDone = true;
        m_bMultiplayerPrivilege = false;
    }
    m_bOnlineCheckFailed = false;

    LARGE_INTEGER Now;
    QueryPerformanceCounter(&Now);
    m_CheckStartTime = Now;
    m_SignInChanged.Emit();
}

cLocalPlayer::eSignIn cLocalPlayer::SignIn() const
{
    if (!m_bSignInAllowed || !m_bActive)
    {
        return eSignIn_None;
    }
    if (m_SignIn == eSignIn_Live && (!m_bOnlineCheckDone || m_bOnlineCheckFailed))
    {
        return eSignIn_Local;
    }
    return m_SignIn;
}

} // namespace Live

// ---- adjustor thunks (PROVISIONAL names) ----
extern char* sub_824183D0(char* pThis, unsigned flags); // cLocalPlayer deleting destructor
extern void sub_82418600(char* pThis);                  // cLocalPlayer::Update

// retail 8245D728: virtual base (offset at this[-1])
char* cLocalPlayer_DtorThunk_8245D728(char* pThis, unsigned flags)
{
    return sub_824183D0(pThis - *(int*)(pThis - 4) - 0x84, flags);
}

// retail 8245D8F8: virtual base (offset at this[-1])
void cLocalPlayer_UpdateThunk_8245D8F8(char* pThis)
{
    sub_82418600(pThis - *(int*)(pThis - 4));
}
