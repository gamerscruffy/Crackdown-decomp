#include <string>
#include <string.h>
#include <new>
#include "fundamental/Memory.h"
// XL_cStorage.cpp (partial)
#include "live/XL_cStorage.h"

namespace Live
{

template class cSingleton<cStorage>; // retail 82458D60

} // namespace Live

extern void* cAllocator_Allocate_824549C8(void* pThis, unsigned n);
extern char Glob_820ACB34[];

// retail 82451BC8 - PROVISIONAL name: std::list node creation for a cached storage file, deep-copying its downloaded buffer.
void* XL_cStorage_BuyFileNode_82451BC8(void* pList, void* pNext, void* pPrev, char* pSource)
{
    char* pNode = (char*)cAllocator_Allocate_824549C8(pList, 1);
    if (pNode)
        *(void**)pNode = pNext;
    if (pNode + 4)
        *(void**)(pNode + 4) = pPrev;
    char* pValue = pNode + 8;
    if (pValue)
    {
        char* pSourceBase = pSource ? pSource + 8 : 0;
        *(__int64*)(pValue + 8) = *(__int64*)pSourceBase;
        std::wstring* pName = new (pValue + 0x10) std::wstring();
        pName->assign(*(const std::wstring*)(pSourceBase + 8), 0, std::wstring::npos);
        *(void**)pValue = Glob_820ACB34;
        if (*(void**)(pSource + 0x30))
        {
            void* pData = new((eMemType)0x40, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStorage.cpp", 0x145) char[*(int*)(pSource + 0x34)];
            *(void**)(pValue + 0x30) = pData;
            *(int*)(pValue + 0x34) = *(int*)(pSource + 0x34);
            memcpy(pData, *(void**)(pSource + 0x30), *(int*)(pSource + 0x34));
        }
        else
            *(void**)(pValue + 0x30) = 0;
    }
    return pNode;
}

extern void* XL_SingletonInstance_82458CB8();
extern bool sub_82439670(char* pThis, std::wstring* pPath, void* pUser);
extern void ResetChild30(void* pThis);
extern char* Live_cSingleton_cLocalPlayer_Instance_823C65A0();
extern unsigned XStorageDownloadToMemory(unsigned nUser, const wchar_t* pPath, unsigned nBytes, void* pBuffer,
                                         unsigned nResults, void* pResults, void* pOverlapped);

// retail 824397C8 - PROVISIONAL name: build the server path and start the asynchronous download.
void XL_cStorage_StartDownload_824397C8(char* pThis)
{
    XL_SingletonInstance_82458CB8();
    std::wstring* pPath = (std::wstring*)(pThis + 0x5c);
    if (sub_82439670(pThis, pPath, *(char**)(*(char**)(pThis + 0x10) + 4) + 8))
    {
        if (!*(void**)(pThis + 0x24))
            *(void**)(pThis + 0x24) = new((eMemType)0x40, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStorage.cpp", 0x59) char[*(int*)(pThis + 0x28)];
        int* pOverlapped = (int*)(pThis + 0x40);
        for (int i = 0; i < 7; ++i)
            pOverlapped[i] = 0;
        char* pPlayer = Live_cSingleton_cLocalPlayer_Instance_823C65A0();
        unsigned nError = XStorageDownloadToMemory(*(unsigned*)(pPlayer + 0x10), pPath->c_str(), *(unsigned*)(pThis + 0x28),
                                                   *(void**)(pThis + 0x24), 0x14, pThis + 0x2c, pOverlapped);
        if (nError == 0 || nError == 0x7a || nError == 0x3e5)
        {
            *(int*)(pThis + 8) = 2;
            return;
        }
    }
    ResetChild30(pThis);
}

// retail 82439670 - PROVISIONAL name: build the Live storage server path for a user's file name.
// ORIGINAL BUG: an error other than ERROR_INSUFFICIENT_BUFFER leaks the path buffer.
bool sub_82439670(char* pThis, std::wstring* pPath, void* pUser)
{
    char* u = (char*)pUser;
    DWORD nSize = 0x100;
    wchar_t* pBuffer = 0;
    for (;;)
    {
        if (pBuffer != 0)
        {
            Fun_Runtime::cMemoryBlock block(pBuffer, Fun_Runtime::eMemCtorType_ArrayNew);
            block.Deallocate();
        }
        pBuffer = new((eMemType)0x40, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cStorage.cpp", 0x2F) wchar_t[nSize >> 1];
        DWORD nError = XStorageBuildServerPathByXuid(*(unsigned __int64*)u, (XSTORAGE_FACILITY)3, 0, 0,
            ((std::wstring*)(u + 8))->c_str(), pBuffer, &nSize);
        pBuffer[(nSize >> 1) - 1] = 0;
        if (nError == 0)
            break;
        if (nError != ERROR_INSUFFICIENT_BUFFER)
            return false;
        nSize *= 2;
    }
    pPath->assign(std::wstring(pBuffer), 0, std::wstring::npos);
    if (pBuffer != 0)
    {
        Fun_Runtime::cMemoryBlock block(pBuffer, Fun_Runtime::eMemCtorType_ArrayNew);
        block.Deallocate();
    }
    return true;
}
