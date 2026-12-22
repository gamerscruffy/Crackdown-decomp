// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cLeaderboardList.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern void CallVirt0Range(int a, unsigned* b, unsigned* e); // retail 82452E40
extern void sub_82697740(void* pThis);
extern void sub_8267FBE0(void* pVec, void* pRef);
extern void* XL_SingletonInstance_82459180();
extern void* sub_82647C68(void* pMem, int a, void* pIter, void* pC, int d);
extern char Glob_820E6040[];

// retail 82646C60: PROVISIONAL name; clears the list for tab nIndex, then adds an entry for every matching leaderboard row
void XUIFE_S_ROH_cLeaderboardList_Rebuild_82646C60(char* pThis, int nIndex)
{
    char* pVec = pThis + nIndex * 0x10 + 0x94;
    unsigned* pBegin = *(unsigned**)(pVec + 4);
    unsigned* pEnd = *(unsigned**)(pVec + 8);
    if (pBegin != pEnd)
    {
        CallVirt0Range((int)pVec, pBegin, pEnd);
        *(unsigned**)(pVec + 8) = pBegin;
    }
    char* pIter = *(char**)((char*)XL_SingletonInstance_82459180() + 0x14);
    while (pIter != *(char**)((char*)XL_SingletonInstance_82459180() + 0x18))
    {
        char* pRow = *(char**)(pIter + 4);
        if (pRow != 0 && nIndex == *(int*)(pRow + 0x14) && *(char*)(pRow + 0x80) == 0)
        {
            char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/RollOfHonour/XUIFE_S_ROH_cLeaderboardList.cpp", 0x75) char[0x34];
            char* pObj = 0;
            if (pMem != 0)
                pObj = (char*)sub_82647C68(pMem, *(int*)(pThis + (nIndex + 0x43) * 4), pIter, pThis + 0x2AC, 1);
            struct { void* vtbl; char* ptr; } ref;
            ref.ptr = pObj;
            ref.vtbl = Glob_820E6040;
            if (pObj != 0)
            {
                char* pCounter = pObj + *(int*)(*(int*)(pObj + 4) + 4);
                ++*(int*)(pCounter + 8);
            }
            sub_8267FBE0(pVec, &ref);
            ref.vtbl = Glob_820E6040;
            sub_82697740(&ref);
        }
        pIter += 8;
    }
}
