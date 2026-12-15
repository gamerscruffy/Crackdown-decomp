// z:\rtw\depts\prog\libraries\shared\live\XL_cMonitorPlayer.cpp
#include "live/XL_cMonitorPlayer.h"
#include <algorithm>

namespace Live
{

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

