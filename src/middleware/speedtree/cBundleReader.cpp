// cBundleReader.cpp (SpeedTree middleware; raw-offset pass; file tail of the path is a guess)
#include "fundamental/Memory.h"
#include <io.h>
#include <fcntl.h>

// retail 8271F8A0: PROVISIONAL name; frees the previous data, takes ownership of pData and validates its 0x12345678 magic (clears it when wrong)
bool cBundleReader_SetData_8271F8A0(char* pThis, int* pData)
{
    if (*(char**)pThis != 0)
    {
        delete[] *(char**)pThis;
        *(char**)pThis = 0;
    }
    *(int**)pThis = pData;
    if (*pData != 0x12345678)
    {
        *(char**)pThis = 0;
        return false;
    }
    return true;
}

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
    cBundleReader_SetData_8271F8A0((char*)pThis, (int*)pBuf);
    return true;
}
