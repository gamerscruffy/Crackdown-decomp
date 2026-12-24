// z:\rtw\depts\prog\libraries\shared\activitymanager\persistence\cPersistenceProfile.h (part)
// An RWS attribute handler with no members of its own: retail's MakeNew (821383C8) allocates 0x18 bytes, the size of
// CAttributeHandler, and only stores the vtable 82074CEC after the base's zeroing. Vtable slots: dtor 825D4E18 (the
// base's), HandleAttributes 82138450, the base's slots 0x08..0x20, +0x24 82A25DD0 (returns 1 where the base's returns 0;
// CD2 calls it HandleDataInNewDesignBuild, our base models it as Virtual_24), +0x28 the base's, RetClassName 82138440.
#ifndef CPERSISTENCEPROFILE_H
#define CPERSISTENCEPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cPersistenceProfile : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 82138440 (non-virtual here: the base chain is unmodelled)
    // retail 821383C8 (defined in the header: the allocation names cPersistenceProfile.h, line 21)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 21) cPersistenceProfile();
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 82138450
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cPersistenceProfile"; } // +0x2C, retail 82138440 (no .pdata); CD2's name
};

#endif // CPERSISTENCEPROFILE_H
