// XL_cSession.cpp (raw-offset pass; the session class layout is not modelled)
#include <xtl.h>
#include <string.h>
#include <deque>
#include <algorithm>
#include <string>
#include "XL_cLive.h"
#include "utility/XL_U_cUpdate.h"
#include "../fundamental/Memory.h"
#include "../fundamental/Timers.h"
#include "../savegame/xenon/SG_X_cDLC.h"
#include "../core/NetVersion.h"
#include "../savegame/cLoadStream.h"

extern void* XL_SingletonInstance_82459BD8();
extern void* XL_SingletonInstance_82459848();
extern void* XL_SingletonInstance_82458CB8();
extern void XL_cSession_AdvanceCreateState_8241DC90(void* pThis);
extern void* XL_SingletonInstance_82458858();
extern char* sub_8241C7FC_Instance(); // singleton Instance called at retail 8241C7FC
extern void sub_8243B138(void* pThis, const unsigned __int64* pSessionId);
extern void sub_8245B9B8(void* pRefPtr); // releases the reference held at +4
extern int sub_82418938(void* pThis);
extern int sub_82459798(void* pUnknown);
extern char* XL_SingletonInstance_82459910();
extern void sub_8244AD38(void** ppIterator, void* pMap, const unsigned __int64* pKey); // map find
extern void sub_8244A908(void** ppNext, void* pMap, void* pIterator);                  // map erase
extern void sub_8243B280(void* pThis, const unsigned __int64* pSessionId);
extern void XL_cSession_AdvanceTeardownState_8241DD68(void* pThis);
extern void XL_cSession_RunStateMachine_8241D908(char* pThis);
extern int sub_82744570();
extern void sub_82446AB0(void* pVec, const unsigned __int64* pValue);   // vector push_back (12-byte vector at caller stack)
extern void sub_82433B78(void* pSingleton, int nArg, unsigned __int64 nId, void* pVec, int bFlag);
extern void* XL_SingletonInstance_82459218();
extern void sub_821FF1D0(void* pVec);                                  // cVector dtor
extern void sub_82420528(void* pRestart); // cSessionRestart::DenyRequest
extern char* sub_823C65A0(); // Live::cSingleton<Live::cLocalPlayer>::Instance, user index at +0x10
extern float g_af8207092C[]; // retail 8207092C
extern float g_af82072DDC[]; // retail 82072DDC
int g_nQosBitsInFlight = 0;  // retail 82DE2938 PROVISIONAL name: bandwidth reserved by running QoS lookups
extern char Vtbl_820ACF70[];
extern char Vtbl_820ACF98[];
extern char Vtbl_820ACFE8[];
extern char Vtbl_820ACFD0[];
extern char Vtbl_820ACF78[];
extern char Vtbl_820ACF80[];
extern char Vtbl_820ACFA0[];
extern char Vtbl_820ACFB8[];
extern char Vtbl_820ACFB0[];
bool g_bUnknown82DE2927 = false; // retail 82DE2927 PROVISIONAL name
// retail 8241EB28 - PROVISIONAL: two live objects refer to the same 64-bit id (+0x08)
char sub_8241EB28(char* pElem, void* pValue)
{
    if (*(unsigned __int64*)(pElem + 8) == *(unsigned __int64*)((char*)pValue + 8))
        return 1;
    return 0;
}

// retail 8241EC28 - PROVISIONAL: membership test; walk the ring buffer of element pointers (map +8, capacity +0xC, head +0x10, count +0x14)
bool sub_8241EC28(const char* pOther, const void* pElement)
{
    bool bFound = false;
    unsigned nIdx = *(unsigned*)(pOther + 0x10);
    unsigned nEnd = *(unsigned*)(pOther + 0x14) + nIdx;
    for (; nIdx != nEnd; nIdx++)
    {
        unsigned nSlot = nIdx;
        if (*(unsigned*)(pOther + 0xC) <= nIdx)
            nSlot = nIdx - *(unsigned*)(pOther + 0xC);
        char* pItem = *(char**)(*(char**)(pOther + 8) + nSlot * 4);
        if (*(__int64*)(pItem + 8) == *(__int64*)((const char*)pElement + 8))
            bFound = true;
    }
    return bFound;
}
extern void sub_82570F68(void** ppNode); // tree iterator increment
extern char Vtbl_820ACE38[];
extern char Vtbl_820ACE40[];
extern char Vtbl_820AC9CC[];
extern char Vtbl_820ACE34[];
extern char Vtbl_820E5958[];
extern char* XL_SingletonInstance_82458F58();
extern void sub_8244E458(void** ppResult, void* pVector, void* pFirst, void* pLast); // vector erase
DWORD XL_cSession_SlotCount_82425078(void* pThis); // read twice (public and private)
extern int sub_82459798(void* pUnknown);

// stand-ins for the two session sub-objects (unmodelled); only size, ref count and ctor argument are known
class cStandIn_8241DF40
{
public:
    cStandIn_8241DF40(unsigned __int64 nSessionId);
    virtual ~cStandIn_8241DF40();
    int m_nRefCount;
    char m_Unknown08[0x14 - 0x08];
};

class cStandIn_8241FE98
{
public:
    cStandIn_8241FE98(const unsigned __int64* pSessionId);
    virtual ~cStandIn_8241FE98();
    int m_nRefCount;
    char m_Unknown08[0xA0 - 0x08];
};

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
        XL_cSession_AdvanceCreateState_8241DC90(pThis);
    }
}

// retail 8241C290: PROVISIONAL name; virtual-base adjustor thunk (this -> vbase at vbtable[3] - 0x18) into BeginUpdatingContents
void XL_cSession_BeginUpdatingContentsThunk_8241C290(char* pThis)
{
    int nVbOff = (*(int**)(pThis - 0x18))[3];
    XL_cSession_BeginUpdatingContents_8241C1F8(pThis + nVbOff - 0x18);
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
        XL_cSession_AdvanceCreateState_8241DC90(pThis);
    }
}

// retail 8241C380: PROVISIONAL name
void XL_cSession_BeginCreatingSession_8241C380(char* pThis)
{
    Live::Log(L"Begin creating session");
    typedef DWORD (*tGetFlags)(char*);
    DWORD dwFlags = (*(tGetFlags**)pThis)[0x5c / 4](pThis) | 6;
    DWORD dwPublic = XL_cSession_SlotCount_82425078((char*)XL_SingletonInstance_82459848() + 4);
    DWORD dwPrivate = XL_cSession_SlotCount_82425078((char*)XL_SingletonInstance_82459848() + 4);
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pThis + 0x68);
    memset(pOverlapped, 0, sizeof(XOVERLAPPED));
    DWORD dwResult = XSessionCreate(dwFlags, *(DWORD*)(sub_823C65A0() + 0x10), dwPublic, dwPrivate,
        (ULONGLONG*)(pThis + 0x60), (XSESSION_INFO*)(pThis + 0x24), pOverlapped, (HANDLE*)(pThis + 0x20));
    if (dwResult != ERROR_SUCCESS && dwResult != ERROR_IO_PENDING)
    {
        ((char*)XL_SingletonInstance_82459BD8())[4] = 0;
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 0x88) = 0;
        *(int*)(pThis + 0x8C) = 1;
        pThis[0x84] = 1;
    }
    else
    {
        pThis[0x84] = 0;
        XL_cSession_AdvanceCreateState_8241DC90(pThis);
    }
}

// retail 8241C5A8: PROVISIONAL name; called through a virtual base (pThis - 0x18 holds the vbtable)
void XL_cSession_EndCreatingSession_8241C5A8(char* pThis)
{
    char* pBase = pThis + *(int*)(*(char**)(pThis - 0x18) + 0xc);
    sub_8243B138(XL_SingletonInstance_82458858(), (unsigned __int64*)(pBase + 0xc));
    Live::Log(L"End creating session");
    pBase = pThis + *(int*)(*(char**)(pThis - 0x18) + 0xc);
    IN_ADDR ina;
    if (XNetXnAddrToInAddr((XNADDR*)(pBase + 0x14), (XNKID*)(pBase + 0xc), &ina) == 0)
    {
        char szAddress[0x400];
        int nResult = XNetInAddrToString(ina, szAddress, sizeof(szAddress));
        szAddress[sizeof(szAddress) - 1] = 0;
        if (nResult != 0)
            szAddress[0] = 0;
        Live::Log(L"Connecting to %S (%d.%d.%d.%d)", szAddress, ina.S_un.S_un_b.s_b1, ina.S_un.S_un_b.s_b2,
            ina.S_un.S_un_b.s_b3, ina.S_un.S_un_b.s_b4);
        if (XNetConnect(ina) == 0)
        {
            XL_cSession_AdvanceCreateState_8241DC90(pThis + *(int*)(*(char**)(pThis - 0x18) + 0xc) - 0x18);
            return;
        }
    }
    ((char*)XL_SingletonInstance_82459BD8())[4] = 0;
    XL_SingletonInstance_82458CB8();
    *(int*)(pThis + *(int*)(*(char**)(pThis - 0x18) + 0xc) + 0x74) = 1;
    *(int*)(pThis + *(int*)(*(char**)(pThis - 0x18) + 0xc) + 0x70) = 0;
    pThis[*(int*)(*(char**)(pThis - 0x18) + 0xc) + 0x6c] = 1;
}

// retail 8241C718: PROVISIONAL name; called through a virtual base (pThis - 0x20 holds the vbtable)
void XL_cSession_CreateSessionInfo_8241C718(char* pThis)
{
    char* pBase = pThis + *(int*)(*(char**)(pThis - 0x20) + 0xc);
    sub_8243B138(XL_SingletonInstance_82458858(), (unsigned __int64*)(pBase + 4));
    Live::Log(L"End creating session");
    cStandIn_8241DF40* pNew = new((eMemType)0x40, __FILE__, 0x12f)
        cStandIn_8241DF40(*(unsigned __int64*)(pThis + *(int*)(*(char**)(pThis - 0x20) + 0xc) + 4));
    char* pRef = pThis - 0x1c;
    sub_8245B9B8(pRef);
    *(cStandIn_8241DF40**)(pRef + 4) = pNew;
    if (pNew)
        ++pNew->m_nRefCount;
    XL_cSession_AdvanceCreateState_8241DC90(pThis + *(int*)(*(char**)(pThis - 0x20) + 0xc) - 0x20);
}

// retail 8241C7D0: PROVISIONAL name
void XL_cSession_CreateSessionRestart_8241C7D0(char* pThis)
{
    unsigned __int64* pSessionId = (unsigned __int64*)(pThis + 0x24);
    sub_8243B138(XL_SingletonInstance_82458858(), pSessionId);
    Live::Log(L"End creating session");
    char* pInstance = sub_8241C7FC_Instance();
    unsigned char bFlag = 0;
    if (sub_82418938(pInstance) == 2)
        bFlag = pInstance[0x40];
    if (bFlag && !pThis[0xa8])
    {
        cStandIn_8241DF40* pInfo = new((eMemType)0x40, __FILE__, 0x13c) cStandIn_8241DF40(*pSessionId);
        char* pRef = pThis + 0x98;
        sub_8245B9B8(pRef);
        *(cStandIn_8241DF40**)(pRef + 4) = pInfo;
        if (pInfo)
            ++pInfo->m_nRefCount;
        cStandIn_8241FE98* pRestart = new((eMemType)0x40, __FILE__, 0x13d) cStandIn_8241FE98(pSessionId);
        pRef = pThis + 0xa0;
        sub_8245B9B8(pRef);
        *(cStandIn_8241FE98**)(pRef + 4) = pRestart;
        if (pRestart)
            ++pRestart->m_nRefCount;
    }
    XL_cSession_AdvanceCreateState_8241DC90(pThis);
}

// retail 8241D780: PROVISIONAL name
void XL_cSession_DeleteSession_8241D780(char* pThis)
{
    XL_SingletonInstance_82458CB8();
    char* pSessions = XL_SingletonInstance_82459910();
    unsigned __int64* pSessionId = (unsigned __int64*)(pThis + 0x24);
    void* pMap = pSessions + 8;
    void* pIterator;
    sub_8244AD38(&pIterator, pMap, pSessionId);
    if (pIterator != *(void**)(pSessions + 0xC))
        sub_8244A908(&pIterator, pMap, pIterator);
    Live::Log(L"Begin deleting session");
    sub_8243B280(XL_SingletonInstance_82458858(), pSessionId);
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pThis + 0x68);
    memset(pOverlapped, 0, sizeof(XOVERLAPPED));
    DWORD dwResult = XSessionDelete(*(HANDLE*)(pThis + 0x20), pOverlapped);
    if (dwResult == ERROR_SUCCESS)
    {
        pThis[0x84] = 1;
        XL_cSession_AdvanceTeardownState_8241DD68(pThis);
    }
    else if (dwResult == ERROR_IO_PENDING)
    {
        pThis[0x84] = 0;
        XL_cSession_AdvanceTeardownState_8241DD68(pThis);
    }
    else
    {
        *(int*)(pThis + 0x88) = 0;
        *(int*)(pThis + 0x8C) = 1;
        ((char*)XL_SingletonInstance_82459BD8())[4] = 0;
        XL_SingletonInstance_82458CB8();
        pThis[0x84] = 1;
    }
}

// retail 8241F400: PROVISIONAL name; pPlayer holds a flag at +4 and the XUID at +8.
void XL_cSession_AddPlayer_8241F400(char* pThis, const char* pPlayer)
{
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pThis + 0x88);
    DWORD dwResult;
    bool bSuccess;
    if (*(const unsigned __int64*)(pPlayer + 8) == *(unsigned __int64*)(pThis + 0x68))
    {
        Live::Log(L"Start adding local player to session");
        *(DWORD*)(pThis + 0x78) = *(int*)(sub_823C65A0() + 0x10);
        *(BOOL*)(pThis + 0xA4) = FALSE;
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        dwResult = XSessionJoinLocal(*(HANDLE*)(pThis + 0x58), 1, (DWORD*)(pThis + 0x78), (BOOL*)(pThis + 0xA4), pOverlapped);
        bSuccess = dwResult == ERROR_SUCCESS;
    }
    else
    {
        Live::Log(L"Start adding remote player to session");
        *(XUID*)(pThis + 0x80) = *(const XUID*)(pPlayer + 8);
        *(BOOL*)(pThis + 0xA4) = FALSE;
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        dwResult = XSessionJoinRemote(*(HANDLE*)(pThis + 0x58), 1, (XUID*)(pThis + 0x80), (BOOL*)(pThis + 0xA4), pOverlapped);
        bSuccess = dwResult == ERROR_SUCCESS;
    }
    if (bSuccess)
        pThis[0xA8] = 1;
    else if (dwResult == ERROR_IO_PENDING)
        pThis[0xA8] = 0;
    else
    {
        pThis[0x74] = 1;
        *(int*)(pThis + 0x70) = 0;
        pThis[0xA8] = 1;
        return;
    }
    pThis[0xB4] = pPlayer[4];
    *(unsigned __int64*)(pThis + 0xB8) = *(const unsigned __int64*)(pPlayer + 8);
    *(int*)(pThis + 0x70) = 1;
}

// retail 8241F520: PROVISIONAL name
void XL_cSession_RemovePlayer_8241F520(char* pThis, const char* pPlayer)
{
    XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pThis + 0x88);
    DWORD dwResult;
    if (*(const unsigned __int64*)(pPlayer + 8) == *(unsigned __int64*)(pThis + 0x68))
    {
        Live::Log(L"Start removing local player from session");
        *(DWORD*)(pThis + 0x78) = *(int*)(sub_823C65A0() + 0x10);
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        dwResult = XSessionLeaveLocal(*(HANDLE*)(pThis + 0x58), 1, (DWORD*)(pThis + 0x78), pOverlapped);
    }
    else
    {
        Live::Log(L"Start removing remote player from session");
        *(XUID*)(pThis + 0x80) = *(const XUID*)(pPlayer + 8);
        memset(pOverlapped, 0, sizeof(XOVERLAPPED));
        dwResult = XSessionLeaveRemote(*(HANDLE*)(pThis + 0x58), 1, (XUID*)(pThis + 0x80), pOverlapped);
    }
    if (dwResult == ERROR_SUCCESS)
        pThis[0xA8] = 1;
    else if (dwResult == ERROR_IO_PENDING)
        pThis[0xA8] = 0;
    else
    {
        pThis[0x74] = 1;
        *(int*)(pThis + 0x70) = 0;
        pThis[0xA8] = 1;
        return;
    }
    pThis[0xB4] = pPlayer[4];
    *(unsigned __int64*)(pThis + 0xB8) = *(const unsigned __int64*)(pPlayer + 8);
    *(int*)(pThis + 0x70) = 2;
}

// one player of a session (PROVISIONAL names)
struct sSessionPlayer
{
    int m_Unknown00;
    bool m_bUnknown04;
    XUID m_xuid; // +0x08
};

__forceinline bool operator==(const sSessionPlayer& a, const sSessionPlayer& b)
{
    return a.m_xuid == b.m_xuid;
}

typedef std::deque<sSessionPlayer, Fun_Runtime::cAllocator<sSessionPlayer, eMem_XboxLive> > tSessionPlayers;

// retail 8241F630: PROVISIONAL name; completes the join or leave started on the player at +0xB0.
void XL_cSession_EndPlayerChange_8241F630(char* pThis)
{
    if (!pThis[0xA8])
    {
        XOVERLAPPED* pOverlapped = (XOVERLAPPED*)(pThis + 0x88);
        if (XHasOverlappedIoCompleted(pOverlapped) == FALSE)
            return;
        if (XGetOverlappedExtendedError(pOverlapped) != ERROR_SUCCESS)
        {
            pThis[0xA8] = 1;
            *(int*)(pThis + 0x70) = 0;
            pThis[0x74] = 1;
            return;
        }
    }
    tSessionPlayers& players = *(tSessionPlayers*)(pThis + 0x14);
    const sSessionPlayer& player = *(const sSessionPlayer*)(pThis + 0xB0);
    if (*(int*)(pThis + 0x70) == 2)
    {
        Live::Log(L"End removing player from session");
        players.erase(std::find(players.begin(), players.end(), player));
    }
    else if (*(int*)(pThis + 0x70) == 1)
    {
        Live::Log(L"End adding player to session");
        players.push_back(player);
    }
    ((void (*)(void*))(*(void***)pThis)[0x14 / 4])(pThis);
    *(int*)(pThis + 0x70) = 0;
}

extern int sub_8244B178(void* pContainer);
extern void sub_8241F1D0(char* pThis);

// retail 8241F0F0: PROVISIONAL name; forwards the container at +0x2C to sub_8244B178
int XL_cSession_PlayerContainerOp_8241F0F0(char* pThis)
{
    return sub_8244B178(pThis + 0x2c);
}

// retail 8241F188: PROVISIONAL name; called through the secondary base at +0xC4; dispatches on the change state at -0x54
void XL_cSession_UpdatePlayerChange_8241F188(char* pThis)
{
    if (g_bUnknown82DE2927)
        return;
    unsigned int nState = *(unsigned int*)(pThis - 0x54);
    if (nState < 1)
    {
        sub_8241F1D0(pThis - 0xc4);
        return;
    }
    if (nState == 1)
    {
        XL_cSession_EndPlayerChange_8241F630(pThis - 0xc4);
        return;
    }
    if (nState >= 3)
        return;
    XL_cSession_EndPlayerChange_8241F630(pThis - 0xc4);
}

// retail 8241FAA0: PROVISIONAL name; returns the byte at +0x16
unsigned char XL_cSession_GetFlag16_8241FAA0(char* pThis)
{
    return (unsigned char)pThis[0x16];
}

// PROVISIONAL name: stand-in for the pending operations a session holds; only the slots used here are known
struct cSessionTask
{
    virtual ~cSessionTask();
    virtual bool Unknown04();
    virtual bool Unknown08();
    virtual void Unknown0C();
    virtual void Unknown10();
};

__forceinline void ReleaseSessionHolder(char* pHolder)
{
    sub_8245B9B8(pHolder);
    *(void**)(pHolder + 4) = 0;
}

// sub-object reached through the virtual base (pThis - 0x20 holds the vbtable)
__forceinline char* SessionVirtualBase(char* pThis)
{
    return pThis + *(int*)(*(char**)(pThis - 0x20) + 0xC);
}

// retail 8241CFD8: PROVISIONAL name; tail-jump thunk to XL_cSession_AdvanceCreateState_8241DC90
void XL_cSession_Thunk_8241CFD8(void* pThis)
{
    XL_cSession_AdvanceCreateState_8241DC90(pThis);
}

// retail 8241CFE0: PROVISIONAL name
void XL_cSession_PollUpdate_8241CFE0(char* pThis)
{
    if (pThis[0x90])
    {
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 0x88) = 0x11;
        return;
    }
    if ((*(cSessionTask**)(pThis + 0x14))->Unknown04() && pThis[0x91])
        XL_cSession_AdvanceCreateState_8241DC90(pThis);
}

// retail 8241D160: PROVISIONAL name
void XL_cSession_PollTask_8241D160(char* pThis)
{
    if ((*(cSessionTask**)(SessionVirtualBase(pThis) - 4))->Unknown08())
    {
        (*(cSessionTask**)(SessionVirtualBase(pThis) - 4))->Unknown0C();
        XL_cSession_AdvanceCreateState_8241DC90(SessionVirtualBase(pThis) - 0x20);
    }
}

// retail 8241D558: PROVISIONAL name
void XL_cSession_CancelTask_8241D558(char* pThis)
{
    (*(cSessionTask**)(SessionVirtualBase(pThis) - 4))->Unknown10();
    ReleaseSessionHolder(pThis - 0x1C);
    XL_cSession_AdvanceTeardownState_8241DD68(SessionVirtualBase(pThis) - 0x20);
}

// retail 8241D688: PROVISIONAL name
void XL_cSession_FinishTask_8241D688(char* pThis)
{
    char* pTask = *(char**)(pThis + 0x1C);
    if (pTask[0x14] || ((cSessionTask*)pTask)->Unknown08())
    {
        ReleaseSessionHolder(pThis + 0x18);
        XL_cSession_AdvanceTeardownState_8241DD68(pThis);
    }
}

// retail 8241D708: PROVISIONAL name
void XL_cSession_FinishTask_8241D708(char* pThis)
{
    char* pTask = *(char**)(pThis + 0x14);
    if (pTask[0x74] || ((cSessionTask*)pTask)->Unknown04())
    {
        ReleaseSessionHolder(pThis + 0x10);
        XL_cSession_AdvanceTeardownState_8241DD68(pThis);
    }
}

// retail 8241D630: PROVISIONAL name; cancels the task and drops the restart info and listener
void XL_cSession_CancelRestart_8241D630(char* pThis)
{
    (*(cSessionTask**)(pThis + 0x1C))->Unknown10();
    ReleaseSessionHolder(pThis + 0x98);
    ReleaseSessionHolder(pThis + 0xA0);
    XL_cSession_AdvanceTeardownState_8241DD68(pThis);
}

// retail 8241D8F0: PROVISIONAL name; virtual-base adjustor thunk (vbtable at pThis - 0x10) to XL_cSession_RunStateMachine_8241D908 on the sub-object at +0x8C
void XL_cSession_Thunk_8241D8F0(char* pThis)
{
    XL_cSession_RunStateMachine_8241D908(pThis + (*(int**)(pThis - 0x10))[3] + 0x8c);
}

// retail 8241D700: PROVISIONAL name; tail-jump thunk to XL_cSession_AdvanceTeardownState_8241DD68
void XL_cSession_Thunk_8241D700(void* pThis)
{
    XL_cSession_AdvanceTeardownState_8241DD68(pThis);
}

// retail 8241DEB8: PROVISIONAL name; denies the pending session-restart request (restart object at +0xA4) if one is armed
void XL_cSession_DenyRestartRequest_8241DEB8(char* pThis)
{
    char* pRestart = *(char**)(pThis + 0xA4);
    if (pRestart == 0)
        return;
    if (pRestart[0x70] == 0)
        return;
    sub_82420528(pRestart);
}

// retail 8241DEE0: PROVISIONAL name; clears the armed flag of the restart object at +0xA4
void XL_cSession_ClearRestartArmed_8241DEE0(char* pThis)
{
    char* pRestart = *(char**)(pThis + 0xA4);
    if (pRestart == 0)
        return;
    if (pRestart[0x70] == 0)
        return;
    pRestart[0x70] = 0;
}

// retail 8241D270: PROVISIONAL name
void XL_cSession_PollTask_8241D270(char* pThis)
{
    if ((*(cSessionTask**)(pThis + 0x1C))->Unknown08())
    {
        (*(cSessionTask**)(pThis + 0x1C))->Unknown0C();
        XL_cSession_AdvanceCreateState_8241DC90(pThis);
    }
}

// retail 8241D1E8: PROVISIONAL name; as 8241D160, for the sub-object whose vbtable is at pThis - 0x18
void XL_cSession_PollTask_8241D1E8(char* pThis)
{
    char* pBase = pThis + *(int*)(*(char**)(pThis - 0x18) + 0xC);
    if ((*(cSessionTask**)(pBase + 4))->Unknown08())
    {
        (*(cSessionTask**)(pThis + *(int*)(*(char**)(pThis - 0x18) + 0xC) + 4))->Unknown0C();
        XL_cSession_AdvanceCreateState_8241DC90(pThis + *(int*)(*(char**)(pThis - 0x18) + 0xC) - 0x18);
    }
}


// retail 8241C460: PROVISIONAL name; the XSESSION_CREATE flags for a new session
unsigned int XL_cSession_RetCreateFlags_8241C460()
{
    unsigned int nFlags = 0x20;
    char* pList = *(char**)((char*)XL_SingletonInstance_82459848() + 0x54);
    if (*(int*)(pList + 0xC) == *(int*)(pList + 0x14))
        nFlags = 0x30;
    nFlags |= 0x400;
    if (sub_82459798(*(void**)((char*)XL_SingletonInstance_82459848() + 0x5C)) == 2)
        nFlags |= 0x200;
    if (sub_82459798(*(void**)((char*)XL_SingletonInstance_82459848() + 0x5C)) != 2)
        nFlags |= 8;
    return nFlags;
}

// retail 8241C4F0: PROVISIONAL name; session creation flags, falling back to 0x701 without an open connection
unsigned int XL_cSession_RetHostFlags_8241C4F0(const char* pThis)
{
    if (pThis[0xA8])
        return 0x701;
    int nNatType = XOnlineGetNatType();
    char* pPlayer = sub_823C65A0();
    unsigned char bAllowed = 0;
    if (sub_82418938(pPlayer) == 2)
        bAllowed = pPlayer[0x40];
    if (!bAllowed || nNatType == XONLINE_NAT_STRICT)
        return 0x701;
    unsigned int nFlags = 0x21;
    if (sub_82459798(*(void**)((char*)XL_SingletonInstance_82459848() + 0x5C)) == 2)
        nFlags = 0x221;
    if (sub_82459798(*(void**)((char*)XL_SingletonInstance_82459848() + 0x5C)) != 2)
        nFlags |= 8;
    return nFlags;
}

// retail 8241D4B0: PROVISIONAL name; clears a vector once the local player is idle
void XL_cSession_ClearPending_8241D4B0(char* pThis)
{
    if (*(int*)(XL_SingletonInstance_82458F58() + 8) != 0)
        return;
    char* pPlayer = sub_823C65A0();
    if (*(int*)(pPlayer + 8) != 0 || *(int*)(pPlayer + 0x20) != 0)
        return;
    char* pInstance = XL_SingletonInstance_82458F58();
    *(int*)(pInstance + 0x84) = 0;
    void** ppVector = (void**)(pInstance + 0x50);
    void* pResult;
    sub_8244E458(&pResult, ppVector, ppVector[1], ppVector[2]);
    XL_cSession_AdvanceTeardownState_8241DD68(pThis);
}

// retail 8241DE38: PROVISIONAL name; reads the name and 64-bit id of the current search result (+0xA4)
bool XL_cSession_GetResultInfo_8241DE38(const char* pThis, std::string& rName, unsigned __int64* pId)
{
    char* pInfo = *(char* const*)(pThis + 0xa4);
    if (pInfo && pInfo[0x70])
    {
        rName.assign(*(const std::string*)(pInfo + 0x74), 0, std::string::npos);
        *pId = *(const unsigned __int64*)(*(char* const*)(pThis + 0xa4) + 0x90);
        return true;
    }
    return false;
}

// retail 8241E080: PROVISIONAL name; deleting destructor of the QoS listener (vtable 820ACE34), releases the listen
char* XL_cSession_QosListenerDeletingDtor_8241E080(char* pThis, unsigned int nFlags)
{
    *(char**)pThis = Vtbl_820ACE34;
    XNetQosListen((const XNKID*)(pThis + 8), NULL, 0, 0, XNET_QOS_LISTEN_RELEASE);
    void* pData = *(void**)(pThis + 0x10);
    if (pData)
    {
        Fun_Runtime::cMemoryBlock block(pData, (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
        *(void**)(pThis + 0x10) = NULL;
    }
    *(char**)pThis = Vtbl_820E5958;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
    }
    return pThis;
}

// retail 8241E618: PROVISIONAL name; releases a QoS lookup's bandwidth and restarts its retry timer
void XL_cSession_QosLookupReset_8241E618(char* pThis)
{
    pThis[0x11] = 1;
    pThis[0x10] = 0;
    if (pThis[0x98])
    {
        pThis[0x98] = 0;
        XL_SingletonInstance_82458CB8();
    }
    g_nQosBitsInFlight -= 0x1000;
    unsigned __int64 nNow = Fun_Runtime::cTimer::GetTicks();
    *(int*)(pThis + 0xc) = 0;
    *(unsigned __int64*)(pThis + 0xa0) = nNow;
}

// retail 8241E690: PROVISIONAL name; true when the advertised version differs from this title's DLC and net version
bool XL_cSession_IsVersionMismatch_8241E690(const char* pThis)
{
    unsigned int nCaps = SaveGame::cDLC::RetInstance()->RetCapabilities();
    unsigned int nVersion = ((nCaps << 16) | 0x8000000) | (unsigned short)g_nNetVersion;
    return nVersion != *(const unsigned int*)(pThis + 0x48);
}

// retail 8241E1A0: PROVISIONAL name; starts a QoS lookup once the retry delay has passed and bandwidth allows
void XL_cSession_QosLookupStart_8241E1A0(char* pThis)
{
    if (*(unsigned __int64*)(pThis + 0xa0) != 0)
    {
        unsigned __int64 nNow = Fun_Runtime::cTimer::GetTicks();
        if (Fun_Runtime::cTimer::Ticks2Secs(nNow - *(unsigned __int64*)(pThis + 0xa0)) < g_af8207092C[0])
            return;
    }
    int nBits = g_nQosBitsInFlight + 0x1000;
    if ((unsigned int)nBits > 0x4000)
        return;
    g_nQosBitsInFlight = nBits;
    XL_SingletonInstance_82458CB8();
    XNQOS** ppQos = (XNQOS**)(pThis + 0x94);
    pThis[0x98] = 1;
    if (*ppQos)
        XNetQosRelease(*ppQos);
    *(void**)(pThis + 0x88) = pThis + 0x54;
    *(void**)(pThis + 0x8c) = pThis + 0x4c;
    *(void**)(pThis + 0x90) = pThis + 0x78;
    if (XNetQosLookup(1, (const XNADDR**)(pThis + 0x88), (const XNKID**)(pThis + 0x8c), (const XNKEY**)(pThis + 0x90),
            0, NULL, NULL, 8, 0x1000, 0, NULL, ppQos) != 0)
        XL_cSession_QosLookupReset_8241E618(pThis);
    else
        *(int*)(pThis + 0xc) = 1;
}

extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller
extern float g_fQosZero_820722DC;    // retail 820722DC
extern float g_fQosOne_820722CC;     // retail 820722CC
extern float g_fQosThreshold_82070428; // retail 82070428
extern float g_fQosWeight_8206F394;  // retail 8206F394
extern float g_fQosRttScale_820EE19C; // retail 820EE19C
extern float g_fQosBpsScale_820EE198; // retail 820EE198
extern float g_fQosFinalScale_820EE194; // retail 820EE194

static __forceinline float QosClamp01(float f)
{
    if (f < g_fQosZero_820722DC)
        return g_fQosZero_820722DC;
    if (f > g_fQosOne_820722CC)
        return g_fQosOne_820722CC;
    return f;
}

extern void XL_cSession_QosLookupFinish_8241E378(char* pThis);

// retail 8241E358: PROVISIONAL name; QoS lookup state dispatch (+0xC: 0 = start, 1 = finish)
void XL_cSession_QosLookupUpdate_8241E358(char* pThis)
{
    const unsigned nState = *(unsigned*)(pThis + 0xC);
    if (nState >= 1)
    {
        if (nState != 1)
            return;
        XL_cSession_QosLookupFinish_8241E378(pThis);
        return;
    }
    XL_cSession_QosLookupStart_8241E1A0(pThis);
}

// retail 8241E378: PROVISIONAL name; once the XNQOS lookup (this+0x94) has completed, reads the host's advertised data
// and scores the connection (packet loss, round trip time, up/down bandwidth)
void XL_cSession_QosLookupFinish_8241E378(char* pThis)
{
    XNQOS* pQos = *(XNQOS**)(pThis + 0x94);
    if (pQos->cxnqosPending > 0)
        return;
    const XNQOSINFO& info = pQos->axnqosinfo[0];
    if ((info.bFlags & XNET_XNQOSINFO_TARGET_DISABLED) || info.pbData == NULL || info.cbData == 0)
    {
        XL_cSession_QosLookupReset_8241E618(pThis);
        return;
    }
    SaveGame::cLoadStream stream(info.pbData, info.cbData);
    if (stream.StartChunk(NULL) != 0x17)
    {
        XL_cSession_QosLookupReset_8241E618(pThis);
        return;
    }
    stream.Read(pThis + 0x48, 4);
    stream.Read(pThis + 0x38, 4);
    stream.ReadString(*(Fun_Runtime::cString*)(pThis + 0x1c), 0);
    stream.Read(pThis + 0x40, 8);
    stream.EndChunk();
    sub_82299000(L"End getting QoS data");
    pQos = *(XNQOS**)(pThis + 0x94);
    const XNQOSINFO& result = pQos->axnqosinfo[0];
    float fLoss = g_fQosZero_820722DC;
    if (result.cProbesXmit != 0)
        fLoss = (float)result.cProbesRecv / (float)result.cProbesXmit;
    float fRtt = QosClamp01((float)((int)result.wRttMedInMsecs - 0x1e) * g_fQosRttScale_820EE19C);
    float fRttScore = g_fQosOne_820722CC - fRtt;
    float fUp = QosClamp01((float)(unsigned)(result.dwUpBitsPerSec - 0x3000) * g_fQosBpsScale_820EE198);
    float fDown = QosClamp01((float)(unsigned)(result.dwDnBitsPerSec - 0x3000) * g_fQosBpsScale_820EE198);
    float fScore = (fDown * g_fQosWeight_8206F394 + fUp * g_fQosWeight_8206F394 + fRttScore + fLoss) * g_fQosFinalScale_820EE194;
    *(float*)(pThis + 0x14) = fScore;
    if (!(fRttScore > g_fQosThreshold_82070428))
        *(float*)(pThis + 0x14) = g_fQosZero_820722DC;
    *(int*)(pThis + 0x18) = result.wRttMedInMsecs;
    XL_SingletonInstance_82458CB8();
    pThis[0x98] = 0;
    g_nQosBitsInFlight -= 0x1000;
    pThis[0x10] = 1;
    pThis[0x11] = 0;
    *(int*)(pThis + 0xc) = 2;
}

// retail 8241E2A8: PROVISIONAL name; destructor of the QoS lookup object (cUpdate at +0, ref-counted base at +4)
void XL_cSession_QosLookupDtor_8241E2A8(char* pThis)
{
    *(char**)pThis = Vtbl_820ACE38;
    *(char**)(pThis + 4) = Vtbl_820ACE40;
    if (*(XNQOS**)(pThis + 0x94))
        XNetQosRelease(*(XNQOS**)(pThis + 0x94));
    if (pThis[0x98])
        XL_SingletonInstance_82458CB8();
    if (*(int*)(pThis + 0xc) == 1)
        g_nQosBitsInFlight -= 0x1000;
    typedef std::string tString;
    ((tString*)(pThis + 0x1c))->~tString();
    *(char**)(pThis + 4) = Vtbl_820E5958;
    *(char**)pThis = Vtbl_820AC9CC;
    Live::cUpdateManager::Instance().Remove((Live::cUpdate*)pThis);
}

// PROVISIONAL name: network message stream (slot 1 writes, slot 2 reads)
class cStandIn_LiveStream
{
public:
    virtual ~cStandIn_LiveStream();
    virtual void Write(const void* pData, int nSize);
    virtual void Read(void* pData, int nSize);
};

// retail 8241EBB8: PROVISIONAL name; reads one player record
void XL_cSession_ReadPlayer_8241EBB8(sSessionPlayer* pPlayer, cStandIn_LiveStream* pStream)
{
    pStream->Read(&pPlayer->m_bUnknown04, 1);
    pStream->Read(&pPlayer->m_xuid, 8);
}

// retail 8241F7D0: PROVISIONAL name; reads a 64-bit id into +8
void XL_cSession_ReadId_8241F7D0(char* pThis, cStandIn_LiveStream* pStream)
{
    unsigned __int64 nId;
    pStream->Read(&nId, 8);
    *(unsigned __int64*)(pThis + 8) = nId;
}

// retail 8241F820: PROVISIONAL name; writes the 64-bit id at +8
void XL_cSession_WriteId_8241F820(const char* pThis, cStandIn_LiveStream* pStream)
{
    unsigned __int64 nId = *(const unsigned __int64*)(pThis + 8);
    pStream->Write(&nId, 8);
}

// retail 8241ECC0: PROVISIONAL name; true when the two player lists differ
bool XL_cSession_PlayerListsDiffer_8241ECC0(const char* pThis, const char* pOther)
{
    if (*(const int*)(pThis + 0x14) != *(const int*)(pOther + 0x14))
        return true;
    tSessionPlayers& players = *(tSessionPlayers*)(pThis + 4);
    for (tSessionPlayers::iterator it = players.begin(); it != players.end(); ++it)
    {
        if (!sub_8241EC28(pOther, &*it))
            return true;
    }
    return false;
}

// retail 8241F078: PROVISIONAL name
bool XL_cSession_PlayerListsMatch_8241F078(const char* pThis)
{
    if (g_bUnknown82DE2927)
        return true;
    if (*(const int*)(pThis + 0x70) != 0)
        return false;
    return !XL_cSession_PlayerListsDiffer_8241ECC0(pThis + 0x10, pThis + 0x28);
}

// retail 8241ED90: PROVISIONAL name; writes the player count and each record
void XL_cSession_WritePlayers_8241ED90(char* pThis, cStandIn_LiveStream* pStream)
{
    int nCount = *(int*)(pThis + 0x14);
    pStream->Write(&nCount, 4);
    tSessionPlayers& players = *(tSessionPlayers*)(pThis + 4);
    for (tSessionPlayers::iterator it = players.begin(); it != players.end(); ++it)
    {
        typedef void (*tWrite)(void*, cStandIn_LiveStream*);
        sSessionPlayer* pPlayer = &*it;
        (*(tWrite**)pPlayer)[1](pPlayer, pStream);
    }
}

// retail 8241EE50: PROVISIONAL name; reads the player list
void XL_cSession_ReadPlayers_8241EE50(char* pThis, cStandIn_LiveStream* pStream)
{
    unsigned int nCount;
    pStream->Read(&nCount, 4);
    tSessionPlayers& players = *(tSessionPlayers*)(pThis + 4);
    players.clear();
    while (*(unsigned int*)(pThis + 0x14) < nCount)
    {
        sSessionPlayer player;
        *(char**)&player.m_Unknown00 = Vtbl_820ACF70;
        pStream->Read(&player.m_bUnknown04, 1);
        pStream->Read(&player.m_xuid, 8);
        players.push_back(player);
    }
}

// retail 8241EA60: PROVISIONAL name; erases entries whose pending state has timed out
void XL_cSession_ExpireEntries_8241EA60(char* pThis)
{
    unsigned __int64 nNow = Fun_Runtime::cTimer::GetTicks();
    bool bErased;
    do
    {
        char* pHead = *(char**)(pThis + 8);
        void* pNode = *(void**)pHead;
        bErased = false;
        while (pNode != pHead)
        {
            char* pEntry = (char*)pNode;
            if (*(unsigned int*)(*(char**)(pEntry + 0x5c) + 8) == 1
                && Fun_Runtime::cTimer::Ticks2Secs(nNow - *(unsigned __int64*)(pEntry + 0x50)) > g_af82072DDC[0])
            {
                void* pNext;
                sub_8244A908(&pNext, pThis + 4, pNode);
                bErased = true;
                break;
            }
            sub_82570F68(&pNode);
        }
    } while (bErased);
}

// retail 8241F970: PROVISIONAL name; destructor of a state object with virtual bases (vbtable at +8)
void XL_cSession_StateDtor_8241F970(char* pThis)
{
    *(char**)pThis = Vtbl_820ACFB8;
    *(char**)(pThis + (*(int**)(pThis + 8))[1] + 8) = Vtbl_820ACFB0;
    int nOffset = (*(int**)(pThis + 8))[1];
    *(int*)(pThis + nOffset + 4) = nOffset - 0x64;
    void* pData = *(void**)(pThis + 0x40);
    if (pData)
    {
        Fun_Runtime::cMemoryBlock block(pData, (Fun_Runtime::eMemCtorType)0);
        block.Deallocate();
    }
    *(char**)pThis = Vtbl_820E5958;
}

// retail 8241EF00: PROVISIONAL name; constructor of the player-list state object (vtable 820ACF80, vbtable at +8)
char* XL_cSession_PlayerStateCtor_8241EF00(char* pThis, int nUnknown, const sSessionPlayer* pPlayer)
{
    *(char**)pThis = Vtbl_820ACF80;
    *(int*)(pThis + 4) = 0;
    *(char**)(pThis + (*(int**)(pThis + 8))[1] + 8) = Vtbl_820ACFA0;
    int nOffset = (*(int**)(pThis + 8))[1];
    *(int*)(pThis + nOffset + 4) = nOffset - 0xbc;
    for (int i = 0; i < 2; ++i)
    {
        char* pList = pThis + 0x10 + i * 0x18; // { vtbl, deque }
        memset(pList + 8, 0, 0x10);
        *(char**)pList = Vtbl_820ACF78;
    }
    *(int*)(pThis + 0x44) = 1;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x4c) = 1;
    *(int*)(pThis + 0x48) = 1;
    *(int*)(pThis + 0x50) = 2;
    *(int*)(pThis + 0x54) = 2;
    *(char**)(pThis + 0x60) = Vtbl_820ACF70;
    *(char**)(pThis + 0xb0) = Vtbl_820ACF70;
    *(int*)(pThis + 0x58) = nUnknown;
    pThis[0x64] = pPlayer->m_bUnknown04;
    *(unsigned __int64*)(pThis + 0x68) = pPlayer->m_xuid;
    *(int*)(pThis + 0x70) = 0;
    pThis[0x74] = 0;
    pThis[0xa8] = 1;
    return pThis;
}

// retail 82425078: PROVISIONAL name; slot count for the game type of the object at +0x40
DWORD XL_cSession_SlotCount_82425078(void* pThis)
{
    switch (sub_82459798(*(void**)((char*)pThis + 0x40)))
    {
    case 1:
    case 2:
    case 3:
    case 4:
        return 2;
    case 5:
    case 6:
    case 7:
        return 0x10;
    default:
        return 1;
    }
}

struct sPeerAddressData { unsigned char m_Data[0x24]; }; // XNADDR
struct sPeerKeyID { unsigned char ab[8]; };              // XNKID
extern int sub_82929400(const void* pXnAddr, const void* pKeyID, void* pInAddr); // XNetXnAddrToInAddr
extern void sub_829295F8(void* pHandle);
extern void* sub_82459568();
extern bool sub_8243F4F0(void* pManager);
extern bool g_bUnknown82DE3F1F;
extern char* g_pUnknown82DE3F3C;

// PROVISIONAL name: resolves a peer's secure address (+0x34) from its XNADDR (+5) and key ID (+0x29)
void XL_cSession_ResolvePeer_8243ADF0(char* pThis, const void* pXnAddr, const sPeerKeyID* pKeyID)
{
    memcpy(pThis + 5, pXnAddr, sizeof(sPeerAddressData));
    *(sPeerKeyID*)(pThis + 0x29) = *pKeyID;
    pThis[4] = sub_82929400(pThis + 5, pThis + 0x29, pThis + 0x34) == 0;
}

// PROVISIONAL name: releases the request handle at +0xC while the state is 1 or 2
void XL_cSession_Release_8243BF00(char* pThis)
{
    if ((unsigned)(*(int*)(pThis + 8) - 1) < 2)
    {
        sub_829295F8(*(void**)(pThis + 0xC));
        *(int*)(pThis + 8) = 3;
    }
}

// PROVISIONAL name
bool XL_cSession_CanStart_82442428()
{
    return sub_8243F4F0(sub_82459568()) && !g_bUnknown82DE3F1F && g_pUnknown82DE3F3C
        && *(int*)(g_pUnknown82DE3F3C + 0x1320) != 0;
}

extern void* XL_SingletonInstance_82458858();
extern bool sub_8243AEF8(void* pManager, const char* pSessionInfo);
extern int sub_829293E0(const void* pKeyID, const void* pKey); // XNetRegisterKey
extern char* sub_82445AA8(void* pMap, const class XL_cPeerAddress& key); // std::map operator[]

// PROVISIONAL name: a registered peer's address, built from an XSESSION_INFO
// (session ID at +0, host XNADDR at +8, key exchange key at +0x2C)
class XL_cPeerAddress
{
public:
    XL_cPeerAddress(const char* pSessionInfo, bool bRegister);
    virtual ~XL_cPeerAddress()
    {
        if (m_bValid)
            m_bValid = false;
    }
    XL_cPeerAddress& operator=(const XL_cPeerAddress& other);

    bool m_bValid;                    // +4
    sPeerAddressData m_Address;       // +5
    sPeerKeyID m_KeyID;               // +0x29
    unsigned long m_InAddr;           // +0x34
};

XL_cPeerAddress::XL_cPeerAddress(const char* pSessionInfo, bool bRegister)
{
    if (bRegister)
    {
        char* pManager = (char*)XL_SingletonInstance_82458858();
        if (!sub_8243AEF8(pManager, pSessionInfo))
        {
            sub_829293E0(pSessionInfo, pSessionInfo + 0x2C);
            *(int*)(sub_82445AA8(pManager + 4, XL_cPeerAddress(pSessionInfo, false)) + 0x10) = 1;
        }
    }
    XL_cSession_ResolvePeer_8243ADF0((char*)this, pSessionInfo + 8, (const sPeerKeyID*)pSessionInfo);
}

XL_cPeerAddress& XL_cPeerAddress::operator=(const XL_cPeerAddress& other)
{
    if (!other.m_bValid)
    {
        m_bValid = other.m_bValid;
    }
    else
    {
        m_bValid = true;
        m_InAddr = other.m_InAddr;
        m_Address = other.m_Address;
        m_KeyID = other.m_KeyID;
    }
    return *this;
}

extern void sub_8244BFE8(char** ppNode); // std::map iterator increment
extern int sub_82418938(void* pInstance);
struct sSessionRequest
{
    __int64 m_Unknown00;
    char* m_pOwner;
    int m_Unknown0C;
};
extern void sub_82449DC8(void* pQueue, const sSessionRequest& request);

// PROVISIONAL name: is there a registered peer with this session's host address in a live state?
bool XL_cSession_HasPeer_8243AEF8(char* pManager, const char* pSessionInfo)
{
    char* pHead = *(char**)(pManager + 8);
    for (char* pNode = *(char**)pHead; pNode != pHead; sub_8244BFE8(&pNode))
    {
        const XL_cPeerAddress& peer = *(const XL_cPeerAddress*)(pNode + 0xC);
        bool same = peer.m_bValid && memcmp(&peer.m_Address, pSessionInfo + 8, sizeof(sPeerAddressData)) == 0;
        if (same && *(int*)(pNode + 0x54) != 0)
            return true;
    }
    return false;
}

// PROVISIONAL name
bool XL_cSession_IsReady_8243F4F0(char* pThis)
{
    if (sub_82418938(sub_823C65A0()) == 0)
        return false;
    if (!g_pUnknown82DE3F3C)
        pThis[0x120] = 0;
    if (pThis[0x120])
        return false;
    if (!pThis[0x20])
    {
        sSessionRequest request;
        request.m_Unknown00 = 0;
        request.m_Unknown0C = 0;
        request.m_pOwner = pThis + 4;
        sub_82449DC8(pThis + 0x50, request);
        pThis[0x20] = 1;
        return false;
    }
    return *(int*)(pThis + 0x1C) != 0;
}

extern const int g_aUnknown82070C10[];

struct sSessionIdEntry { int m_Unknown00; char* m_pObject; };

// PROVISIONAL name: the object registered for a slot type (its ID is at +8)
char* XL_cSession_FindObject_82442658(void* pUnused, int nType)
{
    int id = g_aUnknown82070C10[nType];
    sSessionIdEntry* pEntry = *(sSessionIdEntry**)(*(char**)((char*)sub_82459568() + 0x1C) + 0xC);
    for (; pEntry != *(sSessionIdEntry**)(*(char**)((char*)sub_82459568() + 0x1C) + 0x10); ++pEntry)
    {
        if (*(int*)(pEntry->m_pObject + 8) == id)
            return pEntry->m_pObject;
    }
    return 0;
}

// retail 8241D068 - PROVISIONAL name: if the object at +0x1C reports ready (vtbl+8), run its vtbl+0x14 when the singleton list at +0x54 is empty, then refresh.
void XL_cSession_Refresh_8241D068(char* pThis)
{
    typedef char (*tReadyVirtual)(void* pObj);
    typedef void (*tRunVirtual)(void* pObj, void* pOut);
    char* pObj = *(char**)(pThis + 0x1C);
    if (((tReadyVirtual)(*(void***)pObj)[8 / 4])(pObj) != 0)
    {
        char* pList = *(char**)((char*)XL_SingletonInstance_82459848() + 0x54);
        if (*(int*)(pList + 0xC) == *(int*)(pList + 0x14))
        {
            char aOut[16];
            pObj = *(char**)(pThis + 0x1C);
            ((tRunVirtual)(*(void***)pObj)[0x14 / 4])(pObj, aOut);
        }
        XL_cSession_AdvanceCreateState_8241DC90(pThis);
    }
}

#include "../savegame/cSaveStream.h"
extern Fun_Runtime::cString* sub_82424FF8(Fun_Runtime::cString* pOut, void* pSrc);   // copy-construct string
extern unsigned MapErrorCode(int a, int c);                                         // retail 82744B50
extern void sub_8254D558(SaveGame::cSaveStream* pStream);                           // finalise chunk (checksum/sizes)
extern int sub_82929480(void* pDst, void* pBuf, unsigned int nSize, int a, int nType);
extern unsigned char g_QosVersionLo_82DE25DC[4];                                    // +2 = net version halfword
extern char Vtbl_820ACE34[];

// retail 8241E6F0 (PROVISIONAL name): writes the QoS payload (version, session id, name, XUID) into a chunk 0x17 stream.
void XL_cSession_WriteQosPayload_8241E6F0(void* pDummy, SaveGame::cSaveStream* pStream)
{
    unsigned int nCaps = SaveGame::cDLC::RetInstance()->RetCapabilities();
    unsigned int nVersion = (nCaps << 16) | 0x8000000 | *(unsigned short*)(g_QosVersionLo_82DE25DC + 2);
    pStream->WriteValue<unsigned int>(nVersion);
    unsigned int nId = sub_82459798(*(void**)((char*)XL_SingletonInstance_82459848() + 0x44));
    pStream->WriteValue<unsigned int>(nId);
    {
        Fun_Runtime::cString sName;
        sub_82424FF8(&sName, (char*)XL_SingletonInstance_82459848() + 4 + 0xE4);
        pStream->WriteString(sName);
    }
    unsigned __int64 nXuid = 0;
    if (MapErrorCode(*(int*)(sub_823C65A0() + 0x10), (int)&nXuid) != 0)
        nXuid = 0;
    pStream->WriteUInt64(nXuid);
}

// retail 8241DF40 (PROVISIONAL name): QoS listen object ctor; serialises the payload and registers it (type 0xD).
char* XL_cSession_BeginListenQos_8241DF40(char* pThis, unsigned __int64 nKey)
{
    *(unsigned __int64*)(pThis + 8) = nKey;
    *(char**)pThis = Vtbl_820ACE34;
    *(int*)(pThis + 4) = 0;
    sub_82299000(L"Begin listening for QoS requests");
    SaveGame::cSaveStream stream;
    stream.StartChunk(0x17);
    XL_cSession_WriteQosPayload_8241E6F0(pThis, &stream);
    sub_8254D558(&stream);
    unsigned int nSize = stream.m_pBuffer ? stream.m_nTotalSize : 0;
    char* pDst = (char*)Fun_Runtime::AllocateNormal(nSize, 0x10, (eMemType)0);
    *(char**)(pThis + 0x10) = pDst;
    memcpy(pDst, stream.m_pBuffer, stream.m_pBuffer ? stream.m_nTotalSize : 0);
    sub_82929480(pThis + 8, *(void**)(pThis + 0x10), stream.m_pBuffer ? stream.m_nTotalSize : 0, 0, 0xD);
    return pThis;
}

// ---- virtual-base adjustor thunks (vtables 820ACFA0 / 820ACFB0; PROVISIONAL names): this -= vbase offset stored at this[-1], then tail-call ----
extern char* LiveUpdateDeletingDtor_8241F760(char* pThis, unsigned flags);
extern char* LiveUpdateDeletingDtor_8241F900(char* pThis, unsigned flags);
extern void sub_8241F188(char* pThis);
extern void XL_cSessionState_Poll_8241FAA8(char* pBase);

// retail 8245D6A0: vtable 820ACFA0 slot 0
char* XL_cSession_Slot0_8245D6A0(char* pThis, unsigned flags)
{
    return LiveUpdateDeletingDtor_8241F760(pThis - *(int*)(pThis - 4) - 0xC4, flags);
}

// retail 8245D828: vtable 820ACFA0 slot 1
void XL_cSession_Slot1_8245D828(char* pThis)
{
    sub_8241F188(pThis - *(int*)(pThis - 4));
}

// retail 8245D640: vtable 820ACFB0 slot 0
char* XL_cSession_Slot0_8245D640(char* pThis, unsigned flags)
{
    return LiveUpdateDeletingDtor_8241F900(pThis - *(int*)(pThis - 4) - 0x6C, flags);
}

// retail 8245D8A0: vtable 820ACFB0 slot 1
void XL_cSession_Slot1_8245D8A0(char* pThis)
{
    XL_cSessionState_Poll_8241FAA8(pThis - *(int*)(pThis - 4));
}

struct sPairIterator // PROVISIONAL name (same layout as in utility/XL_U_cRefPtr.cpp)
{
    sPairIterator() {}
    sPairIterator(const sPairIterator& o) : m_n0(o.m_n0), m_n4(o.m_n4) {}
    int m_n0;
    int m_n4;
};
extern sPairIterator PairIterator_FindIf_82459C80(sPairIterator* pFirst, sPairIterator* pLast, void* pValue); // defined in utility/XL_U_cRefPtr.cpp
extern sPairIterator sub_82450568(void* pContainer, sPairIterator* pFirst, sPairIterator* pLast);            // retail 82450568 (range removal)

// retail 8241F0F8: vtable 820ACF80 slot 3 - finds pValue in the pair container at +0x2c and removes that single element.
void XL_cSession_Slot3_8241F0F8(char* pThis, void* pValue)
{
    char* pContainer = pThis + 0x2C;
    sPairIterator first;
    first.m_n0 = (int)pContainer;
    first.m_n4 = *(int*)(pContainer + 0xC);
    sPairIterator last;
    last.m_n0 = (int)pContainer;
    last.m_n4 = *(int*)(pContainer + 0x10) + *(int*)(pContainer + 0xC);
    sPairIterator found = PairIterator_FindIf_82459C80(&first, &last, pValue);
    sPairIterator a;
    a.m_n0 = found.m_n0;
    a.m_n4 = found.m_n4;
    sPairIterator b;
    b.m_n0 = found.m_n0;
    b.m_n4 = found.m_n4 + 1;
    sub_82450568(pContainer, &a, &b);
}

extern void sub_82450988(void* pDeque); // retail 82450988 (std::deque<void*>::_Tidy)

// retail 8241EFD8: PROVISIONAL name; destructor body of the player-list state object (vtable 820ACF80): fixes up the virtual base, tidies both deques, installs the root vtable.
void XL_cSession_PlayerStateDtor_8241EFD8(char* pThis)
{
    *(char**)pThis = Vtbl_820ACF80;
    *(char**)(pThis + (*(int**)(pThis + 8))[1] + 8) = Vtbl_820ACFA0;
    int nOffset = (*(int**)(pThis + 8))[1];
    *(int*)(pThis + nOffset + 4) = nOffset - 0xbc;
    char* pA = pThis + 0x28;
    sub_82450988(pA ? pA + 4 : 0);
    char* pB = pThis + 0x10;
    sub_82450988(pB ? pB + 4 : 0);
    *(char**)pThis = Vtbl_820E5958;
}

// retail 8241F868: PROVISIONAL name; constructor of the state object destroyed by 8241F970 (vtable 820ACFB8, vbtable at +8).
char* XL_cSession_StateCtor_8241F868(char* pThis, int nValue)
{
    *(char**)pThis = Vtbl_820ACFB8;
    *(int*)(pThis + 4) = 0;
    *(char**)(pThis + (*(int**)(pThis + 8))[1] + 8) = Vtbl_820ACFB0;
    int nOffset = (*(int**)(pThis + 8))[1];
    *(int*)(pThis + nOffset + 4) = nOffset - 0x64;
    *(int*)(pThis + 0x20) = 1;
    *(int*)(pThis + 0x1C) = 3;
    *(int*)(pThis + 0x28) = 1;
    *(int*)(pThis + 0x24) = 4;
    *(int*)(pThis + 0x30) = 1;
    *(int*)(pThis + 0x2C) = 5;
    *(int*)(pThis + 0x34) = nValue;
    pThis[0x48] = 1;
    pThis[0x18] = 0;
    pThis[0x17] = 0;
    pThis[0x16] = 0;
    pThis[0x15] = 0;
    *(int*)(pThis + 0x40) = 0;
    pThis[0x14] = 0;
    *(int*)(pThis + 0x10) = 0;
    return pThis;
}

extern void Live_cUpdate_Ctor_8243C318(void* pThis); // Live::cUpdate::cUpdate (retail 8243C318)

// retail 8241C8F0: PROVISIONAL name; called through a virtual base (pThis - 0x20 holds the vbtable). Builds the
// session state object (0x70 B, vtable 820ACFB8) and the player-list state object (0xC8 B, vtable 820ACF80), stores
// each in its reference slot (base-8, base-0x10), then hands the local player to the object in slot base-0xC.
void XL_cSession_CreateStates_8241C8F0(char* pThis)
{
    unsigned __int64 nXuid = 0;
    unsigned __int64 nSelf = 0;
    if (MapErrorCode(*(int*)(sub_823C65A0() + 0x10), (int)&nXuid) == 0)
        nSelf = nXuid;
    sSessionPlayer player;
    *(char**)&player.m_Unknown00 = Vtbl_820ACF70;
    player.m_bUnknown04 = true;
    player.m_xuid = nSelf;

    char* pBase = pThis + (*(int**)(pThis - 0x20))[3];

    char* pState = (char*)operator new(0x70, (eMemType)0x40, __FILE__, 0x146);
    if (pState)
    {
        char* pVbSrc = *(char**)(pBase - 0);
        *(char**)(pState + 8) = Vtbl_820ACFE8;
        Live_cUpdate_Ctor_8243C318(pState + 0x6c);
        XL_cSession_StateCtor_8241F868(pState, (int)pVbSrc);
        *(char**)pState = Vtbl_820ACFB8;
        *(char**)(pState + (*(int**)(pState + 8))[1] + 8) = Vtbl_820ACFB0;
        int nOff = (*(int**)(pState + 8))[1];
        *(int*)(pState + nOff + 4) = nOff - 0x64;
    }
    char* pSlot = pBase - 8;
    sub_8245B9B8(pSlot);
    *(char**)(pSlot + 4) = pState;
    if (pState)
        ++*(int*)(pState + 4);

    char* pPlayers = (char*)operator new(0xC8, (eMemType)0x40, __FILE__, 0x147);
    if (pPlayers)
    {
        char* pVbSrc = *(char**)(pBase - 0);
        *(char**)(pPlayers + 8) = Vtbl_820ACF98;
        Live_cUpdate_Ctor_8243C318(pPlayers + 0xc4);
        XL_cSession_PlayerStateCtor_8241EF00(pPlayers, (int)pVbSrc, &player);
        *(char**)pPlayers = Vtbl_820ACF80;
        *(char**)(pPlayers + (*(int**)(pPlayers + 8))[1] + 8) = Vtbl_820ACFA0;
        int nOff = (*(int**)(pPlayers + 8))[1];
        *(int*)(pPlayers + nOff + 4) = nOff - 0xbc;
    }
    pSlot = pBase - 0x10;
    sub_8245B9B8(pSlot);
    *(char**)(pSlot + 4) = pPlayers;
    if (pPlayers)
        ++*(int*)(pPlayers + 4);

    void* pTarget = *(void**)(pBase - 0xC);
    (*(void (***)(void*, void*))pTarget)[2](pTarget, &player);
    XL_cSession_AdvanceCreateState_8241DC90(pBase - 0x20);
}

extern int sub_82929400(void* pA, void* pB, int* pOut);
extern unsigned int sub_82929470(int nValue);

// retail 8241CB10: PROVISIONAL name; called through a virtual base (pThis - 0x18 holds the vbtable). Same state-object
// construction as 8241C8F0, run once the result of sub_82929400 maps (sub_82929470) to the value 2; values 0/1 do
// nothing, anything else records failure (+0x74 = 1, +0x70 = 0).
void XL_cSession_CreateStates_8241CB10(char* pThis)
{
    int nResult = 0;
    char* pBase = pThis + (*(int**)(pThis - 0x18))[3];
    if (pBase[0x78] != 0)
    {
        XL_SingletonInstance_82458CB8();
        *(int*)(pBase + 0x70) = 0x13;
        return;
    }
    if (sub_82929400(pBase + 0x14, pBase + 0xC, &nResult) == 0)
    {
        unsigned int nKind = sub_82929470(nResult);
        if (nKind <= 3)
        {
            if (nKind < 2)
                return;
            if (nKind == 2)
            {
                unsigned __int64 nXuid = 0;
                unsigned __int64 nSelf = 0;
                if (MapErrorCode(*(int*)(sub_823C65A0() + 0x10), (int)&nXuid) == 0)
                    nSelf = nXuid;
                sSessionPlayer player;
                *(char**)&player.m_Unknown00 = Vtbl_820ACF70;
                player.m_bUnknown04 = false;
                player.m_xuid = nSelf;

                char* pState = (char*)operator new(0x70, (eMemType)0x40, __FILE__, 0x17d);
                if (pState)
                {
                    int nSrc = *(int*)(pBase + 8);
                    *(char**)(pState + 8) = Vtbl_820ACFE8;
                    Live_cUpdate_Ctor_8243C318(pState + 0x6c);
                    XL_cSession_StateCtor_8241F868(pState, nSrc);
                    *(char**)pState = Vtbl_820ACFB8;
                    *(char**)(pState + (*(int**)(pState + 8))[1] + 8) = Vtbl_820ACFB0;
                    int nOff = (*(int**)(pState + 8))[1];
                    *(int*)(pState + nOff + 4) = nOff - 0x64;
                }
                char* pSlot = pBase;
                sub_8245B9B8(pSlot);
                *(char**)(pSlot + 4) = pState;
                if (pState)
                    ++*(int*)(pState + 4);

                char* pPlayers = (char*)operator new(0xC8, (eMemType)0x40, __FILE__, 0x17e);
                if (pPlayers)
                {
                    int nSrc = *(int*)(pBase + 8);
                    *(char**)(pPlayers + 8) = Vtbl_820ACF98;
                    Live_cUpdate_Ctor_8243C318(pPlayers + 0xc4);
                    XL_cSession_PlayerStateCtor_8241EF00(pPlayers, nSrc, &player);
                    *(char**)pPlayers = Vtbl_820ACF80;
                    *(char**)(pPlayers + (*(int**)(pPlayers + 8))[1] + 8) = Vtbl_820ACFA0;
                    int nOff = (*(int**)(pPlayers + 8))[1];
                    *(int*)(pPlayers + nOff + 4) = nOff - 0xbc;
                }
                pSlot = pBase - 8;
                sub_8245B9B8(pSlot);
                *(char**)(pSlot + 4) = pPlayers;
                if (pPlayers)
                    ++*(int*)(pPlayers + 4);

                void* pTarget = *(void**)(pBase - 4);
                (*(void (***)(void*, void*))pTarget)[2](pTarget, &player);
                XL_cSession_AdvanceCreateState_8241DC90(pBase - 0x18);
                return;
            }
        }
    }
    ((char*)XL_SingletonInstance_82459BD8())[4] = 0;
    XL_SingletonInstance_82458CB8();
    *(int*)(pBase + 0x74) = 1;
    *(int*)(pBase + 0x70) = 0;
}

// retail 8241CDF8: PROVISIONAL name; non-virtual variant of 8241C8F0 (state vtable 820ACFD0, slots at +0x18/+0x10,
// target object at +0x14, source value at +0x20).
void XL_cSession_CreateStates_8241CDF8(char* pThis)
{
    unsigned __int64 nXuid = 0;
    unsigned __int64 nSelf = 0;
    if (MapErrorCode(*(int*)(sub_823C65A0() + 0x10), (int)&nXuid) == 0)
        nSelf = nXuid;
    sSessionPlayer player;
    *(char**)&player.m_Unknown00 = Vtbl_820ACF70;
    player.m_bUnknown04 = true;
    player.m_xuid = nSelf;

    char* pState = (char*)operator new(0x70, (eMemType)0x40, __FILE__, 0x18b);
    if (pState)
    {
        int nSrc = *(int*)(pThis + 0x20);
        *(char**)(pState + 8) = Vtbl_820ACFE8;
        Live_cUpdate_Ctor_8243C318(pState + 0x6c);
        XL_cSession_StateCtor_8241F868(pState, nSrc);
        *(char**)pState = Vtbl_820ACFD0;
        *(char**)(pState + (*(int**)(pState + 8))[1] + 8) = Vtbl_820ACFB0;
        int nOff = (*(int**)(pState + 8))[1];
        *(int*)(pState + nOff + 4) = nOff - 0x64;
    }
    char* pSlot = pThis + 0x18;
    sub_8245B9B8(pSlot);
    *(char**)(pSlot + 4) = pState;
    if (pState)
        ++*(int*)(pState + 4);

    char* pPlayers = (char*)operator new(0xC8, (eMemType)0x40, __FILE__, 0x18c);
    if (pPlayers)
    {
        int nSrc = *(int*)(pThis + 0x20);
        *(char**)(pPlayers + 8) = Vtbl_820ACF98;
        Live_cUpdate_Ctor_8243C318(pPlayers + 0xc4);
        XL_cSession_PlayerStateCtor_8241EF00(pPlayers, nSrc, &player);
        *(char**)pPlayers = Vtbl_820ACF80;
        *(char**)(pPlayers + (*(int**)(pPlayers + 8))[1] + 8) = Vtbl_820ACFA0;
        int nOff = (*(int**)(pPlayers + 8))[1];
        *(int*)(pPlayers + nOff + 4) = nOff - 0xbc;
    }
    pSlot = pThis + 0x10;
    sub_8245B9B8(pSlot);
    *(char**)(pSlot + 4) = pPlayers;
    if (pPlayers)
        ++*(int*)(pPlayers + 4);

    void* pTarget = *(void**)(pThis + 0x14);
    (*(void (***)(void*, void*))pTarget)[2](pTarget, &player);
    XL_cSession_AdvanceCreateState_8241DC90(pThis);
}

// ---- adjustor thunks (PROVISIONAL names): this -= N, tail-call the XL_cSession member ----
// retail 8241DF38
unsigned int XL_cSession_Thunk_8241DF38(char* pThis)
{
    return XL_cSession_RetCreateFlags_8241C460();
}

// retail 8260F2A8
void XL_cSession_Thunk_8260F2A8(char* pThis)
{
    XL_cSession_CancelTask_8241D558(pThis - 8);
}

// retail 8241DC90: PROVISIONAL name; advances the session-creation state at +0x88 by one step (states 1..0xB)
void XL_cSession_AdvanceCreateState_8241DC90(void* pThis)
{
    char* p = (char*)pThis;
    switch (*(int*)(p + 0x88))
    {
    case 1:  *(int*)(p + 0x88) = 2;  return;
    case 2:  *(int*)(p + 0x88) = 3;  return;
    case 3:  *(int*)(p + 0x88) = 4;  return;
    case 4:  *(int*)(p + 0x88) = 5;  return;
    case 5:  *(int*)(p + 0x88) = 6;  return;
    case 6:  *(int*)(p + 0x88) = 7;  return;
    case 7:  *(int*)(p + 0x88) = 8;  return;
    case 8:  *(int*)(p + 0x88) = 9;  return;
    case 9:  *(int*)(p + 0x88) = 10; return;
    case 10: *(int*)(p + 0x88) = 0xB; return;
    case 0xB: *(int*)(p + 0x88) = 0xC; return;
    default: return;
    }
}

// retail 8241DD68: PROVISIONAL name; advances the teardown/restart state at +0x88; state 0x15 resets it to 0 and clears the busy flag at +0x90
void XL_cSession_AdvanceTeardownState_8241DD68(void* pThis)
{
    char* p = (char*)pThis;
    switch (*(int*)(p + 0x88))
    {
    case 0xC:  *(int*)(p + 0x88) = 0xD;  return;
    case 0xD:  *(int*)(p + 0x88) = 0xE;  return;
    case 0xE:  *(int*)(p + 0x88) = 0x11; return;
    case 0xF:  *(int*)(p + 0x88) = 0x10; return;
    case 0x10: *(int*)(p + 0x88) = 0x13; return;
    case 0x11: *(int*)(p + 0x88) = 0x12; return;
    case 0x12: *(int*)(p + 0x88) = 0xF;  return;
    case 0x13: *(int*)(p + 0x88) = 0x14; return;
    case 0x14: *(int*)(p + 0x88) = 0x15; return;
    case 0x15:
        *(char*)(p + 0x90) = 0;
        *(int*)(p + 0x88) = 0;
        return;
    default: return;
    }
}

// retail 8241D2D8: PROVISIONAL name; when the sub-object at +0x1C is ready, collects the 64-bit ids from the deque at +0x14
// (entries with a non-zero flag at +4 contribute the id at +8) into a vector, submits it, then advances the state.
void XL_cSession_SubmitPending_8241D2D8(char* pThis)
{
    if (*(char*)(pThis + 0x90) != 0)
    {
        XL_SingletonInstance_82458CB8();
        *(int*)(pThis + 0x88) = 0xF;
        return;
    }
    if (!(*(bool (**)(void*))(**(int**)(pThis + 0x1C) + 8))(*(void**)(pThis + 0x1C)))
        return;
    if (!(*(bool (**)(void*))(**(int**)(pThis + 0x1C) + 4))(*(void**)(pThis + 0x1C)))
        return;

    unsigned __int64 nFirst = 0; // ORIGINAL BUG: reads an uninitialised stack slot when the deque is empty or the first entry has a zero flag
    int vec[3] = { 0, 0, 0 };
    char* pDeque = *(char**)(pThis + 0x14);
    for (unsigned int i = 0; i < *(unsigned int*)(*(char**)(pThis + 0x14) + 0x3C); ++i)
    {
        pDeque = *(char**)(pThis + 0x14);
        unsigned int cap = *(unsigned int*)(pDeque + 0x34);
        unsigned int idx = *(unsigned int*)(pDeque + 0x38) + i;
        if (cap <= idx)
            idx -= cap;
        char* pEntry = ((char**)*(char**)(pDeque + 0x30))[idx];
        if (*(char*)(pEntry + 4) != 0)
        {
            nFirst = *(unsigned __int64*)(pEntry + 8);
        }
        else
        {
            unsigned __int64 nVal = *(unsigned __int64*)(pEntry + 8);
            sub_82446AB0(vec, &nVal);
        }
    }
    char* pInst = (char*)XL_SingletonInstance_82459848();
    int a = *(int*)(*(char**)(pInst + 0x54) + 0xC);
    int b = *(int*)(*(char**)(pInst + 0x54) + 0x14);
    sub_82433B78(XL_SingletonInstance_82459218(), *(int*)(pThis + 0x20), nFirst, vec, a == b);
    XL_SingletonInstance_82458CB8();
    XL_cSession_AdvanceCreateState_8241DC90(pThis);
    sub_821FF1D0(vec);
}

// retail 8241D908: PROVISIONAL name; session state-machine tick, called through a virtual base (pThis = object + 0x9C):
// dispatches the state at pThis-0x14 to virtual slot 0xC + 4*(state-1) (0x38 + 4*(state-0xD) from state 0xD) of the outer object.
void XL_cSession_RunStateMachine_8241D908(char* pThis)
{
    char* pBase = pThis - 0x9C;
    int* pVt = *(int**)pBase;
    if (*(char*)(pThis - 0x18) == 0)
    {
        if (*(int*)(pThis - 0x34) == 0x3E5)
            return;
        if (sub_82744570() != 0)
        {
            *(int*)(pThis - 0x10) = 1;
            *(int*)(pThis - 0x14) = 0;
            *((char*)XL_SingletonInstance_82459BD8() + 4) = 0;
            XL_SingletonInstance_82458CB8();
        }
        *(char*)(pThis - 0x18) = 1;
    }
    if (*(char**)(pThis - 0x88) != 0 && *(char*)(*(char**)(pThis - 0x88) + 0x74) != 0)
        *(int*)(pThis - 0x10) = 1;
    if (*(char**)(pThis - 0x80) != 0 && *(char*)(*(char**)(pThis - 0x80) + 0x14) != 0)
        *(int*)(pThis - 0x10) = 1;
    switch (*(int*)(pThis - 0x14))
    {
    case 1: (*(void (**)(char*))(*pVt + 0xC))(pBase); return;
    case 2: (*(void (**)(char*))(*pVt + 0x10))(pBase); return;
    case 3: (*(void (**)(char*))(*pVt + 0x14))(pBase); return;
    case 4: (*(void (**)(char*))(*pVt + 0x18))(pBase); return;
    case 5: (*(void (**)(char*))(*pVt + 0x1C))(pBase); return;
    case 6: (*(void (**)(char*))(*pVt + 0x20))(pBase); return;
    case 7: (*(void (**)(char*))(*pVt + 0x24))(pBase); return;
    case 8: (*(void (**)(char*))(*pVt + 0x28))(pBase); return;
    case 9: (*(void (**)(char*))(*pVt + 0x2C))(pBase); return;
    case 10: (*(void (**)(char*))(*pVt + 0x30))(pBase); return;
    case 11: (*(void (**)(char*))(*pVt + 0x34))(pBase); return;
    case 13: (*(void (**)(char*))(*pVt + 0x38))(pBase); return;
    case 14: (*(void (**)(char*))(*pVt + 0x3C))(pBase); return;
    case 15: (*(void (**)(char*))(*pVt + 0x40))(pBase); return;
    case 16: (*(void (**)(char*))(*pVt + 0x44))(pBase); return;
    case 17: (*(void (**)(char*))(*pVt + 0x48))(pBase); return;
    case 18: (*(void (**)(char*))(*pVt + 0x4C))(pBase); return;
    case 19: (*(void (**)(char*))(*pVt + 0x50))(pBase); return;
    case 20: (*(void (**)(char*))(*pVt + 0x54))(pBase); return;
    case 21: (*(void (**)(char*))(*pVt + 0x58))(pBase); return;
    case 0xC:
        if (*(char*)(pThis - 0xC) != 0)
            XL_cSession_AdvanceTeardownState_8241DD68(pBase);
        return;
    }
}

// ---- adjustor thunks in secondary vtables (PROVISIONAL names): adjust this, tail-call ----
extern void sub_8241C8F0(void* pThis);
extern void sub_8241CB10(void* pThis);

// retail 8260F2A0
void XL_cSession_Thunk_8260F2A0(char* pThis)
{
    sub_8241C8F0(pThis - 8);
}

// retail 8260F470
void XL_cSession_Thunk_8260F470(char* pThis)
{
    sub_8241CB10(pThis - 8);
}
