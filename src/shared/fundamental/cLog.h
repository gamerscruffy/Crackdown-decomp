// z:\rtw\depts\prog\libraries\shared\fundamental\cLog.h (cLog.cpp asserts in retail; its writer thread is
// L"cLogThread"). Double-buffered log file written by a background thread. Class, method and member names are
// Burn's (Fun_Runtime::cLog, 0x268 there: its cMutex is 0x24). Retail size 0x25c (operator new in AddNewLog).
#ifndef CLOG_H
#define CLOG_H

#include "cMultiThreadingLock.h"
#include "cThreadSyncEvent.h"
#include "cThread.h"
#include "Memory.h"
#include <list>

namespace Fun_Runtime
{

class cLog
{
public:
    // Burn's name and signature. Sets the default buffer size and starts the (suspended) writer thread.
    // Inlined into AddNewLog, its only retail caller.
    static void Init(unsigned int nDefaultBufferSize)
    {
        s_nDefaultBufferSize = nDefaultBufferSize;
        s_pLogThread = cThreadManager::CreateThread(L"cLogThread", LogThread, 0, true);
        ResumeThread(s_pLogThread->RetHandle()); // retail 82743350
    }
    static void Term();                                                     // retail 8237C408

    // Asks the writer thread to flush every log and waits until it has. Inlined (cSpew::ShowSpewDialog
    // 82377CD0, OutputString 8237CAB0, 82562E28).
    static void Commit()
    {
        s_bCommitRequested = true;
        RetCommitEvent().Signal();
        RetCommittedEvent().WaitOn();
    }

    // Creates a log writing to pFileName with an nBufferSize-character buffer (0 = default). retail 8237C6E8
    static cLog& AddNewLog(const wchar_t* pFileName, unsigned int nBufferSize);

    // Burn's static. Inlined in retail (cClass::OutputClassList 8237D8E8): only flags the log; the log
    // thread is expected to delete it.
    static void RemoveLog(cLog& log) { log.m_bDeleteMe = true; }

    void Printf(const wchar_t* pFormat, ...);   // retail 8237CA38
    void OutputString(const wchar_t* pString);  // retail 8237CAB0

private:
    typedef std::list<cLog*, cAllocator<cLog*, eMem_Debugger> > cLogList; // Burn: cList<cLog*, ..., &cLogList_FL>

    cLog(const wchar_t* pFileName, unsigned int nBufferSize); // retail 8237C798
    ~cLog();                                                  // retail 8237C948 (not virtual)

    // Inlined into LogThread.
    void FlipBuffers()
    {
        m_FlipCriticalSection.Lock();
        wchar_t* pOut = m_pOutBuffer;
        m_pOutBuffer = m_pInBuffer;
        m_pInBuffer = pOut;
        m_pInsertPoint = m_pInBuffer;
        *m_pInsertPoint = 0;
        m_FlipCriticalSection.Release();
    }
    void WriteBufferToFile(const wchar_t* pBuffer); // inlined into LogThread

    static DWORD WINAPI LogThread(void* pParam);           // retail 8237C4F8 (provisional name)

    // Function-local statics, both cThreadSyncEvent(false). Provisional names.
    static __declspec(noinline) cThreadSyncEvent& RetCommitEvent();  // retail 8237C308 (object 835CBC2C, atexit 82B5B248)
    static __declspec(noinline) cThreadSyncEvent& RetCommittedEvent(); // retail 8237C388 (object 835CBC20, atexit 82B5B298)
    static __declspec(noinline) cLogList& RetLogList();                // retail 8237C260 (object 835AC710, atexit 82B5B238)

    static bool s_bCommitRequested;               // retail 82DE262E (provisional name)
    static cThread* s_pLogThread;                 // retail 82DE2650 (provisional name)
    static unsigned int s_nDefaultBufferSize;     // retail 82BA9C68 = 0x4000 (provisional name)

    wchar_t m_filename[255];                      // +0x000
    wchar_t* m_pOutBuffer;                        // +0x200 being written to the file
    wchar_t* m_pInBuffer;                         // +0x204 being filled by OutputString
    unsigned int m_nBufferSize;                   // +0x208 characters
    wchar_t* m_pInsertPoint;                      // +0x20c
    cMutex m_WriteCriticalSection;                // +0x210
    cMutex m_FlipCriticalSection;                 // +0x230
    cThreadSyncEvent m_BufferFlipped;             // +0x250 constructed, never used in retail
    bool m_bDeleteMe;                             // +0x258 set by RemoveLog (cClass::OutputClassList)
};

} // namespace Fun_Runtime

#endif // CLOG_H
