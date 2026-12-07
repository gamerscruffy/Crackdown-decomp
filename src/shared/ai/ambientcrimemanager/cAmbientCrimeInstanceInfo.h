// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeInstanceInfo.h (part)
// cAmbientCrimeInstanceInfo: the manager's 0x54-byte record per crime instance (operator new 0x54 in 821F8290),
// found by name (821F84C0). Class name from the prototype builds' cambientcrimeinstanceinfo.cpp; layout from the
// constructor 821F7510. Member names are PROVISIONAL unless noted.
#ifndef AI_CAMBIENTCRIMEINSTANCEINFO_H
#define AI_CAMBIENTCRIMEINSTANCEINFO_H

#include "fundamental/cString.h"

class cInfo;

class cAmbientCrimeInstanceInfo
{
public:
    // retail 821F7510: arguments as given to cAmbientCrimeManager::RegisterNewInstance 821F8290 (nUnknown50's type
    // not known).
    cAmbientCrimeInstanceInfo(const char* pTypeName, const char* pName, const char* pInfoName, int nUnknown50);

    // Inlined into cAmbientCrimeManager::DeleteType 821F7FE0.
    ~cAmbientCrimeInstanceInfo()
    {
        if (m_bUnknown4C)
        {
            SetUnknown4C(false);
        }
    }

    // retail 821F75F0 PROVISIONAL name (declared only): sets m_bUnknown4C when it changes, keeping a count of set
    // records in 82DE23B8; setting resets m_fNextPossibleSpawnDelay, clearing sets m_nUnknown48 from a clock.
    void SetUnknown4C(bool bValue);

    Fun_Runtime::cStringc m_sTypeName; // +0x00 the cAmbientCrimeType's name (looked up by 821F81E0)
    Fun_Runtime::cStringc m_sName;     // +0x1C the instance's name (the key of RetInstanceInfo 821F84C0)
    cInfo* m_pInfo;                    // +0x38 cInfo::RetInfoByName(pInfoName): where the instance spawns
    bool m_bUnknown3C;                 // +0x3C
    int m_nUnknown40;                  // +0x40
    float m_fNextPossibleSpawnDelay;   // +0x44 set by the script's SetNextPossibleSpawnDelay
    int m_nUnknown48;                  // +0x48
    bool m_bUnknown4C;                 // +0x4C SetHasEnded only queues records with this set
    int m_nUnknown50;                  // +0x50
};

#endif // AI_CAMBIENTCRIMEINSTANCEINFO_H
