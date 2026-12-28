// z:\rtw\depts\prog\libraries\shared\xuifrontend\Game/XUIFE_G_cServer.cpp (raw-offset pass; class not modelled)
#include "live/XL_cPlayer.h"
#include "fundamental/Memory.h"

extern int InitRefAt4(int p, int v);
extern void sub_826151F8(void* pThis, void* pArg);
extern void* sub_8241C078(void* pMem, int a, int b);

extern void* sub_826164E0(void* pMem, int a);
extern void sub_8260F658(void* pOut, void* pSrc);

// shared tail of the three session starters: enter state 3, flagging the session when it is not yet closing
static __forceinline void XUIFE_G_cServer_EnterState3(char* pThis)
{
    char* pSession = *(char**)(pThis + 0x38);
    if (pSession != 0 && *(unsigned char*)(pThis + 0x3C) == 0)
    {
        *(int*)(pSession + 0x88) = 1;
        *(int*)(pThis + 0x78) = 3;
    }
    else
    {
        *(int*)(pThis + 0x78) = 3;
    }
}

// retail 826163E8: PROVISIONAL name; thunked through a virtual base (this is top+0x124), creates the 0xC8-byte
// session object and enters state 3
void XUIFE_G_cServer_StartSessionLocal_826163E8(char* pThis)
{
    char* pTop = pThis - 0x124;
    sub_826151F8(pTop + *(int*)(*(int*)pTop + 8), pTop + 8);
    char* pMem = new ((eMemType)35, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x13C) char[0xC8];
    char* pObj = 0;
    if (pMem != 0)
        pObj = (char*)sub_826164E0(pMem, 1);
    int nObj = 0;
    if (pObj != 0)
        nObj = (int)pObj + *(int*)(*(int*)pObj + 0xC);
    char* pServer = pTop + *(int*)(*(int*)pTop + 8);
    InitRefAt4((int)(pServer + 0x34), nObj);
    XUIFE_G_cServer_EnterState3(pTop + *(int*)(*(int*)pTop + 8));
}

// retail 826168B8: PROVISIONAL name; as above but only creates the 0xC0-byte session when signed in to Live
void XUIFE_G_cServer_StartSessionIfLive_826168B8(char* pThis)
{
    char* pTop = pThis - 0x124;
    sub_826151F8(pTop + *(int*)(*(int*)pTop + 8), pTop + 8);
    if (Live::cLocalPlayer::Instance().SignIn() == Live::cLocalPlayer::eSignIn_Live)
    {
        char* pMem = new ((eMemType)35, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x14D) char[0xC0];
        int nObj = 0;
        if (pMem != 0)
            nObj = (int)sub_8241C078(pMem, 1, 1);
        InitRefAt4((int)(pTop + *(int*)(*(int*)pTop + 8) + 0x34), nObj);
    }
    XUIFE_G_cServer_EnterState3(pTop + *(int*)(*(int*)pTop + 8));
}

extern void* sub_8260F2C8(void* pMem, const char* pName, int a);
extern int sub_82693878(void* pThis, int v);
extern void* sub_82459910();
extern void* sub_8241E8A0(void* pOut, void* pSingleton, const char* pName);
extern void sub_82459A38(void* pDst, void* pSrc);
extern void sub_8245B938(void* pObj);
extern char Glob_835AC994[]; // default name string used when neither name slot is set

// retail 82616728: PROVISIONAL name; as StartSessionCopy but builds a 0xC0-byte object from the name held at top+0x13C/0x144
// and stores a weak reference to the named entry at top+0x150
void XUIFE_G_cServer_StartSessionNamed_82616728(char* pThis)
{
    char aArg[0x108];
    char aRef[0x10];
    char* pTop = pThis - 0x164;
    sub_8260F658(aArg, pTop + 0x10);
    sub_826151F8(pTop + *(int*)(*(int*)pTop + 8), aArg);
    char* pMem = new ((eMemType)35, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x143) char[0xC0];
    int nObj = 0;
    if (pMem != 0)
    {
        const char* pName;
        char* pA = *(char**)(pTop + 0x13C);
        if (pA != 0)
            pName = pA + 8;
        else
        {
            char* pB = *(char**)(pTop + 0x144);
            pName = pB != 0 ? pB + 8 : Glob_835AC994;
        }
        char* pObj = (char*)sub_8260F2C8(pMem, pName, 1);
        if (pObj != 0)
            nObj = (int)pObj + *(int*)(*(int*)pObj + 0xC);
    }
    sub_82693878(pTop + *(int*)(*(int*)pTop + 8) + 0x34, nObj);
    XUIFE_G_cServer_EnterState3(pTop + *(int*)(*(int*)pTop + 8));
    const char* pName2 = Glob_835AC994;
    char* pA2 = *(char**)(pTop + 0x13C);
    if (pA2 != 0)
        pName2 = pA2 + 8;
    else
    {
        char* pB2 = *(char**)(pTop + 0x144);
        if (pB2 != 0)
            pName2 = pB2 + 8;
    }
    void* pR = sub_8241E8A0(aRef, sub_82459910(), pName2);
    sub_82459A38(pTop + 0x150, pR);
    sub_8245B938(aRef);
}

// retail 826169B0: PROVISIONAL name; as above, building the argument block from the object at top+0x10 first
void XUIFE_G_cServer_StartSessionCopy_826169B0(char* pThis)
{
    char aArg[0x108];
    char* pTop = pThis - 0x15C;
    sub_8260F658(aArg, pTop + 0x10);
    sub_826151F8(pTop + *(int*)(*(int*)pTop + 8), aArg);
    if (Live::cLocalPlayer::Instance().SignIn() == Live::cLocalPlayer::eSignIn_Live)
    {
        char* pMem = new ((eMemType)35, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x155) char[0xC0];
        int nObj = 0;
        if (pMem != 0)
            nObj = (int)sub_8241C078(pMem, 1, 1);
        InitRefAt4((int)(pTop + *(int*)(*(int*)pTop + 8) + 0x34), nObj);
    }
    XUIFE_G_cServer_EnterState3(pTop + *(int*)(*(int*)pTop + 8));
}

// retail 82616AB0: PROVISIONAL name; when signed in to Live create the session object, then move to state 3
void XUIFE_G_cServer_StartSession_82616AB0(char* pThis)
{
    if (Live::cLocalPlayer::Instance().SignIn() == Live::cLocalPlayer::eSignIn_Live)
    {
        sub_826151F8(pThis, pThis + 0x80);
        char* pMem = new ((eMemType)35, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x15E) char[0xC0];
        int nObj = 0;
        if (pMem != 0)
            nObj = (int)sub_8241C078(pMem, 0, 1);
        InitRefAt4((int)(pThis + 0x34), nObj);
    }
    char* pSession = *(char**)(pThis + 0x38);
    if (pSession != 0 && *(unsigned char*)(pThis + 0x3C) == 0)
    {
        *(int*)(pSession + 0x88) = 1;
        *(int*)(pThis + 0x78) = 3;
    }
    else
    {
        *(int*)(pThis + 0x78) = 3;
    }
}

extern char Glob_820E7460[]; // vbtable and vtables (retail addresses)
extern char Glob_820ACECC[];
extern char Glob_820E61E8[];
extern char Glob_820E73F4[];
extern char Glob_820E7400[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern char* g_p82DE27E4; // session manager singleton (retail 82DE27E4)

// Small state setters of the server object (state at +0x78, session at +0x38, +0x3C = local flag); owner evidence: same class as
// StartSession_82616AB0 above (state 3 stores at +0x78), block bounded by the ctors 826161xx and 82617638 (XUIFE_G_cServer.cpp).

// retail 82616310: PROVISIONAL name; true when no session is attached or the attached session's +0x88 is zero
int XUIFE_G_cServer_IsSessionIdle_82616310(char* pThis)
{
    char* pSession = *(char**)(pThis + 0x38);
    if (pSession != 0 && *(int*)(pSession + 0x88) != 0)
        return 0;
    return 1;
}

// retail 82616340: PROVISIONAL name; enters state 3 (marks the session's +0x88 when attached and not local)
void XUIFE_G_cServer_EnterState3_82616340(char* pThis)
{
    char* pSession = *(char**)(pThis + 0x38);
    if (pSession != 0 && *(char*)(pThis + 0x3C) == 0)
        *(int*)(pSession + 0x88) = 1;
    *(int*)(pThis + 0x78) = 3;
}

// retail 82616380: PROVISIONAL name; adjustor-style entry (secondary base at +0x120/+0x118) forwarding to 826151F8
void XUIFE_G_cServer_AdjustorTo_826151F8_82616380(char* pThis)
{
    char* pPrimary = pThis + *(int*)(*(int*)(pThis - 0x120) + 8) - 0x120;
    sub_826151F8(pPrimary, pThis - 0x118);
}

// retail 82616B80: PROVISIONAL name; enters state 4 unless an attached non-local session is in a state other than 0/7
void XUIFE_G_cServer_EnterState4_82616B80(char* pThis)
{
    char* pSession = *(char**)(pThis + 0x38);
    if (pSession != 0 && *(char*)(pThis + 0x3C) == 0)
    {
        int nSessState = *(int*)(pSession + 0x88);
        if (nSessState == 0)
            return;
        if (nSessState != 7)
            return;
    }
    *(int*)(pThis + 0x78) = 4;
}

// retail 82616FB0: PROVISIONAL name; enters state 6 when the session manager has a session object at +0x4DC
void XUIFE_G_cServer_EnterState6IfSession_82616FB0(char* pThis)
{
    if (*(int*)(g_p82DE27E4 + 0x4DC) == 0)
        return;
    *(int*)(pThis + 0x78) = 6;
}

// retail 82616FD0: PROVISIONAL name
void XUIFE_G_cServer_EnterState6_82616FD0(char* pThis)
{
    *(int*)(pThis + 0x78) = 6;
}

// retail 82616FE0: PROVISIONAL name
void XUIFE_G_cServer_EnterState7_82616FE0(char* pThis)
{
    *(int*)(pThis + 0x78) = 7;
}

// retail 82617470: PROVISIONAL name; enters state 9 (marks the session's +0x91 when attached and not local)
void XUIFE_G_cServer_EnterState9_82617470(char* pThis)
{
    char* pSession = *(char**)(pThis + 0x38);
    if (pSession != 0 && *(char*)(pThis + 0x3C) == 0)
        *(char*)(pSession + 0x91) = 1;
    *(int*)(pThis + 0x78) = 9;
}

// retail 82617520: PROVISIONAL name; adjustor-style entry (secondary base) that sets the primary's state to 0xB
void XUIFE_G_cServer_AdjustorEnterStateB_82617520(char* pThis)
{
    *(int*)(pThis + *(int*)(*(int*)(pThis - 0x158) + 8) - 0xE0) = 0xB;
}

// retail 826175D8: PROVISIONAL name; enters state 0xC when the flag at +0x30 is set
void XUIFE_G_cServer_EnterStateCIfFlag_826175D8(char* pThis)
{
    if (*(char*)(pThis + 0x30) == 0)
        return;
    *(int*)(pThis + 0x78) = 0xC;
}

extern void sub_8260F790(void* pThis, int a);
extern void sub_8260FAD0(void* pThis, int a);
extern void sub_8265DC68(void* pThis);
extern void sub_8260B8D8(void* pThis, void* pArg);
extern char* XUIFE_G_cServerSearch_ConstructFromResult_8269D758(char* pThis, const char* pSrc);

// retail 82618878: PROVISIONAL name; inlined constructor with virtual bases, then creates the 0x68-byte server search
char* XUIFE_G_cServer_Construct_82618878(char* pThis, void* pArg, const char* pResult, int bMostDerived)
{
    char* pSearch = 0;
    *(void**)pThis = Glob_820E7460;
    *(void**)(pThis + 0x278) = Glob_820ACECC;
    *(void**)(pThis + 0x268) = Glob_820E61E8;
    *(int*)(pThis + 0x26C) = 0;
    ++g_n82DE44A8;
    sub_8260F790(pThis + 0x274, 0);
    sub_8260FAD0(pThis, 0);
    char* pSub = pThis + 0x158;
    *(void**)(pThis + *(int*)(*(int*)pThis + 4)) = Glob_820E73F4;
    *(void**)(pThis + *(int*)(*(int*)pThis + 8)) = Glob_820E7400;
    int nOffset = *(int*)(*(int*)pThis + 8);
    *(int*)(pThis + nOffset - 4) = nOffset - 0x274;
    sub_8265DC68(pSub);
    sub_8260B8D8(pSub, pArg);
    pThis[0x260] = 0;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x3A9) char[0x68];
    if (pMem != 0)
        pSearch = XUIFE_G_cServerSearch_ConstructFromResult_8269D758(pMem, pResult);
    *(char**)(pThis + 0x264) = pSearch;
    return pThis;
}

extern char Glob_820E73E8[];
extern char Glob_820E71B8[];
extern char Glob_820E71C0[];
extern char Glob_820E7380[];
extern char Glob_820E7388[];
extern void sub_8260F9D8(void* pThis, int a);
extern void sub_8260F518(void* pThis, int a);
extern void sub_82615170(void* pThis, void* pArg);
extern char* sub_8269C3D8(char* pMem, void* pArg, int a);

// retail 82618230: PROVISIONAL name; inlined constructor with virtual bases (variant of 82618878), then creates the
// 0x198-byte object from a copy of the argument block at pArg+8
char* XUIFE_G_cServer_ConstructFromRequest_82618230(char* pThis, char* pArg)
{
    char aCopy1[0x108];
    char aCopy2[0x108];
    char* pObj = 0;
    *(void**)pThis = Glob_820E73E8;
    *(void**)(pThis + 0x2B0) = Glob_820ACECC;
    *(void**)(pThis + 0x2A0) = Glob_820E61E8;
    ++g_n82DE44A8;
    *(int*)(pThis + 0x2A4) = 0;
    sub_8260F790(pThis + 0x2AC, 0);
    sub_8260F9D8(pThis, 0);
    *(void**)(pThis + *(int*)(*(int*)pThis + 4)) = Glob_820E71B8;
    *(void**)(pThis + *(int*)(*(int*)pThis + 8)) = Glob_820E71C0;
    int nOffset = *(int*)(*(int*)pThis + 8);
    *(int*)(pThis + nOffset - 4) = nOffset - 0x15C;
    *(void**)(pThis + *(int*)(*(int*)pThis + 4)) = Glob_820E7380;
    *(void**)(pThis + *(int*)(*(int*)pThis + 8)) = Glob_820E7388;
    nOffset = *(int*)(*(int*)pThis + 8);
    *(int*)(pThis + nOffset - 4) = nOffset - 0x2AC;
    sub_8260F518(pThis + 0x158, 1);
    pThis[0x150] = 0;
    sub_82615170(pThis + 0x158, pArg);
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x366) char[0x198];
    if (pMem != 0)
    {
        sub_8260F658(aCopy1, pArg + 8);
        sub_8260F658(aCopy2, aCopy1);
        pObj = sub_8269C3D8(pMem, aCopy2, 1);
    }
    *(char**)(pThis + 0x154) = pObj;
    return pThis;
}

extern char Glob_820ACE24[];
extern char Glob_820E761C[];
extern void sub_826150D0(void* pThis);
extern void sub_8245B9B8(void* pThis);
extern void* sub_824213B0(void* pMem, __int64 nId, __int64 nKey, int a);

// retail 82618A00: PROVISIONAL name; inlined constructor with virtual bases (variant of 82618878). When the request
// has the flag at +0x12E and an empty field at +0xE8 of its copy, creates the 0x68-byte search object inline;
// otherwise copy-constructs the virtual base from the request.
char* XUIFE_G_cServer_Construct_82618A00(char* pThis, char* pArg, int bMostDerived)
{
    char aCopy[0x108];
    *(void**)pThis = Glob_820E7460;
    ++g_n82DE44A8;
    *(void**)(pThis + 0x278) = Glob_820ACECC;
    *(void**)(pThis + 0x268) = Glob_820E61E8;
    *(int*)(pThis + 0x26C) = 0;
    sub_8260F790(pThis + 0x274, 0);
    sub_8260FAD0(pThis, 0);
    *(void**)(pThis + *(int*)(*(int*)pThis + 4)) = Glob_820E73F4;
    *(void**)(pThis + *(int*)(*(int*)pThis + 8)) = Glob_820E7400;
    int nOffset = *(int*)(*(int*)pThis + 8);
    *(int*)(pThis + nOffset - 4) = nOffset - 0x274;
    char* pSub = pThis + 0x158;
    sub_8265DC68(pSub);
    sub_8260F658(aCopy, pArg + 8);
    sub_8260B8D8(pSub, aCopy);
    pThis[0x260] = 0;
    bool bCreate = false;
    if (pArg[0x12E] != 0)
    {
        sub_8260F658(aCopy, pArg + 8);
        bCreate = *(int*)(aCopy + 0xE8) == 0;
    }
    if (bCreate)
    {
        char* pSearch = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x3B3) char[0x68];
        if (pSearch != 0)
        {
            char* pA = *(char**)(pArg + 0x134);
            char* pB = *(char**)(pArg + 0x13C);
            __int64 nKey;
            const char* pId;
            if (pA == 0)
                nKey = pB == 0 ? 0 : *(__int64*)(*(char**)(pB + 0x48) + 0x40);
            else
                nKey = *(__int64*)(*(char**)(pA + 0x58) + 0x40);
            if (pA == 0)
                pId = pB == 0 ? Glob_835AC994 : pB + 8;
            else
                pId = pA + 8;
            *(int*)(pSearch + 4) = 0;
            *(void**)pSearch = Glob_820E761C;
            *(void**)(pSearch + 0x18) = Glob_820ACE24;
            ++g_n82DE44A8;
            *(int*)(pSearch + 0x1C) = 0;
            *(void**)(pSearch + 0x5C) = Glob_820ACE24;
            *(int*)(pSearch + 0x60) = 0;
            *(__int64*)(pSearch + 8) = *(const __int64*)pId;
            *(__int64*)(pSearch + 0x10) = nKey;
            char* pObj = 0;
            char* pMem = new ((eMemType)52, "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend\\Game\\XUIFE_G_cServerSearch.cpp", 0x21D) char[0x70];
            if (pMem != 0)
                pObj = (char*)sub_824213B0(pMem, *(__int64*)(pSearch + 8), *(__int64*)(pSearch + 0x10), 1);
            sub_8245B9B8(pSearch + 0x18);
            *(char**)(pSearch + 0x1C) = pObj;
            if (pObj != 0)
                ++*(int*)(pObj + 4);
        }
        *(char**)(pThis + 0x264) = pSearch;
    }
    else
    {
        sub_826150D0(pThis + *(int*)(*(int*)pThis + 8));
        sub_82615170(pThis + 8, pArg);
        *(int*)(pThis + 0x264) = 0;
    }
    return pThis;
}

extern void sub_8245A110(void* pVector, void* ppValue); // vector<T*>::push_back (retail 8245A110)

// retail 82619560 - PROVISIONAL name: closes the current screen request (vtbl+0x24) and queues it on the list at +0x10.
void XUIFE_G_cServer_ReleaseListener_82619560(char* pThis)
{
    char** ppItem = (char**)(pThis + 0xC);
    if (*ppItem)
    {
        typedef void (*tVirtual)(void*);
        (*(tVirtual**)*ppItem)[0x24 / 4](*ppItem);
        sub_8245A110(pThis + 0x10, ppItem);
        *ppItem = 0;
    }
}
extern void* sub_826158B0(void* pMem, void* pArg, int b);
extern void* sub_82615BE8(void* pMem, void* pArg, int b);

// retail 82619278: PROVISIONAL name; builds the 0x1a0-byte screen for the mode in pArg+0xF8 and stores its
// virtual-base adjusted pointer at this+0xC
void XUIFE_G_cServer_CreateScreen_82619278(char* pThis, char* pArg)
{
    XUIFE_G_cServer_ReleaseListener_82619560(pThis);
    unsigned int nMode = *(unsigned int*)(pArg + 0xF8);
    if (nMode < 1)
    {
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x454) char[0x1A0];
        char* pObj = 0;
        if (pMem != 0)
            pObj = (char*)sub_82615BE8(pMem, pArg, 1);
        int nPtr = 0;
        if (pObj != 0)
            nPtr = (int)pObj + *(int*)(*(int*)pObj + 8);
        *(int*)(pThis + 0xC) = nPtr;
    }
    else if (nMode == 1)
    {
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x457) char[0x1A0];
        char* pObj = 0;
        if (pMem != 0)
            pObj = (char*)sub_826158B0(pMem, pArg, 1);
        int nPtr = 0;
        if (pObj != 0)
            nPtr = (int)pObj + *(int*)(*(int*)pObj + 8);
        *(int*)(pThis + 0xC) = nPtr;
    }
}

extern char Glob_820E7378[]; // vtables (retail addresses)
extern char Glob_820E7310[];
extern char Glob_820E7370[];
extern void sub_8260F790(void* pThis, int a);
extern void sub_8265DC68(void* pThis);
extern void sub_826150D0(void* pThis);
extern void sub_8260B8D8(void* pThis, void* pArg);

// retail 82619488: PROVISIONAL name; inlined construction of the 0x198-byte screen object (virtual base at +0x4),
// stored at this+0xC (0 when the allocation fails)
void XUIFE_G_cServer_CreateScreen2_82619488(char* pThis, void* pArg)
{
    XUIFE_G_cServer_ReleaseListener_82619560(pThis);
    char* p = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp", 0x480) char[0x198];
    if (p == 0)
    {
        *(int*)(pThis + 0xC) = 0;
        return;
    }
    *(void**)(p + 4) = Glob_820E7378;
    *(int*)(p + 0x194) = 0;
    *(void**)(p + 0x190) = Glob_820E61E8;
    g_n82DE44A8 = g_n82DE44A8 + 1;
    sub_8260F790(p, 0);
    *(void**)(p + 0) = Glob_820E7310;
    char* pVBase = p + *(int*)(*(int*)(p + 4) + 4);
    *(void**)(pVBase + 4) = Glob_820E7370;
    sub_8265DC68(p + 0x80);
    *(unsigned char*)(p + 0x188) = 0;
    sub_826150D0(p);
    sub_8260B8D8(p + 0x80, pArg);
    *(char**)(pThis + 0xC) = p;
}

extern void sub_8260F658(void* pOut, const void* pSrc); // retail 8260F658
extern void* sub_82618230(void* pMem, void* pArg, int b);
extern void* sub_82615D98(void* pMem, void* pArg, int b);
extern char* g_pUnknown82DE27E4; // 82DE27E4
extern void* g_pUnknown82DE3EA0; // 82DE3EA0

#define SERVER_FILE "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Game/XUIFE_G_cServer.cpp"
#define SERVER_CREATE(SIZE, CTOR, LINE)                                            \
    {                                                                              \
        char* pMem = new ((eMemType)52, SERVER_FILE, LINE) char[SIZE];             \
        char* pObj = pMem != 0 ? (char*)CTOR(pMem, pArg, 1) : 0;                   \
        *(char**)(pThis + 0xC) = pObj != 0 ? pObj + (*(int**)pObj)[2] : 0;         \
    }

// retail 82619348 - PROVISIONAL name: creates the screen for the mode stored in the request at pArg+8.
void XUIFE_G_cServer_CreateScreenForRequest_82619348(char* pThis, char* pArg)
{
    XUIFE_G_cServer_ReleaseListener_82619560(pThis);
    char aRequest[0x120];
    sub_8260F658(aRequest, pArg + 8);
    unsigned int nMode = *(unsigned int*)(aRequest + 0xF8);
    if (nMode < 1)
    {
        if (g_pUnknown82DE3EA0 != 0 && g_pUnknown82DE27E4[0x2F5] == 0)
            SERVER_CREATE(0x1D8, sub_82615D98, 0x469)
        else
            SERVER_CREATE(0x328, sub_82618230, 0x467)
    }
    else if (nMode == 1)
        SERVER_CREATE(0x2F0, XUIFE_G_cServer_Construct_82618A00, 0x46D)
}

// ---- adjustor thunks in secondary vtables (PROVISIONAL names): adjust this, tail-call ----
extern void sub_82617520(void* pThis);

// retail 8269AC68
void XUIFE_G_cServer_Thunk_8269AC68(char* pThis)
{
    sub_82617520(pThis - 340);
}

// retail 8269AD20
void XUIFE_G_cServer_Thunk_8269AD20(char* pThis)
{
    sub_82617520(pThis - 4);
}

// retail 8269AD50
void XUIFE_G_cServer_Thunk_8269AD50(char* pThis)
{
    sub_82617520(pThis - 284);
}

// retail 8269AEE8
void XUIFE_G_cServer_Thunk_8269AEE8(char* pThis)
{
    sub_82617520(pThis - 12);
}
