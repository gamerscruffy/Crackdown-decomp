// z:\rtw\depts\prog\libraries\shared\audiologic\logic\cAudioLogicRWSInterface.h (part)
#ifndef CAUDIOLOGICRWSINTERFACE_H
#define CAUDIOLOGICRWSINTERFACE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

// An RWS attribute handler with no members of its own: retail's MakeNew (82264138) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 8208824C after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// HandleAttributes 82274FA8, the base's slots 0x08..0x28, RetClassName 822641B0.
class cAudioLogicRWSScriptObjectInterface : public RWS::CAttributeHandler
{
public:
    // retail 82264138 (defined in the header: the allocation names cAudioLogicRWSInterface.h, line 65)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 65) cAudioLogicRWSScriptObjectInterface();
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 82274FA8
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cAudioLogicRWSScriptObjectInterface"; } // +0x2C, retail 822641B0 (no .pdata); CD2's name
};

#endif // CAUDIOLOGICRWSINTERFACE_H
