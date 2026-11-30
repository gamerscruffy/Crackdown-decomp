// z:\rtw\depts\prog\libraries\shared\fundamental\cThreadSyncEvent.h (cThreadSyncEvent.cpp is a real source
// file in the 2006/2007 Release builds). Names and the 0xc layout are Burn's (Fun_Runtime::cMultiThreadingObject
// / cThreadSyncEvent). Only what the decompiled code uses is declared; no body is decompiled yet.
#ifndef CTHREADSYNCEVENT_H
#define CTHREADSYNCEVENT_H

#include <xtl.h>

namespace Fun_Runtime
{

// Base of the kernel-object wrappers (vtable: vector deleting destructor, WaitOn, TryWaitOn).
class cMultiThreadingObject
{
public:
    virtual ~cMultiThreadingObject();
    virtual void WaitOn();                       // vtable slot 1
    virtual bool TryWaitOn(unsigned int nTimeout);

    void* RetHandle() const { return m_Handle; }

protected:
    void* m_Handle;                              // +0x04
    unsigned long m_ThreadId;                    // +0x08
};

class cThreadSyncEvent : public cMultiThreadingObject
{
public:
    // retail 8237A090 (vtable 8209EE24): m_Handle = -1, then CreateEvent(0, bManualReset, FALSE, 0).
    explicit cThreadSyncEvent(bool bManualReset);
    virtual ~cThreadSyncEvent();

    // Inlined (cSpew::ShowSpewDialog). SetEvent is retail 82743DB0.
    void Signal() { SetEvent(m_Handle); }
};

} // namespace Fun_Runtime

#endif // CTHREADSYNCEVENT_H
