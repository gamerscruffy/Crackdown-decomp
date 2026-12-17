// Z:\RTW\Depts\Prog\Libraries\Shared\Live/XL_cMonitorPlayer.h
// Xbox Live presence of players the title asked to watch (XPresenceSubscribe / XPresenceCreateEnumerator).
// The file is placed by retail's XL_cMonitorPlayer.cpp string and the trace strings L"Get list of players size" /
// L"End get list of monitored players data"; the class names are PROVISIONAL.
#ifndef XL_CMONITORPLAYER_H
#define XL_CMONITORPLAYER_H

#include "live/utility/XL_U_cSingleton.h"
#include "live/utility/XL_U_cUpdate.h"
#include "live/utility/XL_U_cSignal.h"
#include "live/utility/XL_U_cPtr.h"
#include <xtl.h>
#include <xonline.h>
#include <vector>

namespace Live
{

// PROVISIONAL name: one enumerated presence record (0xB0 bytes: vbptr, then the XONLINE_PRESENCE record, then
// cPtrTarget at +0xA8). Its deleting destructor (retail 82436F20, todo) sits in the cPtrTarget vtable and is only
// emitted with the code that builds these records (the blocked list-reading functions).
class cMonitoredPresence : public virtual cPtrTarget
{
public:
    XONLINE_PRESENCE m_Presence; // +0x04 (pack 1 in xonline.h)
};

// PROVISIONAL name: the monitored-player singleton (0xD0 bytes, vtable 820ACBE0, cUpdate vtable 820ACBE4 at +4).
// Instance() is retail 824594D0.
class cMonitorPlayer : public cSingleton<cMonitorPlayer>, public cUpdate
{
public:
    // PROVISIONAL name: a watched XUID and how many callers asked for it.
    struct sEntry
    {
        XUID m_Xuid;           // +0x00
        unsigned int m_nRefs;  // +0x08
    };

    // PROVISIONAL name: the find_if predicate retail 82457F38 inlines (one shared instantiation).
    struct cMatchXuid
    {
        explicit cMatchXuid(XUID xuid) : m_Xuid(xuid) {}
        bool operator()(const sEntry& entry) const
        {
            return entry.m_Xuid == m_Xuid;
        }
        XUID m_Xuid;
    };

    typedef std::vector<sEntry, Fun_Runtime::cAllocator<sEntry, eMem_XboxLive> > tEntries;
    typedef std::vector<XUID, Fun_Runtime::cAllocator<XUID, eMem_XboxLive> > tXuids;
    typedef std::vector<cMonitoredPresence, Fun_Runtime::cAllocator<cMonitoredPresence, eMem_XboxLive> >
        tPresences;

    enum
    {
        MAX_SUBSCRIBED = 400 // PROVISIONAL name: XPresenceInitialize's peer subscription count
    };

    cMonitorPlayer();          // retail 82436F88
    virtual ~cMonitorPlayer(); // retail 824370E8 (deleting 82437080)
    virtual void Update();     // retail 82437518

    void StartMonitoring(XUID xuid); // retail 824371D8 PROVISIONAL name
    void StopMonitoring(XUID xuid);  // retail 82437378 PROVISIONAL name

    int m_State;                   // +0x08 TODO name: 0 idle, 1 wait after subscribing, 2 create enumerator,
                                   // 3 enumerate, 4 read results
    tEntries m_Subscribed;         // +0x0C PROVISIONAL name: at most MAX_SUBSCRIBED
    tEntries m_ToSubscribe;        // +0x1C PROVISIONAL name
    tXuids m_ToUnsubscribe;        // +0x2C PROVISIONAL name
    LARGE_INTEGER m_SubscribeTime; // +0x40 PROVISIONAL name: the list is read 4 s after the last subscription
    DWORD m_dwPeersToReturn;       // +0x48 (100)
    XUID* m_pPeers;                // +0x4C the subscribed XUIDs passed to XPresenceCreateEnumerator
    HANDLE m_hEnum;                // +0x50
    DWORD m_cbBuffer;              // +0x54
    XONLINE_PRESENCE* m_pBuffer;   // +0x58
    XOVERLAPPED m_Overlapped;      // +0x5C
    tPresences m_Presences;        // +0x78 PROVISIONAL name: the published list
    tPresences m_NewPresences;     // +0x88 PROVISIONAL name: the list being enumerated
    bool m_bUpToDate;              // +0x98 PROVISIONAL name: the list is refreshed every 20 s
    LARGE_INTEGER m_LastRefresh;   // +0xA0 PROVISIONAL name
    cSignal m_Changed;             // +0xA8 PROVISIONAL name

private:
    // PROVISIONAL names, after the state each runs in (all todo).
    void UpdateSubscriptions(); // retail 82437678
    void CreateEnumerator();    // retail 82437940
    void Enumerate();           // retail 82437AE0
    void ReadResults();         // retail 82437C20
};

} // namespace Live

#endif
