// XL_cSessionState.cpp (raw-offset pass; the session state class layout is not modelled).
// +0x10 pending operation, +0x14 error, +0x15/+0x16 start wanted/done, +0x17/+0x18 arbitration wanted/done,
// +0x34 session handle, +0x38 session nonce, +0x40/+0x44 arbitration results, +0x48 idle, +0x4C XOVERLAPPED.
#include <xtl.h>
#include <string.h>
#include "../fundamental/Memory.h"

bool g_bUnknown82DE293C = false; // retail 82DE293C PROVISIONAL name: suspends session polling

// retail 8241FA00: PROVISIONAL name; true when no start/arbitration request is outstanding
bool XL_cSessionState_IsSettled_8241FA00(char* pThis)
{
    if (g_bUnknown82DE293C)
        return true;
    if (!*(unsigned char*)(pThis + 0x48))
        return false;
    return *(unsigned char*)(pThis + 0x15) == *(unsigned char*)(pThis + 0x16) &&
           *(unsigned char*)(pThis + 0x17) == *(unsigned char*)(pThis + 0x18);
}

// retail 8241FA58: PROVISIONAL name; stores the 64-bit nonce from pSource+8 and requests arbitration
void XL_cSessionState_RequestArbitration_8241FA58(char* pThis, char* pSource)
{
    *(unsigned __int64*)(pThis + 0x38) = *(unsigned __int64*)(pSource + 8);
    *(unsigned char*)(pThis + 0x17) = 1;
}

// retail 8241FA70: PROVISIONAL name; requests session start (done at once while polling is suspended)
void XL_cSessionState_RequestStart_8241FA70(char* pThis)
{
    *(unsigned char*)(pThis + 0x15) = 1;
    if (g_bUnknown82DE293C)
        *(unsigned char*)(pThis + 0x16) = 1;
}

// retail 8241FA90: PROVISIONAL name; clears the start and arbitration requests
void XL_cSessionState_ClearRequests_8241FA90(char* pThis)
{
    *(unsigned char*)(pThis + 0x17) = 0;
    *(unsigned char*)(pThis + 0x15) = 0;
}

// retail 8241FD20: PROVISIONAL name; registers for arbitration, growing the results buffer as asked
void XL_cSessionState_RegisterArbitration_8241FD20(char* pThis)
{
    DWORD* pSize = (DWORD*)(pThis + 0x44);
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pThis + 0x4c);
    *pSize = 0x10;
    for (;;)
    {
        void* pOld = *(void**)(pThis + 0x40);
        if (pOld)
        {
            Fun_Runtime::cMemoryBlock block(pOld, (Fun_Runtime::eMemCtorType)0);
            block.Deallocate();
        }
        *(char**)(pThis + 0x40) = new((eMemType)0x40, __FILE__, 0x53) char[*pSize];
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        DWORD nAskedSize = *pSize;
        DWORD dwResult = XSessionArbitrationRegister(*(HANDLE*)(pThis + 0x34), 0, *(ULONGLONG*)(pThis + 0x38),
            pSize, *(XSESSION_REGISTRATION_RESULTS**)(pThis + 0x40), pOverlapped);
        if (dwResult == ERROR_SUCCESS)
        {
            *(int*)(pThis + 0x10) = 0;
            pThis[0x18] = 1;
            pThis[0x48] = 1;
            return;
        }
        if (dwResult == ERROR_INSUFFICIENT_BUFFER)
        {
            if (*pSize <= nAskedSize)
                *pSize <<= 1;
            continue;
        }
        if (dwResult == ERROR_IO_PENDING)
        {
            pThis[0x48] = 0;
            *(int*)(pThis + 0x10) = 1;
        }
        else
        {
            pThis[0x14] = 1;
            *(int*)(pThis + 0x10) = 0;
            pThis[0x48] = 1;
        }
        return;
    }
}

// retail 8241FBC0: PROVISIONAL name; issues whichever of arbitration, start or end is still outstanding
void XL_cSessionState_Advance_8241FBC0(char* pThis)
{
    if (pThis[0x15] == pThis[0x16] && pThis[0x17] == pThis[0x18])
        return;
    if (pThis[0x17] && !pThis[0x18])
    {
        XL_cSessionState_RegisterArbitration_8241FD20(pThis);
        return;
    }
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pThis + 0x4c);
    if (pThis[0x15] && !pThis[0x16])
    {
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        DWORD dwResult = XSessionStart(*(HANDLE*)(pThis + 0x34), 0, pOverlapped);
        if (dwResult == ERROR_SUCCESS)
        {
            pThis[0x16] = 1;
        }
        else if (dwResult == ERROR_IO_PENDING)
        {
            pThis[0x48] = 0;
            *(int*)(pThis + 0x10) = 2;
            return;
        }
        else
        {
            pThis[0x14] = 1;
        }
    }
    else if (!pThis[0x15] && pThis[0x16])
    {
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        DWORD dwResult = XSessionEnd(*(HANDLE*)(pThis + 0x34), pOverlapped);
        if (dwResult == ERROR_SUCCESS)
        {
            pThis[0x18] = 0;
            pThis[0x16] = 0;
        }
        else if (dwResult == ERROR_IO_PENDING)
        {
            pThis[0x48] = 0;
            *(int*)(pThis + 0x10) = 3;
            return;
        }
        else
        {
            pThis[0x14] = 1;
        }
    }
    else
    {
        return;
    }
    *(int*)(pThis + 0x10) = 0;
    pThis[0x48] = 1;
}

// retail 8241FAA8: PROVISIONAL name; poll entered through the base at +0x6C
void XL_cSessionState_Poll_8241FAA8(char* pBase)
{
    if (g_bUnknown82DE293C)
        return;
    if (pBase[-0x24])
    {
        XL_cSessionState_Advance_8241FBC0(pBase - 0x6c);
        return;
    }
    char* pThis = pBase - 0x6c;
    DWORD dwResult = XGetOverlappedResult((XOVERLAPPED*)(pThis + 0x4c), NULL, FALSE);
    if (dwResult == ERROR_IO_INCOMPLETE)
        return;
    if (dwResult != ERROR_SUCCESS)
    {
        pThis[0x48] = 1;
        pThis[0x14] = 1;
        *(int*)(pThis + 0x10) = 0;
        return;
    }
    switch (*(int*)(pThis + 0x10))
    {
    case 1:
        pThis[0x18] = 1;
        break;
    case 2:
        pThis[0x16] = 1;
        break;
    case 3:
        pThis[0x18] = 0;
        pThis[0x16] = 0;
        break;
    }
    pThis[0x48] = 1;
    *(int*)(pThis + 0x10) = 0;
}

// retail 8241FE88: PROVISIONAL name; marks arbitration as requested and done
void XL_cSessionState_MarkArbitrationDone_8241FE88(char* pThis)
{
    *(unsigned char*)(pThis + 0x18) = 1;
    *(unsigned char*)(pThis + 0x17) = 1;
}
