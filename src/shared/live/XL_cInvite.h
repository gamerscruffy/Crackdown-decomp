// z:\rtw\depts\prog\libraries\shared\live\XL_cInvite.h (no header path survives; the .cpp is XL_cInvite.cpp)
// Live game invites: cInvite catches XN_LIVE_INVITE_ACCEPTED and keeps the accepted XINVITE_INFO (2006 Release
// asserts: "HasInvite()", "0L==XInviteGetAcceptedInfo( cLocalPlayer::Instance().LocalConsoleID(), &Invite )");
// cInviteSender queues invites and sends them one at a time with XInviteSend.
#ifndef XL_CINVITE_H
#define XL_CINVITE_H

#include "live/utility/XL_U_cSingleton.h"
#include "live/utility/XL_U_cUpdate.h"
#include "live/utility/XL_U_cSignal.h"
#include "fundamental/cString.h"
#include <xtl.h>
#include <xonline.h>
#include <deque>

namespace Live
{

// PROVISIONAL name (from the file name only). 0x90 bytes: vtable 820ACA18, vbtable 820ACA24, cUpdate (vtable 820ACA1C) at +0x8C behind a vtordisp.
// Instance() is retail 82693218 (constructor inlined).
class cInvite : public cSingleton<cInvite>, public virtual cUpdate
{
public:
    cInvite()
    {
        m_bHasInvite = false;
        m_bCheckPending = false;
        m_hNotification = XNotifyCreateListener(XNOTIFY_LIVE);
    }
    virtual ~cInvite(); // retail 82417788 (scalar deleting, body inlined)
    virtual void Update(); // retail 82417920 (through vtordisp thunk 8245D798)

    bool HasInvite() const
    {
        return m_bHasInvite;
    }

    bool m_bCheckPending;    // +0x08 PROVISIONAL name: Update asks for the accepted invite even without a notification
    bool m_bHasInvite;       // +0x09
    XINVITE_INFO m_Invite;   // +0x0A (pack 1 in xonline.h)
    HANDLE m_hNotification;  // +0x60 PROVISIONAL name: XNotifyCreateListener(XNOTIFY_LIVE), closed by the destructor
    cSignal1<const XINVITE_INFO&> m_InviteAccepted; // +0x64 PROVISIONAL name (vtable 820ACA2C)
};

// PROVISIONAL name: 0x70 bytes, vtable 820ACA34, cUpdate (vtable 820ACA38) at +4 (not virtual here).
// Instance() is retail 82693340 (constructor inlined).
class cInviteSender : public cSingleton<cInviteSender>, public cUpdate
{
public:
    // PROVISIONAL names
    enum eState
    {
        eState_Idle = 0,
        eState_Sending = 1
    };

    // PROVISIONAL name: one queued invite (0x28 bytes).
    struct sInvite
    {
        XUID m_Xuid;                 // +0x00
        Fun_Runtime::cString m_Text; // +0x08
    };

    cInviteSender()
    {
        m_pText = 0;
        m_State = eState_Idle;
    }
    virtual ~cInviteSender(); // retail 82417AF8 (deleting 82417A18)
    virtual void Update();    // retail 82417BA0

    void SendNext();      // retail 82417CE0 PROVISIONAL name
    void UpdateSending(); // retail 82417EC8 PROVISIONAL name

    eState m_State;   // +0x08
    std::deque<sInvite, Fun_Runtime::cAllocator<sInvite, eMem_XboxLive> > m_Queue; // +0x0C PROVISIONAL name
    wchar_t* m_pText; // +0x20 PROVISIONAL name: XInviteSend's text, alive until the send ends
    XUID m_Xuid;      // +0x28 PROVISIONAL name: XInviteSend's invitee
    XOVERLAPPED m_Overlapped; // +0x30
    cSignal m_InviteAccepted; // +0x4C PROVISIONAL name: emitted by Update when a friend accepted an invite
};

// PROVISIONAL name: a gate on cInviteSender::Update that nothing in Final writes (a debug toggle like
// g_bDisableFriendList). retail 82DE2925
extern bool g_bDisableInviteSender;

} // namespace Live

#endif
