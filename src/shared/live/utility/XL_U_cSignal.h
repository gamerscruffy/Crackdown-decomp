// Z:\RTW\Depts\Prog\Libraries\Shared\Live/Utility/XL_U_cSignal.h
// A Live signal (0x24 bytes, vtable 820AC9D8): Emit (vslot 1) calls vslot 1 of every connected slot.
// The out-of-line bodies sit in XL_cInvite.cpp's range (first user).
#ifndef XL_U_CSIGNAL_H
#define XL_U_CSIGNAL_H

#include "fundamental/Memory.h"
#include <vector>

namespace Live
{

// PROVISIONAL name: the receiving end (vslot 0 destructor, vslot 1 handler).
class cSlot
{
public:
    virtual ~cSlot() {}
    virtual void OnSignal() = 0; // PROVISIONAL name
};

// PROVISIONAL name: the abstract base of cSignal (vtable 820E6A88: destructor, pure Emit).
class cSignalBase
{
public:
    virtual ~cSignalBase() {}
    virtual void Emit() = 0;
};

class cSignal : public cSignalBase
{
public:
    virtual ~cSignal() {} // retail 82417A80 (deleting)
    virtual void Emit();  // retail 82417550 todo

    std::vector<cSlot*, Fun_Runtime::cAllocator<cSlot*, eMem_XboxLive> > m_Slots;  // +0x04 PROVISIONAL name
    std::vector<void*, Fun_Runtime::cAllocator<void*, eMem_XboxLive> > m_Emitting; // +0x14 PROVISIONAL name:
                                                                                   // one stack marker per Emit in progress
};

} // namespace Live

#endif
