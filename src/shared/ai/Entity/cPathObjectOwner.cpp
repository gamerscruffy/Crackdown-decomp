// z:\rtw\depts\prog\libraries\shared\ai\Entity/cPathObjectOwner.cpp (raw-offset pass)
#include "fundamental/Memory.h"

extern char Glob_8207E570[]; // callback vtables (retail addresses)
extern char Glob_8207E584[];
extern void sub_82161F78();
extern void sub_82161F98();

struct sPathCallback { char* m_pVtbl; int m_nUnknown4; void (*m_pFunc)(); char* m_pOwner; };

// retail 82161D48: PROVISIONAL name; creates the two 0x10-byte callback objects stored at +8 and +0xC, binds them
// (vtbl+8 with the id at +4) and notifies the owner (vtbl+0x24 of *pThis) when the state at id+0x14 is 4
void cPathObjectOwner_CreateCallbacks_82161D48(char* pThis)
{
    sPathCallback* pCb = (sPathCallback*)new ((eMemType)38, "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\Entity/cPathObjectOwner.cpp", 0x109) char[0x10];
    if (pCb != 0)
    {
        pCb->m_pOwner = pThis;
        pCb->m_pFunc = sub_82161F78;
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
        pCb->m_pFunc = sub_82161F98;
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
