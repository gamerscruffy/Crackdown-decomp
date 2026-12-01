// z:\rtw\depts\prog\libraries\shared\fundamental\cReadWriteLock.cpp
// Retail 82378EC0..82378FA4 (after cMultiThreadingLock.cpp, before cThread.cpp). Only LockWrite and
// ReleaseWrite have out-of-line copies; every other use is inlined (LTCG). Names are Burn's; the member
// names are provisional (Burn's lock is a critical section).
#include "cReadWriteLock.h"

namespace Fun_Runtime
{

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
