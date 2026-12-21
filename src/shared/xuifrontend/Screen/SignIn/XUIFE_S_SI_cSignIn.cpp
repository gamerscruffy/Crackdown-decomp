#include <xtl.h>
#include "fundamental/cThread.h"
// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/SignIn/XUIFE_S_SI_cSignIn.cpp (raw-offset pass)
extern unsigned char g_b82DE44F0;
extern unsigned char g_b82DE44F3;
extern char* sub_82460250();
extern void XUIFE_G_cServer_ReleaseListener_82619560(char* pThis); // XUIFE_G_cServer.cpp
extern void* XUIFE_SingletonInstance_8268D880();
extern void sub_8266CB90(void* pThis);
extern char* g_pUnknown82DE3E98;
extern char g_Unknown830B6F58[];
extern char g_Unknown82C6324C[];
extern char g_Unknown82D07F98[];
extern void sub_8253A5E8(void* p);       // retail 8253A5E8
extern void sub_822574F0();              // retail 822574F0
extern void D3DDevice_BlockUntilIdle(void* pDevice);
extern int ReleaseRef3CScoped(char* p);  // retail 826BC0A0

// retail 82325970 - PROVISIONAL name: stops the front end's worker thread and the other systems before leaving after sign-in.
void XUIFE_S_SI_cSignIn_ShutDownSystems_82325970()
{
    char* pOwner = g_pUnknown82DE3E98;
    if (pOwner && *(void**)(pOwner + 0x80))
    {
        Fun_Runtime::cThreadManager::ShutDownThread((Fun_Runtime::cThread**)(pOwner + 0x80), 0, false);
        *(void**)(pOwner + 0x80) = 0;
    }
    sub_8253A5E8(g_Unknown830B6F58);
    void* pObj = g_Unknown82C6324C + 0x58;
    typedef void (*tVirtual)(void*);
    (*(tVirtual**)pObj)[1](pObj);
    sub_822574F0();
    Fun_Runtime::cThreadManager::SuspendAllThreads();
    void* pDevice = *(void**)(g_Unknown82D07F98 + 4);
    D3DDevice_BlockUntilIdle(pDevice);
    ReleaseRef3CScoped((char*)pDevice);
    Sleep(500);
}
extern int LinearHelper_82743800(int, int); // retail 82743800

// retail 8266EA70: PROVISIONAL name; leave the sign-in screen: normally return to state 5, otherwise relaunch the title
void XUIFE_S_SI_cSignIn_Finish_8266EA70(char* pThis)
{
    if (g_b82DE44F0 == 0)
    {
        XUIFE_G_cServer_ReleaseListener_82619560(sub_82460250());
        void* pMgr = XUIFE_SingletonInstance_8268D880();
        sub_8266CB90(pMgr);
        *(int*)(pThis + 0xC) = 5;
        return;
    }
    g_b82DE44F3 = 1;
    XUIFE_S_SI_cSignIn_ShutDownSystems_82325970();
    LinearHelper_82743800((int)"d:\\default.xex", 0);
}
