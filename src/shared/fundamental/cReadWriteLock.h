// z:\rtw\depts\prog\libraries\shared\fundamental\cReadWriteLock.h (cReadWriteLock.cpp is a real source file in
// the 2006/2007 Release and Test builds). Many readers or one writer. Method names are Burn's
// (Fun_Runtime::cReadWriteLock); Burn's version is a single CRITICAL_SECTION (0x1c), retail's is built from two
// mutexes and two manual-reset events (0x14, layout from the inlined constructor in retail 823790B0).
#ifndef CREADWRITELOCK_H
#define CREADWRITELOCK_H

#include <xtl.h>

namespace Fun_Runtime
{

class cReadWriteLock
{
public:
    // Inlined only (retail 823790B0, the cThreadManager constructor). Store order: count, events, mutexes.
    __forceinline cReadWriteLock()
    {
        m_nNumReaders = 0;
        m_hNoWriterEvent = CreateEvent(0, TRUE, TRUE, 0);
        m_hNoReadersEvent = CreateEvent(0, TRUE, TRUE, 0);
        m_hAccessMutex = CreateMutex(0, FALSE, 0);
        m_hWriterMutex = CreateMutex(0, FALSE, 0);
    }

    // Inlined only (retail 823791B0, the cThreadManager destructor).
    __forceinline ~cReadWriteLock()
    {
        CloseHandle(m_hNoWriterEvent);
        CloseHandle(m_hNoReadersEvent);
        CloseHandle(m_hAccessMutex);
        CloseHandle(m_hWriterMutex);
    }

    // The Test/Release builds assert on the TryTo* result (L"TryToReleaseRead(0xFFFFFFFF)" in retail
    // 82379B00's Test copy); Final keeps the call and drops the check.
    __forceinline void LockRead() { TryToLockRead(INFINITE); }            // inlined only (82379C08)
    __forceinline void ReleaseRead() { TryToReleaseRead(INFINITE); }      // inlined only (82379C90, 82379B00)
    __declspec(noinline) void LockWrite();                                     // retail 82378EC0
    void ReleaseWrite();                                    // retail 82378F40 (also inlined at most sites)

    // Header-inline: retail has no out-of-line copy of any TryTo* (every use is inlined). __forceinline (and
    // noinline on LockWrite, which retail never inlines: 6 call sites) reproduces retail's whole-program
    // LTCG choices, which our partial program does not make on its own. Final keeps the result as a bool.
    __forceinline bool TryToLockRead(unsigned int nTimeout)
    {
        HANDLE handles[2];
        handles[1] = m_hNoWriterEvent;
        handles[0] = m_hAccessMutex;
        bool bOk = WaitForMultipleObjects(2, handles, TRUE, nTimeout) < WAIT_OBJECT_0 + 2;
        if (bOk)
        {
            ++m_nNumReaders;
            ResetEvent(m_hNoReadersEvent);
            ReleaseMutex(m_hAccessMutex);
        }
        return bOk;
    }

    __forceinline bool TryToReleaseRead(unsigned int nTimeout)
    {
        bool bOk = WaitForSingleObject(m_hAccessMutex, nTimeout) == WAIT_OBJECT_0;
        if (bOk)
        {
            if (--m_nNumReaders == 0)
                SetEvent(m_hNoReadersEvent);
            ReleaseMutex(m_hAccessMutex);
        }
        return bOk;
    }

    __forceinline bool TryToLockWrite(unsigned int nTimeout)
    {
        HANDLE handles[3] = { m_hAccessMutex, m_hNoReadersEvent, m_hWriterMutex };
        bool bOk = WaitForMultipleObjects(3, handles, TRUE, nTimeout) < WAIT_OBJECT_0 + 3;
        if (bOk)
        {
            // m_hWriterMutex stays owned until ReleaseWrite.
            ResetEvent(m_hNoWriterEvent);
            ReleaseMutex(m_hAccessMutex);
        }
        return bOk;
    }

    __forceinline bool TryToReleaseWrite(unsigned int nTimeout)
    {
        bool bOk = WaitForSingleObject(m_hAccessMutex, nTimeout) == WAIT_OBJECT_0;
        if (bOk)
        {
            ReleaseMutex(m_hWriterMutex);
            SetEvent(m_hNoReadersEvent);
            SetEvent(m_hNoWriterEvent);
            ReleaseMutex(m_hAccessMutex);
        }
        return bOk;
    }

private:
    HANDLE m_hAccessMutex;      // +0x00 guards the other members
    int m_nNumReaders;          // +0x04
    HANDLE m_hWriterMutex;      // +0x08 held by the writer between LockWrite and ReleaseWrite
    HANDLE m_hNoWriterEvent;    // +0x0c reset while a writer holds the lock; readers wait on it
    HANDLE m_hNoReadersEvent;   // +0x10 reset while readers hold the lock; the writer waits on it
};

} // namespace Fun_Runtime

#endif // CREADWRITELOCK_H
