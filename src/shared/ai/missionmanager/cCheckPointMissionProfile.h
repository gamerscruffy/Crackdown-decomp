// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cCheckPointMissionProfile.h (part)
// An RWS attribute handler with no members of its own (MakeNew 8220DB28 allocates 0x18 bytes, the size of
// CAttributeHandler). Its settings live in statics instead. Vtable 82083D58: dtor 825D4E18 (the base's),
// HandleAttributes 8220EAB0, the base's slots 0x08..0x20, +0x24 82A25DD0 (returns 1; CD2's HandleDataInNewDesignBuild),
// +0x28 the base's, RetClassName 8220DBB8.
#ifndef CCHECKPOINTMISSIONPROFILE_H
#define CCHECKPOINTMISSIONPROFILE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "fundamental/Memory.h"

class cCheckPointMissionProfile : public RWS::CAttributeHandler
{
public:
    // retail 8220DB28 (defined in the header: the allocation names cCheckPointMissionProfile.h, line 30)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 30) cCheckPointMissionProfile();
    }

    cCheckPointMissionProfile()
    {
        for (int i = 0; i < 4; i++)
        {
            ms_aEffectIds[i] = -1;
        }
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 8220EAB0
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const; // +0x2C, retail 8220DBB8 (no .pdata); CD2's name

    // retail 82D333A4 PROVISIONAL name: HandleAttributes stores four VFX::cParticleEffectManager::RetEffectId results here.
    static int ms_aEffectIds[4];
};

#endif // CCHECKPOINTMISSIONPROFILE_H
