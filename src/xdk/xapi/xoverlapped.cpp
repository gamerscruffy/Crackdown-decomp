// XDK static library code. The XDK supplied with the project has no Xbox headers. PROVISIONAL parameter names.
typedef unsigned long DWORD;
typedef long NTSTATUS;
typedef void* HANDLE;

struct XOVERLAPPED
{
    DWORD InternalLow;
    DWORD InternalHigh;
    DWORD InternalContext;
    HANDLE hEvent;
};

extern "C"
{
DWORD WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds); // retail 82743390
DWORD GetLastError(); // retail 82742D10
}

// retail 82744CA8
extern "C" DWORD XGetOverlappedResult(XOVERLAPPED* pOverlapped, DWORD* pdwResult, int bWait)
{
    if (pOverlapped->InternalLow == 0x3E5)
    {
        DWORD dwWait;
        if (bWait && pOverlapped->hEvent != 0)
            dwWait = WaitForSingleObject(pOverlapped->hEvent, 0xFFFFFFFF);
        else
            dwWait = 0x102;
        if (dwWait == 0x102)
            return 0x3E4;
        if (dwWait != 0)
            return GetLastError();
    }
    if (pdwResult != 0)
        *pdwResult = pOverlapped->InternalHigh;
    return pOverlapped->InternalLow;
}
