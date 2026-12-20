// z:\rtw\depts\prog\libraries\shared\xuifrontend\Game/XUIFE_G_cServer.cpp (raw-offset pass; class not modelled)
#include "live/XL_cPlayer.h"
#include "fundamental/Memory.h"

extern int InitRefAt4(int p, int v);
extern void sub_826151F8(void* pThis, void* pArg);
extern void* sub_8241C078(void* pMem, int a, int b);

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

extern void sub_82619560();
extern void* sub_826158B0(void* pMem, void* pArg, int b);
extern void* sub_82615BE8(void* pMem, void* pArg, int b);

// retail 82619278: PROVISIONAL name; builds the 0x1a0-byte screen for the mode in pArg+0xF8 and stores its
// virtual-base adjusted pointer at this+0xC
void XUIFE_G_cServer_CreateScreen_82619278(char* pThis, char* pArg)
{
    sub_82619560();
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
extern char Glob_820E61E8[];
extern char Glob_820E7310[];
extern char Glob_820E7370[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern void sub_8260F790(void* pThis, int a);
extern void sub_8265DC68(void* pThis);
extern void sub_826150D0(void* pThis);
extern void sub_8260B8D8(void* pThis, void* pArg);

// retail 82619488: PROVISIONAL name; inlined construction of the 0x198-byte screen object (virtual base at +0x4),
// stored at this+0xC (0 when the allocation fails)
void XUIFE_G_cServer_CreateScreen2_82619488(char* pThis, void* pArg)
{
    sub_82619560();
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
