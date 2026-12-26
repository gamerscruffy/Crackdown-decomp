// z:\rtw\depts\prog\libraries\shared\live\XL_cFriend.cpp
#include "live/XL_cFriend.h"
#include "live/XL_cLive.h"
#include "fundamental/Timers.h"
#include <algorithm>
#include <string.h>

namespace Live
{

bool g_bDisableFriendList;

#pragma inline_depth(0)
Fun_Runtime::cString cFriend::Gamertag() const
{
    unsigned int nLength = 0;
    while (nLength <= XUSER_NAME_SIZE - 1 && m_Friend.szGamertag[nLength] != 0)
    {
        nLength++;
    }
    return Fun_Runtime::cString(m_Friend.szGamertag, m_Friend.szGamertag + nLength);
}
#pragma inline_depth()

bool cFriend::IsJoinable() const
{
    if (m_bBanned)
    {
        return false;
    }
    if (!(m_Friend.dwFriendState & XONLINE_FRIENDSTATE_FLAG_ONLINE))
    {
        return false;
    }
    if (!(m_Friend.dwFriendState & XONLINE_FRIENDSTATE_FLAG_JOINABLE)
        && !(m_Friend.dwFriendState & XONLINE_FRIENDSTATE_FLAG_RECEIVEDINVITE))
    {
        return false;
    }
    if (m_Friend.dwTitleID != 0x4D5307DC) // Crackdown's title ID
    {
        return false;
    }
    for (unsigned int i = 0; i < sizeof(m_Friend.sessionID); i++)
    {
        if (m_Friend.sessionID.ab[i] != 0)
        {
            return true;
        }
    }
    return false;
}

cFriendList::cFriendList()
{
    m_State = eState_Idle;
    m_pBuffer = 0;
    m_bUpToDate = false;
    m_bDiscard = false;
    m_SignIn = cLocalPlayer::Instance().SignIn();
    if (m_SignIn != cLocalPlayer::eSignIn_None)
    {
        m_Gamertag = cLocalPlayer::Instance().Name();
    }
    m_SignInSlot.Bind(this, &cFriendList::OnSignInChanged);
    cLocalPlayer::Instance().m_SignInChanged.Connect(&m_SignInSlot);
    m_hNotification = XNotifyCreateListener(XNOTIFY_FRIENDS);
}

cFriendList::~cFriendList()
{
    cLocalPlayer::Instance().m_SignInChanged.Disconnect(&m_SignInSlot);
    CloseHandle(m_hNotification);
    if (m_pBuffer)
    {
        Fun_Runtime::cMemoryBlock block(m_pBuffer, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        m_pBuffer = 0;
    }
}

void cFriendList::OnSignInChanged()
{
    cLocalPlayer& player = cLocalPlayer::Instance();
    if (!player.m_bOnlineCheckDone || player.m_CheckStartTime.QuadPart != 0)
    {
        return;
    }
    cLocalPlayer::eSignIn signIn = cLocalPlayer::Instance().SignIn();
    Fun_Runtime::cString gamertag;
    if (signIn != cLocalPlayer::eSignIn_None)
    {
        gamertag = cLocalPlayer::Instance().Name();
    }
    if (signIn != m_SignIn || !(gamertag == m_Gamertag))
    {
        m_SignIn = signIn;
        m_Gamertag = gamertag;
        m_Friends.clear();
        if (m_State != eState_Idle)
        {
            m_bDiscard = true;
        }
        m_bUpToDate = false;
        m_Changed.Emit();
    }
}

void cFriendList::Update()
{
    if (g_bDisableFriendList)
    {
        return;
    }
    if (cLocalPlayer::Instance().SignIn() != cLocalPlayer::eSignIn_Live)
    {
        return;
    }

    DWORD id;
    ULONG_PTR param;
    BOOL bPresenceChanged = XNotifyGetNext(m_hNotification, XN_FRIENDS_PRESENCE_CHANGED, &id, &param);
    BOOL bFriendAdded = XNotifyGetNext(m_hNotification, XN_FRIENDS_FRIEND_ADDED, &id, &param);
    BOOL bFriendRemoved = XNotifyGetNext(m_hNotification, XN_FRIENDS_FRIEND_REMOVED, &id, &param);
    if (bPresenceChanged || bFriendAdded || bFriendRemoved)
    {
        m_bUpToDate = false;
    }

    switch (m_State)
    {
    case eState_Idle:
    {
        LARGE_INTEGER now;
        now.QuadPart = Fun_Runtime::cTimer::GetTicks();
        if (!m_bUpToDate || Fun_Runtime::cTimer::Ticks2Secs(now.QuadPart - m_LastRefresh.QuadPart) > 120.0f)
        {
            m_LastRefresh = now;
            m_bUpToDate = true;
            m_NewFriends.clear();
            m_NewFriends.reserve(MAX_FRIENDS);
            m_State = eState_CreateEnumerator;
        }
        break;
    }
    case eState_CreateEnumerator:
    {
        Log(L"Get list of friends size");
        m_dwUserIndex = cLocalPlayer::Instance().LocalConsoleID();
        m_dwFriendsToReturn = MAX_FRIENDS;
        DWORD nResult = XFriendsCreateEnumerator(m_dwUserIndex, m_NewFriends.size(), m_dwFriendsToReturn,
                                                 &m_cbBuffer, &m_hEnum);
        if (nResult == ERROR_SUCCESS || nResult == ERROR_NO_MORE_FILES)
        {
            m_State = eState_Enumerate;
        }
        else
        {
            m_bUpToDate = false;
            m_State = eState_Idle;
        }
        break;
    }
    case eState_Enumerate:
        Enumerate();
        break;
    case eState_Enumerating:
        EndEnumerate();
        break;
    case eState_BanCheckWait:
        m_State = eState_BanCheck;
        break;
    case eState_BanCheck:
        CheckBans();
        break;
    }
}

void cFriendList::Enumerate()
{
    if (m_pBuffer)
    {
        Fun_Runtime::cMemoryBlock block(m_pBuffer, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        m_pBuffer = 0;
    }
    m_pBuffer = static_cast<XONLINE_FRIEND*>(Fun_Runtime::AllocateNormal(m_cbBuffer, 16, eMem_XboxLive));
    memset(m_pBuffer, 0, m_cbBuffer);
    memset(&m_Overlapped, 0, sizeof(m_Overlapped));
    DWORD nResult = XEnumerate(m_hEnum, m_pBuffer, m_cbBuffer, 0, &m_Overlapped);
    if (nResult == ERROR_SUCCESS || nResult == ERROR_IO_PENDING)
    {
        m_State = eState_Enumerating;
    }
    else
    {
        m_bUpToDate = false;
        m_State = eState_Idle;
    }
}

void cFriendList::EndEnumerate()
{
    DWORD nResult = XGetOverlappedResult(&m_Overlapped, 0, FALSE);
    switch (nResult)
    {
    case ERROR_IO_INCOMPLETE:
    case ERROR_IO_PENDING:
        return;
    case ERROR_SUCCESS:
    case ERROR_FUNCTION_FAILED:
        break;
    default:
        CloseHandle(m_hEnum);
        m_bUpToDate = false;
        m_State = eState_Idle;
        return;
    }

    Log(L"End get list of friends data");
    unsigned int nFriends = 0;
    if (nResult != ERROR_FUNCTION_FAILED)
    {
        for (; nFriends < m_cbBuffer / sizeof(XONLINE_FRIEND); nFriends++)
        {
            if (m_pBuffer[nFriends].xuid == 0)
            {
                break;
            }
        }
    }

    for (unsigned int i = 0; i < nFriends; i++)
    {
        const XONLINE_FRIEND& Friend = m_pBuffer[i];
        if (Friend.dwFriendState & XONLINE_FRIENDSTATE_FLAG_SENTREQUEST)
        {
            continue;
        }
        tFriends::iterator it = m_Friends.begin();
        for (; it != m_Friends.end(); ++it)
        {
            if (it->Xuid() == Friend.xuid)
            {
                break;
            }
        }
        if (m_NewFriends.size() < MAX_FRIENDS)
        {
            if (it == m_Friends.end())
            {
                m_NewFriends.push_back(cFriend(Friend));
            }
            else
            {
                m_NewFriends.push_back(*it);
                m_NewFriends.back().m_Friend = Friend;
            }
        }
    }

    if (!CloseHandle(m_hEnum))
    {
        m_bUpToDate = false;
        m_State = eState_Idle;
        return;
    }
    if (nFriends >= m_dwFriendsToReturn)
    {
        m_State = eState_CreateEnumerator;
        return;
    }
    if (m_NewFriends.empty())
    {
        m_Friends = m_NewFriends;
        m_NewFriends.clear();
        m_Changed.Emit();
        m_State = eState_Idle;
        return;
    }
    m_nBansChecked = 0;
    m_State = eState_BanCheckWait;
}

void cFriendList::CheckBans()
{
    unsigned int nChecked = 0;
    for (tFriends::iterator it = m_NewFriends.begin() + m_nBansChecked; it != m_NewFriends.end(); ++it)
    {
        bool bBanned;
        if (!cFriendBanList::Instance().Lookup(&bBanned, it->Xuid()))
        {
            break;
        }
        nChecked++;
        it->m_bBanned = bBanned;
    }
    m_nBansChecked += nChecked;
    if (m_nBansChecked < m_NewFriends.size())
    {
        m_State = eState_BanCheckWait;
        return;
    }
    if (!m_bDiscard)
    {
        m_Friends = m_NewFriends;
    }
    m_NewFriends.clear();
    m_Changed.Emit();
    m_bDiscard = false;
    m_State = eState_Idle;
}

unsigned int cFriendList::NumJoinable() const
{
    unsigned int nJoinable = 0;
    for (tFriends::const_iterator it = m_Friends.begin(); it != m_Friends.end(); ++it)
    {
        if (it->IsJoinable())
        {
            nJoinable++;
        }
    }
    return nJoinable;
}

// retail 824366C0
unsigned int cFriendList::NumOnline() const
{
    unsigned int nOnline = 0;
    for (tFriends::const_iterator it = m_Friends.begin(); it != m_Friends.end(); ++it)
    {
        if (it->m_Friend.dwFriendState & 1)
        {
            nOnline++;
        }
    }
    return nOnline;
}

// retail 824367A8
bool cFriendList::Find(cFriend** ppFriend, XUID xuid) const
{
    for (tFriends::const_iterator it = m_Friends.begin(); it != m_Friends.end(); ++it)
    {
        if (it->Xuid() == xuid)
        {
            *ppFriend = const_cast<cFriend*>(&*it);
            return true;
        }
    }
    *ppFriend = 0;
    return false;
}

// retail 82436818
cFriendBanList::cFriendBanList()
{
    m_State = 0;
    m_Queue.reserve(4);
}

// retail 82436968 (deleting destructor, body inlined)
cFriendBanList::~cFriendBanList()
{
}

bool cFriendBanList::Lookup(bool* pbBanned, XUID xuid)
{
    tBans::iterator it = m_Bans.find(xuid);
    if (it != m_Bans.end())
    {
        if (pbBanned)
        {
            *pbBanned = it->second;
        }
        return true;
    }
    if (m_Queue.size() < 4)
    {
        if (std::find(m_Queue.begin(), m_Queue.end(), xuid) == m_Queue.end())
        {
            m_Queue.push_back(xuid);
        }
    }
    return false;
}

// retail 82436C08 (PROVISIONAL name; no direct callers, probably a vtable slot): when signed in, sends the first (up to) four queued
// XUIDs to the ban query helper; on success the queue is emptied and re-reserved, on failure m_State becomes 2.
void cFriendBanList::BeginBanQuery()
{
    int nState = 0;
    if (cLocalPlayer::Instance().SignIn() != cLocalPlayer::eSignIn_None)
    {
        XUID aXuids[4];
        unsigned int nCount = 0;
        for (tXuids::iterator it = m_Queue.begin(); it != m_Queue.end() && nCount < 4; ++it)
        {
            aXuids[nCount++] = *it;
        }
        if (!m_Helper.Query(cLocalPlayer::Instance().LocalConsoleID(), aXuids, nCount))
        {
            nState = 2;
        }
        else
        {
            m_Queue.clear();
            m_Queue.reserve(4);
        }
    }
    m_State = nState;
}

// retail 82436D00 (PROVISIONAL name; no direct callers, probably a vtable slot): collects the answer of the ban query started by
// BeginBanQuery. Unbanned XUIDs go straight to m_Bans; a banned one is counted in m_BanCounts and only becomes banned in m_Bans
// once it has been reported five times.
void cFriendBanList::ProcessBanQuery()
{
    if (m_Helper.Poll() < 0)
    {
        m_Queue.clear();
        m_Queue.reserve(4);
        m_State = 0;
        return;
    }
    if (m_Helper.IsComplete())
    {
        for (tXuids::iterator it = m_Queue.begin(); it != m_Queue.end(); ++it)
        {
            bool bValid;
            bool bBanned = m_Helper.GetResult(*it, &bValid);
            if (bValid)
            {
                if (!bBanned)
                {
                    m_Bans[*it] = false;
                }
                else
                {
                    tBanCounts::iterator itCount = m_BanCounts.find(*it);
                    if (itCount == m_BanCounts.end())
                    {
                        m_BanCounts.insert(std::make_pair(*it, 1u));
                    }
                    else if (++itCount->second > 4)
                    {
                        m_BanCounts.erase(itCount);
                        m_Bans[*it] = true;
                    }
                }
            }
        }
        m_Queue.clear();
        m_Queue.reserve(4);
        m_State = 0;
    }
}

template class cSingleton<cFriendBanList>; // retail 82458C20

} // namespace Live

// ---- adjustor thunks (PROVISIONAL names) ----
extern char* sub_82436968(char* pThis, unsigned flags); // cFriendBanList deleting destructor
extern char* sub_82435CC8(char* pThis, unsigned flags); // cFriendList deleting destructor

// retail 8245D720
char* cFriendBanList_DtorThunk_8245D720(char* pThis, unsigned flags)
{
    return sub_82436968(pThis - 4, flags);
}

// retail 8245D928
char* cFriendList_DtorThunk_8245D928(char* pThis, unsigned flags)
{
    return sub_82435CC8(pThis - 4, flags);
}
