// z:\rtw\depts\prog\libraries\shared\fundamental\cThread.cpp
// Retail 82378FA8..82379FCC (after cReadWriteLock.cpp, before cMultiThreadingObject's methods). The
// __LINE__ values passed to operator new are retail's (84, 311, 315, 409, 413).
#include "cThread.h"
#include "cThreadSyncEvent.h"

// retail 82743190: XAPI wrapper whose real name is unknown. ObReferenceObjectByHandle(hThread, ExThreadObjectType)
// (82B67414), then *pbResult = (the list head at KTHREAD+0x154 is not empty), ObDereferenceObject (82B673F4),
// return TRUE; on failure it sets the last error from the NTSTATUS (827461A0) and returns FALSE.
extern "C" BOOL WINAPI XapiQueryThreadListPending(HANDLE hThread, BOOL* pbResult);

// Retail inlines the empty thread map's construction into cThreadManager's constructor (823790B0): map(),
// _Tree() and _Init()/_Buynode() have no out-of-line copy, only the node allocate (82711D00) is called. Our
// partial program leaves them out of line, so these explicit specialisations repeat the stock VS2005
// <map>/<xtree> bodies verbatim (no /EHsc: the _TRY_BEGIN block is empty) and only add __forceinline.
// Same modelling as the class-ID map in cClass.cpp.
typedef std::_Tmap_traits<const wchar_t*, Fun_Runtime::cThread*, Fun_Runtime::cwstrless,
                          Fun_Runtime::cAllocator<std::pair<const wchar_t* const, Fun_Runtime::cThread*>,
                                                  eMem_System>, false> tThreadMapTraits;

// _Init with _Buynode()'s body written in place (its _Nodeptr return type is protected).
template<> __forceinline void std::_Tree<tThreadMapTraits>::_Init()
{
    _Nodeptr _Wherenode = this->_Alnod.allocate(1);
    this->_Alptr.construct(&_Left(_Wherenode), 0);
    this->_Alptr.construct(&_Parent(_Wherenode), 0);
    this->_Alptr.construct(&_Right(_Wherenode), 0);
    _Color(_Wherenode) = _Black;
    _Isnil(_Wherenode) = false;
    _Myhead = _Wherenode;
    _Isnil(_Myhead) = true;
    _Root() = _Myhead;
    _Lmost() = _Myhead, _Rmost() = _Myhead;
    _Mysize = 0;
}

template<> __forceinline std::_Tree<tThreadMapTraits>::_Tree(const key_compare& _Parg, const allocator_type& _Al)
    : _Tree_val<tThreadMapTraits>(_Parg, _Al)
{
    _Init();
}

template<> __forceinline std::map<const wchar_t*, Fun_Runtime::cThread*, Fun_Runtime::cwstrless,
    Fun_Runtime::cAllocator<std::pair<const wchar_t* const, Fun_Runtime::cThread*>, eMem_System> >::map()
    : _Mybase(key_compare(), allocator_type())
{
}

namespace Fun_Runtime
{

unsigned int g_nCurrentID;                          // retail 82DE264C
__declspec(thread) unsigned int t_nThreadID;        // retail TLS +0x20

// What the new thread needs before it runs pFunc (0xc bytes, eMem_System). Name provisional.
struct sThreadStartData
{
    unsigned int m_nID;
    LPTHREAD_START_ROUTINE m_pFunc;
    void* m_pParam;
};

// retail 82378FA8. Entry point of every cThreadManager thread. Name provisional.
static DWORD WINAPI ThreadEntry(void* pData)
{
    sThreadStartData* pStart = (sThreadStartData*)pData;
    unsigned int nID = pStart->m_nID;
    LPTHREAD_START_ROUTINE pFunc = pStart->m_pFunc;
    void* pParam = pStart->m_pParam;
    delete pStart;
    t_nThreadID = nID;
    return pFunc(pParam);
}

// Inlined into CreateThread (retail 82379440). CreateThread is retail 82743030.
cThread::cThread(const wchar_t* pName, LPTHREAD_START_ROUTINE pFunc, void* pParam, bool bStartSuspended)
{
    m_sName = pName;
    unsigned int nID = ++g_nCurrentID;
    sThreadStartData* pStart = new(eMem_System, __FILE__, 84) sThreadStartData;
    pStart->m_nID = nID;
    pStart->m_pParam = pParam;
    pStart->m_pFunc = pFunc;
    HANDLE hThread = ::CreateThread(0, 0, ThreadEntry, pStart, bStartSuspended ? CREATE_SUSPENDED : 0, 0);
    m_nID = nID;
    m_bSystemThread = false;
    m_bToBeShutDown = false;
    m_Handle = hThread;
    cThreadManager::RegisterThread(m_Handle);
}

// Inlined into AddSystemThread (retail 82379880).
cThread::cThread(const wchar_t* pName, void* hThread, unsigned int nID)
    : cMultiThreadingObject(hThread)
{
    m_sName = pName;
    m_nID = nID;
    m_bToBeShutDown = false;
    m_bSystemThread = true;
}

// retail 82378FF8 (scalar deleting destructor; retail has no separate ~cThread, so it is force-inlined).
// CloseHandle is retail 82742480.
__forceinline cThread::~cThread()
{
    if (m_sName != 0)
    {
        // ORIGINAL BUG: the name was allocated with new[] but is freed with scalar delete (harmless here:
        // retail's cMemoryBlock ignores how a block was allocated).
        delete m_sName;
        m_sName = 0;
    }
    if (m_Handle != INVALID_HANDLE_VALUE)
    {
        cThreadManager::UnRegisterThread(m_Handle);
        CloseHandle(m_Handle);
    }
}

// retail 823790B0 (map head node via cAllocator 82711D00, then the inlined lock constructor); `this` is
// folded to the static at 835AC728.
cThreadManager::cThreadManager()
{
}

// retail 823791B0. Asks every running thread the game created to stop and waits for it (the lock is dropped
// while waiting so the thread can still use the registry), then deletes every cThread.
cThreadManager::~cThreadManager()
{
    m_ThreadAccessLock.LockWrite();
    bool bAllStopped;
    do
    {
        bAllStopped = true;
        for (ThreadMap::iterator it = RetTM().m_ThreadMap.begin(); it != RetTM().m_ThreadMap.end(); ++it)
        {
            cThread* pThread = it->second;
            if (!pThread->m_bSystemThread)
            {
                if (pThread->IsRunning())
                {
                    pThread->SetToBeShutDown();
                    m_ThreadAccessLock.ReleaseWrite();
                    pThread->WaitOn();
                    m_ThreadAccessLock.LockWrite();
                    bAllStopped = false;
                    break;
                }
            }
        }
    } while (!bAllStopped);

    for (ThreadMap::iterator it = RetTM().m_ThreadMap.begin(); it != RetTM().m_ThreadMap.end(); ++it)
    {
        delete it->second;
    }
    m_ThreadMap.clear(); // _Erase 82457488
    m_ThreadAccessLock.ReleaseWrite();
}

// retail 82379440. The name is copied (the map keeps the pointer); the thread starts suspended.
cThread* cThreadManager::CreateThread(const wchar_t* pName, LPTHREAD_START_ROUTINE pFunc, void* pParam,
                                      bool bStartSuspended)
{
    RetTM().m_ThreadAccessLock.LockWrite();
    size_t nLen = wcslen(pName) + 1;
    wchar_t* pNameCopy = new(eMem_System, __FILE__, 311) wchar_t[nLen];
    if (nLen != 0)
    {
        wcsncpy(pNameCopy, pName, nLen - 1); // retail 82AB9DE0
        pNameCopy[nLen - 1] = 0;
    }
    cThread* pThread = new(eMem_System, __FILE__, 315) cThread(pNameCopy, pFunc, pParam, bStartSuspended);
    RetTM().m_ThreadMap[pNameCopy] = pThread; // operator[] 82383298
    RetTM().m_ThreadAccessLock.ReleaseWrite();
    return pThread;
}

// retail 823795B8. Flags the thread to stop and wakes it through pEvent; with bDelete, waits for it to exit,
// removes it from the registry and deletes it.
void cThreadManager::ShutDownThread(cThread** ppThread, cThreadSyncEvent* pEvent, bool bDelete)
{
    if ((*ppThread)->IsRunning())
    {
        (*ppThread)->SetToBeShutDown();
        if (pEvent != 0)
            pEvent->Signal();
        if (bDelete)
            (*ppThread)->WaitOn();
    }
    if (bDelete)
    {
        RetTM().m_ThreadAccessLock.LockWrite();
        for (ThreadMap::iterator it = RetTM().m_ThreadMap.begin(); it != RetTM().m_ThreadMap.end(); ++it)
        {
            if (it->second == *ppThread)
            {
                RetTM().m_ThreadMap.erase(it); // 82551D30
                break;
            }
        }
        if (*ppThread != 0)
        {
            delete *ppThread;
            *ppThread = 0;
        }
        RetTM().m_ThreadAccessLock.ReleaseWrite();
    }
}

// retail 82379750
void cThreadManager::DeleteThread(cThread** ppThread)
{
    RetTM().m_ThreadAccessLock.LockWrite();
    for (ThreadMap::iterator it = RetTM().m_ThreadMap.begin(); it != RetTM().m_ThreadMap.end(); ++it)
    {
        if (it->second == *ppThread)
        {
            RetTM().m_ThreadMap.erase(it);
            break;
        }
    }
    // Unlike ShutDownThread, *ppThread is not cleared afterwards.
    delete *ppThread;
    RetTM().m_ThreadAccessLock.ReleaseWrite();
}

// retail 82379880. The only caller (FundamentalInit) passes L"MainLoop"; LTCG folded it in.
cThread* cThreadManager::AddSystemThread(const wchar_t* pName, void* hThread)
{
    RetTM().m_ThreadAccessLock.LockWrite();
    unsigned int nID = t_nThreadID;
    for (ThreadMap::iterator it = RetTM().m_ThreadMap.begin(); it != RetTM().m_ThreadMap.end(); ++it)
    {
        // Empty in Final: only the iteration survives (presumably a Release-only check on each entry).
    }
    size_t nLen = wcslen(pName) + 1;
    wchar_t* pNameCopy = new(eMem_System, __FILE__, 409) wchar_t[nLen];
    if (nLen != 0)
    {
        wcsncpy(pNameCopy, pName, nLen - 1);
        pNameCopy[nLen - 1] = 0;
    }
    cThread* pThread = new(eMem_System, __FILE__, 413) cThread(pNameCopy, hThread, nID);
    RetTM().m_ThreadMap[pNameCopy] = pThread;
    RetTM().m_ThreadAccessLock.ReleaseWrite();
    return pThread;
}

// retail 82379A30. Unlocked. The only caller passes L"Sockets" (folded in).
cThread* cThreadManager::RetThread(const wchar_t* pName)
{
    ThreadMap::iterator it = RetTM().m_ThreadMap.find(pName); // lower_bound 8253F808
    if (it != RetTM().m_ThreadMap.end())
        return it->second;
    return 0;
}

// retail 82379B00
cThread* cThreadManager::RetCurrentThread()
{
    unsigned int nID = t_nThreadID;
    LockAccessToThreads();
    for (ThreadMap::iterator it = RetTM().m_ThreadMap.begin(); it != RetTM().m_ThreadMap.end(); ++it)
    {
        if (it->second->m_nID == nID)
        {
            cThread* pThread = it->second;
            UnlockAccessToThreads();
            return pThread;
        }
    }
    UnlockAccessToThreads(); // inlined on this path
    return 0;
}

// retail 82379C08. Retail calls RetTM() twice and drops the first result.
void cThreadManager::LockAccessToThreads()
{
    RetTM();
    RetTM().m_ThreadAccessLock.LockRead();
}

// retail 82379C90. Same double RetTM() call.
void cThreadManager::UnlockAccessToThreads()
{
    RetTM();
    RetTM().m_ThreadAccessLock.ReleaseRead();
}

// Inlined into CreateThread. No capacity check in Final.
void cThreadManager::RegisterThread(void* hThread)
{
    RetIDList().push_back(hThread);
}

// retail 82379DF0. Retail calls RetIDList() once more than it needs before the loop.
void cThreadManager::UnRegisterThread(void* hThread)
{
    RetIDList();
    for (cThreadIdVec::iterator it = RetIDList().begin(); it != RetIDList().end(); ++it)
    {
        if (*it == hThread)
        {
            RetIDList().erase(it);
            return;
        }
    }
}

// retail 82379EA0 (GetExitCodeThread 82743100, SuspendThread 827430C0, GetLastError 82742D10). Only caller 82325970.
// The count is read once before the loop. Each failure calls GetLastError() and drops the result (the Release
// build reports it). Then it spins on 82743190 until the suspended thread's KTHREAD+0x154 list is empty.
// The unlock at the end is UnlockAccessToThreads() inlined (double RetTM() call kept).
void cThreadManager::SuspendAllThreads()
{
    LockAccessToThreads();
    unsigned int nCount = RetIDList().size();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        HANDLE hThread = RetIDList().begin()[i];
        if (hThread == (HANDLE)-2) // GetCurrentThread() pseudo-handle (the main thread's registration)
            continue;

        DWORD nExitCode;
        if (!GetExitCodeThread(hThread, &nExitCode))
        {
            GetLastError();
            continue;
        }
        if (nExitCode != STILL_ACTIVE)
            continue;

        if (SuspendThread(hThread) == (DWORD)-1)
        {
            GetLastError();
            continue;
        }

        BOOL bPending;
        if (!XapiQueryThreadListPending(hThread, &bPending))
        {
            GetLastError();
            continue;
        }
        while (bPending)
        {
            // ORIGINAL BUG: on failure bPending is left unchanged, so a failing query spins forever.
            if (!XapiQueryThreadListPending(hThread, &bPending))
                GetLastError();
        }
    }
    UnlockAccessToThreads();
}

// retail 82379D00
cThreadManager& cThreadManager::RetTM()
{
    static cThreadManager s_ThreadManager; // 835AC728
    return s_ThreadManager;
}

// retail 82379D78
cThreadManager::cThreadIdVec& cThreadManager::RetIDList()
{
    static cThreadIdVec s_IDList; // 835AC750
    return s_IDList;
}

} // namespace Fun_Runtime
