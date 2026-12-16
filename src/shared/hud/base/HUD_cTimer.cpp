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

// retail 82405B88: timer init variant using the 820A7AF0 callback class (line 0x1E7)
extern char Vtbl_820A7AF0[];
void HUDTimerInit_82405B88(char* pThis, unsigned pOwner, void (*pFunc)())
{
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = pOwner;
        pRaw->m_pFunc = pFunc;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x18), (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
}

// retail 82406EB8: clone of the 820A7AF0 callback object
sHUDTimerCallback* HUDTimerCallbackClone_82406EB8(sHUDTimerCallback* pThis)
{
    sHUDTimerCallback* pNew = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x2C) char[0xC];
    if (pNew)
    {
        pNew->m_pVtbl = Vtbl_820A7AF0;
        pNew->m_pOwner = pThis->m_pOwner;
        pNew->m_pFunc = pThis->m_pFunc;
        return pNew;
    }
    return 0;
}

// retail 82405AB8: owner slot setter - deletes the previous owner (virtual deleting dtor) before storing the new one
struct cHUDTimerOwnerBase { virtual ~cHUDTimerOwnerBase() {} };
struct sHUDTimerOwnerSlot { int m_Unknown0; cHUDTimerOwnerBase* m_pOwner; };
sHUDTimerOwnerSlot* HUDTimerSetOwner_82405AB8(sHUDTimerOwnerSlot* pThis, cHUDTimerOwnerBase* pNew)
{
    if (pThis->m_pOwner)
    {
        delete pThis->m_pOwner;
        pThis->m_pOwner = 0;
    }
    pThis->m_pOwner = pNew;
    return pThis;
}

// retail 82406448: timer init (820A7AF0 callback in slot +0x1C, line 0x21F, duration 0.5)
void HUDTimerInit_82406448(char* pThis, unsigned pOwner, void (*pFunc)())
{
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x21F) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = pOwner;
        pRaw->m_pFunc = pFunc;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x1C), (char*)pCallback);
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x24), 0);
    *(float*)(pThis + 0x18) = 0.5f;
    *(int*)(pThis + 0x2C) = 0;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
}

extern void HUDTimerCallback_823E5C40();

// retail 824064F0
void HUDTimerInit_824064F0(char* pThis, unsigned pOwner) { InitTimer(pThis, pOwner, HUDTimerCallback_823E5C40, 3.0f); }

// timer init with duration and optional second (820A7AFC) callback in slot +0x24
template <bool kVtblFirst>
static __forceinline void InitTimer2(char* pThis, unsigned pOwner, void (*pFunc)(), void (*pFunc2)(), float fDuration)
{
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x21F) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = pOwner;
        if (kVtblFirst)
        {
            pRaw->m_pVtbl = Vtbl_820A7AF0;
            pRaw->m_pFunc = pFunc;
        }
        else
        {
            pRaw->m_pFunc = pFunc;
            pRaw->m_pVtbl = Vtbl_820A7AF0;
        }
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x1C), (char*)pCallback);
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x24), 0);
    if (pFunc2)
    {
        sHUDTimerCallback* pRaw2 = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x222) char[0xC];
        sHUDTimerCallback* pCallback2;
        if (pRaw2)
        {
            pRaw2->m_pOwner = pOwner;
            pRaw2->m_pFunc = pFunc2;
            pRaw2->m_pVtbl = Vtbl_820A7AFC;
            pCallback2 = pRaw2;
        }
        else
            pCallback2 = 0;
        ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x24), (char*)pCallback2);
    }
    *(float*)(pThis + 0x18) = fDuration;
    *(int*)(pThis + 0x2C) = 0;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
}

// retail 82406730
void HUDTimerInit_82406730(char* pThis, unsigned pOwner, void (*pFunc)(), void (*pFunc2)(), float fDuration) { InitTimer2<false>(pThis, pOwner, pFunc, pFunc2, fDuration); }

extern void HUDTimerCallback_823DB2C0();

// retail 82407548 (r5 unused)
void HUDTimerInit_82407548(char* pThis, unsigned pOwner, int, void (*pFunc2)(), float fDuration) { InitTimer2<true>(pThis, pOwner, HUDTimerCallback_823DB2C0, pFunc2, fDuration); }

extern void HUDTimerCallback_823E3680();
extern void HUDTimerCallback_823E3688();

// retail 824060A8 (r5/r6 unused)
void HUDTimerInit_824060A8(char* pThis, unsigned pOwner, int, int) { InitTimer2<true>(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823E3680, (void (*)())(unsigned)HUDTimerCallback_823E3688, 0.3f); }

extern char Vtbl_820A7AE8[];
extern void HUDTimerCallback_823E8888();
extern void HUDTimerCallback_823E88E0();
extern void HUDTimerCallback_823E7480();
extern void HUDTimerCallback_823E7A18();

// two callbacks (820A7AE8 in slot +0x18, 820A7AF0 in slot +0x20) and two float parameters
static __forceinline void InitTimer3(char* pThis, unsigned pOwner, void (*pFunc)(), unsigned pOwner2, void (*pFunc2)(), float f0, float f1)
{
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x25F) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = pOwner;
        pRaw->m_pVtbl = Vtbl_820A7AE8;
        pRaw->m_pFunc = pFunc;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x18), (char*)pCallback);
    sHUDTimerCallback* pRaw2 = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x260) char[0xC];
    sHUDTimerCallback* pCallback2;
    if (pRaw2)
    {
        pRaw2->m_pOwner = pOwner2;
        pRaw2->m_pFunc = pFunc2;
        pRaw2->m_pVtbl = Vtbl_820A7AF0;
        pCallback2 = pRaw2;
    }
    else
        pCallback2 = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x20), (char*)pCallback2);
    *(float*)(pThis + 0x28) = f0;
    *(float*)(pThis + 0x2C) = f1;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
}

// retail 82407EC0 (r7 unused)
void HUDTimerInit_82407EC0(char* pThis, unsigned pOwner, int, unsigned pOwner2, int, float f0, float f1) { InitTimer3(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823E8888, pOwner2, (void (*)())(unsigned)HUDTimerCallback_823E7480, f0, f1); }

// retail 82407FC0
void HUDTimerInit_82407FC0(char* pThis, unsigned pOwner, int, unsigned pOwner2, int, float f0, float f1) { InitTimer3(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823E88E0, pOwner2, (void (*)())(unsigned)HUDTimerCallback_823E7A18, f0, f1); }

extern void HUDTimerCallback_823DA560();
extern void HUDTimerCallback_823DA298();
extern void HUDTimerCallback_823F1C60();
extern void HUDTimerCallback_823F1C68();

static __forceinline sHUDTimerCallback* MakeTimerCallback(unsigned pOwner, void (*pFunc)(), char* pVtbl, int nLine)
{
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", nLine) char[0xC];
    if (!pRaw)
        return 0;
    pRaw->m_pOwner = pOwner;
    pRaw->m_pFunc = pFunc;
    pRaw->m_pVtbl = pVtbl;
    return pRaw;
}

// three callbacks (slots +0x8/+0x10/+0x18, optional ones skipped when null) and three floats
static __forceinline void InitTimer4(char* pThis, unsigned pOwner, void (*pFunc0)(), void (*pFunc1)(), void (*pFunc2)(), float f0, float f1)
{
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x8), 0);
    if (pFunc0)
        ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x8), (char*)MakeTimerCallback(pOwner, pFunc0, Vtbl_820A7AE8, 0x288));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x10), 0);
    if (pFunc1)
        ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x10), (char*)MakeTimerCallback(pOwner, pFunc1, Vtbl_820A7AF0, 0x28C));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x18), 0);
    if (pFunc2)
        ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x18), (char*)MakeTimerCallback(pOwner, pFunc2, Vtbl_820A7AFC, 0x290));
    *(float*)(pThis + 0x20) = f0;
    *(float*)(pThis + 0x24) = f1;
    *(float*)(pThis + 0x28) = 0.0f;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 0x30) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
}

// retail 82405920 (r5/r6 unused)
void HUDTimerInit_82405920(char* pThis, unsigned pOwner, int, int, void (*pFunc2)(), float f0) { InitTimer4(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823DA560, (void (*)())(unsigned)HUDTimerCallback_823DA298, pFunc2, f0, 2.0f); }

// retail 82405C10 (r5/r6 unused)
void HUDTimerInit_82405C10(char* pThis, unsigned pOwner, int, int, void (*pFunc2)(), float f0) { InitTimer4(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823F1C60, (void (*)())(unsigned)HUDTimerCallback_823F1C68, pFunc2, f0, 3.3333333f); }

extern void HUDTimerCallback_823F0E70();

// retail 823F0CB8: same timer init as 82406448 applied to the timer block embedded at +0x2550 (owner = outer object, duration 1.0)
void HUDTimerInit_823F0CB8(char* pOwner)
{
    char* pTimer = pOwner + 0x2550;
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x21F) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pOwner;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pRaw->m_pFunc = HUDTimerCallback_823F0E70;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x1C), (char*)pCallback);
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x24), 0);
    *(float*)(pTimer + 0x18) = 1.0f;
    *(int*)(pTimer + 0x2C) = 0;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pTimer + 8) = now.QuadPart;
    *(long long*)(pTimer + 0x10) = now.QuadPart;
    *(char*)(pTimer + 4) = 1;
}

extern void HUDTimerCallback_823F1B20();

// retail 823F1D50: clears two fields at +0x189C/+0x18A0, then starts the timer block embedded at +0x3278 (PROVISIONAL name)
void HUDTimerInit_823F1D50(char* pOwner)
{
    char* pTimer = pOwner + 0x3278;
    *(float*)(pOwner + 0x18A0) = 0.0f;
    *(char*)(pOwner + 0x189C) = 0;
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pOwner;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pRaw->m_pFunc = HUDTimerCallback_823F1B20;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x18), (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pTimer + 8) = now.QuadPart;
    *(long long*)(pTimer + 0x10) = now.QuadPart;
    *(char*)(pTimer + 4) = 1;
}
