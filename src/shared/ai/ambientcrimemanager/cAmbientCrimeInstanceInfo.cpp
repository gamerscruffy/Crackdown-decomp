// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeInstanceInfo.cpp (part)
// Prototype builds name this file; retail has no string from it, the constructor sits after cAmbientCrimeInstance.
#include "cAmbientCrimeInstanceInfo.h"
#include "ai/cInfo.h"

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
