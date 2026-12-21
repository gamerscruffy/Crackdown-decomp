// XL_cSession.cpp (raw-offset pass; the session class layout is not modelled)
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
