// Network middleware: CNetworkManager's server table and the lock that guards it. The source path is not evidenced;
// CNetworkManager / NetworkManager method names come from the lock-owner strings the functions pass.
#include "CNetworkLock.h"

// The middleware was built for size (retail shares epilogues and compares into cr0).
#pragma optimize("s", on)

struct sNetworkServer
{
    DWORD m_dwAddress;
    DWORD m_dwPort;
};

class CNetworkManager
{
public:
    static void SetServerAddress(unsigned int nServer, DWORD dwAddress); // retail 82A9CFE0
    static void SetServerPort(unsigned int nServer, WORD wPort);         // retail 82A9D0C8
    static void Shutdown();                                              // retail 82A9CEB0 PROVISIONAL name
};

class NetworkManager
{
public:
    static DWORD GetServerAddressU32(unsigned int nServer); // retail 82A9D050
    static int GetServerPortU16(unsigned int nServer);      // retail 82A9D138
};

extern int g_bNetworkServersLocked;        // retail 82BA371C; PROVISIONAL name
extern sNetworkServer g_aNetworkServers[]; // retail 82BA3720; PROVISIONAL name
extern unsigned int g_bNetworkManagerStarted;      // retail 82D2B284; PROVISIONAL name
extern CNetworkLock g_NetworkManagerLock;  // retail 82D2B28C; PROVISIONAL name

void CNetworkManager::SetServerAddress(unsigned int nServer, DWORD dwAddress)
{
    if (g_bNetworkManagerStarted && nServer <= 16)
    {
        g_NetworkManagerLock.Enter("CNetworkManager::SetServerAddress");
        g_aNetworkServers[nServer].m_dwAddress = dwAddress;
        g_NetworkManagerLock.Leave("CNetworkManager::SetServerAddress");
    }
}

DWORD NetworkManager::GetServerAddressU32(unsigned int nServer)
{
    if (g_bNetworkServersLocked)
        return 0xFFFFFFFF;
    if (!g_NetworkManagerLock.TryEnter("NetworkManager::GetServerAddressU32"))
        return 0xFFFFFFFF;
    DWORD dwAddress = g_aNetworkServers[nServer].m_dwAddress;
    g_NetworkManagerLock.Leave("NetworkManager::GetServerAddressU32");
    return dwAddress;
}

void CNetworkManager::SetServerPort(unsigned int nServer, WORD wPort)
{
    if (nServer <= 16 && g_NetworkManagerLock.TryEnter("CNetworkManager::SetServerPort"))
    {
        g_aNetworkServers[nServer].m_dwPort = wPort;
        g_NetworkManagerLock.Leave("CNetworkManager::SetServerPort");
    }
}

int NetworkManager::GetServerPortU16(unsigned int nServer)
{
    if (!g_NetworkManagerLock.TryEnter("NetworkManager::GetServerPortU16"))
        return -1;
    int nPort = (WORD)g_aNetworkServers[nServer].m_dwPort;
    g_NetworkManagerLock.Leave("NetworkManager::GetServerPortU16");
    return nPort;
}

void CNetworkLock::Enter(const char* szCaller)
{
    EnterCriticalSection(&m_Section);
    NetworkLog(7, m_szCategory, "Try(blocking) succeeded on %s by %s", m_szName, szCaller);
}

BOOL CNetworkLock::TryEnter(const char* szCaller)
{
    if (!TryEnterCriticalSection(&m_Section))
    {
        NetworkLog(2, m_szCategory, "TryEnter failed on %s by %s", m_szName, szCaller);
        return FALSE;
    }
    NetworkLog(7, m_szCategory, "TryEnter succeeded on %s by %s", m_szName, szCaller);
    return TRUE;
}

void CNetworkLock::Leave(const char* szCaller)
{
    LeaveCriticalSection(&m_Section);
    NetworkLog(7, m_szCategory, "Exit succeeded on %s by %s", m_szName, szCaller);
}

extern void sub_8294EF18(); // retail target is a bare blr
extern void* g_p82D2B288;   // retail 82D2B288 PROVISIONAL name

class CNetworkProcessorObj
{
public:
    virtual ~CNetworkProcessorObj();
};

// retail 82A9CEB0 - PROVISIONAL name: destroy the request processor and reset the server table
void CNetworkManager::Shutdown()
{
    CNetworkProcessorObj* pProcessor = (CNetworkProcessorObj*)g_bNetworkManagerStarted;
    if (pProcessor != 0)
        delete pProcessor;
    g_bNetworkManagerStarted = 0;
    sub_8294EF18();
    g_bNetworkManagerStarted = 0;
    g_p82D2B288 = 0;
    g_bNetworkServersLocked = 1;
    for (int i = 0; i < 16; i++)
    {
        g_aNetworkServers[i].m_dwPort = 1000;
        g_aNetworkServers[i].m_dwAddress = 0;
    }
}
