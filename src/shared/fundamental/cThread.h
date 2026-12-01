// z:\rtw\depts\prog\libraries\shared\fundamental\cThread.h (named by the 2007 Release/Test builds)
// Thread wrapper and the global thread registry. Class, method and member names are Burn's
// (Fun_Runtime::cThread / cThreadManager); retail takes wide thread names where Burn takes const char*.
#ifndef CTHREAD_H
#define CTHREAD_H

#include "cMultiThreadingObject.h"
#include "cReadWriteLock.h"
#include "cVectorip.h"
#include "Memory.h"
#include <map>
#include <wchar.h>

namespace Fun_Runtime
{

class cThreadSyncEvent;

// Retail size 0x14, vtable 8209EE40 (vector deleting destructor 82378FF8, then cMultiThreadingObject's
// WaitOn / TryWaitOn). m_Handle is the thread handle.
class cThread : public cMultiThreadingObject
{
    friend class cThreadManager;

public:
    bool IsToBeShutDown() const { return m_bToBeShutDown; }
    // Burn's name. Inlined only (retail 823795B8, 823791B0): the result is kept as a bool.
    bool IsRunning()
    {
        DWORD nExitCode = 0;
        GetExitCodeThread(m_Handle, &nExitCode); // retail 82743100
        return nExitCode == STILL_ACTIVE;
    }
    const wchar_t* RetName() const { return m_sName; }
    unsigned int RetID() const { return m_nID; }

private:
    // Both are inlined into cThreadManager (CreateThread 82379440 / AddSystemThread 82379880).
    cThread(const wchar_t* pName, LPTHREAD_START_ROUTINE pFunc, void* pParam, bool bStartSuspended);
    cThread(const wchar_t* pName, void* hThread, unsigned int nID);   // a thread the game did not create
    virtual ~cThread();                                               // retail 82378FF8

    void SetToBeShutDown() { m_bToBeShutDown = true; }

    bool m_bSystemThread;           // +0x08
    bool m_bToBeShutDown;           // +0x09 polled by the thread's own loop
    const wchar_t* m_sName;         // +0x0c owned copy (map key)
    unsigned int m_nID;             // +0x10 value of t_nThreadID inside the thread
};

// Orders the thread map by name. The compare is inlined (wcscmp 82AB9DAC) into map::find (82379A30).
struct cwstrless
{
    bool operator()(const wchar_t* a, const wchar_t* b) const { return wcscmp(a, b) < 0; }
};

// Retail size 0x20 (static at 835AC728, guard 835D47AC; the next static starts at 835AC750).
class cThreadManager
{
public:
    // Every retail caller passes pParam = 0 and bStartSuspended = true; LTCG folded both into the body.
    static cThread* CreateThread(const wchar_t* pName, LPTHREAD_START_ROUTINE pFunc, void* pParam,
                                 bool bStartSuspended);                            // retail 82379440
    // Registers a thread the game did not create through cThreadManager (the main thread). retail 82379880
    static cThread* AddSystemThread(const wchar_t* pName, void* hThread);
    static void ShutDownThread(cThread** ppThread, cThreadSyncEvent* pEvent, bool bDelete); // 823795B8
    static void DeleteThread(cThread** ppThread);                                 // retail 82379750
    static cThread* RetThread(const wchar_t* pName);                              // retail 82379A30
    static cThread* RetCurrentThread();                                           // retail 82379B00
    static void LockAccessToThreads();                                            // retail 82379C08
    static void UnlockAccessToThreads();                                          // retail 82379C90
    static void RegisterThread(void* hThread);                                    // inlined only
    static void UnRegisterThread(void* hThread);                                  // retail 82379DF0
    static void SuspendAllThreads();                                              // retail 82379EA0

    // Gives the calling thread the next thread ID. Inlined into FundamentalInit (retail 82377278).
    static void SetupSystemThreadId();

    cThreadManager();               // retail 823790B0 (members only)
    ~cThreadManager();              // retail 823791B0 (atexit thunk 82B5B220)

private:
    typedef std::map<const wchar_t*, cThread*, cwstrless,
                     cAllocator<std::pair<const wchar_t* const, cThread*>, eMem_System> > ThreadMap;
    typedef cVectorip<void*, 16> cThreadIdVec;

    static __declspec(noinline) cThreadManager& RetTM();     // retail 82379D00 (function-local static)
    static __declspec(noinline) cThreadIdVec& RetIDList();   // retail 82379D78 (function-local static 835AC750, atexit 82B5B230)

    ThreadMap m_ThreadMap;              // +0x00
    cReadWriteLock m_ThreadAccessLock;  // +0x0c
};

extern unsigned int g_nCurrentID;       // retail 82DE264C (Burn's name)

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
