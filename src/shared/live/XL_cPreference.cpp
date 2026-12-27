// PROVISIONAL file contents: profile-setting write polling (retail source XL_cPreference.cpp).
#include <xtl.h>
#include "live/XL_cPreference.h"
#include "live/XL_cPlayer.h"
#include "fundamental/Memory.h"
#include <string>
#include <string.h>
#include "savegame/cSaveStream.h"
#include "fundamental/cLocalisedString.h"
#include "savegame/cLoadStream.h"
#include "savegame/xenon/SG_X_cDeviceIO.h"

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

// retail 8241BA68 - PROVISIONAL name: polls the profile-setting read at the head of the request list (pThis+0xC -> +0 -> +8);
// returns 1 when finished (the result records at +4 are handed to the listener at +0x2C, one per 0x28 bytes, and the buffer is
// freed), 0 while still pending (a failed overlapped query re-queues the entry).
int Preference_PollProfileRead_8241BA68(char* pThis)
{
    char* pEntry = *(char**)(**(int**)(pThis + 0xC) + 8);
    if (*(char*)(pEntry + 0xC) == '\0')
    {
        if (*(int*)(pEntry + 0x10) == 0x3E5)
            return 0;
        if (sub_82744570() == 0)
            *(char*)(pEntry + 0xC) = 1;
        else
        {
            if (*(int*)(pEntry + 4) != 0)
            {
                Fun_Runtime::cMemoryBlock block((void*)*(int*)(pEntry + 4), (Fun_Runtime::eMemCtorType)0);
                block.Deallocate();
            }
            *(int*)(pEntry + 4) = 0;
            int tmp[4];
            sub_8244B108(pThis + 8);
            sub_8244C120(pThis + 8, *(void**)(pThis + 0xC), tmp);
            sub_82458CB8();
            return 0;
        }
    }
    if (*(int*)(pEntry + 0x2C) != 0)
    {
        char* pResults = *(char**)(pEntry + 4);
        for (unsigned int i = 0; i < *(unsigned int*)pResults; ++i)
        {
            void* pListener = *(void**)(pEntry + 0x2C);
            (*(void (***)(void*, char*))pListener)[1](pListener, *(char**)(pResults + 4) + i * 0x28);
            pResults = *(char**)(pEntry + 4);
        }
    }
    if (*(int*)(pEntry + 4) != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)*(int*)(pEntry + 4), (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
    }
    *(int*)(pEntry + 4) = 0;
    sub_82458CB8();
    return 1;
}

extern unsigned char g_b82DE2926; // retail 82DE2926; non-zero = skip the sign-in check (treated as loaded)

// retail 8241BCA0 - PROVISIONAL name: true when every profile preference record has finished loading (the fixed
// per-record flag bytes at the offsets below), or when nobody is signed in / the skip global is set.
bool Preference_AllLoaded_8241BCA0(char* pThis)
{
    if (g_b82DE2926 != 0)
        return true;
    if (Live::cLocalPlayer::Instance().SignIn() == 0)
        return true;
    if (pThis[0x7C] == 0) return false;
    if (pThis[0x118] == 0) return false;
    if (pThis[0x1B4] == 0) return false;
    if (pThis[0x250] == 0) return false;
    if (pThis[0x2EC] == 0) return false;
    if (pThis[0x388] == 0) return false;
    if (pThis[0x424] == 0) return false;
    if (pThis[0x4C0] == 0) return false;
    if (pThis[0x55C] == 0) return false;
    if (pThis[0x5F8] == 0) return false;
    if (pThis[0x694] == 0) return false;
    if (pThis[0xD0C] == 0) return false;
    return pThis[0x1198] == 0 ? false : true;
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

extern void sub_8213BFF8(void* pStr, int bFree, int nZero); // std::basic_string<wchar_t>::_Tidy

extern int Linear_82418260(int p0);
extern void Linear_82418200(void* p0);
extern void RefPtr_Release_8245B9B8(void* pRef);
extern const char g_RefPtrVTable_820ACE24[]; // vtable stored into each released ref slot (retail 820ACE24)

// retail 82418068 - PROVISIONAL name: destructor body of the preference record; releases the ref slots
// (0xE4 array of 5 walked backwards, then 0xB4..0x3C stepping 8) and runs the base teardown.
void cPreference_DtorBody_82418068(char* pThis)
{
    Linear_82418260((int)(pThis + 0xE4));
    char* pSlot = pThis + 0xE4;
    for (int i = 4; i >= 0; --i)
    {
        pSlot -= 8;
        *(const void**)pSlot = g_RefPtrVTable_820ACE24;
        RefPtr_Release_8245B9B8(pSlot);
    }
    for (int off = 0xB4; off >= 0x3C; off -= 8)
    {
        char* p = pThis + off;
        *(const void**)p = g_RefPtrVTable_820ACE24;
        RefPtr_Release_8245B9B8(p);
    }
    Linear_82418200(pThis);
}

// retail 82418B00 - PROVISIONAL name: cPreference base-class init (called from the derived constructor 82419250). Sets the
// vtables (primary, +0x18, +0x30 sub-objects and the two virtual-base slots reached through the vbtable at +0xC),
// initialises the (empty) gamertag string at +0x54 and clears the pending flag at +0x70.
void cPreference_BaseInit_82418B00(char* pThis)
{
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACE78;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[2] + 0xC) = 0x820E6234;
    *(int*)(pThis + 0x18) = 0x820ACE88;
    *(int*)(pThis + 0x30) = 0x820ACE88;
    sub_8213BFF8(pThis + 0x54, 0, 0);
    *(char*)(pThis + 0x70) = 0;
}

// retail 82418C10 - PROVISIONAL name: cPreference destructor body entered through the secondary base at +0x78 (pThis is the
// sub-object; the full object starts at pThis-0x78). Resets the vtables, disconnects the sign-in slot at object+0x18, clears
// the owner pointer in every queued request that points at this preference, and tidies the string at object+0x54.
void cPreference_DtorBodyThunk_82418C10(char* pThis)
{
    *(int*)(pThis - 0x78) = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis - 0x6C))[1] - 0x6C) = 0x820ACE78;
    *(int*)(pThis + (*(int**)(pThis - 0x6C))[2] - 0x6C) = 0x820E6234;
    char* pSlot = pThis - 0x60;
    Live::cLocalPlayer::Instance().m_SignInChanged.Disconnect((Live::cSlot*)pSlot);
    int nOwner = *(int*)(pThis - 0x30);
    char* pQueue = (char*)XL_SingletonInstance_82459AD0();
    int* pSentinel = *(int**)(pQueue + 0xC);
    int* pNode = (int*)*pSentinel;
    if (pSentinel != pNode)
    {
        do
        {
            char* pData = (char*)pNode[2];
            if (*(char**)(pData + 0x2C) == pThis - 0x48 && *(int*)pData == nOwner)
                *(int*)(pData + 0x2C) = 0;
            pNode = (int*)*pNode;
        } while (*(int**)(pQueue + 0xC) != pNode);
    }
    sub_8213BFF8(pThis - 0x24, 1, 0);
    *(int*)(pThis - 0x48) = 0x820E6A88;
    *(int*)pSlot = 0x820E6A88;
}

extern void sub_8245A110(void* pSignal, void* ppSlot); // retail 8245A110 (signal connect), declared only
extern wchar_t g_awEmptyName_82065E90[]; // retail 82065E90 (L"")

// retail 82418D18 - PROVISIONAL name: cPreference init for setting id nId: clears the pending state, caches the sign-in
// state and gamertag, connects the sign-in slot at +0x18 (handler 82418E18) to the local player's signal at +0x20, then
// queues the first profile-setting read.
void Preference_Init_82418D18(char* pThis, int nId)
{
    *(int*)(pThis + 0x48) = nId;
    *(int*)(pThis + 0x4C) = 0;
    Live::cLocalPlayer::eSignIn signIn = Live::cLocalPlayer::Instance().SignIn();
    *(int*)(pThis + 0x50) = signIn;
    Fun_Runtime::cString& name = *(Fun_Runtime::cString*)(pThis + 0x54);
    if (signIn == 0)
        name = Fun_Runtime::cString(g_awEmptyName_82065E90);
    else
        name = Live::cLocalPlayer::Instance().Name();
    char* pSlot = pThis + 0x18;
    *(char**)(pSlot + 4) = pThis;
    *(int*)(pSlot + 0xC + 4) = 0;
    *(int*)(pSlot + 0xC) = 0x82418E18;
    *(int*)(pSlot + 0xC + 8) = 0;
    sub_8245A110((char*)&Live::cLocalPlayer::Instance() + 0x20, &pSlot);
    Preference_QueueRead_82418F80(pThis);
}

// retail 82418E18 - PROVISIONAL name: sign-in changed handler (pThis = the preference). Unless the local player record at
// +0x79/+0x48 says otherwise it re-reads the sign-in state and gamertag; when the gamertag differs the pending state is
// cleared, otherwise a changed sign-in state re-queues the pending read (1) or write (2).
void Preference_OnSignInChanged_82418E18(char* pThis)
{
    char* pPlayer = (char*)&Live::cLocalPlayer::Instance();
    bool bSkip;
    if (*(char*)(pPlayer + 0x79) == 0)
        bSkip = true;
    else
        bSkip = *(long long*)(pPlayer + 0x48) != 0;
    if (bSkip)
        return;
    Live::cLocalPlayer::eSignIn signIn = Live::cLocalPlayer::Instance().SignIn();
    Fun_Runtime::cString cur;
    if (signIn == 0)
        cur = Fun_Runtime::cString(g_awEmptyName_82065E90);
    else
        cur = Live::cLocalPlayer::Instance().Name();
    std::wstring& curW = *(std::wstring*)&cur;
    std::wstring& oldW = *(std::wstring*)(pThis + 0x54);
    if (wcscmp(oldW.c_str(), curW.c_str()) != 0)
    {
        *(char*)(pThis + 0x70) = 0;
        *(int*)(pThis + 0x4C) = 0;
    }
    else if (*(int*)(pThis + 0x50) != (int)signIn)
    {
        int state = *(int*)(pThis + 0x4C);
        if (state == 2)
        {
            Preference_QueueWrite_82419108(pThis);
        }
        else if (state == 1)
        {
            Preference_QueueRead_82418F80(pThis);
        }
    }
}

// retail 82419250 - PROVISIONAL name: derived preference constructor (setting id 0x10040005; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_82419250(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    Preference_Init_82418D18(pThis, 0x10040005);
    return pThis;
}

// retail 824193F8 - PROVISIONAL name: derived preference constructor (setting id 0x10040015, flag +0x7C = 1; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_824193F8(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 1;
    Preference_Init_82418D18(pThis, 0x10040015);
    return pThis;
}

// retail 82419540 - PROVISIONAL name: derived preference constructor (setting id 0x10040002, flag +0x7C = 0; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_82419540(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACE90;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 0;
    Preference_Init_82418D18(pThis, 0x10040002);
    return pThis;
}

// retail 82419868 - PROVISIONAL name: derived preference constructor (setting id 0x10040018, flag +0x7C = 0; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_82419868(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 0;
    Preference_Init_82418D18(pThis, 0x10040018);
    return pThis;
}

// retail 824199A8 - PROVISIONAL name: derived preference constructor (setting id 0x10040022, flag +0x7C = 1; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_824199A8(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 1;
    Preference_Init_82418D18(pThis, 0x10040022);
    return pThis;
}

// retail 82419AF0 - PROVISIONAL name: derived preference constructor (setting id 0x1004000C, flag +0x7C = 0; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_82419AF0(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 0;
    Preference_Init_82418D18(pThis, 0x1004000C);
    return pThis;
}

// retail 82419C30 - PROVISIONAL name: derived preference constructor (setting id 0x1004000D, flag +0x7C = 0; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_82419C30(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 0;
    Preference_Init_82418D18(pThis, 0x1004000D);
    return pThis;
}

// retail 82419D70 - PROVISIONAL name: derived preference constructor (setting id 0x1004000E, flag +0x7C = 0; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_82419D70(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 0;
    Preference_Init_82418D18(pThis, 0x1004000E);
    return pThis;
}

// retail 82419EB0 - PROVISIONAL name: derived preference constructor (setting id 0x10040024, flag +0x7C = 0; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_82419EB0(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACEC0;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 0;
    Preference_Init_82418D18(pThis, 0x10040024);
    return pThis;
}

// retail 82419720 - PROVISIONAL name: derived preference constructor (setting id 0x10040003, flag +0x7C = 3; 0x98-byte object with a
// virtual base at +0x78/+0x90). Wires all vtables, runs the base init (82418B00) and then Preference_Init_82418D18.
char* Preference_Ctor_82419720(char* pThis)
{
    char* p78 = pThis + 0x78;
    char* p90 = pThis + 0x90;
    *(int*)(pThis + 0xC) = 0x820ACEB4;
    *(int*)(pThis + 0x94) = 0x820ACECC;
    *(int*)p78 = 0x820ACE98;
    *(int*)(pThis + 0x84) = 0x820ACA80;
    *(int*)(pThis + 0x88) = 0;
    *(int*)p90 = 0x820E6234;
    *(int*)(p90 + (*(int**)(p90 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    *(int*)(p78 + (*(int**)p78)[1]) = 0x820ACAA0;
    int nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8) = 0x820ACAB0;
    nOff8 = (*(int**)p78)[2];
    *(int*)(p78 + nOff8 - 4) = nOff8 - 0x14;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEA4;
    int nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 0xC) = 0x820ACEC8;
    nOffV = (*(int**)(pThis + 0xC))[2];
    *(int*)(pThis + nOffV + 8) = nOffV - 0x84;
    *(int*)(pThis + 0x7C) = 3;
    Preference_Init_82418D18(pThis, 0x10040003);
    return pThis;
}

extern int g_82DE3EA8; // retail 82DE3EA8 (pointer to the active player/target record here)
#define g_pPreferenceTarget_82DE3EA8 ((char*)g_82DE3EA8)

// retail 82419680 - PROVISIONAL name: sets the boolean flag at +0x7C (applies it to the target at 82DE3EA8 first). When the
// stored flag differs the new value is stored and virtual slot 0 (save/apply) is invoked.
void Preference_SetFlag_82419680(char* pThis, unsigned char bValue)
{
    if (g_pPreferenceTarget_82DE3EA8)
    {
        g_pPreferenceTarget_82DE3EA8[0xBF] = bValue;
        g_pPreferenceTarget_82DE3EA8[0x1C] = 1;
    }
    unsigned int cur = (*(unsigned int*)(pThis + 0x7C) == 1) ? 1 : 0;
    if (bValue == cur)
        return;
    *(unsigned int*)(pThis + 0x7C) = (bValue != 0);
    (*(void (***)(char*))pThis)[0](pThis);
}

// retail 824196E8 - PROVISIONAL name: pushes the flag at +0x7C (1 -> true) to the target at 82DE3EA8.
void Preference_ApplyFlag_824196E8(char* pThis)
{
    if (!g_pPreferenceTarget_82DE3EA8)
        return;
    g_pPreferenceTarget_82DE3EA8[0xBF] = (*(unsigned int*)(pThis + 0x7C) == 1) ? 1 : 0;
    g_pPreferenceTarget_82DE3EA8[0x1C] = 1;
}

// retail 8241B2F0 - PROVISIONAL name: base constructor of the 0x480-byte preference record (value at +0x468, setting id nId):
// runs the common base init, wires the +0x78 sub-object (vbptr at +0x7C) and the main vtables, then Preference_Init_82418D18.
char* Preference_BaseCtor_8241B2F0(char* pThis, int nValue, int nId)
{
    cPreference_BaseInit_82418B00(pThis);
    char* p78 = pThis + 0x78;
    *(int*)p78 = 0x820E69FC;
    *(int*)(p78 + (*(int**)(p78 + 4))[1] + 4) = 0x820ACB14;
    *(int*)p78 = 0x82083EB0;
    *(int*)(p78 + (*(int**)(p78 + 4))[1] + 4) = 0x820ACB14;
    *(int*)(p78 + (*(int**)(p78 + 4))[2] + 4) = 0x820ACB24;
    *(int*)p78 = 0x820ACF30;
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACF38;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[2] + 0xC) = 0x820ACF48;
    *(int*)(pThis + 0x468) = nValue;
    Preference_Init_82418D18(pThis, nId);
    return pThis;
}

// retail 8241B0C8 - PROVISIONAL name: derived constructor (setting id 0x63E83FFE). Wires the vtables of the +0x7C/+0x47C
// virtual-base chain, runs Preference_BaseCtor_8241B2F0(this, 0, 0x63E83FFE) and installs the final vtables.
char* Preference_Ctor_8241B0C8(char* pThis)
{
    char* p47C = pThis + 0x47C;
    *(int*)(pThis + 0xC) = 0x820ACF4C;
    *(int*)(pThis + 0x7C) = 0x820ACF58;
    *(int*)(pThis + 0x480) = 0x820ACF10;
    *(int*)(pThis + 0x474) = 0x820ACA80;
    *(int*)(pThis + 0x478) = 0;
    *(int*)p47C = 0x820E6234;
    *(int*)(p47C + (*(int**)(p47C + 4))[1] + 4) = 0x820ACA90;
    Preference_BaseCtor_8241B2F0(pThis, 0, 0x63E83FFE);
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + 0x78) = 0x820ACF30;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACF38;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[2] + 0xC) = 0x820ACF48;
    return pThis;
}

// retail 8241B210 - PROVISIONAL name: derived constructor (setting id 0x63E83FFD). Wires the vtables of the +0x7C/+0x47C
// virtual-base chain, runs Preference_BaseCtor_8241B2F0(this, 1, 0x63E83FFD) and installs the final vtables.
char* Preference_Ctor_8241B210(char* pThis)
{
    char* p47C = pThis + 0x47C;
    *(int*)(pThis + 0xC) = 0x820ACF4C;
    *(int*)(pThis + 0x7C) = 0x820ACF58;
    *(int*)(pThis + 0x480) = 0x820ACF10;
    *(int*)(pThis + 0x474) = 0x820ACA80;
    *(int*)(pThis + 0x478) = 0;
    *(int*)p47C = 0x820E6234;
    *(int*)(p47C + (*(int**)(p47C + 4))[1] + 4) = 0x820ACA90;
    Preference_BaseCtor_8241B2F0(pThis, 1, 0x63E83FFD);
    *(int*)pThis = 0x820ACF28;
    *(int*)(pThis + 0x78) = 0x820ACF30;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACF38;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[2] + 0xC) = 0x820ACF48;
    return pThis;
}

extern void* XL_SingletonInstance_82459340(); // XL_SingletonInstances.cpp (retail 82459340)
extern void XL_cStatistics_SavePage_824347A8(char* pThis, SaveGame::cSaveStream* pStream, int nPage); // XL_cStatistics.cpp

// retail 8241B3E0 - PROVISIONAL name: serialises statistics page [+0x3F0] into a memory save stream (chunk 0x16, then an
// empty chunk 1) and copies the image (at most 0x3E8 bytes) into the buffer at +8. Returns the buffer (0 on overflow) and
// stores the written size through pSize.
char* Preference_SerializeStats_8241B3E0(char* pThis, int* pSize)
{
    SaveGame::cSaveStream stream;
    stream.StartChunk(0x16);
    int nPage = *(int*)(pThis + 0x3F0);
    XL_cStatistics_SavePage_824347A8((char*)XL_SingletonInstance_82459340(), &stream, nPage);
    stream.EndChunk();
    stream.StartChunk(1);
    stream.EndChunk();
    unsigned char* pData = stream.m_pBuffer;
    unsigned int nSize = stream.m_nTotalSize;
    if (pData != 0 && nSize > 0x3E8)
        return 0;
    char* pBuf = pThis + 8;
    memcpy(pBuf, pData, pData == 0 ? 0 : nSize);
    *pSize = (pData == 0) ? 0 : (int)nSize;
    return pBuf;
}

// retail 8241B828 - PROVISIONAL name: allocates a result buffer (initial size 0x20, doubled while the read reports
// ERROR_INSUFFICIENT_BUFFER 0x7A) and issues XUserReadProfileSettings for the signed-in user; the record at the head of the
// request list (+0xC -> +0) is filled in place, then re-queued on the list at +8.
void Preference_ReadProfileSettings_8241B828(char* pThis)
{
    sub_82458CB8();
    char* pRecord = *(char**)(**(int**)(pThis + 0xC) + 8);
    DWORD* pSize = (DWORD*)(pRecord + 8);
    *pSize = 0x20;
    DWORD nStart = 0;
    for (;;)
    {
        if (*(int*)(pRecord + 4) != 0)
        {
            Fun_Runtime::cMemoryBlock freeBlock((void*)*(int*)(pRecord + 4), (Fun_Runtime::eMemCtorType)0);
            freeBlock.Deallocate();
            *(int*)(pRecord + 4) = 0;
        }
        Fun_Runtime::cMemoryBlock block(Fun_Runtime::cMemoryAttributes_Contiguous(*pSize, 0x10, (eMemType)0x40, 0x53));
        if (block.Attributes().MemoryPool() == Fun_Runtime::eMemoryPool_ContiguousPhysical)
            block.AllocatePhysical();
        else
            block.Allocate();
        *(int*)(pRecord + 4) = (int)((char*)block.MemoryUser() + 0x18);
        for (int i = 0; i < 7; ++i)
            *(int*)(pRecord + 0x10 + i * 4) = 0;
        if (nStart == 0)
            nStart = *pSize;
        char* pPlayer = (char*)&Live::cLocalPlayer::Instance();
        if (*(char*)(pPlayer + 0x14) == 0 || *(char*)(pPlayer + 0x7A) == 0)
            return;
        int nSign = *(int*)(pPlayer + 0x18);
        bool bOk;
        if (nSign == 2 && *(char*)(pPlayer + 0x79) == 0)
            bOk = true;
        else if (nSign == 2 && *(char*)(pPlayer + 0x79) != 0 && *(char*)(pPlayer + 0x78) != 0)
            bOk = true;
        else
            bOk = nSign > 0 && nSign <= 2;
        if (!bOk)
            return;
        pPlayer = (char*)&Live::cLocalPlayer::Instance();
        DWORD r = XUserReadProfileSettings(0, *(DWORD*)(pPlayer + 0x10), 1, (const DWORD*)pRecord, pSize,
            (PXUSER_READ_PROFILE_SETTING_RESULT)*(void**)(pRecord + 4), (PXOVERLAPPED)(pRecord + 0x10));
        if (r == 0)
        {
            *(char*)(pRecord + 0xC) = 1;
            return;
        }
        if (r == 0x3E5)
        {
            *(char*)(pRecord + 0xC) = 0;
            return;
        }
        if (r == 0x7A)
        {
            if (*pSize > nStart)
                continue;
            *pSize = *pSize << 1;
            continue;
        }
        if (*pSize > nStart)
            continue;
        break;
    }
    if (*(int*)(pRecord + 4) != 0)
    {
        Fun_Runtime::cMemoryBlock freeBlock((void*)*(int*)(pRecord + 4), (Fun_Runtime::eMemCtorType)0);
        freeBlock.Deallocate();
        *(int*)(pRecord + 4) = 0;
    }
    sub_8244B108(pThis + 8);
    void* pNode = pRecord;
    sub_8244C120(pThis + 8, *(void**)(pThis + 0xC), &pNode);
    sub_82458CB8();
}

// retail 8241A338 - PROVISIONAL name: empties and frees two arrays of wide strings embedded in the preference record:
// 10 strings of stride 0x20 stepping down from +0x1C0 and 4 strings of stride 0x1C stepping down from +0x7C.
void Preference_ClearStringArrays_8241A338(char* pThis)
{
    char* pStr = pThis + 0x1E4 - 0x20 - 4;
    for (int i = 9; i >= 0; --i)
    {
        sub_8213BFF8(pStr, 1, 0);
        pStr -= 0x20;
    }
    pStr = pThis + 0x98 + 4 - 0x1C - 4;
    for (int i = 3; i >= 0; --i)
    {
        sub_8213BFF8(pStr, 1, 0);
        pStr -= 0x1C;
    }
}

// retail 8241A548 - PROVISIONAL name: writes the preference string at +4 to the save stream.
void Preference_WriteString_8241A548(char* pThis, SaveGame::cSaveStream* pStream)
{
    pStream->WriteString(*(Fun_Runtime::cString*)(pThis + 4));
}

// retail 8241A488 - PROVISIONAL name: reads the string at +4 from the load stream: a u16 length (> 16 is rejected and sets
// the stream's error flag at +0x1C) followed by one u16 per character.
bool Preference_ReadString_8241A488(char* pThis, SaveGame::cLoadStream* pStream)
{
    std::wstring& str = *(std::wstring*)(pThis + 4);
    str.clear();
    unsigned short nBuf = 0;
    if (!pStream->Read(&nBuf, 2))
        return false;
    unsigned short nLen = nBuf;
    if (nLen > 0x10)
    {
        *((char*)pStream + 0x1C) = 0;
        return false;
    }
    for (unsigned short i = 0; i < nLen; ++i)
    {
        if (!pStream->Read(&nBuf, 2))
            return false;
        str.push_back((wchar_t)nBuf);
    }
    return true;
}

// retail 8241A6E8 - PROVISIONAL name: serialises the preference sub-object at +8 (virtual slot 1) into a memory save stream
// (chunk 0x15, then an empty chunk 1) and copies the image (at most 0x3E8 bytes) into the buffer at +0x200. Returns the
// buffer (0 on overflow) and stores the written size through pSize.
char* Preference_Serialize_8241A6E8(char* pThis, int* pSize)
{
    SaveGame::cSaveStream stream;
    stream.StartChunk(0x15);
    char* pObj = pThis + 8;
    (*(void (***)(char*, SaveGame::cSaveStream*))pObj)[1](pObj, &stream);
    stream.EndChunk();
    stream.StartChunk(1);
    stream.EndChunk();
    unsigned char* pData = stream.m_pBuffer;
    unsigned int nSize = stream.m_nTotalSize;
    if (pData != 0 && nSize > 0x3E8)
        return 0;
    char* pBuf = pThis + 0x200;
    memcpy(pBuf, pData, pData == 0 ? 0 : nSize);
    *pSize = (pData == 0) ? 0 : (int)nSize;
    return pBuf;
}

extern char* g_p835AA6C4;                 // retail 835AA6C4 (options defaults record)
extern float g_f8207047C;                 // retail 8207047C
extern float g_f820722CC;                 // retail 820722CC (8207047C + 0x1E50)
extern int g_n82BA9C6C;                   // retail 82BA9C6C (language compared against the audio language)
extern unsigned int sub_82B67024(); // retail 82B67024 (xam import returning a flags dword here; the splash screen reads it as bool)

// retail 8241A898 - PROVISIONAL name: resets the options sub-object (pObj = preference + 8) to its defaults: two floats from
// the defaults record at 835AA6C4 (+0x394/+0x398), two global float defaults, the subtitle flag at +0x19 (set unless the
// audio language equals 82BA9C6C and the platform dword has only the 0x100 bit in 0xFF00), then clears the 4 wide strings
// (stride 0x1C from +0x28) and the trailing counters from +0x1DC.
void Preference_ResetOptions_8241A898(char* pObj)
{
    char* pDefaults = g_p835AA6C4;
    *(float*)(pObj + 4) = *(float*)(pDefaults + 0x394);
    *(float*)(pObj + 8) = *(float*)(pDefaults + 0x398);
    pObj[0x1A] = 0;
    pObj[0x18] = 0;
    *(float*)(pObj + 0xC) = g_f820722CC;
    *(float*)(pObj + 0x10) = g_f8207047C;
    *(float*)(pObj + 0x14) = g_f8207047C;
    unsigned int nPlatform = sub_82B67024();
    int nAudio = cLocalisedString::GetAudioLanguage();
    char bFlag;
    if (nAudio == g_n82BA9C6C)
        bFlag = ((nPlatform & 0xFF00) == 0x100) ? 0 : 1;
    else
        bFlag = 1;
    pObj[0x19] = bFlag;
    pObj[0x1B] = 0;
    *(int*)(pObj + 0x1C) = 0;
    *(int*)(pObj + 0x24) = 0;
    *(int*)(pObj + 0x98) = 0;
    *(int*)(pObj + 0x20) = -1;
    char* pStr = pObj + 0x28;
    for (int i = 4; i != 0; --i)
    {
        std::wstring empty;
        ((std::wstring*)pStr)->assign(empty, 0, (size_t)-1);
        pStr += 0x1C;
    }
    pObj[0x1DC] = 0;
    *(int*)(pObj + 0x1E0) = 0;
    *(int*)(pObj + 0x1E4) = 0;
    *(int*)(pObj + 0x1E8) = 5;
    *(int*)(pObj + 0x1EC) = 5;
    *(int*)(pObj + 0x1F0) = 3;
    *(int*)(pObj + 0x1F4) = 1;
}

// retail 8241A9E0 - PROVISIONAL name: loads the options sub-object (pObj = preference + 8) from a load stream: a fixed
// sequence of field reads, a counted array of up to 10 entries (count at +0x98, stride 0x20 from +0x9C, each read by its
// virtual slot 0), then the trailer fields from +0x1DC. Any failed read resets the options to their defaults.
int Preference_LoadOptions_8241A9E0(char* pObj, SaveGame::cLoadStream* pStream)
{
    static const struct { unsigned short off; unsigned char size; } aFields1[] = {
        {0x04, 4}, {0x08, 4}, {0x0C, 4}, {0x1A, 1}, {0x10, 4}, {0x14, 4}, {0x18, 1}, {0x19, 1}, {0x1B, 1},
        {0x1C, 4}, {0x24, 4}, {0x20, 4}
    };
    static const struct { unsigned short off; unsigned char size; } aFields2[] = {
        {0x1DC, 1}, {0x1E0, 4}, {0x1E4, 4}, {0x1E8, 4}, {0x1EC, 4}, {0x1F0, 4}, {0x1F4, 4}
    };
    bool bOk = true;
    for (int i = 0; i < 12; ++i)
        bOk = pStream->Read(pObj + aFields1[i].off, aFields1[i].size) && bOk;
    unsigned int nCount = 0;
    bool bCountOk = false;
    if (pStream->Read(&nCount, 4) && nCount <= 10)
    {
        bCountOk = true;
        *(unsigned int*)(pObj + 0x98) = nCount;
    }
    bOk = bCountOk && bOk;
    char* pEntry = pObj + 0x9C;
    for (unsigned int i = 0; i < *(unsigned int*)(pObj + 0x98); ++i)
    {
        bool bEntry = (*(bool (***)(char*, SaveGame::cLoadStream*))pEntry)[0](pEntry, pStream);
        bOk = bEntry && bOk;
        pEntry += 0x20;
    }
    for (int i = 0; i < 7; ++i)
        bOk = pStream->Read(pObj + aFields2[i].off, aFields2[i].size) && bOk;
    if (!bOk)
        Preference_ResetOptions_8241A898(pObj);
    return bOk;
}

// retail 8241ACA8 - PROVISIONAL name: save counterpart of Preference_LoadOptions_8241A9E0 (same field order; the array
// entries are written through virtual slot 1).
void Preference_SaveOptions_8241ACA8(char* pObj, SaveGame::cSaveStream* pStream)
{
    pStream->WriteValue<float>(*(float*)(pObj + 0x04));
    pStream->WriteValue<float>(*(float*)(pObj + 0x08));
    pStream->WriteValue<float>(*(float*)(pObj + 0x0C));
    pStream->WriteValue<unsigned char>(*(unsigned char*)(pObj + 0x1A));
    pStream->WriteValue<float>(*(float*)(pObj + 0x10));
    pStream->WriteValue<float>(*(float*)(pObj + 0x14));
    pStream->WriteValue<unsigned char>(*(unsigned char*)(pObj + 0x18));
    pStream->WriteValue<unsigned char>(*(unsigned char*)(pObj + 0x19));
    pStream->WriteValue<unsigned char>(*(unsigned char*)(pObj + 0x1B));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x1C));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x24));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x20));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x98));
    char* pEntry = pObj + 0x9C;
    for (unsigned int i = 0; i < *(unsigned int*)(pObj + 0x98); ++i)
    {
        (*(void (***)(char*, SaveGame::cSaveStream*))pEntry)[1](pEntry, pStream);
        pEntry += 0x20;
    }
    pStream->WriteValue<unsigned char>(*(unsigned char*)(pObj + 0x1DC));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x1E0));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x1E4));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x1E8));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x1EC));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x1F0));
    pStream->WriteValue<unsigned int>(*(unsigned int*)(pObj + 0x1F4));
}

// retail 82418E10 - PROVISIONAL name: tail-jump thunk to Preference_QueueWrite_82419108
int Preference_QueueWriteThunk_82418E10(char* pThis)
{
    return Preference_QueueWrite_82419108(pThis);
}

// retail 8241A7B8 - PROVISIONAL name: resets the preference sub-object at +8 and, when an image is supplied, loads it:
// each chunk of type 0x15 (and not type 1) is read by virtual slot 0 of the sub-object; if the chunk was not fully
// consumed the save is flagged corrupt.
void Preference_Deserialize_8241A7B8(char* pThis, const void* pData, unsigned int nSize)
{
    char* pObj = pThis + 8;
    Preference_ResetOptions_8241A898(pObj);
    if (pData == 0)
        return;
    SaveGame::cLoadStream stream(pData, nSize);
    int nChunk = stream.StartChunk(0);
    while (nChunk != 0 && nChunk != 1)
    {
        if (nChunk == 0x15)
        {
            (*(void (***)(char*, SaveGame::cLoadStream*))pObj)[0](pObj, &stream);
            if (stream.m_nCurrentSize != stream.m_nNextChunk)
                SaveGame::cDeviceIO::SignalCorruptSave();
        }
        stream.m_nCurrentSize = stream.m_nNextChunk;
        nChunk = stream.StartChunk(0);
    }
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

// retail 8241A110 - PROVISIONAL name: options preference constructor (setting id 0x63E83FFF; object with virtual bases at +0x78 and
// +0x668). Wires the vtables, runs the base init (82418B00), builds 4 + 10 option slots and resets the options (8241A898).
char* Preference_Ctor_8241A110(char* pThis)
{
    char* p668 = pThis + 0x668;
    char* p78 = pThis + 0x78;
    *(int*)(pThis + 0xC) = 0x820ACEF8;
    *(int*)(pThis + 0x7C) = 0x820ACF04;
    *(int*)(pThis + 0x66C) = 0x820ACF10;
    *(int*)(pThis + 0x660) = 0x820ACA80;
    *(int*)(pThis + 0x664) = 0;
    *(int*)p668 = 0x820E6234;
    *(int*)(p668 + (*(int**)(p668 + 4))[1] + 4) = 0x820ACA90;
    cPreference_BaseInit_82418B00(pThis);
    *(int*)p78 = 0x820E69FC;
    *(int*)(p78 + (*(int**)(p78 + 4))[1] + 4) = 0x820ACB14;
    *(int*)p78 = 0x82083EB0;
    *(int*)(p78 + (*(int**)(p78 + 4))[1] + 4) = 0x820ACB14;
    *(int*)(p78 + (*(int**)(p78 + 4))[2] + 4) = 0x820ACB24;
    *(int*)p78 = 0x820ACEDC;
    *(int*)pThis = 0x820ACED4;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[1] + 0xC) = 0x820ACEE4;
    *(int*)(pThis + (*(int**)(pThis + 0xC))[2] + 0xC) = 0x820ACEF4;
    char* pOpt = pThis + 0x80;
    *(int*)pOpt = 0x820ACF20;
    char* pSlot = pOpt + 0x28 + 4;
    for (int i = 3; i >= 0; --i)
    {
        *(int*)(pSlot + 0x14) = 7;
        *(int*)(pSlot + 0x10) = 0;
        *(short*)pSlot = 0;
        pSlot += 0x1C;
    }
    char* pEntry = pOpt + 0x9C;
    for (int i = 9; i >= 0; --i)
    {
        *(int*)pEntry = 0x820ACF18;
        *(int*)(pEntry + 8 + 0x14) = 7;
        *(int*)(pEntry + 8 + 0x10) = 0;
        *(short*)(pEntry + 8) = 0;
        pEntry += 0x20;
    }
    Preference_ResetOptions_8241A898(pOpt);
    Preference_Init_82418D18(pThis, 0x63E83FFF);
    return pThis;
}

extern int sub_8292A970(int nUser, int nType, void* pReq, void* pOut); // retail 8292A970 (Linear_8292A970), declared only

// retail 8241B608 - PROVISIONAL name: per-frame update of the profile write / read request queues. pThis = preference + 0x28;
// write queue list at -0x14 (cursor -0x10, pending flag -0xC), read queue list at -0x20 (cursor -0x1C, pending flag -0x18).
void Preference_Update_8241B608(char* pThis)
{
    if (g_b82DE2926 != 0)
        return;
    if (*(int*)(pThis - 0xC) != 0)
    {
        char* pEntry = *(char**)(**(int**)(pThis - 0x10) + 8);
        if (*(char*)(pEntry + 0x28) == '\0')
        {
            if (Live::cLocalPlayer::Instance().SignIn() != 0)
            {
                sub_82458CB8();
                pEntry = *(char**)(**(int**)(pThis - 0x10) + 8);
                for (int i = 0; i < 7; ++i)
                    *(int*)(pEntry + 0x2C + i * 4) = 0;
                int nResult = sub_8292A970(*(int*)((char*)&Live::cLocalPlayer::Instance() + 0x10), 1, pEntry, pEntry + 0x2C);
                if (nResult == 0)
                {
                    *(char*)(pEntry + 0x48) = 1;
                    *(char*)(pEntry + 0x28) = 1;
                }
                else if (nResult == 0x3E5)
                {
                    *(char*)(pEntry + 0x48) = 0;
                    *(char*)(pEntry + 0x28) = 1;
                }
                else
                {
                    int tmp[4];
                    tmp[0] = (int)pEntry;
                    sub_82299000(g_aProfileWriteStr_820AB2B0);
                    sub_8244B108(pThis - 0x14);
                    sub_8244C120(pThis - 0x14, *(void**)(pThis - 0x10), tmp);
                    sub_82458CB8();
                }
            }
        }
        else if ((unsigned char)Preference_PollProfileWrite_8241BBB8(pThis - 0x28) != 0)
        {
            char* pDone = *(char**)(**(int**)(pThis - 0x10) + 8);
            if (pDone != 0)
            {
                Fun_Runtime::cMemoryBlock block((void*)pDone, (Fun_Runtime::eMemCtorType)0);
                block.Deallocate();
                *(int*)(**(int**)(pThis - 0x10) + 8) = 0;
            }
            sub_8244B108(pThis - 0x14);
        }
    }
    if (*(int*)(pThis - 0x18) != 0)
    {
        if (*(int*)(*(int*)(**(int**)(pThis - 0x1C) + 8) + 4) == 0)
        {
            if (Live::cLocalPlayer::Instance().SignIn() != 0)
                Preference_ReadProfileSettings_8241B828(pThis - 0x28);
        }
        else if ((unsigned char)Preference_PollProfileRead_8241BA68(pThis - 0x28) != 0)
        {
            char* pDone = *(char**)(**(int**)(pThis - 0x1C) + 8);
            if (pDone != 0)
            {
                Fun_Runtime::cMemoryBlock block((void*)pDone, (Fun_Runtime::eMemCtorType)0);
                block.Deallocate();
                *(int*)(**(int**)(pThis - 0x1C) + 8) = 0;
            }
            sub_8244B108(pThis - 0x20);
        }
    }
}
