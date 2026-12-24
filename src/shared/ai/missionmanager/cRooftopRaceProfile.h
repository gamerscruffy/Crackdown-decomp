// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRooftopRaceProfile.h (part)
// An RWS attribute handler with no members of its own (MakeNew 82207D10 allocates 0x18 bytes, the size of
// CAttributeHandler). Its settings live in statics instead. Vtable 820841A8: dtor 825D4E18 (the base's),
// HandleAttributes 82207DC8 (it also creates a cRooftopRaceMission), the base's slots 0x08..0x20, +0x24 82A25DD0
// (returns 1; CD2's HandleDataInNewDesignBuild), +0x28 the base's, RetClassName 82207DB8.
#ifndef CROOFTOPRACEPROFILE_H
#define CROOFTOPRACEPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cRooftopRaceProfile : public RWS::CAttributeHandler
{
public:
    const char* RetName() const; // retail 82207DB8 (non-virtual here: the base chain is unmodelled)
    // retail 82207D10 (defined in the header: the allocation names cRooftopRaceProfile.h, line 39)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 39) cRooftopRaceProfile();
    }

    cRooftopRaceProfile()
    {
        for (int i = 0; i < 10; i++)
        {
            ms_aEffectIds[i] = -1;
        }
        ms_fUnknown = 0.0f;
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 82207DC8
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cRooftopRaceProfile"; } // +0x2C, retail 82207DB8 (no .pdata); CD2's name

    // retail 82D335D8 PROVISIONAL name: HandleAttributes stores ten VFX::cParticleEffectManager::RetEffectId results here.
    static int ms_aEffectIds[10];
    // retail 82D333D4: a float attribute HandleAttributes reads (byte-swapped from the packet); meaning unknown.
    static float ms_fUnknown;
};

#endif // CROOFTOPRACEPROFILE_H
