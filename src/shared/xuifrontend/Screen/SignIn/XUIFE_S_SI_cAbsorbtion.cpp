// z:\rtw\depts\prog\libraries\shared\xuifrontend\screen\signin\xuife_s_si_cabsorbtion.cpp (raw-offset pass)
#include <xtl.h>
#include "fundamental/cString.h"
#include "fundamental/cLocalisedString.h"
#include "live/XL_cFriend.h"

extern void sub_8265D790(void* pThis); // retail 8265D790
extern void* g_pUnknown82D94DD8;
extern int g_n82D94D44;
extern int g_n82D94D40;
extern int g_n82D94D3C;
extern int g_n82D94D38;
extern char* sub_8240E880(void* pArg);
extern void* XUIFE_SingletonInstance_82390910();
extern void sub_8266F3A0(void* pSingleton, int nSlot, char* pFriend);
extern void sub_82670AB0(char* pThis);
extern void Linear_8265D6C0(void* pThis, int nId);

// retail 82670330 - PROVISIONAL name: formats the selected friend's gamertag into the screen's caption text.
void XUIFE_S_SI_cAbsorbtion_UpdateCaption_82670330(char* pThis)
{
    *(int*)(pThis + 0x214) = 1;
    char* pEntries = *(char**)(pThis + 0xD8);
    unsigned nCount = 0;
    if (pEntries != 0)
        nCount = (unsigned)((*(int*)(pThis + 0xDC) - (int)pEntries) >> 3);
    unsigned nSelected = *(unsigned*)(pThis + 0x210);
    if (nSelected < nCount)
    {
        Live::cFriend* pFriend = (Live::cFriend*)(*(char**)(pEntries + nSelected * 8 + 4) + 0xC);
        Fun_Runtime::cString sGamertag = pFriend->Gamertag();
        Fun_Runtime::cString sText = Fun_Runtime::cString::Format(cLocalisedString::GetString(0x388), sGamertag.c_str());
        *(unsigned char*)(pThis + 0xB4) = 1;
        ((Fun_Runtime::cString*)(pThis + 0xB8))->assign(sText, 0, Fun_Runtime::cString::npos);
        sub_8265D790(pThis + 0x90);
    }
}

// retail 82671370 - PROVISIONAL name: handles a button/user press for the selected friend; the controller index
// is matched against four 0x18-byte device slots to find which pad (0-3) pressed it.
void XUIFE_S_SI_cAbsorbtion_OnUserAction_82671370(char* pThis, int nUser)
{
    if (*(int*)(pThis + 0x214) != 1 || g_pUnknown82D94DD8 == 0)
        return;
    char* pManager = sub_8240E880(g_pUnknown82D94DD8);
    if (pManager == 0)
        return;
    char* pSlots = (*(char* (**)(char*))(*(char**)pManager + 0x20))(pManager);
    int nPad;
    if (*(int*)(pSlots + g_n82D94D44 * 0x18 + 0x10) == nUser)
        nPad = 0;
    else if (*(int*)(pSlots + g_n82D94D40 * 0x18 + 0x10) == nUser)
        nPad = 1;
    else if (*(int*)(pSlots + g_n82D94D3C * 0x18 + 0x10) == nUser)
        nPad = 2;
    else if (*(int*)(pSlots + g_n82D94D38 * 0x18 + 0x10) == nUser)
        nPad = 3;
    else
        return;

    char* pEntries = *(char**)(pThis + 0xD8);
    unsigned nCount = 0;
    if (pEntries != 0)
        nCount = (unsigned)((*(int*)(pThis + 0xDC) - (int)pEntries) >> 3);
    unsigned nSelected = *(unsigned*)(pThis + 0x210);
    if (nSelected < nCount)
    {
        char* pFriend = *(char**)(pEntries + nSelected * 8 + 4) + 0xC;
        sub_8266F3A0(XUIFE_SingletonInstance_82390910(), nPad, pFriend);
        sub_82670AB0(pThis);
        *(int*)(pThis + 0x214) = 0;
        Linear_8265D6C0(pThis + 0x90, 0x387);
    }
}
