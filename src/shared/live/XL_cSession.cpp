// XL_cSession.cpp (raw-offset pass; the session class layout is not modelled)
#include "XL_cLive.h"

extern void* XL_SingletonInstance_82459BD8();
extern void* XL_SingletonInstance_82459848();
extern void* XL_SingletonInstance_82458CB8();
extern void sub_8241DC90(void* pThis);

// retail 8241C1F8: PROVISIONAL name; flips the update-in-progress flag and, when it becomes set, restarts the update
void XL_cSession_BeginUpdatingContents_8241C1F8(char* pThis)
{
    char* pFlags = (char*)XL_SingletonInstance_82459BD8();
    pFlags[4] = (pFlags[4] == 0);
    if (pFlags[4])
    {
        Live::Log(L"Begin updating contents/properties for session");
        pThis[0x91] = 0;
        int* pList = (int*)((char*)XL_SingletonInstance_82459848() + 4);
        int nCount = 0;
        if (pList[3] != 0)
            nCount = (pList[4] - pList[3]) >> 3;
        pList[1] = nCount;
        sub_8241DC90(pThis);
    }
}

// retail 8241C2A8: PROVISIONAL name
void XL_cSession_EndUpdatingContents_8241C2A8(char* pThis)
{
    char* pState = (char*)XL_SingletonInstance_82459848();
    bool bDone;
    if (*(int*)(pState + 8) != 0)
        bDone = false;
    else
        bDone = *(int*)(pState + 0x20) == 0;
    if (bDone)
    {
        Live::Log(L"End updating contents/properties for session");
        XL_SingletonInstance_82458CB8();
        sub_8241DC90(pThis);
    }
}
