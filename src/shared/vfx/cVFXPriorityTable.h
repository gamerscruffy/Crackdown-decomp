// Z:\RTW\Depts\Prog\Libraries\Shared\VFX/cVFXPriorityTable.h (part)
// An RWS attribute handler with no members of its own: retail's MakeNew (825D4D90) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 820D9E14 after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// HandleAttributes 825DA358, the base's slots 0x08..0x20, +0x24 82A25DD0 (returns 1 where the base's returns 0; CD2 calls it
// HandleDataInNewDesignBuild, our base models it as Virtual_24), +0x28 the base's, RetClassName 825D4E08.
#ifndef CVFXPRIORITYTABLE_H
#define CVFXPRIORITYTABLE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

// PROVISIONAL name: the 51 priority floats at 83198300, stride 8 (one per attribute type 0..0x32).
struct VFXPrioritySlot { float m_fValue; float m_fPad; };
extern VFXPrioritySlot g_aVFXPriority[51];

class cVFXPriorityTable : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 825D4E08 (non-virtual here: the base chain is unmodelled)
    // retail 825D4D90 (defined in the header: the allocation names this header, line 112)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 112) cVFXPriorityTable();
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 825DA358
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cVFXPriorityTable"; } // +0x2C, retail 825D4E08 (no .pdata); CD2's name
};

#endif // CVFXPRIORITYTABLE_H
