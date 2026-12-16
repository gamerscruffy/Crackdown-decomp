// HUD observer helpers (PROVISIONAL names)
#include "fundamental/Memory.h"

extern char Vtbl_820A7B0C[];
extern void HUDObserverCallback_823E3280();
extern void sub_82400520(void* pList, void** ppCallback);

struct sHUDObserverCallback { char* m_pVtbl; unsigned m_pOwner; void (*m_pFunc)(); };

// retail 82405E88: allocate a callback (vtable 820A7B0C) and add it to the observer list at +4
void HUDObserver_Add_82405E88(char* pThis, unsigned pOwner)
{
    sHUDObserverCallback* pRaw = (sHUDObserverCallback*)new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cObserver.h", 0x39) char[0xC];
    sHUDObserverCallback* pCallback;
    if (pRaw)
    {
        pCallback = pRaw;
        pRaw->m_pOwner = pOwner;
        pRaw->m_pVtbl = Vtbl_820A7B0C;
        pRaw->m_pFunc = HUDObserverCallback_823E3280;
    }
    else
        pCallback = 0;
    sub_82400520(pThis + 4, (void**)&pCallback);
}

// retail 824074C8: same as above with a caller-supplied callback function
void HUDObserver_Add_824074C8(char* pThis, unsigned pOwner, void (*pFunc)())
{
    sHUDObserverCallback* pRaw = (sHUDObserverCallback*)new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cObserver.h", 0x39) char[0xC];
    sHUDObserverCallback* pCallback;
    if (pRaw)
    {
        pCallback = pRaw;
        pRaw->m_pOwner = pOwner;
        pRaw->m_pFunc = pFunc;
        pRaw->m_pVtbl = Vtbl_820A7B0C;
    }
    else
        pCallback = 0;
    sub_82400520(pThis + 4, (void**)&pCallback);
}
