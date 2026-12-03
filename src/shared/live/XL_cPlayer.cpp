// z:\rtw\depts\prog\libraries\shared\live\XL_cPlayer.cpp
#include "live/XL_cPlayer.h"
#include "fundamental/Memory.h"
#include <string>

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
