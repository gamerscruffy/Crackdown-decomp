// Base of the kernel-object wrappers (Burn: Fun_Runtime::cMultiThreadingObject). File name assumed from the
// class name; no retail or prototype string names it.
// Retail's base is 8 bytes (vtable + handle): Burn's m_ThreadId (+0x08) does not exist, since cThread's own
// members start at +0x08 (retail 82379440). vtable 8209EE18: vector deleting destructor, WaitOn, TryWaitOn.
#ifndef CMULTITHREADINGOBJECT_H
#define CMULTITHREADINGOBJECT_H

#include <xtl.h>

namespace Fun_Runtime
{

class cMultiThreadingObject
{
public:
    cMultiThreadingObject() : m_Handle(INVALID_HANDLE_VALUE) {}
    virtual ~cMultiThreadingObject();                    // retail 82379FD0
    virtual void WaitOn();                               // retail 8237A030
    virtual bool TryWaitOn(unsigned int nTimeout);       // retail 8237A048

    void* RetHandle() const { return m_Handle; }

protected:
    explicit cMultiThreadingObject(void* hHandle) : m_Handle(hHandle) {}

    void* m_Handle;                                      // +0x04 INVALID_HANDLE_VALUE when unset
};

} // namespace Fun_Runtime

#endif // CMULTITHREADINGOBJECT_H
