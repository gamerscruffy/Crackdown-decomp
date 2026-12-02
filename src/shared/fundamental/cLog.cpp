// z:\rtw\depts\prog\libraries\shared\fundamental\cLog.cpp
// Retail 8237C260..8237CBFC (after cParser/cLexer's first block). The __LINE__ passed to operator new (230) is
// retail's.
#include "cLog.h"
#include "cString.h" // Fun_snwprintf
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>

// retail 823844B8: list<cLog*>::_Insert stays out of line (AddNewLog's push_back calls it), like
// cRandManager.cpp's list<cRandGen*> copy. Stock VS2005 <list> body (no iterator debugging), only noinline added.
template<> inline __declspec(noinline) void
std::list<Fun_Runtime::cLog*, Fun_Runtime::cAllocator<Fun_Runtime::cLog*, eMem_Debugger> >::_Insert(iterator _Where,
                                                                                    Fun_Runtime::cLog* const& _Val)
{
    _Nodeptr _Pnode = _Where._Mynode();
    _Nodeptr _Newnode = _Buynode(_Pnode, _Prevnode(_Pnode), _Val);
    _Incsize(1);
    _Prevnode(_Pnode) = _Newnode;
    _Nextnode(_Prevnode(_Newnode)) = _Newnode;
}

namespace Fun_Runtime
{

bool cLog::s_bCommitRequested = false;              // retail 82DE262E
cThread* cLog::s_pLogThread = 0;                    // retail 82DE2650
unsigned int cLog::s_nDefaultBufferSize = 0x4000;   // retail 82BA9C68

// retail 8237C260
cLog::cLogList& cLog::RetLogList()
{
    static cLogList s_LogList;
    return s_LogList;
}

// retail 8237C308
cThreadSyncEvent& cLog::RetCommitEvent()
{
    static cThreadSyncEvent s_CommitEvent(false);
    return s_CommitEvent;
}

// retail 8237C388
cThreadSyncEvent& cLog::RetCommittedEvent()
{
    static cThreadSyncEvent s_CommittedEvent(false);
    return s_CommittedEvent;
}

// retail 8237C408. Stops the writer thread (the commit event wakes it so it sees the shutdown flag), then
// deletes every log. The list clear is the shared out-of-line std::list<T*>::clear 8253EFC8.
void cLog::Term()
{
    cThreadManager::ShutDownThread(&s_pLogThread, 0, false);
    RetCommitEvent().Signal();
    cThreadManager::ShutDownThread(&s_pLogThread, 0, true);

    for (cLogList::iterator it = RetLogList().begin(); it != RetLogList().end(); ++it)
    {
        delete *it;
    }
    RetLogList().clear();
}

// Inlined into LogThread: appends pBuffer to the file (reopened every time).
void cLog::WriteBufferToFile(const wchar_t* pBuffer)
{
    FILE* pFile = _wfopen(m_filename, L"a"); // retail 82ABA028
    if (pFile)
    {
        fputws(pBuffer, pFile);             // retail 82ABAC30
        fclose(pFile);                      // retail 82AB7048
    }
}

// retail 8237C4F8. Each wake-up flips and writes every log's buffer, deletes logs marked for deletion once
// they are empty, and answers a pending Commit. Exits after the pass in which it was told to shut down.
DWORD WINAPI cLog::LogThread(void* pParam)
{
    bool bQuit;
    do
    {
        RetCommitEvent().WaitOn();
        cThread* pThread = cThreadManager::RetCurrentThread();
        bQuit = pThread && pThread->IsToBeShutDown();

        cLogList::iterator it = RetLogList().begin();
        while (it != RetLogList().end())
        {
            cLog* pLog = *it;
            cLogList::iterator current = it;
            ++it;

            pLog->FlipBuffers();
            pLog->WriteBufferToFile(pLog->m_pOutBuffer);

            if (pLog->m_bDeleteMe && *pLog->m_pInBuffer == 0)
            {
                RetLogList().erase(current);
                delete pLog;
            }
        }

        if (s_bCommitRequested)
        {
            s_bCommitRequested = false;
            RetCommittedEvent().Signal();
        }
    } while (!bQuit);
    return 0;
}

// retail 8237C6E8. The first call starts the writer thread with a 0x1000-character default buffer.
cLog& cLog::AddNewLog(const wchar_t* pFileName, unsigned int nBufferSize)
{
    if (s_pLogThread == 0)
        Init(0x1000);

    cLog* pLog = new (eMem_System, __FILE__, 230) cLog(pFileName, nBufferSize);
    RetLogList().push_back(pLog); // retail 823844B8 (list insert before end)
    return *pLog;
}

// retail 8237C798. Truncates the file and writes a banner, then allocates both buffers (16-byte aligned,
// eMem_Default) through the inlined allocator; the in buffer is allocated first.
cLog::cLog(const wchar_t* pFileName, unsigned int nBufferSize)
    : m_BufferFlipped(false)
{
    wcsncpy(m_filename, pFileName, 254); // retail 82AB9DE0
    m_filename[254] = 0;

    FILE* pFile = _wfopen(m_filename, L"w");
    if (pFile)
    {
        wchar_t buffer[1000];
        Fun_snwprintf(buffer, 999, L"Logging Initialised\n\n");
        fputws(buffer, pFile);
        fclose(pFile);
    }

    m_bDeleteMe = false;
    m_nBufferSize = nBufferSize ? nBufferSize : s_nDefaultBufferSize;
    m_pInBuffer = (wchar_t*)AllocateNormalForced(m_nBufferSize * sizeof(wchar_t), 16, eMem_Default);
    m_pOutBuffer = (wchar_t*)AllocateNormalForced(m_nBufferSize * sizeof(wchar_t), 16, eMem_Default);
    m_pInsertPoint = m_pInBuffer;
}

// retail 8237C948. Appends the closing banner and frees both buffers. Does not flush what is still in
// m_pInBuffer.
cLog::~cLog()
{
    FILE* pFile = _wfopen(m_filename, L"a");
    if (pFile)
    {
        wchar_t buffer[1000];
        Fun_snwprintf(buffer, 999, L"\nLog Successfully Closed\n");
        fwprintf(pFile, buffer); // retail 82ABADB0; the banner is passed as the format string
        fclose(pFile);
    }

    if (m_pInBuffer)
    {
        cMemoryBlock block(m_pInBuffer, eMemCtorType_None);
        block.Deallocate();
        m_pInBuffer = 0;
    }
    if (m_pOutBuffer)
    {
        cMemoryBlock block(m_pOutBuffer, eMemCtorType_None);
        block.Deallocate();
        m_pOutBuffer = 0;
    }
}

// retail 8237CA38
void cLog::Printf(const wchar_t* pFormat, ...)
{
    wchar_t buffer[1000];
    va_list args;
    va_start(args, pFormat);
    _vsnwprintf_s(buffer, 999, _TRUNCATE, pFormat, args); // retail 82ABBAF0
    va_end(args);
    buffer[998] = 0;
    OutputString(buffer);
}

// retail 8237CAB0. Appends pString to the in buffer, keeping room for 2 more characters; while it does not
// fit, asks the writer thread to flush (Commit) and retries. A string longer than the whole buffer never
// fits.
// ORIGINAL BUG: if nLen >= m_nBufferSize - 2 this loops forever (every Commit empties the buffer, which is
// still too small).
void cLog::OutputString(const wchar_t* pString)
{
    unsigned int nLen = wcslen(pString); // retail 82AB61B8
    bool bDone = false;
    m_WriteCriticalSection.Lock();
    do
    {
        m_FlipCriticalSection.Lock();
        if (m_nBufferSize - (m_pInsertPoint - m_pInBuffer) - 2 > nLen)
        {
            for (unsigned int i = 0; i < nLen; ++i)
                m_pInsertPoint[i] = pString[i];
            m_pInsertPoint += nLen;
            *m_pInsertPoint = 0;
            m_FlipCriticalSection.Release();
            bDone = true;
        }
        else
        {
            m_FlipCriticalSection.Release();
            Commit();
        }
    } while (!bDone);
    m_WriteCriticalSection.Release();
    RetCommitEvent().Signal();
}

} // namespace Fun_Runtime
