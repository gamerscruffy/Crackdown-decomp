// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/RollOfHonour/XUIFE_S_ROH_cAchievement.cpp (raw-offset pass; class not modelled)
// Owner evidence: ctor 82648888 carries XUIFE_S_ROH_cAchievement.cpp in its allocation asserts; 82648E70 / 82649A08 lie between it
// and the next ctor 82649EA8 (XUIFE_S_ROH_cLeaderBoard.cpp), and 82648E70 shares the +0x254 pending index with 82648E20 ConsumePending.

#include "live/XL_cPlayer.h"

extern void sub_82648ED8(char* pThis);  // retail 82648ED8 (rebuild; still todo)
extern int Glob_82070C10[0x32];  // retail 82070C10 (table of 0x32 item type ids)
extern char sub_82445548(int* pOutIndex, int nSlot);  // retail 82445548
extern void* XL_SingletonInstance_82459180();
extern int LinearHelper_8268E3F0();
extern void* RefPtr_AssignWeak_82459A38(void* pThis, void* pOther);
extern int sub_823508F8();
extern void sub_82628918(int nMgr, int nScreen, int a, int b, int c);

// retail 82648E70: PROVISIONAL name; advances the current entry index (+0x254), wrapping to 0 on an empty vector (+0x1A4..+0x1A8,
// 8-byte elements) and clamping to the last entry, then rebuilds
int XUIFE_S_ROH_cAchievement_AdvanceEntry_82648E70(char* pThis)
{
    int nIndex = *(int*)(pThis + 0x254) + 1;
    *(int*)(pThis + 0x254) = nIndex;
    unsigned nCount = 0;
    if (*(unsigned*)(pThis + 0x1A4) != 0)
        nCount = (unsigned)(*(int*)(pThis + 0x1A8) - *(int*)(pThis + 0x1A4)) >> 3;
    if (nCount == 0)
        *(int*)(pThis + 0x254) = 0;
    else if ((unsigned)nIndex >= nCount)
        *(int*)(pThis + 0x254) = (int)nCount - 1;
    sub_82648ED8(pThis);
    return 1;
}

// retail 82649AB0: PROVISIONAL name; when signed in to Live and the item at +0xC has one of the 0x32 known type ids (table 82070C10),
// and the matching slot test passes, returns whether that slot's entry (8-byte entries at +4 of the XL singleton's +0x14) is non-null
int XUIFE_S_ROH_cAchievement_FindSlot_82649AB0(char* pThis, int* pOutIndex)
{
    if (Live::cLocalPlayer::Instance().SignIn() == Live::cLocalPlayer::eSignIn_Live && *(int*)(pThis + 0xC) != 0)
    {
        for (int i = 0; i < 0x32; ++i)
        {
            Live::cLocalPlayer::Instance();
            if (*(int*)(*(char**)(pThis + 0xC) + 8) == Glob_82070C10[i] && sub_82445548(pOutIndex, i) != 0)
            {
                int nIndex = *pOutIndex;
                return *(int*)(*(char**)((char*)XL_SingletonInstance_82459180() + 0x14) + nIndex * 8 + 4) != 0;
            }
        }
    }
    return 0;
}

extern char Glob_820E65A4[], Glob_820ACE24[], Glob_820E61E8[];  // vtables (retail addresses)
extern int g_n82DE44A8;                                        // retail 82DE44A8, instance counter
extern int g_n835AAB5C;                                        // retail 835AAB5C
extern char g_x82DE21BC[];                                       // retail 82DE21BC (Xui handle table: base ptr at +0, count at +8)
extern int sub_826D94F8(int hScene, int a);
extern int sub_826D8B18(int a, void* pArg);
extern void sub_826E0FC8(int hObj);
extern void sub_8269BA10(void* p);
extern void sub_8269B3C8(void* pMsg, int nMsg);
extern int sub_826D99B0(int h, void* pMsg);
extern int sub_826D9790(int hObj, void* pMsg);                 // XuiSendMessage
extern void sub_826D73B0(void* pObj);                          // _XuiDestroyObject
extern void sub_8245B9B8(void* pRef);

// retail 82649870: PROVISIONAL name; destructor body (called by DeletingDtor_82649490). Tears down the scene referenced by the ref at
// +0x18 (queues its destruction message / destroys it through the Xui handle table), releases the weak ref at +8 and restores the
// base vtable
void XUIFE_S_ROH_cAchievement_DtorBody_82649870(char* pThis)
{
    char aMsg[0x40];
    *(void**)pThis = Glob_820E65A4;
    char* pRef = *(char**)(pThis + 0x18);
    int hScene = *(int*)(pRef + 4);
    if (hScene != 0 && g_n835AAB5C != 0)
    {
        int pObj = sub_826D94F8(hScene, g_n835AAB5C);
        if (pObj != 0)
        {
            char* pTmp = 0;
            if (sub_826D8B18(pObj, &pTmp) >= 0 && pTmp != 0 && (*(unsigned*)(pTmp + 0x38) & 3) != 0)
                sub_826E0FC8(*(int*)(*(char**)(pThis + 0x18) + 4));
        }
    }
    pRef = *(char**)(pThis + 0x18);
    sub_8269BA10(pRef != 0 ? pRef + 4 : 0);
    int hMsg = *(int*)(*(char**)(pThis + 0x18) + 4);
    sub_8269B3C8(aMsg, 10);
    int nTarget = sub_826D99B0(hMsg, aMsg);
    if (sub_826D9790(nTarget, aMsg) >= 0)
    {
        unsigned nHandle = (unsigned)sub_826D99B0(hMsg, 0);
        unsigned nIdx = nHandle & 0xFFFF;
        char* pTable = g_x82DE21BC;
        if (nIdx < *(unsigned*)(pTable + 8))
        {
            unsigned short* pEnt = (unsigned short*)(*(char**)pTable + nIdx * 12);
            if ((pEnt[1] & 1) == 1 && pEnt[0] == (nHandle >> 16))
            {
                char* pObj = *(char**)(pEnt + 2);
                if (pObj != 0)
                {
                    unsigned short nCount = *(unsigned short*)(pObj + 0x10);
                    *(unsigned short*)(pObj + 0x12) |= 1;
                    if (nCount == 0)
                        sub_826D73B0(pObj);
                }
            }
        }
    }
    *(void**)(pThis + 8) = Glob_820ACE24;
    sub_8245B9B8(pThis + 8);
    *(void**)pThis = Glob_820E61E8;
    --g_n82DE44A8;
}

// retail 82649A08: PROVISIONAL name; when the item at +0xC resolves to an achievement slot, makes that slot the current weak ref
// and opens screen 0x47
int XUIFE_S_ROH_cAchievement_OpenSelected_82649A08(char* pThis)
{
    int nIndex;
    if (*(int*)(pThis + 0xC) == 0)
        return 0;
    if ((XUIFE_S_ROH_cAchievement_FindSlot_82649AB0(pThis, &nIndex) & 0xFF) == 0)
        return 0;
    char* pSlot = *(char**)((char*)XL_SingletonInstance_82459180() + 0x14) + nIndex * 8;
    RefPtr_AssignWeak_82459A38((char*)LinearHelper_8268E3F0() + 4, pSlot);
    sub_82628918(sub_823508F8(), 0x47, 0, 0, 0);
    return 1;
}
