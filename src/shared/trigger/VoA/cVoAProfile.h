// z:\rtw\depts\prog\libraries\shared\trigger\voa\cVoAProfile.h (part)
// An RWS attribute handler with no members of its own: retail's MakeNew (82582378) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 820D3410 after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// HandleAttributes 82585560, the base's slots 0x08..0x20, +0x24 82A25DD0 (returns 1 where the base's returns 0; CD2 calls it
// HandleDataInNewDesignBuild, our base models it as Virtual_24), +0x28 the base's, RetClassName 82582408.
#ifndef CVOAPROFILE_H
#define CVOAPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cVoAProfile : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 82582408 (non-virtual here: the base chain is unmodelled)
    // retail 82582378 (defined in the header: the allocation names this header, line 24)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 24) cVoAProfile();
    }

    cVoAProfile()
    {
        for (int i = 0; i < 270; i++)
        {
            ms_aUnknown[i] = 0;
        }
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 82585560
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cVoAProfile"; } // +0x2C, retail 82582408 (no .pdata); CD2's name
    // retail 82D9D210: 270 words the constructor zeroes; meaning unknown (filled by HandleAttributes 82585560).
    static unsigned int ms_aUnknown[270];
};

#endif // CVOAPROFILE_H
