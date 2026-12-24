// z:\rtw\depts\prog\libraries\shared\e3_collisionbarrier\cDemoSettings.h (part)
// An RWS attribute handler with no members of its own: retail's MakeNew (82350870) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 82097060 after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// the base's HandleAttributes and slots 0x08..0x20, +0x24 82A25DD0 (returns 1, where the base's returns 0; CD2 calls
// the slot HandleDataInNewDesignBuild, our base models it as Virtual_24), +0x28 the base's, RetClassName 823508E8.
#ifndef CDEMOSETTINGS_H
#define CDEMOSETTINGS_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cDemoSettings : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 823508E8 (non-virtual here: the base chain is unmodelled)
    // retail 82350870 (defined in the header: the allocation names cDemoSettings.h, line 23)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 23) cDemoSettings();
    }

    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cDemoSettings"; } // +0x2C, retail 823508E8 (no .pdata); CD2's name
};

#endif // CDEMOSETTINGS_H
