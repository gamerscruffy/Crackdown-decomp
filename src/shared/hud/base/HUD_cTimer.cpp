// HUD timer objects (PROVISIONAL names): each binds a callback object (vtable 820A7AFC, 12 bytes) and stamps the start time.
#include "fundamental/Memory.h"
#include "hud/base/HUD_cTimer.h"
#include <xtl.h>
#include <string>

extern char Vtbl_820A7AFC[];
extern void HUDTimerCallback_823FB248();
extern void HUDTimerCallback_823FD980(char*);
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

extern char Vtbl_820A7AE8[];
extern char Vtbl_820A7AF0[];
extern void HUDTimerCallback_823F0CA8();
extern void HUDTimerCallback_823F0CB0();
extern void HUDTimerInit_823F0CB8(char* pOwner);

static __forceinline void InitTimerSlot3(char* pThis, unsigned pOwner, char* pVtbl, void (*pFunc)(), int nLine, int nOffset)
{
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + nOffset), 0);
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", nLine) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = pOwner;
        pRaw->m_pFunc = pFunc;
        pRaw->m_pVtbl = pVtbl;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + nOffset), (char*)pCallback);
}

static __forceinline void InitTimer3(char* pThis, unsigned pOwner, void (*pFunc0)(), void (*pFunc1)(), void (*pFunc2)())
{
    InitTimerSlot3(pThis, pOwner, Vtbl_820A7AE8, pFunc0, 0x288, 8);
    InitTimerSlot3(pThis, pOwner, Vtbl_820A7AF0, pFunc1, 0x28C, 0x10);
    InitTimerSlot3(pThis, pOwner, Vtbl_820A7AFC, pFunc2, 0x290, 0x18);
    *(float*)(pThis + 0x20) = 1.0f;
    *(float*)(pThis + 0x24) = 2.0f;
    *(int*)(pThis + 0x28) = 0;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 0x30) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
}

extern float HUDTimerCallback_823E9B58(char*);
extern void HUDTimerCallback_823E9B60(char*, float);
extern void sub_821E03D0();

// retail 82403E60 (PROVISIONAL name): three-slot timer init (+8 vtbl 820A7AE8, +0x10 vtbl 820A7AF0, +0x18 vtbl 820A7AFC; lines 0x288/0x28C/0x290), parameters 1.0/2.0/0 at +0x20..+0x28.
void HUDTimerInit_82403E60(char* pThis, unsigned pOwner)
{
    InitTimer3(pThis, pOwner, HUDTimerCallback_823F0CA8, HUDTimerCallback_823F0CB0, (void (*)())(unsigned)HUDTimerInit_823F0CB8);
}

// retail 82403FF8 (PROVISIONAL name): same three-slot timer init used by HUDMapTimer_Init (the existing call there passes the callbacks, which retail has baked in).
void HUDTimerInit_82403FF8(char* pThis, unsigned pOwner)
{
    InitTimer3(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823E9B58, (void (*)())(unsigned)HUDTimerCallback_823E9B60, sub_821E03D0);
}

// retail 82404440
void HUDTimerInit_82404440(char* pThis, unsigned pOwner) { InitTimer(pThis, pOwner, HUDTimerCallback_823FB248, 20.0f); }

// retail 824044F8
void HUDTimerInit_824044F8(char* pThis, unsigned pOwner) { InitTimer(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823FD980, 5.0f); }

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

extern void HUDTimerCallback_823DB2C0(char* pThis, float fT);

// retail 82407548 (r5 unused)
void HUDTimerInit_82407548(char* pThis, unsigned pOwner, int, void (*pFunc2)(), float fDuration) { InitTimer2<true>(pThis, pOwner, (void (*)())HUDTimerCallback_823DB2C0, pFunc2, fDuration); }

extern void HUDTimerCallback_823E3680(char*, float);
extern void HUDTimerCallback_823E3688();

// retail 824060A8 (r5/r6 unused)
void HUDTimerInit_824060A8(char* pThis, unsigned pOwner, int, int) { InitTimer2<true>(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823E3680, (void (*)())(unsigned)HUDTimerCallback_823E3688, 0.3f); }

extern char Vtbl_820A7AE8[];
extern char Vtbl_820A7AF0[];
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

extern float HUDTimerCallback_823DA560(char*);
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

extern void HUDTimerCallback_823F7CC8();
extern void HUDTimerCallback_823F7CD0(char*, float);

// retail 82404668 (r5/r6 unused)
void HUDTimerInit_82404668(char* pThis, unsigned pOwner, int, int, void (*pFunc2)(), float f0, float f1) { InitTimer4(pThis, pOwner, HUDTimerCallback_823F7CC8, (void (*)())(unsigned)HUDTimerCallback_823F7CD0, pFunc2, f0, f1); }

// retail 82405920 (r5/r6 unused)
void HUDTimerInit_82405920(char* pThis, unsigned pOwner, int, int, void (*pFunc2)(), float f0) { InitTimer4(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823DA560, (void (*)())(unsigned)HUDTimerCallback_823DA298, pFunc2, f0, 2.0f); }

// retail 82405C10 (r5/r6 unused)
void HUDTimerInit_82405C10(char* pThis, unsigned pOwner, int, int, void (*pFunc2)(), float f0) { InitTimer4(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823F1C60, (void (*)())(unsigned)HUDTimerCallback_823F1C68, pFunc2, f0, 3.3333333f); }

extern float HUDTimerCallback_823E3548(char*);

// retail 82405F18
void HUDTimerInit_82405F18(char* pThis, unsigned pOwner, void (*pFunc1)(), void (*pFunc2)(), float f0) { InitTimer4(pThis, pOwner, (void (*)())(unsigned)HUDTimerCallback_823E3548, pFunc1, pFunc2, f0, 2.0f); }

// retail 824065A8
void HUDTimerInit_824065A8(char* pThis, unsigned pOwner, void (*pFunc0)(), void (*pFunc1)(), void (*pFunc2)(), float f0, float f1) { InitTimer4(pThis, pOwner, pFunc0, pFunc1, pFunc2, f0, f1); }

// two callbacks (slots +0x8/+0x10, lines 0x2CE/0x2CF), floats at +0x38/+0x3C, start time at +0x40; then the clock object (+0xC) is queried (vslot 1), the optional object at +0x2C is notified and the object at +0x14 receives the value (vslot 1)
static __forceinline void InitTimer2(char* pThis, unsigned pOwner0, unsigned pOwner1, void (*pFunc0)(), void (*pFunc1)(), float f0, float f1)
{
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x8), (char*)MakeTimerCallback(pOwner0, pFunc0, Vtbl_820A7AE8, 0x2CE));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x10), (char*)MakeTimerCallback(pOwner1, pFunc1, Vtbl_820A7AF0, 0x2CF));
    *(float*)(pThis + 0x38) = f0;
    *(float*)(pThis + 0x3C) = f1;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 0x40) = now.QuadPart;
    char* pClock = *(char**)(pThis + 0xC);
    *(float*)(pThis + 0x48) = (*(float (**)(char*))(*(char**)pClock + 4))(pClock);
    char* pNotify = *(char**)(pThis + 0x2C);
    if (pNotify != 0)
        (*(void (**)(char*))(*(char**)pNotify + 4))(pNotify);
    char* pSink = *(char**)(pThis + 0x14);
    (*(void (**)(char*, float))(*(char**)pSink + 4))(pSink, *(float*)(pThis + 0x48));
    *(int*)(pThis + 0x4C) = 1;
    *(char*)(pThis + 0x50) = 1;
    *(char*)(pThis + 4) = 1;
}

extern void HUDTimerCallback_823F0640();
extern void HUDTimerCallback_823EF950();
extern void HUDTimerCallback_823F0660();
extern void HUDTimerCallback_823EFA80();

// retail 824087F8 (r5/r7 unused)
void HUDTimerInit_824087F8(char* pThis, unsigned pOwner0, int, unsigned pOwner1, int, float f0, float f1) { InitTimer2(pThis, pOwner0, pOwner1, HUDTimerCallback_823F0640, HUDTimerCallback_823EF950, f0, f1); }

// retail 82408950 (r5/r7 unused)
void HUDTimerInit_82408950(char* pThis, unsigned pOwner0, int, unsigned pOwner1, int, float f0, float f1) { InitTimer2(pThis, pOwner0, pOwner1, HUDTimerCallback_823F0660, HUDTimerCallback_823EFA80, f0, f1); }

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

extern void HUDTimerCallback_823DA070();
extern void HUDSkillStart_823DA298(char* pThis, float fValue); // retail 823DA298, declared only

// retail 823D9FA8 (PROVISIONAL name): restarts the element's 0.5s timer (+0x60) and kicks off the next stage.
void HUDTimerRestart_823D9FA8(char* pThis)
{
    typedef void (*pfnVirt)(void*);
    void* pObj = pThis + 0x28;
    (*(pfnVirt**)pObj)[2](pObj);
    InitTimer(pThis + 0x60, (unsigned)pThis, HUDTimerCallback_823DA070, 0.5f);
    HUDSkillStart_823DA298(pThis, 1.0f);
}

extern int g_i_82DE2830; // retail 82DE2830 (HUD singleton pointer, defined in LinearFuncs2.cpp)
extern void HUDTimerCallback_823DE178();

// retail 823DE0B0 (PROVISIONAL name): stores a string on the HUD singleton (+0x124), marks it active (+0xC) and starts its 5s timer (+0x48).
void HUDSingleton_SetTextAndStartTimer(const std::string& rText)
{
    char* pHud = (char*)g_i_82DE2830;
    if (pHud)
    {
        ((std::string*)(pHud + 0x124))->assign(rText, 0, std::string::npos);
        pHud = (char*)g_i_82DE2830;
        pHud[0xC] = 1;
        InitTimer(pHud + 0x48, (unsigned)pHud, HUDTimerCallback_823DE178, 5.0f);
    }
}

extern void HUDTimerCallback_82408FD8(char*);
extern float HUDTimerCallback_823E9B58(char*);
extern void HUDTimerCallback_823E9B60(char*, float);
extern void sub_821E03D0(); // retail 821E03D0, declared only
extern void sub_82403FF8(char* pTarget, char* pOwner, void (*pFunc0)(), void (*pFunc1)(), void (*pFunc2)(), float f0, float f1, float f2); // retail 82403FF8 (binds a fade/animation helper), declared only

// retail 823E9A70 (PROVISIONAL name): map element timer setup; 1.5s timer at +0x28 with callback vtbl 820A7AF0, helper at +0x58.
void HUDMapTimer_Init(char* pThis)
{
    char* pTimer = pThis + 0x28;
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x21F) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pThis;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pRaw->m_pFunc = (void (*)())(unsigned)HUDTimerCallback_82408FD8;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x1C), (char*)pCallback);
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x24), 0);
    *(float*)(pTimer + 0x18) = 1.5f;
    *(int*)(pTimer + 0x2C) = 0;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pTimer + 8) = now.QuadPart;
    *(long long*)(pTimer + 0x10) = now.QuadPart;
    *(char*)(pTimer + 4) = 1;
    sub_82403FF8(pThis + 0x58, pThis, (void (*)())(unsigned)HUDTimerCallback_823E9B58, (void (*)())(unsigned)HUDTimerCallback_823E9B60, sub_821E03D0, 1.0f, 2.0f, 0.0f);
    *(float*)(pThis + 0x35C) = 8.0f;
    *(char*)(pThis + 0x200) = 1;
}

// retail 823EBF90 (PROVISIONAL name): sets the map element state (+0x378); 0 stops the timer at +0x28 (vslot 2), 1/2/>=3 restart it for 1.5s/1.0s/2.0s.
void HUDMapTimer_SetState(char* pThis, int nState)
{
    if (*(int*)(pThis + 0x378) == nState)
        return;
    if (nState == 0)
    {
        char* pTimer = pThis + 0x28;
        typedef void (*tfn)(char*);
        (*(tfn*)(*(char**)pTimer + 8))(pTimer);
        *(int*)(pThis + 0x378) = nState;
        return;
    }
    float fDuration;
    if ((unsigned)nState == 1)
        fDuration = 1.5f;
    else if ((unsigned)nState >= 3)
        fDuration = 2.0f;
    else
        fDuration = 1.0f;
    char* pTimer = pThis + 0x28;
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x21F) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pThis;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pRaw->m_pFunc = (void (*)())(unsigned)HUDTimerCallback_82408FD8;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x1C), (char*)pCallback);
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x24), 0);
    *(float*)(pTimer + 0x18) = fDuration;
    *(int*)(pTimer + 0x2C) = 0;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pTimer + 8) = now.QuadPart;
    *(long long*)(pTimer + 0x10) = now.QuadPart;
    *(char*)(pTimer + 4) = 1;
    *(int*)(pThis + 0x378) = nState;
}

struct sHUDElementBase;
extern sHUDElementBase* HUDElementBase_Init_823D5F98(sHUDElementBase* pThis);
extern char Vtbl_820A7C0C[];
extern char Vtbl_820A7BD8[];
extern char Vtbl_820A7FA0[];
extern void HUDTimerCallback_823F0568();

// retail 823F0478 (PROVISIONAL name): timed HUD element constructor; callback (vtbl 820A7AFC) installed at the timer slot +0x18.
char* HUDTimedElementInit_823F0478(char* pThis)
{
    HUDElementBase_Init_823D5F98((sHUDElementBase*)pThis);
    char* pTimer = pThis + 0x18;
    *(char**)pThis = Vtbl_820A7C0C;
    pThis[4] = 0;
    *(int*)(pTimer + 4) = 0;
    *(char**)pTimer = Vtbl_820A7BD8;
    char* pList = pThis + 0x2C;
    *(char**)pList = Vtbl_820A7FA0;
    *(int*)(pList + 8) = 0;
    *(int*)(pList + 0xC) = 0;
    *(int*)(pList + 0x10) = 0;
    *(int*)(pThis + 0x28) = 9;
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x210) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pThis;
        pRaw->m_pVtbl = Vtbl_820A7AFC;
        pRaw->m_pFunc = HUDTimerCallback_823F0568;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)pTimer, (char*)pCallback);
    *(float*)(pThis + 0x24) = 0.0f;
    *(float*)(pThis + 0x20) = 1.0f;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
    return pThis;
}

extern char Vtbl_820A7BC8[];
extern unsigned char g_b82D57967;
extern unsigned char g_b82DE282F;
// retail 823F1198 (PROVISIONAL name): timer callback of HUDTimedElementInit_823F10C0 elements; on change of the global flag, latch it at +0x20 and notify the observer at +0x24 (vslot 1).
void HUDTimerCallback_823F1198(char* pThis)
{
    unsigned char bNew = g_b82D57967;
    if (bNew == (unsigned char)pThis[0x20])
        return;
    pThis[0x20] = bNew;
    void* pObs = pThis + 0x24;
    ((void (*)(void*))(*(void***)pObs)[4 / 4])(pObs);
}


// retail 823F10C0 (PROVISIONAL name): timed HUD element constructor; callback (vtbl 820A7AF0) installed at the timer slot +0x18.
char* HUDTimedElementInit_823F10C0(char* pThis)
{
    HUDElementBase_Init_823D5F98((sHUDElementBase*)pThis);
    char* pTimer = pThis + 0x18;
    *(char**)pThis = Vtbl_820A7BC8;
    pThis[4] = 0;
    *(int*)(pTimer + 4) = 0;
    *(char**)pTimer = Vtbl_820A7BD8;
    char* pList = pThis + 0x24;
    *(char**)pList = Vtbl_820A7FA0;
    *(int*)(pList + 8) = 0;
    *(int*)(pList + 0xC) = 0;
    *(int*)(pList + 0x10) = 0;
    pThis[0x20] = 0;
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pThis;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pRaw->m_pFunc = (void (*)())HUDTimerCallback_823F1198;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)pTimer, (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
    return pThis;
}

// retail 823F12A8 (PROVISIONAL name): timer callback of HUDTimedElementInit_823F11D0 elements; latch global flag at +0x34 and notify observer at +0x20 (vslot 1).
void HUDTimerCallback_823F12A8(char* pThis)
{
    unsigned char bNew = g_b82DE282F;
    if (bNew == (unsigned char)pThis[0x34])
        return;
    pThis[0x34] = bNew;
    void* pObs = pThis + 0x20;
    ((void (*)(void*))(*(void***)pObs)[4 / 4])(pObs);
}


// retail 823F11D0 (PROVISIONAL name): timed HUD element constructor; callback (vtbl 820A7AF0) installed at the timer slot +0x18.
char* HUDTimedElementInit_823F11D0(char* pThis)
{
    HUDElementBase_Init_823D5F98((sHUDElementBase*)pThis);
    char* pTimer = pThis + 0x18;
    *(char**)pThis = Vtbl_820A7BC8;
    pThis[4] = 0;
    *(int*)(pTimer + 4) = 0;
    *(char**)pTimer = Vtbl_820A7BD8;
    char* pList = pThis + 0x20;
    *(char**)pList = Vtbl_820A7FA0;
    *(int*)(pList + 8) = 0;
    *(int*)(pList + 0xC) = 0;
    *(int*)(pList + 0x10) = 0;
    pThis[0x34] = 0;
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pThis;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pRaw->m_pFunc = (void (*)())HUDTimerCallback_823F12A8;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)pTimer, (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
    return pThis;
}

// retail 823F1CA8 (PROVISIONAL name): resets the percentage readout text (+0x3138) to "0.00%", value +0x10 = 0, flag +0xC cleared.
void HUDPercent_Reset(char* pThis)
{
    *(std::wstring*)(pThis + 0x3138) = std::wstring(L"0.00%");
    *(float*)(pThis + 0x10) = 0.0f;
    pThis[0xC] = 0;
}

#include "fundamental/cString.h"

extern unsigned char g_b_82DE2848; // retail 82DE2848 (flag set when the percentage reaches its limit), declared only

// retail 823F1B20 (PROVISIONAL name): advances the percentage value (+0x3270, limit +0x3274), formats it "%.2f%%" into +0x3238/+0x3138 and picks the colour (+0x3114..).
void HUDPercent_Update(char* pThis)
{
    float fValue = *(float*)(pThis + 0x3270) + 1.2f;
    *(float*)(pThis + 0x3270) = fValue;
    if (!(fValue < *(float*)(pThis + 0x3274)))
    {
        *(float*)(pThis + 0x3270) = *(float*)(pThis + 0x3274);
        g_b_82DE2848 = 1;
        char* pObj = pThis + 0x3278;
        typedef void (*tfn)(char*);
        (*(tfn*)(*(char**)pObj + 8))(pObj);
    }
    wchar_t buf[20];
    Fun_Runtime::Fun_snwprintf_Count(buf, 20, L"%.2f%%", (double)*(float*)(pThis + 0x3270));
    *(std::wstring*)(pThis + 0x3238) = std::wstring(buf);
    *(std::wstring*)(pThis + 0x3138) = *(std::wstring*)(pThis + 0x3238);
    float fPercent = *(float*)(pThis + 0x3270);
    if (!(fPercent > 20.0f))
    {
        *(float*)(pThis + 0x3114) = 1.0f;
        *(float*)(pThis + 0x3118) = 0.0f;
        *(float*)(pThis + 0x311C) = 0.0f;
        return;
    }
    if (fPercent < 50.0f)
    {
        *(float*)(pThis + 0x3114) = 1.0f;
        *(float*)(pThis + 0x3118) = 0.5f;
        *(float*)(pThis + 0x311C) = 0.1f;
        return;
    }
    *(float*)(pThis + 0x3114) = 0.0f;
    *(float*)(pThis + 0x3118) = 1.0f;
    *(float*)(pThis + 0x311C) = 0.0f;
}

extern void HUDTimerCallback_823F2DE8(char*, float);
extern float sub_823E8DC0(char* pThis); // retail 823E8DC0
extern void sub_823F2E20(char* pThis, float f); // retail 823F2E20
extern void sub_824065A8(char* pTarget, char* pOwner, void (*pFunc0)(), void (*pFunc1)(), int nArg, float f0, float f1, float f2); // retail 824065A8 (starts an animation helper), declared only

// retail 823F2CA0 (PROVISIONAL name): tracks a flag (+0x88) of the object at +0x84; on a change either restarts the timer at +0x138 (flag set) or stops it and starts the helper at +0x168.
void HUDTimerElement_Refresh(char* pThis)
{
    unsigned char bFlag = *(unsigned char*)(*(char**)(pThis + 0x84) + 0x7C);
    if (bFlag == *(unsigned char*)(pThis + 0x88))
        return;
    *(unsigned char*)(pThis + 0x88) = bFlag;
    typedef void (*tfn)(char*);
    if (bFlag)
    {
        char* pHelper = pThis + 0x168;
        (*(tfn*)(*(char**)pHelper + 8))(pHelper);
        float fDuration = *(float*)(pThis + 0x1A0);
        char* pTimer = pThis + 0x138;
        sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x23E) char[0xC];
        sHUDTimerCallback* pCallback;
        if (pRaw)
        {
            pRaw->m_pOwner = (unsigned)pThis;
            pRaw->m_pVtbl = Vtbl_820A7AF0;
            pRaw->m_pFunc = (void (*)())(unsigned)HUDTimerCallback_823F2DE8;
            pCallback = pRaw;
        }
        else
            pCallback = 0;
        ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x1C), (char*)pCallback);
        ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x24), 0);
        *(float*)(pTimer + 0x18) = fDuration;
        *(int*)(pTimer + 0x2C) = 0;
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        *(long long*)(pTimer + 8) = now.QuadPart;
        *(long long*)(pTimer + 0x10) = now.QuadPart;
        *(char*)(pTimer + 4) = 1;
    }
    else
    {
        char* pTimer = pThis + 0x138;
        (*(tfn*)(*(char**)pTimer + 8))(pTimer);
        sub_824065A8(pThis + 0x168, pThis, (void (*)())(unsigned)sub_823E8DC0, (void (*)())(unsigned)sub_823F2E20, 0, 0.0f, *(float*)(pThis + 0x1A4), 0.0f);
    }
}

extern void HUDTimerCallback_823F3DB8(char*);
extern void sub_82257E20(int nA, int nB, float fA, int nC); // retail 82257E20 (plays a UI sound/effect), declared only

// retail 823F3C48 (PROVISIONAL name): visibility refresh; flag +0x1845 tracks the shown state. Showing plays effect 0x34 (unless already shown) and restarts the 0.5s fade timer at +0x1810.
void HUDFadeElement_Refresh(char* pThis)
{
    unsigned char bShow = 0;
    if (*(unsigned char*)(*(char**)(pThis + 0x28) + 0x7C))
    {
        typedef char (*tfn0)(char*);
        if ((*(tfn0*)(*(char**)pThis + 0x44))(pThis))
            bShow = 1;
    }
    typedef void (*tfn)(char*);
    if (!bShow)
    {
        char* pTimer = pThis + 0x1810;
        (*(tfn*)(*(char**)pTimer + 8))(pTimer);
        if (*(unsigned char*)(pThis + 0x1844))
            HUDTimerCallback_823F3DB8(pThis);
        *(unsigned char*)(pThis + 0x1845) = bShow;
        return;
    }
    if (!*(unsigned char*)(pThis + 0x1845) && !*(unsigned char*)(pThis + 0x1846))
        sub_82257E20(-1, 0x34, 0.0f, 0);
    if (*(unsigned char*)(pThis + 0x1814))
    {
        char* pOld = pThis + 0x1810;
        (*(tfn*)(*(char**)pOld + 8))(pOld);
    }
    char* pTimer = pThis + 0x1810;
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x210) char[0xC];
    sHUDTimerCallback* pCallback;
    if (pRaw)
    {
        pRaw->m_pOwner = (unsigned)pThis;
        pRaw->m_pVtbl = Vtbl_820A7AFC;
        pRaw->m_pFunc = (void (*)())(unsigned)HUDTimerCallback_823F3DB8;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimer + 0x18), (char*)pCallback);
    *(float*)(pTimer + 0x24) = 0.0f;
    *(float*)(pTimer + 0x20) = 0.5f;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pTimer + 8) = now.QuadPart;
    *(long long*)(pTimer + 0x10) = now.QuadPart;
    *(char*)(pTimer + 4) = 1;
    *(unsigned char*)(pThis + 0x1845) = bShow;
}

extern void* HUD_SingletonInstance_823CF528();
extern void* sub_823D8168(void* pConfig, const void* pFile);
extern void* sub_82405268(void* pFile, const std::wstring& key); // retail 82405268 (config value lookup)

// retail 823CF038: float config value stored under "<key>.<section>".
float sub_823CF038(void* pFile, const void* pKey, const std::wstring& section)
{
    std::wstring sFull;
    sFull = *(const std::wstring*)pKey + L"." + section;
    return ((float*)sub_82405268(pFile, sFull))[1];
}

// Arms the embedded fade with a duration read from the HUD config ("cycle" section).
static __forceinline void StartCycleTimer(char* pThis, unsigned pOwner, void (*pFunc)(), const void* pFile, const void* pKey)
{
    float fDuration;
    {
        std::wstring section(L"cycle");
        fDuration = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    sHUDTimerCallback* pRaw = (sHUDTimerCallback*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x21F) char[0xC];
    if (pRaw)
    {
        pRaw->m_pOwner = pOwner;
        pRaw->m_pVtbl = Vtbl_820A7AF0;
        pRaw->m_pFunc = pFunc;
    }
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x1C), (char*)pRaw);
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x24), 0);
    *(float*)(pThis + 0x18) = fDuration;
    *(int*)(pThis + 0x2C) = 0;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    *(char*)(pThis + 4) = 1;
}

// retail 823DB9B0: pulse callback, blends the configured minimum and maximum opacity.
void sub_823DB9B0(char* pThis, float fT)
{
    float fMin = ((float*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &std::wstring(L"skills")), std::wstring(L"skills.bar.pulse.opacity.min")))[1];
    float fMax = ((float*)sub_82405268(sub_823D8168(HUD_SingletonInstance_823CF528(), &std::wstring(L"skills")), std::wstring(L"skills.bar.pulse.opacity.max")))[1];
    *(float*)(pThis + 0x4C) = (fMax - fMin) * fT + fMin;
}

// retail 824078E8
void HUDTimerInitFromConfig_824078E8(char* pThis, unsigned pOwner, const void* pFile, const void* pKey)
{
    StartCycleTimer(pThis, pOwner, (void (*)())sub_823DB9B0, pFile, pKey);
}

// retail 82407CE0
void HUDTimerInitFromConfig_82407CE0(char* pThis, unsigned pOwner, void (*pFunc)(), const void* pFile, const void* pKey)
{
    StartCycleTimer(pThis, pOwner, pFunc, pFile, pKey);
}

// retail 82406830 (PROVISIONAL name): two-duration timer init; reads "variation" then "cycle" durations from the HUD config file
// (r5/r7 unused).
void HUDTimerInit_82406830(char* pThis, unsigned pOwner, int, unsigned pOwner2, int, const void* pFile, const void* pKey)
{
    float fVariation;
    {
        std::wstring section(L"variation");
        fVariation = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    float fCycle;
    {
        std::wstring section(L"cycle");
        fCycle = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    HUDTimerInit_82407EC0(pThis, pOwner, 0, pOwner2, 0, fVariation, fCycle);
}

// retail 82406910 (PROVISIONAL name): same as 82406830 but arms via 82407FC0.
void HUDTimerInit_82406910(char* pThis, unsigned pOwner, int, unsigned pOwner2, int, const void* pFile, const void* pKey)
{
    float fVariation;
    {
        std::wstring section(L"variation");
        fVariation = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    float fCycle;
    {
        std::wstring section(L"cycle");
        fCycle = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    HUDTimerInit_82407FC0(pThis, pOwner, 0, pOwner2, 0, fVariation, fCycle);
}

extern int Linear_823D79F8(int pFile, int pKey, int pSection);              // retail 823D79F8 (key exists?)

extern float g_f820722DC; // default deadline duration (retail 820722DC)

// retail 82404190 (PROVISIONAL name): reads "speed" (and, when present, "deadline") from the HUD config entry <pKey> of <pFile> and arms
// the two-callback timer via 824087F8 (r5/r7/r8/r9 unused).
void HUDTimerInit_82404190(char* pThis, unsigned pOwner0, int, unsigned pOwner1, int, int, int, const void* pFile, const void* pKey)
{
    float fSpeed;
    {
        std::wstring section(L"speed");
        fSpeed = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    float fDeadline = g_f820722DC;
    bool bHas;
    {
        std::wstring section(L"deadline");
        bHas = Linear_823D79F8((int)sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), (int)pKey, (int)&section) != 0;
    }
    if (bHas)
    {
        std::wstring section(L"deadline");
        fDeadline = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    HUDTimerInit_824087F8(pThis, pOwner0, (int)HUDTimerCallback_823F0640, pOwner1, (int)HUDTimerCallback_823EF950, fSpeed, fDeadline);
}

// retail 824042E8 (PROVISIONAL name): same as 82404190 but arms via 82408950 (callbacks 823F0660/823EFA80).
void HUDTimerInit_824042E8(char* pThis, unsigned pOwner0, int, unsigned pOwner1, int, int, int, const void* pFile, const void* pKey)
{
    float fSpeed;
    {
        std::wstring section(L"speed");
        fSpeed = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    float fDeadline = g_f820722DC;
    bool bHas;
    {
        std::wstring section(L"deadline");
        bHas = Linear_823D79F8((int)sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), (int)pKey, (int)&section) != 0;
    }
    if (bHas)
    {
        std::wstring section(L"deadline");
        fDeadline = sub_823CF038(sub_823D8168(HUD_SingletonInstance_823CF528(), pFile), pKey, section);
    }
    HUDTimerInit_82408950(pThis, pOwner0, (int)HUDTimerCallback_823F0660, pOwner1, (int)HUDTimerCallback_823EFA80, fSpeed, fDeadline);
}
extern int Linear_823CF108(int pOut, int pFile, int pKey, int pSection);    // retail 823CF108 (read vector2 into pOut, returns pOut)

// retail 823CFA68 (PROVISIONAL name): loads "opacity" (+0x10) and "position" (+4/+8) from the HUD config file when present.
void HUDElement_LoadOpacityPosition_823CFA68(char* pThis, void* pFile, const void* pKey)
{
    bool bHas;
    {
        std::wstring s(L"opacity");
        bHas = Linear_823D79F8((int)pFile, (int)pKey, (int)&s) != 0;
    }
    if (bHas)
    {
        std::wstring s(L"opacity");
        *(float*)(pThis + 0x10) = sub_823CF038(pFile, pKey, s);
    }
    {
        std::wstring s(L"position");
        bHas = Linear_823D79F8((int)pFile, (int)pKey, (int)&s) != 0;
    }
    if (bHas)
    {
        std::wstring s(L"position");
        float aVec[2];
        float* pVec = (float*)Linear_823CF108((int)aVec, (int)pFile, (int)pKey, (int)&s);
        float f0 = pVec[0];
        float f1 = pVec[1];
        *(float*)(pThis + 4) = f0;
        *(float*)(pThis + 8) = f1;
    }
}

// retail 823CFCC0 (PROVISIONAL name): base opacity/position load, then optional "size" (+0x28 flag, +0x2C/+0x30) and
// "pivot" (+0x38 flag, +0x3C/+0x40) vectors.
void HUDElement_LoadSizePivot_823CFCC0(char* pThis, void* pFile, const void* pKey)
{
    HUDElement_LoadOpacityPosition_823CFA68(pThis, pFile, pKey);
    bool bHas;
    {
        std::wstring s(L"size");
        bHas = Linear_823D79F8((int)pFile, (int)pKey, (int)&s) != 0;
    }
    if (bHas)
    {
        std::wstring s(L"size");
        float aVec[2];
        float* pVec = (float*)Linear_823CF108((int)aVec, (int)pFile, (int)pKey, (int)&s);
        float f0 = pVec[0];
        float f1 = pVec[1];
        pThis[0x28] = 1;
        *(float*)(pThis + 0x2C) = f0;
        *(float*)(pThis + 0x30) = f1;
    }
    {
        std::wstring s(L"pivot");
        bHas = Linear_823D79F8((int)pFile, (int)pKey, (int)&s) != 0;
    }
    if (bHas)
    {
        std::wstring s(L"pivot");
        float aVec[2];
        float* pVec = (float*)Linear_823CF108((int)aVec, (int)pFile, (int)pKey, (int)&s);
        float f0 = pVec[0];
        float f1 = pVec[1];
        *(float*)(pThis + 0x3C) = f0;
        *(float*)(pThis + 0x40) = f1;
        pThis[0x38] = 1;
    }
}

extern int Linear_823CF1D0(int pOut, int pFile, int pKey, int pSection);    // retail 823CF1D0 (read vector3 into pOut, returns pointer)
extern void sub_823D1A70(char* pThis, void* pFile, const void* pKey);        // retail 823D1A70, declared only

// retail 823D1D30 (PROVISIONAL name): base load (823D1A70), then optional "colour" vector3 at +0xF0.
void HUDElement_LoadColour_823D1D30(char* pThis, void* pFile, const void* pKey)
{
    sub_823D1A70(pThis, pFile, pKey);
    bool bHas;
    {
        std::wstring s(L"colour");
        bHas = Linear_823D79F8((int)pFile, (int)pKey, (int)&s) != 0;
    }
    if (bHas)
    {
        std::wstring s(L"colour");
        float aVec[3];
        float* pVec = (float*)Linear_823CF1D0((int)aVec, (int)pFile, (int)pKey, (int)&s);
        float f0 = pVec[0];
        float f1 = pVec[1];
        float f2 = pVec[2];
        *(float*)(pThis + 0xF0) = f0;
        *(float*)(pThis + 0xF4) = f1;
        *(float*)(pThis + 0xF8) = f2;
    }
}

extern void sub_8240A788();      // retail 8240A788, declared only (result passed through g_n82D94CBC)
extern int g_n82D94CBC;          // retail 82D94CBC

// retail 823D5D38 (PROVISIONAL name): size/pivot load, then optional "text_size" (+0x64, resets +0x44 via 8240A788) and
// "colour" vector3 at +0x6C.
void HUDText_LoadTextSizeColour_823D5D38(char* pThis, void* pFile, const void* pKey)
{
    HUDElement_LoadSizePivot_823CFCC0(pThis, pFile, pKey);
    bool bHas;
    {
        std::wstring s(L"text_size");
        bHas = Linear_823D79F8((int)pFile, (int)pKey, (int)&s) != 0;
    }
    if (bHas)
    {
        std::wstring s(L"text_size");
        *(float*)(pThis + 0x64) = sub_823CF038(pFile, pKey, s);
        *(int*)(pThis + 0x44) = 0;
        sub_8240A788();
        *(int*)(pThis + 0x44) = g_n82D94CBC;
    }
    {
        std::wstring s(L"colour");
        bHas = Linear_823D79F8((int)pFile, (int)pKey, (int)&s) != 0;
    }
    if (bHas)
    {
        std::wstring s(L"colour");
        float aVec[3];
        float* pVec = (float*)Linear_823CF1D0((int)aVec, (int)pFile, (int)pKey, (int)&s);
        *(float*)(pThis + 0x6C) = pVec[0];
        *(float*)(pThis + 0x70) = pVec[1];
        *(float*)(pThis + 0x74) = pVec[2];
    }
}

// retail 823CF930 (PROVISIONAL name): calls vtable slot 1 (arg r4) on every child in the pointer vector [+0x1C, +0x20).
void HUDElement_ForEachChild_823CF930(char* pThis, int nArg)
{
    char** pIt = *(char***)(pThis + 0x1C);
    char** pEnd = *(char***)(pThis + 0x20);
    while (pEnd != pIt)
    {
        char* pChild = *pIt;
        (*(void (**)(char*, int))(*(char**)pChild + 4))(pChild, nArg);
        ++pIt;
    }
}

extern const float Glob_8207047C; // retail 8207047C
struct sHUDVec2 { float x, y; };

// retail 823CFB90 (PROVISIONAL name): sets the position (+4/+8) from a centre point: pos = centre - size * factor, size = vtable slot 9.
void HUDElement_SetCentre_823CFB90(char* pThis, sHUDVec2 vCentre)
{
    typedef float* (*tGetSize)(char*);
    float* pSize = (*(tGetSize*)(*(char**)pThis + 0x24))(pThis);
    float fY = pSize[1];
    float fF = Glob_8207047C;
    float fYOut = vCentre.y - fY * fF;
    pSize = (*(tGetSize*)(*(char**)pThis + 0x24))(pThis);
    *(float*)(pThis + 8) = fYOut;
    *(float*)(pThis + 4) = vCentre.x - pSize[0] * fF;
}

// retail 823CFC20 (PROVISIONAL name): returns the pivot vector (+0x3C); if not yet set (+0x38 == 0) derives it as size * factor.
float* HUDElement_GetPivot_823CFC20(char* pThis)
{
    typedef float* (*tGetSize)(char*);
    if (pThis[0x38] == 0)
    {
        float* pSize = (*(tGetSize*)(*(char**)pThis + 0x24))(pThis);
        float fF = Glob_8207047C;
        float fY = pSize[1] * fF;
        pSize = (*(tGetSize*)(*(char**)pThis + 0x24))(pThis);
        float fX = pSize[0] * fF;
        *(float*)(pThis + 0x40) = fY;
        *(float*)(pThis + 0x3C) = fX;
        pThis[0x38] = 1;
    }
    return (float*)(pThis + 0x3C);
}

// ---- retail 823DD510 (PROVISIONAL name): lazily allocates the 0x80-byte HUD element for slot nIndex (callers 823DFE00, 82502498) ----
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine); // operator new (file/line)
extern char* HUDElementInit_823DF900(char* pThis, int nArg);
extern char Glob_820A6070[];
extern char* g_pHUDElementSlots_835AA7E8[];

char* HUDElementGetSlot_823DD510(int nIndex)
{
    if (g_pHUDElementSlots_835AA7E8[nIndex] == 0)
    {
        void* pMem = sub_82381650(0x80, 0x33, Glob_820A6070, 0xA5);
        if (pMem != 0)
        {
            g_pHUDElementSlots_835AA7E8[nIndex] = HUDElementInit_823DF900((char*)pMem, nIndex);
            return g_pHUDElementSlots_835AA7E8[nIndex];
        }
        g_pHUDElementSlots_835AA7E8[nIndex] = 0;
    }
    return g_pHUDElementSlots_835AA7E8[nIndex];
}

extern void HUDTimerCallback_823E5568();
extern void HUDTimerCallback_823E4260();
extern void HUDTimerCallback_82299000();
extern void HUDTimerCallback_823E42D8();
extern void HUDTimerCallback_823E4338(char*);

// retail 824061B0 (r5 unused): six callback slots (+8..+0x30), two floats, start time and one-shot priming of the slot objects
void HUDTimerInit_824061B0(char* pThis, unsigned pOwner, int, unsigned pOwner2)
{
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x8), (char*)MakeTimerCallback(pOwner, HUDTimerCallback_823E5568, Vtbl_820A7AE8, 0x2CE));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x10), (char*)MakeTimerCallback(pOwner2, HUDTimerCallback_823E4260, Vtbl_820A7AF0, 0x2CF));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x18), (char*)MakeTimerCallback(pOwner2, HUDTimerCallback_82299000, Vtbl_820A7AFC, 0x2D1));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x20), (char*)MakeTimerCallback(pOwner2, HUDTimerCallback_82299000, Vtbl_820A7AFC, 0x2D3));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x28), (char*)MakeTimerCallback(pOwner2, HUDTimerCallback_823E42D8, Vtbl_820A7AFC, 0x2D5));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x30), (char*)MakeTimerCallback(pOwner2, (void (*)())(unsigned)HUDTimerCallback_823E4338, Vtbl_820A7AFC, 0x2D7));
    *(float*)(pThis + 0x38) = 10.0f;
    *(float*)(pThis + 0x3C) = 0.5f;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now); // retail 827438A0
    *(long long*)(pThis + 0x40) = now.QuadPart;
    char* pSlotC = *(char**)(pThis + 0xC);
    *(float*)(pThis + 0x48) = ((float (*)(char*))(*(void***)pSlotC)[1])(pSlotC);
    char* pSlot2C = *(char**)(pThis + 0x2C);
    if (pSlot2C)
        ((void (*)(char*))(*(void***)pSlot2C)[1])(pSlot2C);
    char* pSlot14 = *(char**)(pThis + 0x14);
    ((void (*)(char*, float))(*(void***)pSlot14)[1])(pSlot14, *(float*)(pThis + 0x48));
    *(int*)(pThis + 0x4C) = 1;
    *(char*)(pThis + 0x50) = 1;
    *(char*)(pThis + 4) = 1;
}

extern void HUDTimerCallback_823DBF08();
extern void HUDTimerCallback_823DBAB0(char*, float);
extern void HUDTimerCallback_823DB880();
extern void HUDTimerCallback_823DB908();

// retail 82407650 (r5 unused): same layout as 824061B0 with the skills-bar callbacks, floats 50.0 / 0.0
void HUDTimerInit_82407650(char* pThis, unsigned pOwner, int, unsigned pOwner2)
{
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x8), (char*)MakeTimerCallback(pOwner, HUDTimerCallback_823DBF08, Vtbl_820A7AE8, 0x2CE));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x10), (char*)MakeTimerCallback(pOwner2, (void (*)())(unsigned)HUDTimerCallback_823DBAB0, Vtbl_820A7AF0, 0x2CF));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x18), (char*)MakeTimerCallback(pOwner2, HUDTimerCallback_823DB880, Vtbl_820A7AFC, 0x2D1));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x20), (char*)MakeTimerCallback(pOwner2, HUDTimerCallback_823DB908, Vtbl_820A7AFC, 0x2D3));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x28), (char*)MakeTimerCallback(pOwner2, HUDTimerCallback_823DB880, Vtbl_820A7AFC, 0x2D5));
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x30), (char*)MakeTimerCallback(pOwner2, HUDTimerCallback_823DB908, Vtbl_820A7AFC, 0x2D7));
    *(float*)(pThis + 0x38) = 50.0f;
    *(float*)(pThis + 0x3C) = 0.0f;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now); // retail 827438A0
    *(long long*)(pThis + 0x40) = now.QuadPart;
    char* pSlotC = *(char**)(pThis + 0xC);
    *(float*)(pThis + 0x48) = ((float (*)(char*))(*(void***)pSlotC)[1])(pSlotC);
    char* pSlot2C = *(char**)(pThis + 0x2C);
    if (pSlot2C)
        ((void (*)(char*))(*(void***)pSlot2C)[1])(pSlot2C);
    char* pSlot14 = *(char**)(pThis + 0x14);
    ((void (*)(char*, float))(*(void***)pSlot14)[1])(pSlot14, *(float*)(pThis + 0x48));
    *(int*)(pThis + 0x4C) = 1;
    *(char*)(pThis + 0x50) = 1;
    *(char*)(pThis + 4) = 1;
}

extern float g_f82DE2670;      // QueryPerformanceCounter tick -> seconds
extern float g_f82070528;      // minimum elapsed time before an update
extern float g_f820722DC;      // 0.0f

// retail 823D6AB8 (PROVISIONAL name): eases the value of the object at +0x14 towards the value read from the object at +0xC.
void HUDTimer_Update_823D6AB8(char* pThis)
{
    if (pThis[4] == 0)
        return;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    long long nNow = now.QuadPart;
    float fElapsed = (float)(unsigned long long)(nNow - *(long long*)(pThis + 0x30)) * g_f82DE2670;
    if (!(fElapsed > g_f82070528))
        return;
    *(long long*)(pThis + 0x30) = nNow;
    void* pSource = *(void**)(pThis + 0xC);
    float fCur = ((float (*)(void*))(*(void***)pSource)[4 / 4])(pSource);
    float fSpeed = *(float*)(pThis + 0x24);
    float fLimit = *(float*)(pThis + 0x28);
    float fStep = fSpeed * fElapsed;
    if (fLimit != g_f820722DC)
    {
        float fRatio = fabsf(fCur - *(float*)(pThis + 0x20)) / fabsf(fLimit - fElapsed);
        if (!(fSpeed >= fRatio))
            fStep = fRatio * fElapsed;
    }
    float fStart = *(float*)(pThis + 0x20);
    void* pTarget = *(void**)(pThis + 0x14);
    if (fabsf(fCur - fStart) > fStep)
    {
        float fNew = fStart >= fCur ? fStep + fCur : fCur - fStep;
        ((void (*)(void*, float))(*(void***)pTarget)[4 / 4])(pTarget, fNew);
    }
    else
    {
        ((void (*)(void*, float))(*(void***)pTarget)[4 / 4])(pTarget, fStart);
        ((void (*)(void*))(*(void***)pThis)[8 / 4])(pThis);
        void* pDone = *(void**)(pThis + 0x1C);
        if (pDone != 0)
            ((void (*)(void*))(*(void***)pDone)[4 / 4])(pDone);
    }
}

// ---- float property accessors and the animation starters that use them (neighbours of HUDPercent_Update/Reset/HUDTimerInit_823F1D50) ----
extern float g_f82072008;   // retail 82072008
extern float g_f82072200;   // retail 82072200
extern float g_f820722DC;   // retail 820722DC (0.0f)

// retail 823F0CA8 (PROVISIONAL name): reads the float property at +0x18A0 (the one HUDTimerInit_823F1D50 clears)
float HUDPercent_GetShown_823F0CA8(char* pThis)
{
    return *(float*)(pThis + 0x18A0);
}

// retail 823F0CB0 (PROVISIONAL name): writes the float property at +0x18A0
void HUDPercent_SetShown_823F0CB0(char* pThis, float fValue)
{
    *(float*)(pThis + 0x18A0) = fValue;
}

// retail 823F1C60 (PROVISIONAL name): reads the percentage value at +0x10 (cleared by HUDPercent_Reset)
float HUDPercent_GetValue_823F1C60(char* pThis)
{
    return *(float*)(pThis + 0x10);
}

// retail 823F1C68 (PROVISIONAL name): writes the percentage value at +0x10
void HUDPercent_SetValue_823F1C68(char* pThis, float fValue)
{
    *(float*)(pThis + 0x10) = fValue;
}

// retail 823F1D18 (PROVISIONAL name): starts the animation helper at +0x32D0 with the +0x18A0 accessors and the HUDTimerInit_823F1D50 end callback
void HUDPercent_StartFadeEnd_823F1D18(char* pThis);

// retail 823F1C70 (PROVISIONAL name): starts the animation helper at +0x32D0 with the +0x18A0 accessors; the end callback is 823F1D18
void HUDPercent_StartFade_823F1C70(char* pThis)
{
    sub_824065A8(pThis + 0x32D0, pThis, (void (*)())HUDPercent_GetShown_823F0CA8, (void (*)())HUDPercent_SetShown_823F0CB0,
                 (int)HUDPercent_StartFadeEnd_823F1D18, g_f82072008, g_f82072200, g_f820722DC);
}

void HUDPercent_StartFadeEnd_823F1D18(char* pThis)
{
    sub_824065A8(pThis + 0x32D0, pThis, (void (*)())HUDPercent_GetShown_823F0CA8, (void (*)())HUDPercent_SetShown_823F0CB0,
                 (int)HUDTimerInit_823F1D50, g_f820722DC, g_f82072200, g_f820722DC);
}

// HUD timer callbacks (PROVISIONAL names, bound by the HUDTimerInit_* helpers above)
extern float g_f820722CC[]; // retail 820722CC float pool
float HUDTimerCallback_823DA560(char* pThis) { return *(float*)(pThis + 0x90); }
float HUDTimerCallback_823E3548(char* pThis) { return *(float*)(pThis + 0x94C); }
void HUDTimerCallback_823E3680(char* pThis, float f) { *(float*)(pThis + 0x7B8) = f; }
float HUDTimerCallback_823E9B58(char* pThis) { return *(float*)(pThis + 0x35C); }
void HUDTimerCallback_823E9B60(char* pThis, float f) { *(float*)(pThis + 0x35C) = f; }
void HUDTimerCallback_823F7CD0(char* pThis, float f) { *(float*)(pThis + 0x28) = f; *(float*)(pThis + 0x10) = f; }
void HUDTimerCallback_823FD980(char* pThis)
{
    char* pSub = pThis + 0x28;
    (*(void (**)(char*))(*(char**)pSub + 8))(pSub);
    *(char*)(pThis + 0xC) = 0;
}
void HUDTimerCallback_82408FD8(char* pThis) { (*(void (**)(char*))(*(char**)pThis + 0x3C))(pThis); }

extern void sub_823F2E28(char* pThis); // retail 823F2E28 (re-applies the animated value)
// retail 823E8DC0 (PROVISIONAL name): timer getter for the value at +0x1A8
float sub_823E8DC0(char* pThis) { return *(float*)(pThis + 0x1A8); }
// retail 823F2E20 (PROVISIONAL name): timer setter - stores the value at +0x1A8 then re-applies it
void sub_823F2E20(char* pThis, float f)
{
    *(float*)(pThis + 0x1A8) = f;
    sub_823F2E28(pThis);
}

extern float g_f82C432DC; // retail 82C432DC (angle range limit)

// retail 823F2DE8 (PROVISIONAL name): timer setter for the angle at +0x1A8 (scaled by 82C432DC and wrapped back into +-82C432DC once), then re-applies it.
void HUDTimerCallback_823F2DE8(char* pThis, float f)
{
    float fLimit = g_f82C432DC;
    float fV = fLimit * f;
    *(float*)(pThis + 0x1A8) = fV;
    if (fV > fLimit)
        *(float*)(pThis + 0x1A8) = fV - fLimit;
    else if (fV < -fLimit)
        *(float*)(pThis + 0x1A8) = fV + fLimit;
    sub_823F2E28(pThis);
}

// retail 823F3DB8 (PROVISIONAL name): fade timer callback; toggles the flag at +0x1844, clears the two values at +0x183C/+0x1840 and sets +0x1838 to 0.5 (flag set) or 1.0.
void HUDTimerCallback_823F3DB8(char* pThis)
{
    bool bFlag = (*(unsigned char*)(pThis + 0x1844) == 0);
    *(unsigned char*)(pThis + 0x1844) = bFlag;
    *(float*)(pThis + 0x183C) = g_f820722DC;
    *(float*)(pThis + 0x1840) = g_f820722DC;
    if (bFlag)
        *(float*)(pThis + 0x1838) = Glob_8207047C;
    else
        *(float*)(pThis + 0x1838) = g_f820722CC[0];
}
