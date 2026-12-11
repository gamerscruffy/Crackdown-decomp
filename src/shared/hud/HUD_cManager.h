// Z:\RTW\Depts\Prog\Libraries\Shared\HUD/HUD_cManager.h (part)
// cHUDSettings: an RWS attribute handler that is also an (inert) event handler. Retail's MakeNew (823E2228) allocates
// 0x20 bytes: CAttributeHandler (0x18) then CEventHandler at +0x18 (vtable 820A81F8, word 1 at +0x1C).
// Primary vtable 820A81C4: dtor 823FF7C0, HandleAttributes 823FF848, the base's slots 0x08..0x28, RetClassName 823E22C0.
// Secondary vtable 820A81F8: dtor thunk 82408FD0, the CEventHandler base's slots, HandleEvents 82299000 (empty).
#ifndef HUD_CMANAGER_H
#define HUD_CMANAGER_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "rws/eventhandler.h"
#include "fundamental/Memory.h"

// HUD tuning globals set by cHUDSettings::HandleAttributes (PROVISIONAL names: address based).
extern float g_fHUDSetting82BA8E0C;          // attribute 0, stored squared
extern float g_fHUDSetting82BA8E00;          // attribute 1
extern float g_fHUDSetting82BA8DFC;          // attribute 2
extern float g_fHUDSetting82BA8E08;          // attribute 3
extern float g_fHUDSetting82BA8E04;          // attribute 4
extern unsigned short g_nHUDSetting82DE4094; // attribute 5, accumulated
extern unsigned short g_nHUDSetting82DE4098; // attribute 6, accumulated

class cHUDSettings : public RWS::CAttributeHandler, public RWS::CEventHandler
{
public:
    // retail 823E2228 (defined in the header: the allocation names this header, line 217)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new((eMemType)0x10, __FILE__, 217) cHUDSettings();
    }

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 823FF848
    // +0x28: the base's 827B76E8 (returns 0); our CAttributeHandler models ten slots only (see cMovableLight.h).
    virtual bool AllocatedFromFixedPool() { return false; }
    virtual const char* RetClassName() const { return "cHUDSettings"; } // +0x2C, retail 823E22C0 (no .pdata)
    virtual void HandleEvents(RWS::CMsg& msg) {} // CEventHandler +0x14, retail 82299000 (shared empty body)
};

#endif // HUD_CMANAGER_H
