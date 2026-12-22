#include <xtl.h>
#include "live/XL_cLive.h"
#include "fundamental/Memory.h"
// cAchievementWriteQueue.cpp (partial)
#include "live/achievements/cAchievementWriteQueue.h"

namespace Live
{

template class cSingleton<cAchievementWriteQueue>; // retail 82459568

} // namespace Live

extern char* sub_823C65A0();              // Live::cSingleton<Live::cLocalPlayer>::Instance
extern int sub_82418938(void* pThis);     // sign-in state
void cAchievementWriteQueue_BeginWriting_8243EFA0(char* pQueue);   // starts the next write (defined below)

// retail 8243EEB8: PROVISIONAL name; pThis is the sub-object at +0x40 of the queue, state at -8.
void cAchievementWriteQueue_EndWriting_8243EEB8(char* pThis)
{
    if (sub_82418938(sub_823C65A0()) == 0)
        return;
    char* pQueue = pThis - 0x40;
    unsigned int nState = *(unsigned int*)(pThis - 8);
    if (nState < 1)
        cAchievementWriteQueue_BeginWriting_8243EFA0(pQueue);
    else if (nState == 1)
    {
        DWORD dwResult = XGetOverlappedResult((XOVERLAPPED*)(pQueue + 0x1C), 0, FALSE);
        if (dwResult == ERROR_IO_INCOMPLETE || dwResult == ERROR_IO_PENDING)
            return;
        if (dwResult != ERROR_SUCCESS)
            *(int*)(pQueue + 0x38) = 0; // ORIGINAL BUG: the failure state is overwritten at once
        *(int*)(pQueue + 0x38) = 2;
    }
    else if (nState < 3)
    {
        void* pData = *(void**)(pQueue + 0x18);
        if (pData != 0)
        {
            Fun_Runtime::FunFree(pData, (Fun_Runtime::eMemCtorType)2, __FILE__, __LINE__);
            *(void**)(pQueue + 0x18) = 0;
        }
        *(void**)(pQueue + 0x18) = 0;
        Live::Log(L"End writing achievement data");
        *(int*)(pQueue + 0x38) = 0;
    }
}

extern void sub_82450988(void* pDeque);   // std::deque<...>::_Tidy

// retail 8243EFA0 (PROVISIONAL name): packs the queued achievements (deque at +4: map +8, map size +0xC, offset +0x10,
// count +0x14) newest first into a buffer of {user index, achievement id} pairs and starts XUserWriteAchievements.
// State (+0x38): 2 = written, 1 = pending, 0 = failed.
void cAchievementWriteQueue_BeginWriting_8243EFA0(char* pQueue)
{
    if (*(unsigned int*)(pQueue + 0x14) == 0)
        return;
    Live::Log(L"Begin writing achievement data");
    if (*(void**)(pQueue + 0x18) != 0)
    {
        Fun_Runtime::cMemoryBlock blk(*(void**)(pQueue + 0x18), (Fun_Runtime::eMemCtorType)2);
        blk.Deallocate();
        *(void**)(pQueue + 0x18) = 0;
    }
    unsigned int nCount = *(unsigned int*)(pQueue + 0x14);
    unsigned int nBytes = nCount > 0x1FFFFFFF ? 0xFFFFFFFF : nCount * 8;
    *(void**)(pQueue + 0x18) = new((eMemType)0x40, __FILE__, 0x51) char[nBytes];
    char* pDeque = pQueue + 4;
    unsigned int nPos = *(unsigned int*)(pQueue + 0x14) + *(unsigned int*)(pQueue + 0x10);
    int nOut = 0;
    while (nPos != *(unsigned int*)(pQueue + 0x10))
    {
        char* pUser = sub_823C65A0();
        --nPos;
        *(int*)(*(char**)(pQueue + 0x18) + nOut) = *(int*)(pUser + 0x10);
        unsigned int nBlock = nPos >> 2;
        if (*(unsigned int*)(pQueue + 0xC) <= nBlock)
            nBlock -= *(unsigned int*)(pQueue + 0xC);
        char* pDst = *(char**)(pQueue + 0x18) + nOut;
        nOut += 8;
        *(int*)(pDst + 4) = *(int*)(*(char**)(*(char**)(pQueue + 8) + nBlock * 4) + (nPos & 3) * 4);
    }
    for (int i = 0; i < 7; ++i)
        *(int*)(pQueue + 0x1C + i * 4) = 0;
    int nRet = XUserWriteAchievements(*(unsigned int*)(pQueue + 0x14), *(XUSER_ACHIEVEMENT**)(pQueue + 0x18), (XOVERLAPPED*)(pQueue + 0x1C));
    if (nRet == 0)
        *(int*)(pQueue + 0x38) = 2;
    else if (nRet == 0x3E5)
        *(int*)(pQueue + 0x38) = 1;
    else
        *(int*)(pQueue + 0x38) = 0;
    sub_82450988(pDeque);
}
