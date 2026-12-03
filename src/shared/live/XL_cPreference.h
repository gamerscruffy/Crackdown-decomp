// z:\rtw\depts\prog\libraries\shared\live\XL_cPreference.h
// Profile-setting preferences (one object per XPROFILE setting id) and the manager singleton that queues their
// XUserReadProfileSettings / XUserWriteProfileSettings requests. cPreference itself is not modelled yet: see HANDOFF.
#ifndef XL_CPREFERENCE_H
#define XL_CPREFERENCE_H

#include "live/utility/XL_U_cSingleton.h"
#include "live/utility/XL_U_cUpdate.h"
#include "fundamental/Memory.h"
#include <list>

namespace Live
{

struct cPreferenceReadRequest;  // PROVISIONAL name: 0x30 bytes, allocated by cPreference's read (setting id at +0)
struct cPreferenceWriteRequest; // PROVISIONAL name: 0x50 bytes, a copied XUSER_PROFILE_SETTING then a bool

// PROVISIONAL name: the 0x2C-byte singleton (vtable 820ACF64, cUpdate vtable 820ACF68) behind every cPreference.
class cPreferenceManager : public cSingleton<cPreferenceManager>, public virtual cUpdate // Instance() is retail 82459AD0
{
public:
    cPreferenceManager();                   // retail 824189A0
    virtual ~cPreferenceManager() {}        // retail 82418A80 (deleting)
    virtual void Update();                  // retail 8241B608 todo (reached through a vtordisp thunk)

    std::list<cPreferenceReadRequest*, Fun_Runtime::cAllocator<cPreferenceReadRequest*, eMem_XboxLive> >
        m_ReadRequests;                     // +0x08 PROVISIONAL name
    std::list<cPreferenceWriteRequest*, Fun_Runtime::cAllocator<cPreferenceWriteRequest*, eMem_XboxLive> >
        m_WriteRequests;                    // +0x14 PROVISIONAL name
    bool m_bBusy;                           // +0x20 PROVISIONAL name
};

} // namespace Live

#endif
