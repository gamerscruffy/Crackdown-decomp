// z:\rtw\depts\prog\libraries\shared\physics\cPickupProfile.h (part)
// An RWS attribute handler with no members of its own: retail's MakeNew (824EFAE8) allocates 0x18 bytes, the size of
// CAttributeHandler, and stores the vtable 820B3B3C after the base's zeroing. Vtable slots: dtor 825D4E18 (the base's),
// HandleAttributes 824EFB90, the base's slots 0x08..0x20, +0x24 82A25DD0 (returns 1 where the base's returns 0; CD2 calls it
// HandleDataInNewDesignBuild, our base models it as Virtual_24), +0x28 the base's, RetClassName 824EFB80.
#ifndef CPICKUPPROFILE_H
#define CPICKUPPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cPickupProfile : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 824EFB80 (non-virtual here: the base chain is unmodelled)
    // retail 824EFAE8 (defined in the header: the allocation names this header, line 33)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 33) cPickupProfile();
    }

    cPickupProfile()
    {
        for (int i = 0; i < 7; i++)
        {
            ms_aEffectIds[i] = -1;
        }
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 824EFB90
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cPickupProfile"; } // +0x2C, retail 824EFB80 (no .pdata); CD2's name
    // retail 82D98F08 PROVISIONAL name: HandleAttributes stores VFX::cParticleEffectManager::RetEffectId results here.
    static int ms_aEffectIds[7];
};

#endif // CPICKUPPROFILE_H
