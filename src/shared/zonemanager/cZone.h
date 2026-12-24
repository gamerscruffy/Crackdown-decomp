// z:\rtw\depts\prog\libraries\shared\zonemanager\cZone.h (part)
#ifndef CZONE_H
#define CZONE_H

#include "fundamental/cClass.h"
#include "rws/attributes.h"
#include "script/cScriptHost.h"

// Vtables at +0x00 (CAttributeHandler), +0x18 and +0x2C (cScriptHost), from the destructor 826A3000.
class cZone : public RWS::CAttributeHandler, public cScriptHost
{
public:
    // retail 826A3818. Builds the class descriptor on first use: class ID 1041, size 0x38.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8269EAC8 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8269EAD8 (non-virtual here)
};

#endif // CZONE_H
