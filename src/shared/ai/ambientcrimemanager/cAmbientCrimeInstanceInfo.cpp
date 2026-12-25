// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeInstanceInfo.cpp (part)
// Prototype builds name this file; retail has no string from it, the constructor sits after cAmbientCrimeInstance.
#include "cAmbientCrimeInstanceInfo.h"
#include "ai/cInfo.h"

extern unsigned char* g_pUnknown82DE2674;
extern int g_nUnknown82DE23B8; // count of records with m_bUnknown4C set

// retail 821F7510.
cAmbientCrimeInstanceInfo::cAmbientCrimeInstanceInfo(const char* pTypeName, const char* pName, const char* pInfoName,
                                                     int nUnknown50)
{
    m_sTypeName = pTypeName;
    m_sName = pName;
    m_pInfo = cInfo::RetInfoByName(pInfoName);
    m_nUnknown50 = nUnknown50;
    m_nUnknown48 = 0;
    m_bUnknown3C = false;
    m_fNextPossibleSpawnDelay = 0.0f;
    m_nUnknown40 = 0;
    m_bUnknown4C = false;
}

// retail 821F75F0 PROVISIONAL name.
void cAmbientCrimeInstanceInfo::SetUnknown4C(bool bValue)
{
    if (bValue == m_bUnknown4C)
    {
        return;
    }
    if (bValue)
    {
        m_bUnknown4C = bValue;
        m_fNextPossibleSpawnDelay = 0.0f;
        g_nUnknown82DE23B8++;
        return;
    }
    float fDelay = m_fNextPossibleSpawnDelay;
    int nClock = *(int*)(*(unsigned char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
    g_nUnknown82DE23B8--;
    m_bUnknown4C = bValue;
    *(float*)&m_nUnknown48 = (float)nClock * 0.001f + fDelay; // stored as a float (stfs) although declared int
}
