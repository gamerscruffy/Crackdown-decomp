// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeInstance.h (part)
// cAmbientCrimeInstance (class ID 1025, size 0x50): a running ambient crime as seen by script. cScriptHost at +0x00
// (vtables 8208278C / 820827A4), its name at +0x1C, its position at +0x40. Script methods from the exposure 821F7128
// ("RetName", "SetHasEnded", "SetCrimeDebugString", "SetNextPossibleSpawnDelay"); they forward to the manager's
// record of the same name. Member names are PROVISIONAL.
#ifndef AI_CAMBIENTCRIMEINSTANCE_H
#define AI_CAMBIENTCRIMEINSTANCE_H

#include "script/cScriptHost.h"
#include "fundamental/cString.h"
#include "fundamental/Vector.h"

class cAmbientCrimeInstance : public cScriptHost
{
public:
    cAmbientCrimeInstance(const char* pName, const Fun_Runtime::Vec3& vecPosition); // retail 821F72F0
    virtual ~cAmbientCrimeInstance(); // retail 821F7450 (no .pdata; deleting 821F73E8, no .pdata)

    // retail 821F7080. Builds the class descriptor on first use: class ID 1025, size 0x50.
    static Fun_Runtime::cClass* StaticCreateClass();

    // retail 821F74A8 (no .pdata), script name "RetName" (hides no virtual: cScriptHost::RetName keeps slot +0x10).
    const Fun_Runtime::cStringc& RetCrimeName() const; // PROVISIONAL name
    void SetHasEnded();                              // retail 821F74B0 (no .pdata)
    void SetNextPossibleSpawnDelay(float fDelay);    // retail 821F74D0 (no .pdata)

    Fun_Runtime::cStringc m_sName;     // +0x1C
    unsigned char m_Unknown38[0x40 - 0x38];
    Fun_Runtime::Vec3 m_vecPosition;   // +0x40
};

#endif // AI_CAMBIENTCRIMEINSTANCE_H
