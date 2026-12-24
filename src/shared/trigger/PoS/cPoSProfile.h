// z:\rtw\depts\prog\libraries\shared\trigger\pos\cPoSProfile.h (part)
// An RWS attribute handler with no members of its own: retail's MakeNew (82586428) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 820D3194 after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// HandleAttributes 825878C8, the base's slots 0x08..0x20, +0x24 82A25DD0 (returns 1 where the base's returns 0; CD2 calls it
// HandleDataInNewDesignBuild, our base models it as Virtual_24), +0x28 the base's, RetClassName 825864A0.
#ifndef CPOSPROFILE_H
#define CPOSPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cPoSProfile : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 825864A0 (non-virtual here: the base chain is unmodelled)
    // retail 82586428 (defined in the header: the allocation names this header, line 22)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 22) cPoSProfile();
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 825878C8
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cPoSProfile"; } // +0x2C, retail 825864A0 (no .pdata); CD2's name
};

#endif // CPOSPROFILE_H
