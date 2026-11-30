// cFileASync.cpp (file name assumed; see cFileASync.h). Retail 8237B128..8237B24C.
#include "cFileASync.h"

namespace Fun_Runtime
{

// retail 8237B128. The inlined cFile constructor leaves only m_Handle = INVALID_HANDLE_VALUE (the base vtable
// store is dead). CreateEvent is 82743C10.
cFileASync::cFileASync()
{
    m_hEvent = CreateEvent(0, FALSE, FALSE, 0);
}

// retail 8237B1F0 (callers: the deleting destructor 8237B188, 8227C208, atexit 82B55FD8). ~cFile (8237A1F0)
// is inlined after it: vtable reset to 82088280, then Close(). CloseHandle is 82742480.
cFileASync::~cFileASync()
{
    CloseHandle(m_hEvent);
}

} // namespace Fun_Runtime
