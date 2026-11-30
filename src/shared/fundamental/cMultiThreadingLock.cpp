// z:\rtw\depts\prog\libraries\shared\fundamental\cMultiThreadingLock.cpp
// Retail 82378E68..82378EBC (right before cReadWriteLock.cpp). All four cMutex methods are leaf functions or
// tail calls with no .pdata entry except TryToLock() (82378E70). Address order = definition order below.
#include "cMultiThreadingLock.h"

namespace Fun_Runtime
{

// retail 82378E68: addi r3,r3,4; b RtlEnterCriticalSection (82B672C4).
// The Release build asserts here first (cMultiThreadingLock.cpp(50), "Thread \"%s\" is trying to lock a mutex
// twice") and records the owning thread afterwards; Final has neither.
void cMutex::Lock()
{
    EnterCriticalSection(&m_CriticalSection);
}

// retail 82378E70 (RtlTryEnterCriticalSection 82B672F4)
bool cMutex::TryToLock()
{
    return TryEnterCriticalSection(&m_CriticalSection) != 0;
}

// retail 82378EA8: tail call through vtable slot 2. The timeout is ignored (a critical section cannot wait
// with a timeout); the call stays virtual.
bool cMutex::TryToLock(unsigned int nTimeout)
{
    return TryToLock();
}

// retail 82378EB8: addi r3,r3,4; b RtlLeaveCriticalSection (82B672D4).
void cMutex::Release()
{
    LeaveCriticalSection(&m_CriticalSection);
}

// 2007 Release 82D10DD0 (not in retail).
bool cSemaphore::TryToLock()
{
    DWORD nResult = WaitForSingleObject(m_Handle, 0);
    if (nResult == WAIT_OBJECT_0)
        return true;
    ASSERT(nResult != ((DWORD)0xFFFFFFFF)); // cMultiThreadingLock.cpp(129)
    return false;
}

// 2007 Release 82D10ED8 (not in retail).
bool cSemaphore::TryToLock(unsigned int nTimeout)
{
    DWORD nResult = WaitForSingleObject(m_Handle, nTimeout);
    if (nResult == WAIT_OBJECT_0)
        return true;
    ASSERT(nResult != ((DWORD)0xFFFFFFFF)); // cMultiThreadingLock.cpp(144)
    return false;
}

} // namespace Fun_Runtime
