// z:\rtw\depts\prog\libraries\shared\rpg\RPGGlobals.h (part)
// An RWS attribute handler with no members of its own: retail's MakeNew (82542F60) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 820C770C after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// HandleAttributes 825449B8, the base's slots 0x08..0x20, +0x24 82A25DD0 (returns 1 where the base's returns 0; CD2 calls it
// HandleDataInNewDesignBuild, our base models it as Virtual_24), +0x28 the base's, RetClassName 82542FD8.
#ifndef RPGGLOBALS_H
#define RPGGLOBALS_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cRPGGlobalsInterface : public RWS::CAttributeHandler
{
public:
    // retail 82542F60 (defined in the header: the allocation names this header, line 27)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 27) cRPGGlobalsInterface();
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 825449B8
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cRPGGlobalsInterface"; } // +0x2C, retail 82542FD8 (no .pdata); CD2's name
};

#endif // RPGGLOBALS_H
