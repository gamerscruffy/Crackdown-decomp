// XL_cSession.cpp (raw-offset pass; the session class layout is not modelled)
#include <xtl.h>
#include <string.h>
#include <deque>
#include <algorithm>
#include "XL_cLive.h"
#include "../fundamental/Memory.h"

extern void* XL_SingletonInstance_82459BD8();
extern void* XL_SingletonInstance_82459848();
extern void* XL_SingletonInstance_82458CB8();
extern void sub_8241DC90(void* pThis);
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
extern void sub_8241DD68(void* pThis);
extern char* sub_823C65A0(); // Live::cSingleton<Live::cLocalPlayer>::Instance, user index at +0x10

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
    sub_8241DC90(pThis + *(int*)(*(char**)(pThis - 0x20) + 0xc) - 0x20);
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
    sub_8241DC90(pThis);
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
        sub_8241DD68(pThis);
    }
    else if (dwResult == ERROR_IO_PENDING)
    {
        pThis[0x84] = 0;
        sub_8241DD68(pThis);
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
        sub_8241DC90(pThis);
}

// retail 8241D160: PROVISIONAL name
void XL_cSession_PollTask_8241D160(char* pThis)
{
    if ((*(cSessionTask**)(SessionVirtualBase(pThis) - 4))->Unknown08())
    {
        (*(cSessionTask**)(SessionVirtualBase(pThis) - 4))->Unknown0C();
        sub_8241DC90(SessionVirtualBase(pThis) - 0x20);
    }
}

// retail 8241D558: PROVISIONAL name
void XL_cSession_CancelTask_8241D558(char* pThis)
{
    (*(cSessionTask**)(SessionVirtualBase(pThis) - 4))->Unknown10();
    ReleaseSessionHolder(pThis - 0x1C);
    sub_8241DD68(SessionVirtualBase(pThis) - 0x20);
}

// retail 8241D688: PROVISIONAL name
void XL_cSession_FinishTask_8241D688(char* pThis)
{
    char* pTask = *(char**)(pThis + 0x1C);
    if (pTask[0x14] || ((cSessionTask*)pTask)->Unknown08())
    {
        ReleaseSessionHolder(pThis + 0x18);
        sub_8241DD68(pThis);
    }
}

// retail 8241D708: PROVISIONAL name
void XL_cSession_FinishTask_8241D708(char* pThis)
{
    char* pTask = *(char**)(pThis + 0x14);
    if (pTask[0x74] || ((cSessionTask*)pTask)->Unknown04())
    {
        ReleaseSessionHolder(pThis + 0x10);
        sub_8241DD68(pThis);
    }
}

// retail 8241D630: PROVISIONAL name; cancels the task and drops the restart info and listener
void XL_cSession_CancelRestart_8241D630(char* pThis)
{
    (*(cSessionTask**)(pThis + 0x1C))->Unknown10();
    ReleaseSessionHolder(pThis + 0x98);
    ReleaseSessionHolder(pThis + 0xA0);
    sub_8241DD68(pThis);
}

// retail 8241D270: PROVISIONAL name
void XL_cSession_PollTask_8241D270(char* pThis)
{
    if ((*(cSessionTask**)(pThis + 0x1C))->Unknown08())
    {
        (*(cSessionTask**)(pThis + 0x1C))->Unknown0C();
        sub_8241DC90(pThis);
    }
}

// retail 8241D1E8: PROVISIONAL name; as 8241D160, for the sub-object whose vbtable is at pThis - 0x18
void XL_cSession_PollTask_8241D1E8(char* pThis)
{
    char* pBase = pThis + *(int*)(*(char**)(pThis - 0x18) + 0xC);
    if ((*(cSessionTask**)(pBase + 4))->Unknown08())
    {
        (*(cSessionTask**)(pThis + *(int*)(*(char**)(pThis - 0x18) + 0xC) + 4))->Unknown0C();
        sub_8241DC90(pThis + *(int*)(*(char**)(pThis - 0x18) + 0xC) - 0x18);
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
