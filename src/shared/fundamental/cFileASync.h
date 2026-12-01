// z:\rtw\depts\prog\libraries\shared\fundamental\cFileASync.h (no build names this file; path assumed from
// Burn's class and cFile's)
// Overlapped-read file. Class, base and member names and the layout are Burn's (Fun_Runtime::cFileASync :
// private cFile, size 0x24). Retail keeps only the constructor and destructor out of line (8237B128..8237B24C,
// right after cFile.cpp); Open/Read/etc. are inlined into the callers (AudioCore.cpp, cAudioVocalManager.cpp,
// cResourceCatalogue.cpp) and are not written yet.
#ifndef CFILEASYNC_H
#define CFILEASYNC_H

#include "cFile.h"

namespace Fun_Runtime
{

// vtable retail 8209EE14 (one slot: the deleting destructor 8237B188).
class cFileASync : private cFile
{
public:
    cFileASync();               // retail 8237B128
    // retail 8237B1F0 (deleting: 8237B188, which calls it out of line).
    __declspec(noinline) virtual ~cFileASync();

private:
    HANDLE m_hEvent;                    // +0x0c auto-reset, initially non-signalled
    OVERLAPPED m_OverlappedData;        // +0x10 not touched by the constructor
};

} // namespace Fun_Runtime

#endif // CFILEASYNC_H
