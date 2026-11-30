// Retail 82379FD0..8237A08C, between cThread.cpp and cThreadSyncEvent.cpp. File name assumed (see the header).
#include "cMultiThreadingObject.h"

namespace Fun_Runtime
{

// retail 82379FD0 (scalar deleting destructor). Nothing to release: the derived classes own the handle.
cMultiThreadingObject::~cMultiThreadingObject()
{
}

// retail 8237A030 (tail call to WaitForSingleObject 82743390)
void cMultiThreadingObject::WaitOn()
{
    if (m_Handle != INVALID_HANDLE_VALUE)
        WaitForSingleObject(m_Handle, INFINITE);
}

// retail 8237A048
bool cMultiThreadingObject::TryWaitOn(unsigned int nTimeout)
{
    if (m_Handle == INVALID_HANDLE_VALUE)
        return false;
    return WaitForSingleObject(m_Handle, nTimeout) == WAIT_OBJECT_0;
}

} // namespace Fun_Runtime
