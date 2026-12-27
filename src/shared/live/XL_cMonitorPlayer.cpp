// z:\rtw\depts\prog\libraries\shared\live\XL_cMonitorPlayer.cpp
#include "live/XL_cMonitorPlayer.h"
#include "live/XL_cPlayer.h"
#include "fundamental/Timers.h"
#include "fundamental/Memory.h"
#include <string.h>
#include <algorithm>

namespace Live
{

extern bool g_bDisableMonitorPlayer;        // retail 82DE2943 PROVISIONAL name
extern void UnknownLiveSingletonInstance(); // retail 82458CB8: Instance() of an unidentified Live singleton

#pragma optimize("s", on)
cMonitorPlayer::cMonitorPlayer()
{
    m_State = 0;
    m_pBuffer = 0;
    m_pPeers = 0;
    m_bUpToDate = false;
    XPresenceInitialize(MAX_SUBSCRIBED);
}
#pragma optimize("", on)

cMonitorPlayer::~cMonitorPlayer()
{
    if (m_pBuffer)
    {
        delete m_pBuffer;
        m_pBuffer = 0;
    }
    if (m_pPeers)
    {
        delete[] m_pPeers;
        m_pPeers = 0;
    }
}

extern char* sub_823C65A0(); // Live::cSingleton<Live::cLocalPlayer>::Instance, user index at +0x10
extern unsigned long sub_82929DE8(unsigned long dwUser, unsigned long nPeers, XUID* pPeers, unsigned long nReserved,
                                  unsigned long nReturn, unsigned long* pcbBuffer, HANDLE* phEnum); // XPresenceCreateEnumerator
extern void* sub_82381650(unsigned nSize, unsigned nAlign, const char* szFile, int nLine);

// retail 82437678: moves the queued XUIDs into the subscribed list (up to MAX_SUBSCRIBED) and drops the queued
// unsubscriptions, then waits 4 s before the list is read. A failed call re-queues its entry at the back.
void cMonitorPlayer::UpdateSubscriptions()
{
    while (m_Subscribed.size() < MAX_SUBSCRIBED && !m_ToSubscribe.empty())
    {
        sEntry* pEntry = &m_ToSubscribe.front();
        XUID xuid = pEntry->m_Xuid;
        DWORD nResult = XPresenceSubscribe(*reinterpret_cast<unsigned long*>(sub_823C65A0() + 0x10), 1, &xuid);
        if (nResult == 0)
        {
            m_ToSubscribe.erase(m_ToSubscribe.begin());
            // ORIGINAL BUG: pushes through the pointer taken before the erase (the element shifted into its slot).
            m_Subscribed.push_back(*pEntry);
        }
        else
        {
            sEntry entry = *pEntry;
            m_ToSubscribe.erase(m_ToSubscribe.begin());
            m_ToSubscribe.push_back(entry);
        }
    }
    while (!m_ToUnsubscribe.empty())
    {
        XUID xuid = m_ToUnsubscribe.front();
        DWORD nResult = XPresenceUnsubscribe(*reinterpret_cast<unsigned long*>(sub_823C65A0() + 0x10), 1, &xuid);
        if (nResult == 0)
        {
            tEntries::iterator it = std::find_if(m_Subscribed.begin(), m_Subscribed.end(), cMatchXuid(xuid));
            if (it != m_Subscribed.end())
                m_Subscribed.erase(it);
            m_ToUnsubscribe.erase(m_ToUnsubscribe.begin());
        }
        else
        {
            m_ToUnsubscribe.erase(m_ToUnsubscribe.begin());
            m_ToUnsubscribe.push_back(xuid);
        }
    }
    if (m_Subscribed.empty())
    {
        UnknownLiveSingletonInstance();
        m_State = 0;
        return;
    }
    QueryPerformanceCounter(&m_SubscribeTime);
    m_State = 1;
}

// retail 82437940: copies the subscribed XUIDs and starts the presence enumerator.
void cMonitorPlayer::CreateEnumerator()
{
    m_dwPeersToReturn = 100;
    if (m_pPeers)
    {
        delete[] m_pPeers;
        m_pPeers = 0;
    }
    unsigned nCount = static_cast<unsigned>(m_Subscribed.size());
    m_pPeers = static_cast<XUID*>(sub_82381650(nCount * sizeof(XUID), 0x40, "XL_cMonitorPlayer.cpp", 0x144));
    for (unsigned i = 0; i < nCount; ++i)
        m_pPeers[i] = m_Subscribed[i].m_Xuid;
    unsigned long nResult = sub_82929DE8(*reinterpret_cast<unsigned long*>(sub_823C65A0() + 0x10), nCount, m_pPeers,
                                         static_cast<unsigned long>(m_NewPresences.size()), m_dwPeersToReturn,
                                         &m_cbBuffer, &m_hEnum);
    if (nResult == ERROR_SUCCESS || nResult == ERROR_IO_PENDING)
    {
        m_State = 3;
    }
    else
    {
        m_bUpToDate = false;
        UnknownLiveSingletonInstance();
        m_State = 0;
    }
}

// retail 82437AE0: makes a fresh read buffer and starts the overlapped enumeration.
void cMonitorPlayer::Enumerate()
{
    if (m_pBuffer)
    {
        delete m_pBuffer;
        m_pBuffer = 0;
    }
    m_pBuffer = static_cast<XONLINE_PRESENCE*>(
        Fun_Runtime::AllocateNormal(m_cbBuffer, 0x10, static_cast<eMemType>(0x53)));
    memset(m_pBuffer, 0, m_cbBuffer);
    memset(&m_Overlapped, 0, sizeof(m_Overlapped));
    DWORD nResult = XEnumerate(m_hEnum, m_pBuffer, m_cbBuffer, 0, &m_Overlapped);
    if (nResult != ERROR_SUCCESS && nResult != ERROR_IO_PENDING)
    {
        m_bUpToDate = false;
        UnknownLiveSingletonInstance();
        m_State = 0;
    }
    else
    {
        m_State = 4;
    }
}

// retail 82437518: subscribes, waits 4 s, then enumerates and reads the presence list. An up to date list is
// refreshed every 20 s.
void cMonitorPlayer::Update()
{
    if (g_bDisableMonitorPlayer || cLocalPlayer::Instance().SignIn() != cLocalPlayer::eSignIn_Live)
        return;
    switch (m_State)
    {
    case 0:
    {
        unsigned __int64 nNow = Fun_Runtime::cTimer::GetTicks();
        if (m_bUpToDate && Fun_Runtime::cTimer::Ticks2Secs(nNow - m_LastRefresh.QuadPart) <= 20.0f)
            break;
        UnknownLiveSingletonInstance();
        m_LastRefresh.QuadPart = nNow;
        m_bUpToDate = true;
        m_NewPresences.clear();
        UpdateSubscriptions();
        break;
    }
    case 1:
        if (Fun_Runtime::cTimer::Ticks2Secs(Fun_Runtime::cTimer::GetTicks() - m_SubscribeTime.QuadPart) >= 4.0f)
            m_State = 2;
        break;
    case 2:
        CreateEnumerator();
        break;
    case 3:
        Enumerate();
        break;
    case 4:
        ReadResults();
        break;
    }
}

void cMonitorPlayer::StartMonitoring(XUID xuid)
{
    tEntries::iterator it = std::find_if(m_Subscribed.begin(), m_Subscribed.end(), cMatchXuid(xuid));
    if (it != m_Subscribed.end())
    {
        // A count back from 0 cancels a pending unsubscription.
        if (++it->m_nRefs == 1)
        {
            tXuids::iterator itRemove = std::find(m_ToUnsubscribe.begin(), m_ToUnsubscribe.end(), xuid);
            if (itRemove != m_ToUnsubscribe.end())
            {
                m_ToUnsubscribe.erase(itRemove);
            }
        }
        return;
    }

    it = std::find_if(m_ToSubscribe.begin(), m_ToSubscribe.end(), cMatchXuid(xuid));
    if (it != m_ToSubscribe.end())
    {
        // Retail keeps this search with no use of its result: the check it fed compiles out in Final.
        tXuids::iterator itRemove = std::find(m_ToUnsubscribe.begin(), m_ToUnsubscribe.end(), xuid);
        ASSERT(itRemove == m_ToUnsubscribe.end());
        it->m_nRefs++;
    }
    else
    {
        sEntry entry;
        entry.m_Xuid = xuid;
        entry.m_nRefs = 1;
        m_ToSubscribe.push_back(entry);
    }
}

void cMonitorPlayer::StopMonitoring(XUID xuid)
{
    if (std::find(m_ToUnsubscribe.begin(), m_ToUnsubscribe.end(), xuid) != m_ToUnsubscribe.end())
    {
        return;
    }
    tEntries::iterator it = std::find_if(m_ToSubscribe.begin(), m_ToSubscribe.end(), cMatchXuid(xuid));
    if (it != m_ToSubscribe.end())
    {
        if (--it->m_nRefs == 0)
        {
            m_ToSubscribe.erase(it);
        }
    }
    else
    {
        it = std::find_if(m_Subscribed.begin(), m_Subscribed.end(), cMatchXuid(xuid));
        if (it != m_Subscribed.end() && it->m_nRefs != 0 && --it->m_nRefs == 0)
        {
            m_ToUnsubscribe.push_back(xuid);
        }
    }
}

template class cSingleton<cMonitorPlayer>; // retail 824594D0

} // namespace Live


// ---- adjustor thunk (PROVISIONAL name) ----
extern char* sub_82437080(char* pThis, unsigned flags); // cMonitorPlayer deleting destructor

// retail 8245D7D8
char* cMonitorPlayer_DtorThunk_8245D7D8(char* pThis, unsigned flags)
{
    return sub_82437080(pThis - 4, flags);
}

extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub
namespace Live
{

// retail 82437C20: reads the finished presence enumeration into m_NewPresences (reusing the published record when the XUID is
// already known) and, once all records are in, publishes the list and signals the change.
void cMonitorPlayer::ReadResults()
{
    DWORD dwResult = XGetOverlappedResult(&m_Overlapped, 0, FALSE);
    if (dwResult > 0x3E5)
    {
        if (dwResult != 0x65B)
        {
            CloseHandle(m_hEnum);
            m_bUpToDate = false;
            m_State = 0;
            UnknownLiveSingletonInstance();
            return;
        }
    }
    else
    {
        if (dwResult >= 0x3E4)
            return;
        if (dwResult != 0)
        {
            CloseHandle(m_hEnum);
            m_bUpToDate = false;
            m_State = 0;
            UnknownLiveSingletonInstance();
            return;
        }
    }
    sub_82299000(L"End get list of monitored players data");
    unsigned int nRead = 0;
    if (dwResult != 0x65B && m_cbBuffer / sizeof(XONLINE_PRESENCE) != 0)
    {
        XONLINE_PRESENCE* pRec = m_pBuffer;
        do
        {
            if (pRec->xuid == 0)
                break;
            ++nRead;
            ++pRec;
        } while (nRead < m_cbBuffer / sizeof(XONLINE_PRESENCE));
    }
    for (unsigned int i = 0; i < nRead; ++i)
    {
        tPresences::iterator it = m_Presences.begin();
        while (it != m_Presences.end() && it->m_Presence.xuid != m_pBuffer[i].xuid)
            ++it;
        if (it == m_Presences.end())
        {
            cMonitoredPresence temp;
            memcpy(&temp.m_Presence, &m_pBuffer[i], sizeof(XONLINE_PRESENCE));
            m_NewPresences.push_back(temp);
        }
        else
        {
            m_NewPresences.push_back(*it);
            memcpy(&m_NewPresences.back().m_Presence, &m_pBuffer[i], sizeof(XONLINE_PRESENCE));
        }
    }
    if (CloseHandle(m_hEnum) == 0)
    {
        m_bUpToDate = false;
        m_State = 0;
        return;
    }
    if (nRead < m_dwPeersToReturn)
    {
        m_Presences = m_NewPresences;
        m_NewPresences.clear();
        UnknownLiveSingletonInstance();
        m_State = 0;
    }
    else
    {
        m_State = 2;
    }
    m_Changed.Emit();
}

} // namespace Live
