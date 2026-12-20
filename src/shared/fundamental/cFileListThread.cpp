// "FileListThread" starter (owner file name is a guess; evidence: thread name string only)
#include "fundamental/cThread.h"
#include "fundamental/cSpew.h"
#include <xtl.h>

extern const wchar_t Glob_820C6F88[];
extern const wchar_t Glob_820C6FA0[];
extern unsigned char Glob_82DE3F9A;
extern char Glob_82C63190[];
extern char Glob_82C632DC[];
extern unsigned long FileListThreadProc_8253E918(void* pParam);

// retail 8253EE50: PROVISIONAL name; reset the file-list state and start the (hardware thread 5) worker if enabled
void FileListThread_Start_8253EE50()
{
    Fun_Runtime::_OutputDebugPrintf(Glob_820C6F88);
    unsigned char bEnabled = Glob_82DE3F9A;
    Glob_82C63190[0x8C] = 0;
    *(Fun_Runtime::cThread**)(Glob_82C632DC + 0x58) = 0;
    if (bEnabled != 0)
    {
        Fun_Runtime::cThread* pThread = Fun_Runtime::cThreadManager::CreateThread(L"FileListThread", (LPTHREAD_START_ROUTINE)FileListThreadProc_8253E918, 0, true);
        *(Fun_Runtime::cThread**)(Glob_82C632DC + 0x58) = pThread;
        XSetThreadProcessor(pThread->RetHandle(), 5);
        ResumeThread((*(Fun_Runtime::cThread**)(Glob_82C632DC + 0x58))->RetHandle());
    }
}
