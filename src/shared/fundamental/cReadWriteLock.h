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
    cReadWriteLock()
    {
        m_nNumReaders = 0;
        m_hNoWriterEvent = CreateEvent(0, TRUE, TRUE, 0);
        m_hNoReadersEvent = CreateEvent(0, TRUE, TRUE, 0);
        m_hAccessMutex = CreateMutex(0, FALSE, 0);
        m_hWriterMutex = CreateMutex(0, FALSE, 0);
    }

    // Inlined only (retail 823791B0, the cThreadManager destructor).
    ~cReadWriteLock()
    {
        CloseHandle(m_hNoWriterEvent);
        CloseHandle(m_hNoReadersEvent);
        CloseHandle(m_hAccessMutex);
        CloseHandle(m_hWriterMutex);
    }

    // The Test/Release builds assert on the TryTo* result (L"TryToReleaseRead(0xFFFFFFFF)" in retail
    // 82379B00's Test copy); Final keeps the call and drops the check.
    void LockRead() { TryToLockRead(INFINITE); }            // inlined only (82379C08)
    void ReleaseRead() { TryToReleaseRead(INFINITE); }      // inlined only (82379C90, 82379B00)
    void LockWrite();                                       // retail 82378EC0
    void ReleaseWrite();                                    // retail 82378F40 (also inlined at most sites)

    bool TryToLockRead(unsigned int nTimeout);
    bool TryToReleaseRead(unsigned int nTimeout);
    bool TryToLockWrite(unsigned int nTimeout);
    bool TryToReleaseWrite(unsigned int nTimeout);

private:
    HANDLE m_hAccessMutex;      // +0x00 guards the other members
    int m_nNumReaders;          // +0x04
    HANDLE m_hWriterMutex;      // +0x08 held by the writer between LockWrite and ReleaseWrite
    HANDLE m_hNoWriterEvent;    // +0x0c reset while a writer holds the lock; readers wait on it
    HANDLE m_hNoReadersEvent;   // +0x10 reset while readers hold the lock; the writer waits on it
};

} // namespace Fun_Runtime

#endif // CREADWRITELOCK_H
