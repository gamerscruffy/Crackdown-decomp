// HUD timer objects (PROVISIONAL names): each binds a callback object (vtable 820A7AFC, 12 bytes) and stamps the start time.
#include "fundamental/Memory.h"
#include "hud/base/HUD_cTimer.h"
#include <xtl.h>

extern char Vtbl_820A7AFC[];
extern void HUDTimerCallback_823FB248();
extern void HUDTimerCallback_823FD980();
extern void HUDTimerCallback_823FA608();

struct sHUDTimerCallback { char* m_pVtbl; unsigned m_pOwner; void (*m_pFunc)(); };

static __forceinline void InitTimer(char* pThis, unsigned pOwner, void (*pFunc)(), float fDuration)
{
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x1C), 0);
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1F8) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = pOwner;
        pRaw->m_pVtbl = Vtbl_820A7AFC;
        pRaw->m_pFunc = pFunc;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x24), (char*)pCallback);
    *(float*)(pThis + 0x18) = fDuration;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now); // retail 827438A0
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
}

// retail 82404440
void HUDTimerInit_82404440(char* pThis, unsigned pOwner) { InitTimer(pThis, pOwner, HUDTimerCallback_823FB248, 20.0f); }

// retail 824044F8
void HUDTimerInit_824044F8(char* pThis, unsigned pOwner) { InitTimer(pThis, pOwner, HUDTimerCallback_823FD980, 5.0f); }

// retail 824045B0
void HUDTimerInit_824045B0(char* pThis, unsigned pOwner) { InitTimer(pThis, pOwner, HUDTimerCallback_823FA608, 8.0f); }
