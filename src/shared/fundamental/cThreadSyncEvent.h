// z:\rtw\depts\prog\libraries\shared\fundamental\cThreadSyncEvent.h (cThreadSyncEvent.cpp is a real source
// file in the 2006/2007 Release builds). Names are Burn's (Fun_Runtime::cThreadSyncEvent). Retail size 8.
#ifndef CTHREADSYNCEVENT_H
#define CTHREADSYNCEVENT_H

#include "cMultiThreadingObject.h"

namespace Fun_Runtime
{

class cThreadSyncEvent : public cMultiThreadingObject
{
public:
    // retail 8237A090 (vtable 8209EE24): m_Handle = -1, then CreateEvent(0, bManualReset, FALSE, 0).
    explicit __declspec(noinline) cThreadSyncEvent(bool bManualReset); // retail never inlines it (cLog::RetCommitEvent calls 8237A090)
    virtual ~cThreadSyncEvent();                 // retail 8237A0F0

    // Inlined (cSpew::ShowSpewDialog, cThreadManager::ShutDownThread). SetEvent is retail 82743DB0.
    void Signal() { SetEvent(m_Handle); }
};

} // namespace Fun_Runtime

#endif // CTHREADSYNCEVENT_H
