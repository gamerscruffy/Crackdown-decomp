// z:\rtw\depts\prog\libraries\shared\ai\Team/cEnemyInfo.h (part)
// What a cTeam keeps per enemy (class ID 1022, size 0x90, base cScriptHost). Only the entity pointer is
// modelled (cTeam's accessors read it at +0x1C); the rest is filler until the constructor is decompiled.
#ifndef CENEMYINFO_H
#define CENEMYINFO_H

#include "script/cScriptHost.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cEnemyInfo : public cScriptHost
{
public:
    // retail 8216A9A8. Builds the class descriptor on first use: class ID 1022, size 0x90.
    static Fun_Runtime::cClass* StaticCreateClass();

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x1C PROVISIONAL name
    unsigned char m_Unknown2C[0x90 - 0x2C];
};

#endif // CENEMYINFO_H
