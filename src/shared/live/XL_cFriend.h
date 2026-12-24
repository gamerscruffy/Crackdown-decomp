// Z:\RTW\Depts\Prog\Libraries\Shared\Live/XL_cFriend.h
// The signed-in player's Xbox Live friend list. Retail has no class strings for this file: the file is placed by
// the 2007 Final/Test builds (XL_cFriend.cpp asserts next to the mapped constructor) and the trace strings
// L"Get list of friends size" / L"End get list of friends data"; the class names are PROVISIONAL.
#ifndef XL_CFRIEND_H
#define XL_CFRIEND_H

#include "live/utility/XL_U_cSingleton.h"
#include "live/utility/XL_U_cUpdate.h"
#include "live/utility/XL_U_cSignal.h"
#include "live/utility/XL_U_cPtr.h"
#include "live/XL_cPlayer.h"
#include "fundamental/cString.h"
#include <xtl.h>
#include <xonline.h>
#include <vector>
#include <map>

namespace Live
{

// PROVISIONAL name: one friend (0xD4 bytes: vbptr, then the XONLINE_FRIEND record, then cPtrTarget at +0xCC).
// Its virtual destructor sits in the cPtrTarget vtable; deleting destructor retail 824359F0.
class cFriend : public virtual cPtrTarget
{
public:
    explicit cFriend(const XONLINE_FRIEND& Friend) : m_Friend(Friend)
    {
        m_bAcceptReported = false;
        m_bUnknown5 = false;
        m_bBanned = false;
    }

    Fun_Runtime::cString Gamertag() const; // retail 82435A58 PROVISIONAL name
    bool IsJoinable() const;               // retail 82435B00 (leaf, no .pdata) PROVISIONAL name

    XUID Xuid() const // PROVISIONAL name
    {
        return m_Friend.xuid;
    }

    // PROVISIONAL name: true once per acceptance of an invite the player sent (inlined into
    // cInviteSender::Update); a new invite re-arms it.
    bool CheckInviteAccepted()
    {
        if (m_bBanned)
        {
            return false;
        }
        if (m_Friend.dwFriendState & XONLINE_FRIENDSTATE_FLAG_SENTINVITE)
        {
            m_bAcceptReported = false;
        }
        if (!(m_Friend.dwFriendState & XONLINE_FRIENDSTATE_FLAG_INVITEACCEPTED))
        {
            m_bAcceptReported = false;
            return false;
        }
        if (m_bAcceptReported)
        {
            return false;
        }
        m_bAcceptReported = true;
        return true;
    }

    bool m_bAcceptReported;  // +0x04 PROVISIONAL name: CheckInviteAccepted already reported this acceptance
    bool m_bUnknown5;        // +0x05 TODO name: only ever cleared in this file
    XONLINE_FRIEND m_Friend; // +0x06 (pack 1 in xonline.h)
    bool m_bBanned;          // +0xCA PROVISIONAL name: the ban state cFriendBanList::Lookup reports (L"Error getting ban
                             // state for friends - 0x%x" in the 2007 builds)
};

// PROVISIONAL name: the XDK-side helper inside cFriendBanList (constructor retail 82718220, destructor 82718388,
// query 827183E8); only its size is used.
class cBanQueryHelper
{
public:
    cBanQueryHelper();  // retail 82718338 (declared only; no csv entry)
    ~cBanQueryHelper(); // retail 82718388
    int Poll();                // retail 827184D8 (declared only)
    bool IsComplete();         // retail 82718788 (declared only)
    bool GetResult(XUID xuid, bool* pbValid); // retail 827187A0 (declared only)
    int Query(DWORD dwUser, const XUID* pXuids, unsigned int nCount); // retail 827183E8 (declared only)
    unsigned char m_Unknown00[0x6C];
};

// PROVISIONAL name: the friends' ban state cache (vtable 820ACA74, cUpdate vtable 820ACA78 at +4).
// Instance() is retail 82458C20, constructor 82436818, deleting destructor 82436968.
// The object at +0x38 is cBanQueryHelper.
class cFriendBanList : public cSingleton<cFriendBanList>, public cUpdate
{
public:
    typedef std::map<XUID, bool, std::less<XUID>, Fun_Runtime::cAllocator<std::pair<const XUID, bool>, eMem_XboxLive> >
        tBans;
    typedef std::map<XUID, unsigned int, std::less<XUID>,
                     Fun_Runtime::cAllocator<std::pair<const XUID, unsigned int>, eMem_XboxLive> > tBanCounts;
    typedef std::vector<XUID, Fun_Runtime::cAllocator<XUID, eMem_XboxLive> > tXuids;

    cFriendBanList();           // retail 82436818
    virtual ~cFriendBanList();  // retail 82436968 (deleting, body inlined)
    virtual void Update();      // retail 82436BA8 (leaf, no .pdata) todo

    // Reports the cached ban state of xuid; an unknown one is queued (at most 4 at a time) and false returned.
    bool Lookup(bool* pbBanned, XUID xuid); // retail 82436A10 PROVISIONAL name
    void ProcessBanQuery();                 // retail 82436D00 PROVISIONAL name
    void BeginBanQuery();                   // retail 82436C08 PROVISIONAL name

    int m_State;            // +0x08 TODO name
    tBans m_Bans;           // +0x0C PROVISIONAL name
    tBanCounts m_BanCounts; // +0x18 PROVISIONAL name: positive answers per XUID; past 4 the XUID moves to m_Bans
                            // (its destructor folds with m_Bans')
    tXuids m_Queue;         // +0x24 PROVISIONAL name: XUIDs waiting for a query, reserved to 4
    unsigned char m_Unknown30[0x38 - 0x30];
    cBanQueryHelper m_Helper; // +0x38; Instance() allocates 0xA8
};

// The pointer to OnSignInChanged inside m_SignInSlot needs the inheritance model before the class is complete.
class __multiple_inheritance cFriendList;

// PROVISIONAL name: the friend list singleton (0xD0 bytes, vtable 820ACA60, cUpdate vtable 820ACA64 at +4).
// Instance() is retail 82458B88.
class cFriendList : public cSingleton<cFriendList>, public cUpdate
{
public:
    // PROVISIONAL names
    enum eState
    {
        eState_Idle = 0,
        eState_CreateEnumerator = 1,
        eState_Enumerate = 2,
        eState_Enumerating = 3,
        eState_BanCheckWait = 4,
        eState_BanCheck = 5
    };

    typedef std::vector<cFriend, Fun_Runtime::cAllocator<cFriend, eMem_XboxLive> > tFriends;

    cFriendList();          // retail 82435B78
    virtual ~cFriendList(); // retail 82435D30 (deleting 82435CC8)
    virtual void Update();  // retail 82435F40

    void OnSignInChanged(); // retail 82435E10 PROVISIONAL name
    void Enumerate();       // retail 82436168 PROVISIONAL name
    void EndEnumerate();    // retail 824362A0 PROVISIONAL name
    void CheckBans();       // retail 82436580 PROVISIONAL name
    unsigned int NumJoinable() const; // retail 82436728 PROVISIONAL name
    unsigned int NumOnline() const; // retail 824366C0 PROVISIONAL name: friends whose dwFriendState bit 0 (online) is set
    bool Find(cFriend** ppFriend, XUID xuid) const; // retail 824367A8 PROVISIONAL name: published friend with this XUID (null when absent)

    eState m_State;                // +0x08
    HANDLE m_hNotification;        // +0x0C XNotifyCreateListener(XNOTIFY_FRIENDS)
    DWORD m_dwUserIndex;           // +0x10
    DWORD m_dwFriendsToReturn;     // +0x14
    HANDLE m_hEnum;                // +0x18
    DWORD m_cbBuffer;              // +0x1C
    XONLINE_FRIEND* m_pBuffer;     // +0x20
    XOVERLAPPED m_Overlapped;      // +0x24
    unsigned int m_nBansChecked;   // +0x40 PROVISIONAL name: m_NewFriends entries whose ban state is known
    tFriends m_Friends;            // +0x44 PROVISIONAL name: the published list
    tFriends m_NewFriends;         // +0x54 PROVISIONAL name: the list being enumerated
    bool m_bUpToDate;              // +0x64 PROVISIONAL name: cleared by friend notifications and failures
    LARGE_INTEGER m_LastRefresh;   // +0x68 PROVISIONAL name: the list is refreshed every 120 s
    cSignal m_Changed;             // +0x70 PROVISIONAL name
    cMemberSlot<cFriendList> m_SignInSlot; // +0x98 PROVISIONAL name: connected to cLocalPlayer::m_SignInChanged
    cLocalPlayer::eSignIn m_SignIn;        // +0xA8 PROVISIONAL name
    Fun_Runtime::cString m_Gamertag;       // +0xAC PROVISIONAL name
    bool m_bDiscard;               // +0xC8 PROVISIONAL name: the sign-in changed mid-enumeration
};

// PROVISIONAL name: a gate on the friend list's Update that nothing in Final writes (a debug toggle next to the
// other Live files' ones at 82DE2941/82DE2943). retail 82DE2942
extern bool g_bDisableFriendList;

} // namespace Live

#endif
