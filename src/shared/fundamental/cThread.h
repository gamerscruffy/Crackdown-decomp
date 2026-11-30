// z:\rtw\depts\prog\libraries\shared\fundamental\cThread.h (cThread.cpp asserts in retail, e.g. in
// AddSystemThread 82379880). Thread registry (Burn: Fun_Runtime::cThreadManager) and its reader/writer lock
// (Burn: cReadWriteLock, cReadWriteLock.cpp). Only what FundamentalInit uses is declared; no body is
// decompiled yet.
#ifndef CTHREAD_H
#define CTHREAD_H

namespace Fun_Runtime
{

class cThread;

class cReadWriteLock
{
public:
    void LockWrite();                            // retail 82378EC0
    void ReleaseWrite();                         // retail 82378F40

private:
    unsigned char m_Data[0x1c];                  // layout not recovered (Burn: 0x1c)
};

// Retail's thread map is 0xc bytes (Burn's cMap is 0x10), so the lock sits at +0xc (Burn: +0x10).
class cThreadManager
{
public:
    // Registers a thread the game did not create through cThreadManager (the main thread). Retail takes the
    // name as a wide string (L"MainLoop"); Burn's takes const char*. retail 82379880
    static cThread* AddSystemThread(const wchar_t* pName, void* hThread);

    // Gives the calling thread the next thread ID. Inlined into FundamentalInit (retail 82377278).
    static void SetupSystemThreadId();

private:
    static cThreadManager& RetTM();              // retail 82379D00 (function-local static)

    unsigned char m_ThreadMap[0xc];              // +0x00 cMap<const char*, cThread*> (not recovered)
    cReadWriteLock m_ThreadAccessLock;           // +0x0c
};

extern unsigned int g_nCurrentID;                // retail 82DE264C (Burn's name)

// The calling thread's ID (TLS offset 0x20 in retail). Burn reads it through CustomGetCurrentThreadId();
// the variable's own name is provisional.
extern __declspec(thread) unsigned int t_nThreadID;

inline void cThreadManager::SetupSystemThreadId()
{
    RetTM().m_ThreadAccessLock.LockWrite();
    t_nThreadID = ++g_nCurrentID;
    RetTM().m_ThreadAccessLock.ReleaseWrite();
}

} // namespace Fun_Runtime

#endif // CTHREAD_H
