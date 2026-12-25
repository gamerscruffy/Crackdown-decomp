// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Matchmaking/XUIFE_S_MM_cRouter.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"
#include "live/XL_cPlayer.h"

extern char Glob_820E681C[]; // vtables (retail addresses)
extern void sub_82695300(void* pThis);
extern char* XUIFE_SingletonInstance_82693448();
extern int sub_823508F8();
extern void sub_82628918(int nMgr, int nScreen, int a, int b, int c);
extern void* sub_826676C0(void* pMem);
extern void* g_p835AA6C4;    // retail 835AA6C4

void XUIFE_S_MM_cRouter_Route_82662DE8(char* pThis);

void XUIFE_S_MM_cRouter_Select_82662B78(char* pThis);

extern char* g_pUnknown82DE27E4; // retail 82DE27E4 (game session manager)
extern char* g_pUnknown82DE2674; // retail 82DE2674
extern char* sub_826938D8();
extern void* sub_8268CAD0();
extern void* XL_SingletonInstance_821FA3D8();
extern int Preference_QueueWrite_82419108(char* pPreferences);
extern char* cGameSessionManager_GetOtherPlayer(char* pMgr);
extern void sub_82697740(void* pThis);
void XUIFE_S_MM_cRouter_Retry_82662868(char* pThis, unsigned char bAccept, int nArg);
void XUIFE_S_MM_cRouter_Continue_826629C8(char* pThis);

// retail 82662770: PROVISIONAL name; resets two XUIFE singletons, then either posts screen 0x2D (a session in one of the
// states 2/4/0xD/0xE/0xF with a remote player present) or runs the 82662868 step with bAccept 0
void XUIFE_S_MM_cRouter_Begin_82662770(char* pThis, int nArg)
{
    char* pObjD = sub_826938D8();
    *(int*)(pObjD + 0x20) = 0;
    pObjD[0x24] = 1;
    sub_8268CAD0();
    bool bRemote = false;
    if (g_pUnknown82DE2674 != 0)
    {
        int nState = *(int*)(g_pUnknown82DE27E4 + 0x304);
        bool bState = (nState == 2 || nState == 4 || nState == 0xD || nState == 0xE || nState == 0xF);
        if (bState)
        {
            if (*(long long*)(cGameSessionManager_GetOtherPlayer(g_pUnknown82DE27E4) + 0x128) != 0)
                bRemote = true;
        }
    }
    if (bRemote)
        sub_82628918(sub_823508F8(), 0x2D, 0, 0, 0);
    else
        XUIFE_S_MM_cRouter_Retry_82662868(pThis, 0, nArg);
}

// retail 82662868: PROVISIONAL name; with bAccept stores the other player's id (+0x128) into the singleton (+0x100, flag +0xFC),
// notifies it (vslot 0) and routes; otherwise posts screen 0x19 with nArg
void XUIFE_S_MM_cRouter_Retry_82662868(char* pThis, unsigned char bAccept, int nArg)
{
    if (bAccept != 0)
    {
        long long nId = *(long long*)(cGameSessionManager_GetOtherPlayer(g_pUnknown82DE27E4) + 0x128);
        char* pObj = XUIFE_SingletonInstance_82693448() + 8;
        pObj[0xFC] = 1;
        *(long long*)(pObj + 0x100) = nId;
        (*(void (**)(char*))(*(char**)pObj))(pObj);
        XUIFE_S_MM_cRouter_Route_82662DE8(pThis);
    }
    else if (nArg != 0)
    {
        sub_82628918(sub_823508F8(), 0x19, 0, 0, nArg);
    }
    else
    {
        sub_82628918(sub_823508F8(), 0x19, 0, 0, 0);
    }
}

// retail 82662918: PROVISIONAL name; stores nArg in the singleton (+0xE8), notifies it, then posts screen 0x27 when the local
// player is signed in to Live with the 0x40 flag (unless 880 is set), else continues with 826629C8
void XUIFE_S_MM_cRouter_SignedIn_82662918(char* pThis, int nArg)
{
    char* pObj = XUIFE_SingletonInstance_82693448() + 8;
    *(int*)(pObj + 0xE8) = nArg;
    (*(void (**)(char*))(*(char**)pObj))(pObj);
    if (*(unsigned char*)((char*)XL_SingletonInstance_821FA3D8() + 0x880) == 0)
    {
        Live::cLocalPlayer& player = Live::cLocalPlayer::Instance();
        bool bLive = false;
        if (player.SignIn() == Live::cLocalPlayer::eSignIn_Live)
            bLive = ((char*)&player)[0x40] != 0;
        if (bLive)
        {
            sub_82628918(sub_823508F8(), 0x27, 0, 0, 0);
            return;
        }
    }
    XUIFE_S_MM_cRouter_Continue_826629C8(pThis);
}

// retail 826629C8: PROVISIONAL name; flags the preference block (+0x624, byte +0x25C) and queues its write, then for singleton kind
// +0xF0 == 1 posts screen 0x21, for kind 0 clears the reference at +0x28 and routes
void XUIFE_S_MM_cRouter_Continue_826629C8(char* pThis)
{
    char* pPref = (char*)XL_SingletonInstance_821FA3D8() + 0x624;
    pPref[0x25C] = 1;
    Preference_QueueWrite_82419108(pPref);
    unsigned int nKind = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0xF0);
    if (nKind < 1)
    {
        char* pRef = pThis + 0x28;
        sub_82697740(pRef);
        *(int*)(pRef + 4) = 0;
        XUIFE_S_MM_cRouter_Route_82662DE8(pThis);
    }
    else if (nKind == 1)
    {
        sub_82628918(sub_823508F8(), 0x21, 0, 0, 0);
    }
}

// retail 82662A58: PROVISIONAL name; picks the next matchmaking screen from the singleton state and session type
void XUIFE_S_MM_cRouter_Next_82662A58(char* pThis)
{
    char* pObj = XUIFE_SingletonInstance_82693448() + 8;
    pObj[0xFC] = 0;
    (*(void (**)(char*))(*(char**)pObj))(pObj);
    if ((unsigned int)(*(int*)((char*)g_p835AA6C4 + 0x28) - 2) <= 2)
    {
        unsigned int nState = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0x14);
        if (nState < 1)
            XUIFE_S_MM_cRouter_Route_82662DE8(pThis);
        else if (nState < 3)
            sub_82628918(sub_823508F8(), 0x2A, 0, 0, 0);
        return;
    }
    unsigned int nState = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0x14);
    if (nState < 1)
    {
        if (*(int*)(XUIFE_SingletonInstance_82693448() + 0x100) == 0)
            XUIFE_S_MM_cRouter_Select_82662B78(pThis);
        else
            sub_82628918(sub_823508F8(), 0x25, 0, 0, 0);
    }
    else if (nState == 1)
    {
        sub_82628918(sub_823508F8(), 0x2A, 0, 0, 0);
    }
    else if (nState < 3)
    {
        if (*(int*)(XUIFE_SingletonInstance_82693448() + 0x100) != 0)
            sub_82628918(sub_823508F8(), 0x24, 0, 0, 0);
        else
            XUIFE_S_MM_cRouter_Select_82662B78(pThis);
    }
}

// retail 82662B78: PROVISIONAL name; creates the server selection step or navigates straight to the screen
void XUIFE_S_MM_cRouter_Select_82662B78(char* pThis)
{
    unsigned int nState = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0x14);
    if (nState < 1)
    {
        XUIFE_S_MM_cRouter_Route_82662DE8(pThis);
    }
    else if (nState < 3)
    {
        if (*(int*)((char*)g_p835AA6C4 + 0x28) != 0)
        {
            char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/Matchmaking/XUIFE_S_MM_cRouter.cpp", 0xDB) char[0x10];
            char* pObj = 0;
            if (pMem != 0)
                pObj = (char*)sub_826676C0(pMem);
            char* pRef = pThis + 0x20;
            sub_82695300(pRef);
            *(char**)(pRef + 4) = pObj;
            if (pObj != 0)
                ++*(int*)(pObj + 4);
        }
        else if (*(int*)(XUIFE_SingletonInstance_82693448() + 0x100) == 0)
        {
            sub_82628918(sub_823508F8(), 0x29, 0, 0, 0);
        }
        else
        {
            sub_82628918(sub_823508F8(), 0x28, 0, 0, 0);
        }
    }
}

extern void sub_826696E8();
void XUIFE_S_MM_cRouter_Dispatch_82662C80(char* pThis);
extern void sub_82460250_Tail();
extern char* sub_82460250();
extern void* XUIFE_SingletonInstance_8268D5D0();
extern void sub_8265CD78(void* pThis);
void sub_82662EE8(void* pThis);

extern void XUIFE_G_cServer_CreateScreen_82619278(char* pThis, char* pArg);
extern void XUIFE_G_cServer_CreateScreen2_82619488(char* pThis, void* pArg);
extern void XUIFE_G_cServer_CreateScreenForRequest_82619348(char* pThis, char* pArg);
extern void XUIFE_G_cServer_ReleaseListener_82619560(char* pThis);
extern char* XUIFE_G_cServer_Construct_82618878(char* pThis, void* pArg, const char* pResult, int bMostDerived);
extern void* sub_82456F58(void* pDest, const void* pSrc, int n); // record copy-construct (3-arg form as called here)

// retail 82662C80: PROVISIONAL name; opens the server screen matching the singleton's kind (+0xEC==0 request kind
// +0xF0): kind 0 -> CreateScreen2; kind 1 -> by state (+0x14) CreateScreen / CreateScreenForRequest, or builds a new
// 0x2F0-byte server (cServer) and publishes it at +0xC of the 82460250 object
void XUIFE_S_MM_cRouter_Dispatch_82662C80(char* pThis)
{
    unsigned int nSub = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0xF0);
    if (nSub < 1)
    {
        char* pSrv = XUIFE_SingletonInstance_82693448();
        if (pSrv != 0)
            pSrv += 8;
        XUIFE_G_cServer_CreateScreen2_82619488(sub_82460250(), pSrv);
        return;
    }
    if (nSub != 1)
        return;
    unsigned int nState = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0x14);
    if (nState > 3)
        return;
    switch (nState)
    {
    case 0:
    {
        char* pSrv = XUIFE_SingletonInstance_82693448();
        if (pSrv != 0)
            pSrv += 8;
        XUIFE_G_cServer_CreateScreen_82619278(sub_82460250(), pSrv);
        break;
    }
    case 1:
    case 2:
        XUIFE_G_cServer_CreateScreenForRequest_82619348(sub_82460250(), *(char**)(pThis + 0x2C));
        break;
    case 3:
    {
        char* pArg = XUIFE_SingletonInstance_82693448();
        if (pArg != 0)
            pArg += 8;
        char rec[0xD0];
        sub_82456F58(rec, XUIFE_SingletonInstance_82693448() + 8 + 0x10, 1);
        char* pMgr = sub_82460250();
        XUIFE_G_cServer_ReleaseListener_82619560(pMgr);
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x479) char[0x2F0];
        char* pServer = 0;
        if (pMem != 0)
            pServer = XUIFE_G_cServer_Construct_82618878(pMem, pArg, rec, 1);
        if (pServer == 0)
            *(char**)(pMgr + 0xC) = 0;
        else
            *(char**)(pMgr + 0xC) = pServer + **(int**)(*(char**)pServer + 8);
        break;
    }
    }
}

// retail 82662DE8: PROVISIONAL name; finishes the matchmaking route according to the singleton's two request kinds
void XUIFE_S_MM_cRouter_Route_82662DE8(char* pThis)
{
    unsigned int nKind = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0xEC);
    if (nKind < 1)
    {
        XUIFE_S_MM_cRouter_Dispatch_82662C80((char*)pThis);
        unsigned int nSub = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0xF0);
        if (nSub < 1)
        {
            void* pObj = *(void**)(sub_82460250() + 0xC);
            (*(void (**)(void*))(*(char**)pObj + 0x20))(pObj);
            sub_8265CD78(XUIFE_SingletonInstance_8268D5D0());
        }
        else if (nSub == 1)
        {
            sub_82628918(sub_823508F8(), 0x2B, 0, 0, 0);
        }
    }
    else if (nKind == 1)
    {
        unsigned int nSub = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0xF0);
        if (nSub < 1 || (nSub == 1 && *(int*)(XUIFE_SingletonInstance_82693448() + 0x14) == 0))
            sub_826696E8();
        else if (nSub == 1)
            sub_82662EE8(pThis);
    }
}

// retail 82662EE8 (no further name evidence): runs 82662C80, then by the singleton's sub-kind (+0xF0) either releases the 82460250 object (vtable slot 8) and
// resets 8268D5D0 (8265CD78), or posts screen 0x2B.
void sub_82662EE8(void* pThis)
{
    XUIFE_S_MM_cRouter_Dispatch_82662C80((char*)pThis);
    unsigned int nSub = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0xF0);
    if (nSub < 1)
    {
        void* pObj = *(void**)(sub_82460250() + 0xC);
        (*(void (**)(void*))(*(char**)pObj + 0x20))(pObj);
        sub_8265CD78(XUIFE_SingletonInstance_8268D5D0());
    }
    else if (nSub == 1)
    {
        sub_82628918(sub_823508F8(), 0x2B, 0, 0, 0);
    }
}
