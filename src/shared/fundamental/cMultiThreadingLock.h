// z:\rtw\depts\prog\libraries\shared\fundamental\cMultiThreadingLock.h (cMultiThreadingLock.cpp is a real source
// file in the 2006/2007 Release and Test builds). Class and method names are Burn's (Fun_Runtime::*).
// Retail keeps only cMutex out of line (82378E68..82378EB8, vtable 8209EE30). cSemaphore and cAutoLock exist in
// the 2007 Release build (82D10DD0.., 82D10FD8..) but are inlined or dead-stripped in retail.
#ifndef CMULTITHREADINGLOCK_H
#define CMULTITHREADINGLOCK_H

#include <xtl.h>
#include "Memory.h" // ASSERT

namespace Fun_Runtime
{

// Pure interface (size 4: vtable only). No virtual destructor: the vtable has exactly the four slots below.
class cMultiThreadingLock
{
public:
    virtual void Lock() = 0;                                // slot 0
    virtual bool TryToLock(unsigned int nTimeout) = 0;      // slot 1
    virtual bool TryToLock() = 0;                           // slot 2
    virtual void Release() = 0;                             // slot 3
};

// Critical-section lock. Retail size is 0x20 (vtable + CRITICAL_SECTION): cLog places two of them at +0x210 and
// +0x230 (retail 8237C798). Burn's/Release's m_nLockingThread (+0x20, set in Lock to catch double locking,
// "Thread \"%s\" is trying to lock a mutex twice", cMultiThreadingLock.cpp(50)) is not in the Final build.
class cMutex : public cMultiThreadingLock
{
public:
    // Inlined only (RtlInitializeCriticalSection 82B672E4 at every construction site).
    cMutex() { InitializeCriticalSection(&m_CriticalSection); }
    // Inlined only; not virtual.
    ~cMutex() { DeleteCriticalSection(&m_CriticalSection); }

    virtual void Lock();                                    // retail 82378E68
    virtual bool TryToLock(unsigned int nTimeout);          // retail 82378EA8
    virtual bool TryToLock();                               // retail 82378E70
    virtual void Release();                                 // retail 82378EB8

private:
    CRITICAL_SECTION m_CriticalSection;                     // +0x04
};

// Kernel semaphore. Not referenced by retail. The two TryToLock bodies are from the 2007 Release build
// (82D10DD0, 82D10ED8); no build seen has an out-of-line Lock/Release, so those are declared only.
class cSemaphore : public cMultiThreadingLock
{
public:
    cSemaphore(unsigned int nInitialCount, unsigned int nMaximumCount)
    {
        m_Handle = CreateSemaphore(0, nInitialCount, nMaximumCount, 0);
    }
    ~cSemaphore() { CloseHandle(m_Handle); }

    virtual void Lock();
    virtual bool TryToLock(unsigned int nTimeout);
    virtual bool TryToLock();
    virtual void Release();

private:
    HANDLE m_Handle;                                        // +0x04
};

// Scoped lock: locks in the constructor, releases in the destructor. Inlined only in retail.
class cAutoLock
{
public:
    cAutoLock(cMultiThreadingLock& Lock) : m_pLockPrimitive(&Lock)
    {
        ASSERT(m_pLockPrimitive);   // cMultiThreadingLock.cpp(166), Release only
        m_pLockPrimitive->Lock();
    }
    cAutoLock(cMultiThreadingLock* pLock) : m_pLockPrimitive(pLock)
    {
        ASSERT(m_pLockPrimitive);   // cMultiThreadingLock.cpp(173), Release only
        m_pLockPrimitive->Lock();
    }
    ~cAutoLock()
    {
        ASSERT(m_pLockPrimitive);   // cMultiThreadingLock.cpp(181), Release only
        m_pLockPrimitive->Release();
    }

private:
    cMultiThreadingLock* m_pLockPrimitive;                  // +0x00
};

} // namespace Fun_Runtime

#endif // CMULTITHREADINGLOCK_H
