// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/Matchmaking/XUIFE_S_MM_cRouter.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E681C[]; // vtables (retail addresses)
extern void sub_82695300(void* pThis);
extern char* XUIFE_SingletonInstance_82693448();
extern int sub_823508F8();
extern void sub_82628918(int nMgr, int nScreen, int a, int b, int c);
extern void* sub_826676C0(void* pMem);
extern void* g_p835AA6C4;    // retail 835AA6C4

void XUIFE_S_MM_cRouter_Route_82662DE8(char* pThis);

void XUIFE_S_MM_cRouter_Select_82662B78(char* pThis);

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
extern void sub_82662C80(void* pThis);
extern void sub_82460250_Tail();
extern char* sub_82460250();
extern void* XUIFE_SingletonInstance_8268D5D0();
extern void sub_8265CD78(void* pThis);
void sub_82662EE8(void* pThis);

// retail 82662DE8: PROVISIONAL name; finishes the matchmaking route according to the singleton's two request kinds
void XUIFE_S_MM_cRouter_Route_82662DE8(char* pThis)
{
    unsigned int nKind = *(unsigned int*)(XUIFE_SingletonInstance_82693448() + 0xEC);
    if (nKind < 1)
    {
        sub_82662C80(pThis);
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
    sub_82662C80(pThis);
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
