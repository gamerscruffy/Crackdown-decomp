// z:\rtw\depts\prog\libraries\shared\live\XL_cPlayer.h
// Live::cLocalPlayer (0x88 bytes, vtable 820ACA40, cUpdate vtable 820ACA44): the signed-in local profile.
// Names from retail asserts: Instance(), LocalConsoleID(), SignIn(), eSignIn_None, m_SignIn.
#ifndef XL_CPLAYER_H
#define XL_CPLAYER_H

#include "live/utility/XL_U_cSingleton.h"
#include "live/utility/XL_U_cUpdate.h"
#include "live/utility/XL_U_cSignal.h"
#include "fundamental/cString.h"
#include <xtl.h>

namespace Live
{

class cLocalPlayer : public cSingleton<cLocalPlayer>, public virtual cUpdate
{
public:
    // XUSER_SIGNIN_STATE values; eSignIn_Local/eSignIn_Live are PROVISIONAL names.
    enum eSignIn
    {
        eSignIn_None = 0,
        eSignIn_Local = 1,
        eSignIn_Live = 2
    };

    cLocalPlayer(); // retail 824182D8
    virtual ~cLocalPlayer(); // retail 82418440 (deleting 824183D0)

    Fun_Runtime::cString Name() const; // retail 824184E0 PROVISIONAL name: the gamertag, L"<No Name>" on failure
    virtual void Update();             // retail 82418600 todo (reached through a vtordisp thunk)
    void RefreshSignIn();              // retail 82418870 PROVISIONAL name
    eSignIn SignIn() const;            // retail 82418938 (leaf, no .pdata)

    DWORD LocalConsoleID() const
    {
        return m_LocalConsoleID;
    }

    HANDLE m_hNotification;         // +0x0C PROVISIONAL name: XNotifyCreateListener handle, closed by the destructor
    DWORD m_LocalConsoleID;         // +0x10
    bool m_bSignInAllowed;          // +0x14 PROVISIONAL name: SignIn() reports eSignIn_None while false
    eSignIn m_SignIn;               // +0x18
    cSignal m_SignInChanged;        // +0x1C PROVISIONAL name: emitted by RefreshSignIn and when the online check ends
    bool m_bMultiplayerPrivilege;   // +0x40 PROVISIONAL name: XPRIVILEGE_MULTIPLAYER_SESSIONS
    LARGE_INTEGER m_CheckStartTime; // +0x48 PROVISIONAL name: QueryPerformanceCounter at RefreshSignIn, 0 when idle
    int m_nConnectionChanged;       // +0x50 PROVISIONAL name: set to 1 on XN_LIVE_CONNECTIONCHANGED
    cSignal m_ConnectionChanged;    // +0x54 PROVISIONAL name
    bool m_bOnlineCheckFailed;      // +0x78 PROVISIONAL name: a Live sign-in still counts as eSignIn_Local
    bool m_bOnlineCheckDone;        // +0x79 PROVISIONAL name
    bool m_bActive;                 // +0x7A PROVISIONAL name: Update and SignIn() do nothing while false
};

} // namespace Live

#endif
