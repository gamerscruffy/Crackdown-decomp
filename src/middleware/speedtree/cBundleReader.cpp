// cBundleReader.cpp (SpeedTree middleware; raw-offset pass; file tail of the path is a guess)
#include "fundamental/Memory.h"
#include <io.h>
#include <fcntl.h>

extern void sub_8271F8A0(void* pThis, void* pData);

// retail 8271F900: PROVISIONAL name; read the whole file pPath (binary) into a buffer and hand it to the parser
bool cBundleReader_LoadFile_8271F900(void* pThis, const char* pPath)
{
    int fd = _open(pPath, _O_BINARY, 0);
    if (fd < 0)
        return false;
    int nSize = _filelength(fd);
    char* pBuf = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\cBundleReader.cpp", 0x3B) char[nSize];
    int nRead = _read(fd, pBuf, nSize);
    _close(fd);
    if (nRead != nSize)
    {
        delete[] pBuf;
        return false;
    }
    sub_8271F8A0(pThis, pBuf);
    return true;
}
