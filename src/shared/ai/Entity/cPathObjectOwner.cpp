// z:\rtw\depts\prog\libraries\shared\ai\Entity/cPathObjectOwner.cpp (raw-offset pass)
#include "fundamental/Memory.h"

extern char Glob_8207E570[]; // callback vtables (retail addresses)
extern char Glob_8207E584[];
void sub_82161F78(char* pThis);
void sub_82161F98(char* pThis);

struct sPathCallback { char* m_pVtbl; int m_nUnknown4; void (*m_pFunc)(); char* m_pOwner; };

extern char* g_pUnknown82DE2368; // cAiManager instance
extern char* sub_821E92A0(char* pObj);
extern char* sub_821C5268(double dArg, char* pA, int nB, int nC); // retail 821C5268, declared only
extern float g_f82072038;
extern void cPathObjectOwner_CreateCallbacks_82161D48(char* pThis);

// retail 82161C80: PROVISIONAL name; binds the two handle slots at +8 and +0x18: the first from the manager's
// object at +0x54 (id read at +0x10), the second from the manager's 821C5268 lookup of nArg against the id at +4.
void cPathObjectOwner_Init_82161C80(char* pThis, int nArg)
{
    char* pManager = *(char**)(g_pUnknown82DE2368 + 0x158);
    char* pFound = sub_821E92A0(*(char**)(pManager + 0x54));
    int nId = pFound ? *(int*)(pFound + 0x10) : 0;
    *(char**)(pThis + 8) = pThis;
    *(int*)(pThis + 0xC) = nId;
    if (nId)
        cPathObjectOwner_CreateCallbacks_82161D48(pThis + 8);
    char* pResult = sub_821C5268(g_f82072038, pManager, nArg, *(int*)(pThis + 4));
    *(char**)(pThis + 0x18) = pThis;
    *(char**)(pThis + 0x1C) = pResult;
    if (pResult)
        cPathObjectOwner_CreateCallbacks_82161D48(pThis + 0x18);
}

// retail 82161D48: PROVISIONAL name; creates the two 0x10-byte callback objects stored at +8 and +0xC, binds them
// (vtbl+8 with the id at +4) and notifies the owner (vtbl+0x24 of *pThis) when the state at id+0x14 is 4
void cPathObjectOwner_CreateCallbacks_82161D48(char* pThis)
{
    sPathCallback* pCb = (sPathCallback*)new ((eMemType)38, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\Entity/cPathObjectOwner.cpp", 0x109) char[0x10];
    if (pCb != 0)
    {
        pCb->m_pOwner = pThis;
        pCb->m_pFunc = (void (*)())(unsigned)sub_82161F78;
        pCb->m_pVtbl = Glob_8207E570;
        pCb->m_nUnknown4 = 0;
    }
    *(sPathCallback**)(pThis + 8) = pCb;
    pCb = (sPathCallback*)new ((eMemType)38, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\Entity/cPathObjectOwner.cpp", 0x10A) char[0x10];
    if (pCb != 0)
    {
        pCb->m_pOwner = pThis;
        pCb->m_nUnknown4 = 0;
        pCb->m_pVtbl = Glob_8207E584;
        pCb->m_pFunc = (void (*)())(unsigned)sub_82161F98;
    }
    *(sPathCallback**)(pThis + 0xC) = pCb;
    void* pCb0 = *(void**)(pThis + 8);
    ((void (*)(void*, int))(*(void***)pCb0)[2])(pCb0, *(int*)(pThis + 4));
    void* pCb1 = *(void**)(pThis + 0xC);
    ((void (*)(void*, int))(*(void***)pCb1)[2])(pCb1, *(int*)(pThis + 4));
    if (*(int*)(*(char**)(pThis + 4) + 0x14) == 4)
    {
        void* pOwner = *(void**)pThis;
        ((void (*)())(*(void***)pOwner)[9])();
    }
}

// retail 82161E80: PROVISIONAL name; releases the path object: when its state (id+0x14) is 4 the owner is notified
// (vtbl+0x28 of *pThis), both callbacks are unbound (vtbl+0xC with 1), deleted (vtbl slot 0 with 1) and everything is cleared.
void cPathObjectOwner_Release_82161E80(char* pThis)
{
    if (*(char**)(pThis + 4) == 0)
        return;
    if (*(int*)(*(char**)(pThis + 4) + 0x14) == 4)
    {
        void* pOwner = *(void**)pThis;
        ((void (*)(void*))(*(void***)pOwner)[10])(pOwner);
    }
    void* pCb0 = *(void**)(pThis + 8);
    ((void (*)(void*, int))(*(void***)pCb0)[3])(pCb0, 1);
    void* pCb1 = *(void**)(pThis + 0xC);
    ((void (*)(void*, int))(*(void***)pCb1)[3])(pCb1, 1);
    pCb0 = *(void**)(pThis + 8);
    if (pCb0)
    {
        ((void (*)(void*, int))(*(void***)pCb0)[0])(pCb0, 1);
        *(void**)(pThis + 8) = 0;
    }
    pCb1 = *(void**)(pThis + 0xC);
    if (pCb1)
    {
        ((void (*)(void*, int))(*(void***)pCb1)[0])(pCb1, 1);
        *(void**)(pThis + 0xC) = 0;
    }
    *(int*)(pThis + 8) = 0;
    *(int*)(pThis + 0xC) = 0;
    *(int*)(pThis + 4) = 0;
    *(int*)pThis = 0;
}

// retail 82161F78 (PROVISIONAL name): callback bound by CreateCallbacks - forwards (path object) to the owner vtbl+0x24
void sub_82161F78(char* pThis)
{
    void* pOwner = *(void**)pThis;
    ((void (*)(void*, int))(*(void***)pOwner)[9])(pOwner, *(int*)(pThis + 4));
}

// retail 82161F98 (PROVISIONAL name): callback bound by CreateCallbacks - forwards (path object) to the owner vtbl+0x28
void sub_82161F98(char* pThis)
{
    void* pOwner = *(void**)pThis;
    ((void (*)(void*, int))(*(void***)pOwner)[10])(pOwner, *(int*)(pThis + 4));
}
