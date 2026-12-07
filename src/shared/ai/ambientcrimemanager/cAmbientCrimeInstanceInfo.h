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
    // retail 821F7510: nUnknown50 is the 821F8290 caller's last argument (type not known).
    cAmbientCrimeInstanceInfo(const char* pName, const char* pTypeName, const char* pInfoName, int nUnknown50);

    Fun_Runtime::cStringc m_sName;     // +0x00 (the key of 821F84C0)
    Fun_Runtime::cStringc m_sTypeName; // +0x1C
    cInfo* m_pInfo;                    // +0x38 cInfo::RetInfoByName(pInfoName)
    bool m_bUnknown3C;                 // +0x3C
    int m_nUnknown40;                  // +0x40
    float m_fNextPossibleSpawnDelay;   // +0x44 set by the script's SetNextPossibleSpawnDelay
    int m_nUnknown48;                  // +0x48
    bool m_bUnknown4C;                 // +0x4C
    int m_nUnknown50;                  // +0x50
};

#endif // AI_CAMBIENTCRIMEINSTANCEINFO_H
