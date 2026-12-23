// PROVISIONAL file contents: profile-setting write polling (retail source XL_cPreference.cpp).
#include <xtl.h>
#include "live/XL_cPreference.h"
#include "live/XL_cPlayer.h"
#include "fundamental/Memory.h"
#include <string>

extern int sub_82744570();                                   // retail 82744570 (overlapped-complete query), declared only
extern void sub_82299000(const void* pFmt);                  // retail 82299000, declared only
extern void sub_82659760(int a, int b, int c);               // retail 82659760, declared only
extern void sub_8244B108(void* pList);                       // retail 8244B108 (UnlinkFirstNode), declared only
extern void sub_8244C120(void* pList, void* pPos, void* pTmp); // retail 8244C120 (std::list::_Insert), declared only
extern void sub_82458CB8();                                  // retail 82458CB8 (XL_SingletonInstance), declared only
extern char g_aProfileWriteStr_820AB2B0[];                   // retail 820AB2B0

// retail 82418F80 - PROVISIONAL name: queues a profile-setting read request for the setting id at +0x48 (the 0x30-byte request
// points back at the completion record embedded at +0x30), marks the preference pending, then caches the sign-in state and the
// gamertag (empty when nobody is signed in).
void Preference_QueueRead_82418F80(char* pThis)
{
    char* pRecord = pThis + 0x30;
    *(char**)(pRecord + 4) = pThis;
    *(int*)(pThis + 0x3C) = 0x82419098; // completion record vtable
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = 0;
    int nId = *(int*)(pThis + 0x48);
    Live::cPreferenceManager& manager = Live::cPreferenceManager::Instance();
    int* pRequest = (int*)new(eMem_XboxLive, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cPreference.cpp", 0x4D6) char[0x30];
    pRequest[0] = nId;
    pRequest[0x2C / 4] = (int)pRecord;
    pRequest[1] = 0;
    manager.m_ReadRequests.push_back((Live::cPreferenceReadRequest*)pRequest);
    *(char*)(pThis + 0x4C) = 1;
    Live::cLocalPlayer::eSignIn signIn = Live::cLocalPlayer::Instance().SignIn();
    *(int*)(pThis + 0x50) = signIn;
    Fun_Runtime::cString& name = *(Fun_Runtime::cString*)(pThis + 0x54);
    if (signIn == 0)
        name = Fun_Runtime::cString(L"");
    else
        name = Live::cLocalPlayer::Instance().Name();
}

// 8241BBB8 (PROVISIONAL name): poll a pending profile-setting write; returns 1 when finished
int Preference_PollProfileWrite_8241BBB8(char* pThis)
{
    char* pEntry = *(char**)(**(int**)(pThis + 0x18) + 8);
    if (*(char*)(pEntry + 0x48) == '\0')
    {
        if (*(int*)(pEntry + 0x2C) != 0x3E5)
        {
            if (sub_82744570() == 0)
            {
                *(char*)(pThis + 0x20) = 0;
                *(char*)(pEntry + 0x48) = 1;
                sub_82458CB8();
                return 1;
            }
            sub_82299000(g_aProfileWriteStr_820AB2B0);
            if (*(char*)(pThis + 0x20) == '\0')
            {
                *(char*)(pThis + 0x20) = 1;
                sub_82659760(0, 0x17D, 0x16B);
            }
            *(char*)(pEntry + 0x28) = 0;
            int tmp[4];
            sub_8244B108(pThis + 0x14);
            sub_8244C120(pThis + 0x14, *(void**)(pThis + 0x18), tmp);
            sub_82458CB8();
        }
        return 0;
    }
    return 1;
}
