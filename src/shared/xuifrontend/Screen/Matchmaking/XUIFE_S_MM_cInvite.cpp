// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Matchmaking/XUIFE_S_MM_cInvite.cpp (raw-offset pass)
#include "fundamental/Memory.h"
#include "gamemanager/cGameManager.h"
#include <xtl.h>
#include <string.h>

extern void* XUIFE_G_cServerSearch_ConstructFromInvite_8269D848(void* pMem, void* pInvite);
extern void sub_82695300(void* pThis);

// retail 82660470: PROVISIONAL name; accepts an invite (unless it is for the current session or one is pending):
// copies the 0x54-byte invite data to +0x24, builds the 0x68-byte server search held by ref at +0x84, stamps the time
void XUIFE_S_MM_cInvite_Accept_82660470(char* pThis, char* pInvite)
{
    char* pSession = *(char**)((char*)g_pUnknown82DE27E4 + 0x4DC);
    if ((pSession == 0 || *(long long*)(pInvite + 8) != *(long long*)(pSession + 0x128)) && *(int*)(pThis + 0x78) == 0)
    {
        memcpy(pThis + 0x24, pInvite, 0x54);
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Matchmaking/XUIFE_S_MM_cInvite.cpp", 0x57) char[0x68];
        char* pSearch = 0;
        if (pMem != 0)
            pSearch = (char*)XUIFE_G_cServerSearch_ConstructFromInvite_8269D848(pMem, pThis + 0x24);
        sub_82695300(pThis + 0x80);
        *(char**)(pThis + 0x84) = pSearch;
        if (pSearch != 0)
            ++*(int*)(pSearch + 4);
        *(int*)(pThis + 0x78) = 1;
        *(char*)(pThis + 0x7C) = 0;
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        *(long long*)(pThis + 0x90) = now.QuadPart;
    }
}
