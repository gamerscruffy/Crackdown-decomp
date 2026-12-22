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
extern void sub_8243EFA0(void* pQueue);   // starts the next write

// retail 8243EEB8: PROVISIONAL name; pThis is the sub-object at +0x40 of the queue, state at -8.
void cAchievementWriteQueue_EndWriting_8243EEB8(char* pThis)
{
    if (sub_82418938(sub_823C65A0()) == 0)
        return;
    char* pQueue = pThis - 0x40;
    unsigned int nState = *(unsigned int*)(pThis - 8);
    if (nState < 1)
        sub_8243EFA0(pQueue);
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
