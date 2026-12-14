// z:\rtw\depts\prog\libraries\shared\gangmanager\cGangManager.h (part)
#ifndef CGANGMANAGER_H
#define CGANGMANAGER_H

#include "gangmanager/cGangInfo.h"
#include "fundamental/cString.h"
#include "fundamental/cVectorip.h"

class cBossInfo : public cScriptHost
{
public:
    void OnGuardAlerted(class cGameBase* pAttacker, class cAiPlayer* pGuard); // retail 823CB908, declared only
    unsigned char m_Unknown1C[0x24 - 0x1C];
    Fun_Runtime::cString m_strName; // +0x24
    cGangInfo* m_pGang;             // +0x40
    unsigned char m_Unknown44[0x9C - 0x44];
    class cBossMarker* m_pMarker;   // +0x9C PROVISIONAL name and class
    class cAiPlayer* m_pBoss;       // +0xA0 PROVISIONAL name
};

class cGangManager : public cScriptHost
{
public:
    // retail 823CC8E0. Builds the class descriptor on first use: class ID 1034, size 0x130.
    static Fun_Runtime::cClass* StaticCreateClass();

    cGangInfo* RetGangInfoByName(const char* pName) const;           // retail 823CD400 (script name)
    cBossInfo* RetBossInfoByName(const char* pName) const;           // retail 823CD4A0 (script name)
    cBossInfo* RetNearestBossInfo(sFloat3 vPosition, unsigned int eGang);     // retail 823CD598 (script name)
    cGangInfo* RetGangInControl(sFloat3 vPosition) const;            // retail 823CD750 (script name)

    // Capacities are what fits between the two lists and the end of the object.
    unsigned char m_Unknown1C[0x80 - 0x1C];
    Fun_Runtime::cVectorip<cGangInfo*, 12> m_Gangs;     // +0x80
    Fun_Runtime::cVectorip<cBossInfo*, 24> m_BossInfos; // +0xC0
};

#endif // CGANGMANAGER_H
