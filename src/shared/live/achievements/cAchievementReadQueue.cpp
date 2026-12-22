#include <xtl.h>
#include "live/XL_cLive.h"
// cAchievementReadQueue.cpp (partial)
#include "live/achievements/cAchievementReadQueue.h"

namespace Live
{

template class cSingleton<cAchievementReadQueue>; // retail 82211A68

} // namespace Live

extern char* sub_823C65A0(); // Live::cSingleton<Live::cLocalPlayer>::Instance, user index at +0x10

// retail 82440518: PROVISIONAL name; starts the size query for the newest request.
// The request deque sits at +4 (map +4, map size +8, first +0xC, count +0x10), one XUID-led element per block.
void cAchievementReadQueue_BeginSizeRead_82440518(char* pThis)
{
    DWORD nUserIndex = *(DWORD*)(sub_823C65A0() + 0x10);
    char* pDeque = pThis + 4;
    unsigned int nBack = *(unsigned int*)(pDeque + 0x10) + *(unsigned int*)(pDeque + 0xC) - 1;
    unsigned int nMapSize = *(unsigned int*)(pDeque + 8);
    if (nMapSize <= nBack)
        nBack -= nMapSize;
    XUID xuid = *(XUID*)(*(XUID***)(pDeque + 4))[nBack];
    Live::Log(L"Begin reading achievement data size - player 0x%x", xuid);
    *(DWORD*)(pThis + 0x18) = 0;
    DWORD dwResult = XUserCreateAchievementEnumerator(0, nUserIndex, xuid, (DWORD)-1, 0, 0x400,
        (DWORD*)(pThis + 0x18), (HANDLE*)(pThis + 0x20));
    if (dwResult == ERROR_SUCCESS || dwResult == ERROR_IO_PENDING)
    {
        *(int*)(pThis + 0x54) = 2;
        return;
    }
    if (pThis[0x58])
    {
        unsigned int nSize = *(unsigned int*)(pDeque + 0x10);
        if (nSize != 0)
        {
            *(unsigned int*)(pDeque + 0x10) = nSize - 1;
            if (nSize == 1)
                *(unsigned int*)(pDeque + 0xC) = 0;
        }
    }
    *(int*)(pThis + 0x54) = 0;
}
