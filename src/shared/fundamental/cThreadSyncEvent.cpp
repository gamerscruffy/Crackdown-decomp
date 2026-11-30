// z:\rtw\depts\prog\libraries\shared\fundamental\cThreadSyncEvent.cpp
// Retail 8237A090..8237A168 (follows cMultiThreadingObject's methods).
#include "cThreadSyncEvent.h"

namespace Fun_Runtime
{

// retail 8237A090 (CreateEvent 82743C10)
cThreadSyncEvent::cThreadSyncEvent(bool bManualReset)
{
    m_Handle = CreateEvent(0, bManualReset, FALSE, 0);
}

// retail 8237A0F0 (scalar deleting destructor; CloseHandle 82742480). No INVALID_HANDLE_VALUE check.
cThreadSyncEvent::~cThreadSyncEvent()
{
    CloseHandle(m_Handle);
}

} // namespace Fun_Runtime
