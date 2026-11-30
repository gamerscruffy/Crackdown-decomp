// z:\rtw\depts\prog\libraries\shared\fundamental\cLog.h (cLog.cpp asserts in retail; its writer thread is
// L"cLogThread"). Double-buffered log file written by a background thread. Names are Burn's
// (Fun_Runtime::cLog, 0x268 there); retail's layout is not recovered yet, so no members are declared.
#ifndef CLOG_H
#define CLOG_H

#include "cThreadSyncEvent.h"

namespace Fun_Runtime
{

class cLog
{
public:
    // Creates a log writing to pFileName with an nBufferSize-character buffer. retail 8237C6E8
    static cLog& AddNewLog(const wchar_t* pFileName, unsigned int nBufferSize);

    // Burn's name. Asks the writer thread to flush and waits until it has. Inlined in retail
    // (cSpew::ShowSpewDialog 82377CD0).
    static void Commit()
    {
        RetCommitEvent().Signal();
        RetCommittedEvent().WaitOn();
    }

    void OutputString(const wchar_t* pString);   // retail 8237CAB0

private:
    // Function-local statics, both cThreadSyncEvent(false). Provisional names.
    static cThreadSyncEvent& RetCommitEvent();    // retail 8237C308 (object 835CBC2C, atexit 82B5B248)
    static cThreadSyncEvent& RetCommittedEvent(); // retail 8237C388 (object 835CBC20, atexit 82B5B298)
};

} // namespace Fun_Runtime

#endif // CLOG_H
