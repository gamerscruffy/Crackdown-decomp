// PROVISIONAL file contents: profile-setting write polling (retail source XL_cPreference.cpp).
#include <xtl.h>
#include "live/XL_cPreference.h"
#include "live/XL_cPlayer.h"
#include "fundamental/Memory.h"
#include <string>

extern int sub_82744570();                                   // retail 82744570 (overlapped-complete query), declared only
extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller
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

extern void* XL_SingletonInstance_82459AD0(); // XL_SingletonInstances.cpp (retail 82459AD0)

// retail 82419108 - PROVISIONAL name: queues a type-2 profile-setting write request (setting id at +0x48; a virtual call
// through the +0xC virtual base fills two words) when somebody is signed in, marks the preference pending (2), then caches
// the sign-in state and the gamertag (default text when nobody is signed in).
int Preference_QueueWrite_82419108(char* pThis)
{
    int aRequest[10];
    aRequest[0] = 2;
    aRequest[4] = *(int*)(pThis + 0x48);
    char* pBase = pThis + (*(int**)(pThis + 0xC))[1] + 0xC;
    ((void (*)(void*, void*))(*(void***)pBase)[1])(pBase, &aRequest[6]);
    char* pQueue = (char*)XL_SingletonInstance_82459AD0();
    if (Live::cLocalPlayer::Instance().SignIn() != 0)
    {
        int* pRequest = (int*)new(eMem_XboxLive, "z:\\rtw\\depts\\prog\\libraries\\shared\\live\\XL_cPreference.cpp", 0x4F5) char[0x50];
        for (int i = 0; i < 10; ++i)
            pRequest[i] = aRequest[i];
        *(char*)(pRequest + 10) = 0;
        void* pNode = pRequest;
        sub_8244C120(pQueue + 0x14, *(void**)(pQueue + 0x18), &pNode);
    }
    *(int*)(pThis + 0x4C) = 2;
    Live::cLocalPlayer::eSignIn signIn = Live::cLocalPlayer::Instance().SignIn();
    *(int*)(pThis + 0x50) = signIn;
    Fun_Runtime::cString& name = *(Fun_Runtime::cString*)(pThis + 0x54);
    if (signIn == 0)
        name = Fun_Runtime::cString(L"");
    else
        name = Live::cLocalPlayer::Instance().Name();
    return 0; // retail leaves the last callee's r3 here (the thunk SL_8241A6C0 forwards it)
}

extern int sub_82AB9D98(const wchar_t* a, const wchar_t* b); // retail 82AB9D98 (wide string compare, 0 when equal), declared only

static inline std::wstring& Preference_RecentName(char* pThis, unsigned int i)
{
    return *(std::wstring*)(pThis + 0x120 + i * 0x20);
}

// retail 8241A558 - PROVISIONAL name: adds the name held in the wstring at pName+4 to the most-recently-used list of up to
// 10 wide strings (count at +0x118, entries from +0x120, stride 0x20): an equal earlier entry is removed first, the
// oldest entry drops out when the list is full, then the name is appended and the write queued (82419108).
void Preference_AddRecentName_8241A558(char* pThis, char* pName)
{
    std::wstring& name = *(std::wstring*)(pName + 4);
    unsigned int* pCount = (unsigned int*)(pThis + 0x118);
    for (unsigned int i = 1; i - 1 < *pCount; ++i)
    {
        if (sub_82AB9D98(Preference_RecentName(pThis, i - 1).c_str(), name.c_str()) == 0)
        {
            for (unsigned int j = i; j < *pCount; ++j)
                Preference_RecentName(pThis, j - 1).assign(Preference_RecentName(pThis, j), 0, (size_t)-1);
            *pCount = *pCount - 1;
        }
    }
    while (*pCount >= 10)
    {
        for (unsigned int j = 1; j < *pCount; ++j)
            Preference_RecentName(pThis, j - 1).assign(Preference_RecentName(pThis, j), 0, (size_t)-1);
        *pCount = *pCount - 1;
    }
    Preference_RecentName(pThis, *pCount).assign(name, 0, (size_t)-1);
    *pCount = *pCount + 1;
    Preference_QueueWrite_82419108(pThis);
}

// ---- adjustor thunk (PROVISIONAL name) ----
extern char* sub_82418A80(char* pThis, unsigned flags); // cPreferenceManager deleting destructor

// retail 8245D888: virtual base (offset at this[-1])
char* cPreferenceManager_DtorThunk_8245D888(char* pThis, unsigned flags)
{
    return sub_82418A80(pThis - *(int*)(pThis - 4) - 0x28, flags);
}
