// z:\rtw\depts\prog\libraries\shared\fundamental\cReadWriteLock.cpp
// Retail 82378EC0..82378FA4 (after cMultiThreadingLock.cpp, before cThread.cpp). Only LockWrite and
// ReleaseWrite have out-of-line copies; every other use is inlined (LTCG). Names are Burn's; the member
// names are provisional (Burn's lock is a critical section).
#include "cReadWriteLock.h"

namespace Fun_Runtime
{

bool cReadWriteLock::TryToLockRead(unsigned int nTimeout)
{
    HANDLE handles[2];
    handles[0] = m_hAccessMutex;
    handles[1] = m_hNoWriterEvent;
    DWORD nResult = WaitForMultipleObjects(2, handles, TRUE, nTimeout);
    if (nResult < WAIT_OBJECT_0 + 2)
    {
        ++m_nNumReaders;
        ResetEvent(m_hNoReadersEvent);
        ReleaseMutex(m_hAccessMutex);
        return true;
    }
    return false;
}

bool cReadWriteLock::TryToReleaseRead(unsigned int nTimeout)
{
    if (WaitForSingleObject(m_hAccessMutex, nTimeout) == WAIT_OBJECT_0)
    {
        if (--m_nNumReaders == 0)
            SetEvent(m_hNoReadersEvent);
        ReleaseMutex(m_hAccessMutex);
        return true;
    }
    return false;
}

bool cReadWriteLock::TryToLockWrite(unsigned int nTimeout)
{
    HANDLE handles[3];
    handles[0] = m_hAccessMutex;
    handles[1] = m_hNoReadersEvent;
    handles[2] = m_hWriterMutex;
    DWORD nResult = WaitForMultipleObjects(3, handles, TRUE, nTimeout);
    if (nResult < WAIT_OBJECT_0 + 3)
    {
        // m_hWriterMutex stays owned until ReleaseWrite.
        ResetEvent(m_hNoWriterEvent);
        ReleaseMutex(m_hAccessMutex);
        return true;
    }
    return false;
}

bool cReadWriteLock::TryToReleaseWrite(unsigned int nTimeout)
{
    if (WaitForSingleObject(m_hAccessMutex, nTimeout) == WAIT_OBJECT_0)
    {
        ReleaseMutex(m_hWriterMutex);
        SetEvent(m_hNoReadersEvent);
        SetEvent(m_hNoWriterEvent);
        ReleaseMutex(m_hAccessMutex);
        return true;
    }
    return false;
}

// retail 82378EC0 (WaitForMultipleObjects 82743C08, ResetEvent 82743D38, ReleaseMutex 82743D70)
void cReadWriteLock::LockWrite()
{
    TryToLockWrite(INFINITE);
}

// retail 82378F40 (WaitForSingleObject 82743390, SetEvent 82743DB0)
void cReadWriteLock::ReleaseWrite()
{
    TryToReleaseWrite(INFINITE);
}

} // namespace Fun_Runtime
