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

