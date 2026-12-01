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

// retail 8237A048. The `? true : false` form drops the bool byte-truncation (clrlwi) retail lacks.
bool cMultiThreadingObject::TryWaitOn(unsigned int nTimeout)
{
    if (m_Handle != INVALID_HANDLE_VALUE)
        return (WaitForSingleObject(m_Handle, nTimeout) == WAIT_OBJECT_0) ? true : false;
    return false;
}

} // namespace Fun_Runtime
