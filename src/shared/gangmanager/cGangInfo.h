// z:\rtw\depts\prog\libraries\shared\gangmanager\cGangInfo.h (part)
#ifndef CGANGINFO_H
#define CGANGINFO_H

#include "script/cScriptHost.h"
#include "gameobjectmanager/cNonGameBase.h" // sFloat3

class cGangInfo : public cScriptHost
{
public:
    // retail 823C7FA8. Builds the class descriptor on first use: class ID 1035, size 0x2FB0.
    static Fun_Runtime::cClass* StaticCreateClass();

    bool IsInControl(sFloat3 vPosition) const; // retail 823CA158 (script name)

    unsigned char m_Unknown1C[0x64 - 0x1C];
    unsigned int m_eGang; // +0x64 PROVISIONAL name: compared with the eGangs argument of RetNearestBossInfo
};

// The object at +0x104 of the global at 82DE44F4: a leaf lookup (826A4E70) finds the zone at (x, z).
struct sGangZone
{
    unsigned char m_Unknown00[0x58];
    cGangInfo* m_pGang; // +0x58
};

struct sGangZoneMap
{
    sGangZone* RetZoneAt(float fX, float fZ); // retail 826A4E70 PROVISIONAL name
};

struct sGangZoneOwner
{
    unsigned char m_Unknown00[0x104];
    sGangZoneMap* m_pZoneMap; // +0x104
};

extern sGangZoneOwner* g_pGangZoneOwner; // retail 82DE44F4 PROVISIONAL name

#endif // CGANGINFO_H
