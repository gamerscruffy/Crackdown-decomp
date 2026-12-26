// z:\rtw\depts\prog\libraries\shared\live\XL_cInvite.cpp
#include "live/XL_cInvite.h"
#include "live/XL_cPlayer.h"
#include "live/XL_cFriend.h"
#include <string.h>

namespace Live
{

bool g_bDisableInviteSender;

cInvite::~cInvite()
{
    if (m_hNotification != 0)
    {
        CloseHandle(m_hNotification);
    }
}

void cInvite::Update()
{
    if (cLocalPlayer::Instance().SignIn() != cLocalPlayer::eSignIn_Live)
    {
        return;
    }
    DWORD id;
    ULONG_PTR param;
    while (m_bCheckPending || XNotifyGetNext(m_hNotification, XN_LIVE_INVITE_ACCEPTED, &id, &param))
    {
        XINVITE_INFO Invite = { 0 };
        if (XInviteGetAcceptedInfo(cLocalPlayer::Instance().LocalConsoleID(), &Invite) != ERROR_SUCCESS)
        {
            break;
        }
        if (Invite.dwTitleID == 0x4D5307DC) // Crackdown's title ID
        {
            m_Invite = Invite;
            m_bHasInvite = true;
            m_InviteAccepted.Emit(m_Invite);
        }
    }
    m_bCheckPending = false;
}

cInviteSender::~cInviteSender()
{
    if (m_pText != 0)
    {
        delete[] m_pText;
        m_pText = 0;
    }
}

void cInviteSender::Update()
{
    if (g_bDisableInviteSender)
    {
        return;
    }
    if (cLocalPlayer::Instance().SignIn() != cLocalPlayer::eSignIn_Live)
    {
        return;
    }

    bool bAccepted = false;
    for (cFriendList::tFriends::iterator it = cFriendList::Instance().m_Friends.begin();
         it != cFriendList::Instance().m_Friends.end(); ++it)
    {
        if (it->CheckInviteAccepted())
        {
            bAccepted = true;
        }
    }
    if (bAccepted)
    {
        m_InviteAccepted.Emit();
    }

    if (m_State == eState_Idle)
    {
        SendNext();
    }
    else if (m_State == eState_Sending)
    {
        UpdateSending();
    }
}

void cInviteSender::SendNext()
{
    if (m_Queue.empty())
    {
        return;
    }
    m_Xuid = m_Queue.front().m_Xuid;
    if (m_pText != 0)
    {
        delete[] m_pText;
        m_pText = 0;
    }
    m_pText = new (eMem_Default, __FILE__, __LINE__) wchar_t[m_Queue.front().m_Text.size() + 1]; // retail line 222
    wcscpy(m_pText, m_Queue.front().m_Text.c_str());
    ZeroMemory(&m_Overlapped, sizeof(m_Overlapped));
    DWORD result = XInviteSend(cLocalPlayer::Instance().LocalConsoleID(), 1, &m_Xuid, m_pText, &m_Overlapped);
    if (result == ERROR_SUCCESS || result == ERROR_IO_PENDING)
    {
        m_State = eState_Sending;
    }
    else
    {
        // Failed: retry it after the rest of the queue.
        sInvite invite = m_Queue.front();
        m_Queue.pop_front();
        m_Queue.push_back(invite);
        m_State = eState_Idle;
    }
}

void cInviteSender::UpdateSending()
{
    if (!XHasOverlappedIoCompleted(&m_Overlapped))
    {
        return;
    }
    if (XGetOverlappedExtendedError(&m_Overlapped) != ERROR_SUCCESS)
    {
        // Failed: retry it after the rest of the queue.
        sInvite invite = m_Queue.front();
        m_Queue.pop_front();
        m_Queue.push_back(invite);
        m_State = eState_Idle;
        return;
    }
    m_Queue.pop_front();
    m_State = eState_Idle;
}

} // namespace Live

// ---- adjustor thunks (PROVISIONAL names) ----
extern char* sub_82417A18(char* pThis, unsigned flags); // cInviteSender deleting destructor
extern char* sub_82417788(char* pThis, unsigned flags); // cInvite deleting destructor
extern void sub_82417920(char* pThis);                  // cInvite::Update

// retail 8245D6C0: secondary base at +4 -> cInviteSender deleting destructor
char* cInviteSender_DtorThunk_8245D6C0(char* pThis, unsigned flags)
{
    return sub_82417A18(pThis - 4, flags);
}

// retail 8245D758: virtual base (offset at this[-1]) -> cInvite deleting destructor
char* cInvite_DtorThunk_8245D758(char* pThis, unsigned flags)
{
    return sub_82417788(pThis - *(int*)(pThis - 4) - 0x8C, flags);
}

// retail 8245D798: vtordisp thunk, virtual base -> cInvite::Update
void cInvite_UpdateThunk_8245D798(char* pThis)
{
    sub_82417920(pThis - *(int*)(pThis - 4));
}
