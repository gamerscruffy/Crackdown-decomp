// z:\rtw\depts\prog\libraries\shared\ai\Team/cMemberInfo.h (part)
// What a cTeam keeps per member (class ID 1023, size 0x48, base cScriptHost). Only the entity pointer is
// modelled (cTeam's accessors read it at +0x1C); the rest is filler until the constructor is decompiled.
#ifndef CMEMBERINFO_H
#define CMEMBERINFO_H

#include "script/cScriptHost.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cMemberInfo : public cScriptHost
{
public:
    // retail 8216B910. Builds the class descriptor on first use: class ID 1023, size 0x48.
    static Fun_Runtime::cClass* StaticCreateClass();

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x1C PROVISIONAL name
    unsigned char m_Unknown2C[0x48 - 0x2C];
};

#endif // CMEMBERINFO_H
