// HUD element registry (PROVISIONAL names): every HUD element base registers itself in a 2000-slot table.
#include <math.h>
#include <stdlib.h>
#include "fundamental/cLocalisedString.h"
#include <string>
#include "fundamental/Memory.h"
#include "gameobjectmanager/cGameBase.h"
#include "fundamental/cString.h"

extern char Vtbl_820A7BBC[];

struct sHUDElementTable
{
    unsigned m_apElements[2000];
    sHUDElementTable()
    {
        for (int i = 0; i < 2000; i++)
            m_apElements[i] = 0;
    }
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

struct sHUDElementBase
{
    char* m_pVtbl;
    char m_bRegistered;
};

// retail 823D5EE8
sHUDElementTable* HUDElementTable_GetInstance()
{
    static sHUDElementTable* s_pTable = new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\Base/HUD_cTimer.cpp", 0x3D) sHUDElementTable;
    return s_pTable;
}

// retail 823D5F98
sHUDElementBase* HUDElementBase_Init_823D5F98(sHUDElementBase* pThis)
{
    pThis->m_pVtbl = Vtbl_820A7BBC;
    sHUDElementTable* pTable = HUDElementTable_GetInstance();
    int i = 0;
    do
    {
        if (pTable->m_apElements[i] == 0)
        {
            pTable->m_apElements[i] = (unsigned)pThis;
            break;
        }
        i++;
    } while (i < 2000);
    pThis->m_bRegistered = 1;
    return pThis;
}

// retail 823D6078: base destructor body, unregisters the element.
void HUDElementBase_Term_823D6078(sHUDElementBase* pThis)
{
    pThis->m_pVtbl = Vtbl_820A7BBC;
    sHUDElementTable* pTable = HUDElementTable_GetInstance();
    int i = 0;
    do
    {
        if (pTable->m_apElements[i] == (unsigned)pThis)
        {
            pTable->m_apElements[i] = 0;
            return;
        }
        i++;
    } while (i < 2000);
}

// ---- HUD element constructors (PROVISIONAL names) ----
#include "hud/base/HUD_cTimer.h"
#include <xtl.h>

extern char Vtbl_820A7BC8[];
extern char Vtbl_820A7BD8[];
extern char Vtbl_820A7FA0[];
extern char Vtbl_820A7AF0[];
extern void HUDTimerCallback_823E8A30();

struct sHUDSubSlot { char* m_pVtbl; int m_nUnknown04; int m_nUnknown08; int m_nUnknown0C; int m_nUnknown10; };

struct sHUDElement_823E86C0
{
    char* m_pVtbl;                 // +0x00
    char m_bActive;                // +0x04
    char m_Pad05[3];
    long long m_nStart;            // +0x08
    long long m_nLast;             // +0x10
    char* m_pTimerVtbl;            // +0x18
    int m_nTimerCallback;          // +0x1C
    char m_b20;                    // +0x20
    char m_Pad21[7];
    char m_b28;                    // +0x28
    char m_b29;                    // +0x29
    char m_b2A;                    // +0x2A
    char m_Pad2B;
    int m_n2C;                     // +0x2C
    sHUDSubSlot m_aSlots[3];       // +0x30, +0x44, +0x58
};

// retail 823E86C0: HUD element with three 0x14-byte sub-objects and a timer slot at +0x18 (caller 823E5C90, HUD_cVehicle.cpp).
sHUDElement_823E86C0* HUDElementInit_823E86C0(sHUDElement_823E86C0* pThis)
{
    HUDElementBase_Init_823D5F98((sHUDElementBase*)pThis);
    pThis->m_bActive = 0;
    pThis->m_pVtbl = Vtbl_820A7BC8;
    pThis->m_nTimerCallback = 0;
    pThis->m_pTimerVtbl = Vtbl_820A7BD8;
    for (int i = 0; i < 3; i++)
    {
        pThis->m_aSlots[i].m_pVtbl = Vtbl_820A7FA0;
        pThis->m_aSlots[i].m_nUnknown08 = 0;
        pThis->m_aSlots[i].m_nUnknown0C = 0;
        pThis->m_aSlots[i].m_nUnknown10 = 0;
    }
    pThis->m_b20 = 0;
    pThis->m_b29 = 0;
    pThis->m_n2C = 0;
    pThis->m_b28 = 0;
    pThis->m_b2A = 0;
    unsigned* pRaw = (unsigned*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    unsigned* pCallback;
    if (pRaw)
    {
        pRaw[1] = (unsigned)pThis;
        pRaw[0] = (unsigned)Vtbl_820A7AF0;
        pRaw[2] = (unsigned)HUDTimerCallback_823E8A30;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)&pThis->m_pTimerVtbl, (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    pThis->m_nStart = now.QuadPart;
    pThis->m_nLast = now.QuadPart;
    pThis->m_bActive = 1;
    return pThis;
}

float g_fHUDTickToSeconds; // retail 82DE2670

struct sHUDTimedElement
{
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Update(float fDeltaTime) {} // +0x0C
    char m_bActive;                          // +0x04
};

// retail 823D60F8: PROVISIONAL, advances an active HUD element by the time since it started.
void HUDElement_Tick_823D60F8(sHUDTimedElement* pThis)
{
    if (pThis->m_bActive)
    {
        LARGE_INTEGER now;
        QueryPerformanceCounter(&now);
        *(long long*)((char*)pThis + 0x10) = now.QuadPart;
        float fElapsed = (float)(unsigned __int64)(now.QuadPart - *(long long*)((char*)pThis + 8));
        pThis->Update(fElapsed * g_fHUDTickToSeconds);
    }
}

struct sHUDCallback
{
    virtual void Slot00() {}
    virtual void Invoke(float fArg) {} // +0x04
};

struct sHUDFinishCallback
{
    virtual void Slot00() {}
    virtual void Invoke() {} // +0x04
};

struct sHUDTimedElement2
{
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Finish() {} // +0x08
    virtual void Update(float fElapsed); // +0x0C
    char m_Unknown04[0x14];
    float m_fDuration;                // +0x18
    char m_Unknown1C[4];
    sHUDCallback* m_pOnProgress;      // +0x20
    char m_Unknown24[4];
    sHUDFinishCallback* m_pOnFinish;  // +0x28
};

// retail 823D62F0: PROVISIONAL, timed HUD element update: finish when the duration has elapsed, else report progress.
void sHUDTimedElement2::Update(float fElapsed)
{
    float fDuration = m_fDuration;
    if (fElapsed >= fDuration && 0.0001f < fDuration)
    {
        m_pOnFinish->Invoke();
        Finish();
        return;
    }
    sHUDCallback* pProgress = m_pOnProgress;
    bool bNoProgress = pProgress == 0;
    if (!bNoProgress)
        pProgress->Invoke(fElapsed / fDuration);
}

// PROVISIONAL: HUD element that fires a callback at most once per interval (retail 823D67C8, a virtual Update(float)).
struct sHUDThrottledElement
{
    char m_Unknown00[0x1C];
    sHUDFinishCallback* m_pCallback; // +0x1C
    float m_fInterval;               // +0x20
    float m_fLastTime;               // +0x24
    void Update(float fElapsed);
};

void sHUDThrottledElement::Update(float fElapsed)
{
    if (m_fLastTime == 0.0f || fElapsed - m_fLastTime > m_fInterval)
    {
        m_pCallback->Invoke();
        m_fLastTime = fElapsed;
    }
}

// PROVISIONAL: looping HUD tween (retail 823D6668, virtual Update(float)): emits phase in [0,1), firing a loop callback per wrap.
struct sHUDLoopTween
{
    char m_Unknown00[0x18];
    float m_fPeriod;                  // +0x18
    char m_Unknown1C[4];
    sHUDCallback* m_pOnProgress;      // +0x20
    char m_Unknown24[4];
    sHUDFinishCallback* m_pOnLoop;    // +0x28
    unsigned m_nLoops;                     // +0x2C
    void Update(float fElapsed);
};

void sHUDLoopTween::Update(float fElapsed)
{
    float fPhase = (float)fmod(fElapsed, m_fPeriod);
    float fInv = 1.0f / m_fPeriod;
    fPhase = fInv * fPhase;
    bool bNoLoop = m_pOnLoop == 0;
    if (!bNoLoop)
    {
        int nTarget = (int)(__int64)floor(fInv * fElapsed);
        while (nTarget != m_nLoops)
        {
            m_pOnLoop->Invoke();
            m_nLoops = m_nLoops + 1;
        }
    }
    m_pOnProgress->Invoke(fPhase);
}

struct sHUDElementListItem
{
    virtual void Slot00();
    virtual void Notify(); // vtable slot 1
};

// PROVISIONAL: HUD element list owner; retail 823D8328 calls slot 1 on every element in the list (+8 begin, +0xC end).
struct sHUDElementList
{
    char m_Unknown00[8];
    sHUDElementListItem** m_pBegin; // +8
    sHUDElementListItem** m_pEnd;   // +0xC
    void NotifyAll();
};

void sHUDElementList::NotifyAll()
{
    sHUDElementListItem** it = m_pBegin;
    bool bEqual = (unsigned)m_pEnd - (unsigned)it == 0;
    bool bNotEqual = bEqual == 0;
    if (bNotEqual)
    {
        do
        {
            (*it)->Notify();
            ++it;
            bEqual = (unsigned)m_pEnd - (unsigned)it == 0;
            bNotEqual = bEqual == 0;
        } while (bNotEqual);
    }
}

extern char Vtbl_820E6A88[]; // base vtable the HUD element list reverts to (retail 820E6A88)

// retail 823D8240: deletes every owned element, frees the pointer buffer and clears the list.
void Dtor_823D8240(void* pObj)
{
    unsigned** it = (unsigned**)((unsigned*)pObj)[2];
    unsigned* pThis = (unsigned*)pObj;
    pThis[0] = (unsigned)Vtbl_820A7FA0;
    bool bEqual = pThis[3] - (unsigned)it == 0;
    bool bNotEqual = bEqual == 0;
    if (bNotEqual)
    {
        do
        {
            unsigned* pElem = *it;
            if (pElem != 0)
                ((void (*)(unsigned*, int))(*(unsigned**)pElem)[0])(pElem, 1);
            ++it;
            bEqual = pThis[3] - (unsigned)it == 0;
            bNotEqual = bEqual == 0;
        } while (bNotEqual);
    }
    if (pThis[2] != 0)
    {
        Fun_Runtime::cMemoryBlock block((void*)pThis[2], Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pThis[2] = 0;
    pThis[3] = 0;
    pThis[4] = 0;
    pThis[0] = (unsigned)Vtbl_820E6A88;
}

// PROVISIONAL: HUD resource entry, a name plus eight words of data (retail 82400958, constructor).
struct sHUDNamedEntry
{
    std::wstring m_Name;       // +0
    unsigned m_aData[8];       // +0x1C
    sHUDNamedEntry(const std::wstring& sName, const unsigned* pData);
};

sHUDNamedEntry::sHUDNamedEntry(const std::wstring& sName, const unsigned* pData)
{
    m_Name.assign(sName, 0, std::wstring::npos);
    unsigned* pDst = m_aData;
    long long nLeft = 8;
    do
    {
        *pDst = *pData;
        pData++;
        pDst++;
        nLeft--;
    } while (nLeft != 0);
}

extern char Vtbl_820A7890[]; // retail 820A7890

// retail 82403E00: destructor of a HUD tween holder that owns one polymorphic object at +4.
void Dtor_82403E00(void* pObj)
{
    unsigned* pThis = (unsigned*)pObj;
    unsigned* pOwned = (unsigned*)pThis[1];
    pThis[0] = (unsigned)Vtbl_820A7890;
    if (pOwned != 0)
    {
        ((void (*)(unsigned*, int))(*(unsigned**)pOwned)[0])(pOwned, 1);
        pThis[1] = 0;
    }
}

extern void HUDTimerCallback_823DFC08();

// retail 823DF900 (PROVISIONAL name): HUD element with a string at +0x60 and a timer slot at +0x18 (caller 823DD510).
char* HUDElementInit_823DF900(char* pThis, int nArg)
{
    HUDElementBase_Init_823D5F98((sHUDElementBase*)pThis);
    pThis[4] = 0;
    *(char**)pThis = Vtbl_820A7BC8;
    *(float*)(pThis + 0x40) = 0.0f;
    *(float*)(pThis + 0x44) = 0.0f;
    *(char**)(pThis + 0x18) = Vtbl_820A7BD8;
    *(int*)(pThis + 0x1C) = 0;
    *(float*)(pThis + 0x48) = 0.0f;
    new (pThis + 0x60) std::string();
    *(int*)(pThis + 0x20) = nArg;
    pThis[0x24] = 0;
    *(int*)(pThis + 0x28) = 0;
    pThis[0x2C] = 0;
    *(int*)(pThis + 0x30) = 1;
    unsigned* pRaw = (unsigned*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    unsigned* pCallback;
    if (pRaw)
    {
        pRaw[1] = (unsigned)pThis;
        pRaw[0] = (unsigned)Vtbl_820A7AF0;
        pRaw[2] = (unsigned)HUDTimerCallback_823DFC08;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x18), (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    pThis[4] = 1;
    return pThis;
}

extern char Vtbl_820A80BC[];
extern char Vtbl_820A7890[];
extern void HUDTimerCallback_823E0070();
extern void sub_823D6978(char* pThis); // retail 823D6978 (sub-object constructor at +0x28), declared only
extern char* sub_823D6208(char* pThis); // retail 823D6208 (sub-object constructor at +0x60), declared only
extern void sub_823D5660(char* pThis); // retail 823D5660 (font/Arial Unicode MS holder constructor at +0xC0), declared only

// retail 823DFE70 (PROVISIONAL name): composite HUD element; the timed element at +0x90 owns the timer (+0xA8).
char* HUDElementInit_823DFE70(char* pThis)
{
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    pThis[0xC] = 1;
    *(float*)(pThis + 4) = 0.0f;
    *(float*)(pThis + 8) = 0.0f;
    *(float*)(pThis + 0x10) = 1.0f;
    *(float*)(pThis + 0x14) = 0.0f;
    *(char**)pThis = Vtbl_820A80BC;
    sub_823D6978(pThis + 0x28);
    sub_823D6208(pThis + 0x60);
    char* pTimed = pThis + 0x90;
    HUDElementBase_Init_823D5F98((sHUDElementBase*)pTimed);
    pTimed[4] = 0;
    *(char**)pTimed = Vtbl_820A7BC8;
    *(int*)(pTimed + 0x1C) = 0;
    *(char**)(pTimed + 0x18) = Vtbl_820A7BD8;
    *(char**)(pThis + 0xB0) = Vtbl_820A7890;
    *(int*)(pThis + 0xB4) = 0;
    *(char**)(pThis + 0xB8) = Vtbl_820A7890;
    *(int*)(pThis + 0xBC) = 0;
    sub_823D5660(pThis + 0xC0);
    *(float*)(pThis + 0x174) = 0.0f;
    *(float*)(pThis + 0x178) = 0.0f;
    unsigned* pRaw = (unsigned*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    unsigned* pCallback;
    if (pRaw)
    {
        pRaw[1] = (unsigned)pThis;
        pRaw[0] = (unsigned)Vtbl_820A7AF0;
        pRaw[2] = (unsigned)HUDTimerCallback_823E0070;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimed + 0x18), (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    pTimed[4] = 1;
    *(long long*)(pTimed + 8) = now.QuadPart;
    *(long long*)(pTimed + 0x10) = now.QuadPart;
    *(int*)(pThis + 0x17C) = 0;
    return pThis;
}

extern void HUDTimerCallback_823E5850();
struct HUD_cManagerObj;
HUD_cManagerObj* HUD_cManager_GetInstance(); // HUD_cManager.cpp
extern char* g_pUnknown82DE3F3C_Hud;          // retail 82DE3F3C

// retail 823E4D60 - the argument (what 823D6208 returned) is unused.
char HUD_IsSomethingVisible_823E4D60(char* pUnused) // PROVISIONAL name
{
    // ORIGINAL BUG: a null +0x124 entry is turned into a null object pointer and then read.
    char* pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
    char* pObj = pEntry ? pEntry - 0x20 : 0;
    if (*(int*)(pObj + 0x15cc))
        return ((char*)HUD_cManager_GetInstance())[0x15] != 0;
    return 1;
}

// retail 823E4C00 (PROVISIONAL name): equipment HUD element: five 0x14-byte sub-objects at +0x80..+0xD0 and a timer slot at +0x18 (caller 823E29C0).
char* HUDElementInit_823E4C00(char* pThis)
{
    HUDElementBase_Init_823D5F98((sHUDElementBase*)pThis);
    *(char**)pThis = Vtbl_820A7BC8;
    pThis[4] = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(char**)(pThis + 0x18) = Vtbl_820A7BD8;
    char* pSub50 = sub_823D6208(pThis + 0x50);
    for (int i = 0; i < 5; i++)
    {
        char* pSub = pThis + 0x80 + i * 0x14;
        *(char**)pSub = Vtbl_820A7FA0;
        *(int*)(pSub + 8) = 0;
        *(int*)(pSub + 0xC) = 0;
        *(int*)(pSub + 0x10) = 0;
    }
    *(int*)(pThis + 0x24) = 0;
    *(int*)(pThis + 0x28) = 0;
    *(int*)(pThis + 0x2C) = 0;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    char bFlag = g_pUnknown82DE3F3C ? HUD_IsSomethingVisible_823E4D60(pSub50) : 0;
    pThis[0x20] = bFlag;
    unsigned* pRaw = (unsigned*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    unsigned* pCallback;
    if (pRaw)
    {
        pRaw[1] = (unsigned)pThis;
        pRaw[0] = (unsigned)Vtbl_820A7AF0;
        pRaw[2] = (unsigned)HUDTimerCallback_823E5850;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pThis + 0x18), (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pThis + 8) = now.QuadPart;
    *(long long*)(pThis + 0x10) = now.QuadPart;
    pThis[4] = 1;
    return pThis;
}

extern char Vtbl_820A827C[];
extern void HUDTimerCallback_823E7E10();
extern void* HUD_cMaskImage_GetInstance();
extern char Vtbl_820A7D64[];

// retail 823D2488: image base constructor (PROVISIONAL name)
void sub_823D2488(char* pThis)
{
    void* pMask = HUD_cMaskImage_GetInstance();
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    pThis[0xC] = 1;
    *(float*)(pThis + 4) = 0.0f;
    *(float*)(pThis + 8) = 0.0f;
    pThis[0x28] = 0;
    *(float*)(pThis + 0x10) = 1.0f;
    pThis[0x38] = 0;
    *(float*)(pThis + 0x14) = 0.0f;
    *(float*)(pThis + 0x34) = 0.0f;
    *(int*)(pThis + 0x44) = 0;
    *(void**)(pThis + 0x64) = pMask;
    *(int*)(pThis + 0x7C) = 0;
    pThis[0x68] = 0;
    *(char**)pThis = Vtbl_820A7D64;
    pThis[0x69] = 0;
    for (int i = 0; i < 4; ++i)
        pThis[0xEC + i * 0x18] = 0;
}
void sub_823D0550(char* pThis, std::wstring* pName, int nA, int nB); // retail 823D0550 (set image file)

// retail 823E7C50 (PROVISIONAL name): vehicle.png image element with a timed element at +0x150.
char* HUDElementInit_823E7C50(char* pThis)
{
    sub_823D2488(pThis);
    *(char**)pThis = Vtbl_820A827C;
    char* pTimed = pThis + 0x150;
    HUDElementBase_Init_823D5F98((sHUDElementBase*)pTimed);
    pTimed[4] = 0;
    *(char**)pTimed = Vtbl_820A7BC8;
    *(int*)(pTimed + 0x1C) = 0;
    *(char**)(pTimed + 0x18) = Vtbl_820A7BD8;
    *(float*)(pThis + 0x170) = 1.0f;
    {
        std::wstring strFile(L"vehicle.png");
        sub_823D0550(pThis, &strFile, 0, 0);
    }
    float fWidth = (float)*(int*)(pThis + 0x4C);
    *(int*)(pThis + 0x7C) = 0x88;
    *(float*)(pThis + 0x70) = 680.0f / fWidth;
    *(float*)(pThis + 0x78) = 816.0f / fWidth;
    unsigned* pRaw = (unsigned*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\base\\HUD_cTimer.h", 0x1E7) char[0xC];
    unsigned* pCallback;
    if (pRaw)
    {
        pRaw[1] = (unsigned)pThis;
        pRaw[0] = (unsigned)Vtbl_820A7AF0;
        pRaw[2] = (unsigned)HUDTimerCallback_823E7E10;
        pCallback = pRaw;
    }
    else
        pCallback = 0;
    ReplaceBuffer_82407DD0((sHUDBufferSlot*)(pTimed + 0x18), (char*)pCallback);
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    *(long long*)(pTimed + 8) = now.QuadPart;
    *(long long*)(pTimed + 0x10) = now.QuadPart;
    pTimed[4] = 1;
    return pThis;
}

extern char* g_pUnknown82DE3F3C_Hud;          // retail 82DE3F3C
extern void* g_pClass_8309E1F4;               // retail 8309E1F4 (vehicle class descriptor)

// retail 823E87D0 (PROVISIONAL name): the local player's current vehicle, or 0 when it isn't of the expected class
char* HUD_GetTrackedVehicle_823E87D0()
{
    if (g_pUnknown82DE3F3C_Hud != 0)
    {
        char* pEntry = *(char**)(g_pUnknown82DE3F3C_Hud + 0x124);
        if (pEntry != 0 && pEntry != (char*)0x20)
        {
            char* pVehicle = *(char**)(pEntry - 0x20 + 0x15CC);
            if (pVehicle != 0)
            {
                char* pSub = pVehicle + 0x34;
                char bIsA = ((char (*)(char*, void*))(*(char***)pSub)[1])(pSub, g_pClass_8309E1F4);
                return bIsA ? pVehicle : 0;
            }
        }
    }
    return 0;
}

// retail 823E7480 (PROVISIONAL name): vehicle speed readout; sets the dial colour/scale from fSpeed and the "%3d" text at +0x354.
void HUDVehicleSpeed_Update(char* pThis, float fSpeed)
{
    typedef float (*pfnMax)(void*);
    char* pVehicle = HUD_GetTrackedVehicle_823E87D0();
    float fMax = pVehicle ? (*(pfnMax**)pVehicle)[0x4a8 / 4](pVehicle) : 1.0f;
    float fRatio = fSpeed / fMax;
    char* p = pThis + 0x2c;
    *(float*)(p + 0xf0) = 0.001f;
    *(char*)(p + 0xec) = 1;
    *(float*)(p + 0xf4) = fRatio * 0.8666667f + 0.10196078f;
    *(float*)(p + 0xf8) = 1.0f;
    *(float*)(p + 0xfc) = 1.0f;
    *(float*)(p + 0x100) = 1.0f;
    float fShown = fSpeed;
    if (fSpeed > 30.0f)
        fShown = (fSpeed - 30.0f) * 1.5f + 30.0f;
    *(Fun_Runtime::cString*)(pThis + 0x354) = Fun_Runtime::cString::Format(L"%3d", (int)fShown);
}

// retail 823E4260 (PROVISIONAL name): equipment ammo readout "%3d/%4d": current value from fAmmo, stored at +0x8BC, text at +0x754.
void HUDEquipmentAmmo_Update(char* pThis, float fAmmo)
{
    int nAmmo = (int)fAmmo;
    *(int*)(pThis + 0x8bc) = nAmmo;
    *(Fun_Runtime::cString*)(pThis + 0x754) = Fun_Runtime::cString::Format(L"%3d/%4d", *(int*)(pThis + 0x6c0), nAmmo);
}

extern char* sub_823E4F90(char* pThis); // retail 823E4F90 (resolves the tracked object from the element at +0x28), declared only

// retail 823E4170 (PROVISIONAL name): equipment clip readout "%3d/%4d": current value from fClip (stored at +0x6C0), text at +0x754, bar scale at +0x770.
void HUDEquipmentClip_Update(char* pThis, float fClip)
{
    int nClip = (int)fClip;
    *(int*)(pThis + 0x6c0) = nClip;
    *(Fun_Runtime::cString*)(pThis + 0x754) = Fun_Runtime::cString::Format(L"%3d/%4d", *(int*)(pThis + 0x8bc), nClip);
    char* pObj = sub_823E4F90(*(char**)(pThis + 0x28));
    unsigned nMax = 1;
    if (pObj)
    {
        unsigned nCount = *(unsigned*)(*(char**)(pObj + 0x98) + 0x240);
        if (nCount > 1)
            nMax = nCount;
    }
    char* p = pThis + 0x770;
    *(float*)(p + 0xf0) = 0.001f;
    *(char*)(p + 0xec) = 1;
    *(float*)(p + 0xf4) = fClip / (float)nMax;
    *(float*)(p + 0xf8) = 1.0f;
    *(float*)(p + 0xfc) = 1.0f;
    *(float*)(p + 0x100) = 1.0f;
}

extern char Vtbl_820A8170[];
extern char g_Unknown820A7D04[]; // vtable
extern void* HUD_cImage_GetInstance();

// retail 823D03C0 - PROVISIONAL name: constructor of the element sub-object at +0x2C.
void HUD_cElementSub_Construct_823D03C0(char* p)
{
    void* pImage = HUD_cImage_GetInstance();
    *(int*)(p + 0x1C) = 0;
    *(int*)(p + 0x20) = 0;
    *(int*)(p + 0x24) = 0;
    p[0xC] = 1;
    *(float*)(p + 4) = 0.0f;
    *(float*)(p + 8) = 0.0f;
    p[0x28] = 0;
    *(float*)(p + 0x10) = 1.0f;
    p[0x38] = 0;
    *(float*)(p + 0x14) = 0.0f;
    *(float*)(p + 0x34) = 0.0f;
    *(int*)(p + 0x44) = 0;
    *(void**)(p + 0x64) = pImage;
    *(int*)(p + 0x7C) = 0;
    p[0x68] = 0;
    *(void**)p = g_Unknown820A7D04;
    *(float*)(p + 0xF0) = 1.0f;
    *(int*)(p + 0x100) = 0;
    *(float*)(p + 0xF4) = 1.0f;
    *(float*)(p + 0xF8) = 1.0f;
    *(int*)(p + 0x120) = 0;
    *(int*)(p + 0x140) = 0;
    p[0xEC] = 0;
    p[0xFC] = 0;
    p[0x160] = 0;
}
extern void sub_823D5848(char* pThis, const wchar_t* pFont); // retail 823D5848 (sets the font name), declared only
extern const float g_afHUDFontScale_82BA8D48[];

// retail 823D5E78 - a font scale: the localised override if the string exists, else the built-in table.
float HUD_GetFontScale_823D5E78(int nFont) // PROVISIONAL name
{
    const wchar_t* pText = cLocalisedString::GetString(nFont + 0x622);
    if (pText && *pText)
        return (float)_wtof(pText);
    return g_afHUDFontScale_82BA8D48[nFont];
}
extern void sub_8240A788(); // retail 8240A788 (cFontRendering init), declared only
extern void sub_82400520(char* pList, char** ppItem); // retail 82400520 (list add), declared only
struct sHUDTextureRef { int m_an[8]; };
extern sHUDTextureRef sub_823D1E00(const Fun_Runtime::cString& name, int a, int b, int c); // retail 823D1E00 (texture lookup), declared only

// retail 823D0550 - PROVISIONAL name: sets the image file; nB selects mode 3, otherwise nA picks mode 0 or 1.
__declspec(noinline) void sub_823D0550(char* pThis, std::wstring* pName, int nA, int nB)
{
    const Fun_Runtime::cString& name = *reinterpret_cast<const Fun_Runtime::cString*>(pName);
    int nMode = (nB & 0xff) ? 3 : ((nA & 0xff) ? 1 : 0);
    *(sHUDTextureRef*)(pThis + 0x44) = sub_823D1E00(name, nMode, 0, 0);
    *(int*)(pThis + 0x7c) = *(int*)(pThis + 0x4c);
    *(float*)(pThis + 0x6c) = 0.0f;
    *(float*)(pThis + 0x70) = 0.0f;
    *(float*)(pThis + 0x74) = 1.0f;
    *(float*)(pThis + 0x78) = 1.0f;
}

// retail 823D0478 - PROVISIONAL name: load the scan strip texture into +0x100 and mark it loaded (+0xFC)
void sub_823D0478(char* pThis)
{
    *(sHUDTextureRef*)(pThis + 0x100) = sub_823D1E00(Fun_Runtime::cString(L"scanstrip.png"), 0, 0, 0);
    pThis[0xFC] = 1;
}
extern void sub_823E4770(char* pThis); // retail 823E4770, declared only
extern void sub_823E4918(char* pThis); // retail 823E4918, declared only
extern int g_i_82D94CBC;
extern void HUDObserver_Add_824074C8(char* pThis, unsigned pOwner, void (*pFunc)());
extern void* HUD_cGlobalConfig_GetInstance();

// retail 823E4568 (PROVISIONAL name): equipment "weapons_secondary" element constructor; pOwner at +0x28, Monospace text sub-object at +0x190.
char* HUDElementInit_823E4568(char* pThis, int pOwner)
{
    char* pTimer = pThis + 0x18;
    char* pSub = pThis + 0x2C;
    *(int*)(pTimer + 4) = 0;
    *(int*)(pTimer + 8) = 0;
    *(int*)(pTimer + 0xC) = 0;
    pThis[0xC] = 1;
    *(float*)(pThis + 4) = 0.0f;
    *(float*)(pThis + 8) = 0.0f;
    *(float*)(pThis + 0x10) = 1.0f;
    *(float*)(pThis + 0x14) = 0.0f;
    *(char**)pThis = Vtbl_820A8170;
    HUD_cElementSub_Construct_823D03C0(pSub);
    char* pText = pThis + 0x190;
    sub_823D5660(pText);
    *(int*)(pThis + 0x28) = pOwner;
    sub_823D5848(pText, L"Monospace");
    pText[0x28] = 1;
    *(float*)(pText + 0x2C) = 23.0f;
    *(float*)(pText + 0x30) = 37.0f;
    *(float*)(pThis + 0x194) = 164.0f;
    *(float*)(pThis + 0x198) = 88.0f;
    *(float*)(pText + 0x64) = HUD_GetFontScale_823D5E78(7);
    *(int*)(pText + 0x44) = 0;
    sub_8240A788();
    char* pItem = pText;
    *(int*)(pText + 0x44) = g_i_82D94CBC;
    long long vSize = *(long long*)(pThis + 0x194);
    float fHeight = *(float*)((char*)&vSize + 4);
    *(float*)(pThis + 0x21C) = 68.0f - fHeight;
    sub_82400520(pTimer, &pItem);
    HUD_cGlobalConfig_GetInstance();
    *(float*)(pThis + 0x124) = 1.0f;
    *(float*)(pThis + 0x11C) = 0.4313725531101227f;
    *(float*)(pThis + 0x120) = 0.729411780834198f;
    sub_823D0478(pSub);
    pItem = pSub;
    sub_82400520(pTimer, &pItem);
    HUDObserver_Add_824074C8(*(char**)(pThis + 0x28) + 0xBC, (unsigned)pThis, (void (*)())sub_823E4770);
    HUDObserver_Add_824074C8(*(char**)(pThis + 0x28) + 0xD0, (unsigned)pThis, (void (*)())sub_823E4918);
    sub_823E4770(pThis);
    sub_823E4918(pThis);
    return pThis;
}

extern char* sub_823E57C8(char* pOwner); // retail 823E57C8 (resolves the tracked object from the element owner), declared only
// sub_823D0550 (sets the sprite sheet) is defined above.
extern unsigned g_u_8306BC2C;

// retail 823E4770 (PROVISIONAL name): weapons_secondary element refresh: shows/hides (+0x38), sets the sheet and the u range of the current slot.
void HUDWeaponsSecondary_Refresh(char* pThis)
{
    char* pObj = sub_823E57C8(*(char**)(pThis + 0x28));
    bool bShow;
    if (pObj)
    {
        typedef int (*tfn)(char*);
        tfn pFn = *(tfn*)(*(char**)pObj + 0x458);
        bShow = pFn(pObj) != 0;
    }
    else
        bShow = false;
    pThis[0x38] = bShow;
    if (!bShow)
        return;
    char* pSheet = pThis + 0x2C;
    {
        Fun_Runtime::cString sName("weapons_secondary.png");
        sub_823D0550(pSheet, reinterpret_cast<std::wstring*>(&sName), 0, 0);
    }
    *(float*)(pThis + 0x30) = -12.0f;
    *(float*)(pThis + 0x34) = 0.0f;
    *(int*)(pThis + 0xA8) = 0x88;
    pObj = sub_823E57C8(*(char**)(pThis + 0x28));
    unsigned nIndex;
    if (!pObj)
        nIndex = 2;
    else
    {
        char* pSub = pObj + 0x34;
        typedef char (*tfn2)(char*, unsigned);
        tfn2 pFn2 = *(tfn2*)(*(char**)pSub + 4);
        nIndex = (pFn2(pSub, g_u_8306BC2C) != 0);
    }
    unsigned nFrame;
    if (nIndex < 1)
        nFrame = 0xB;
    else if (nIndex == 1)
        nFrame = 0xC;
    else
        nFrame = 0;
    float fW = (float)*(int*)(pSheet + 0x4C);
    float fStride = (float)*(int*)(pSheet + 0x7C);
    *(float*)(pSheet + 0x70) = (float)(int)nFrame * fStride / fW;
    *(float*)(pSheet + 0x78) = (float)(int)(nFrame + 1) * fStride / fW;
}

// retail 823E4918 (PROVISIONAL name): weapons_secondary element: visibility flag (+0x19C) and the "%d" readout text (+0x220).
void HUDWeaponsSecondary_UpdateText(char* pThis)
{
    char* pObj = sub_823E57C8(*(char**)(pThis + 0x28));
    bool bVisible = false;
    if (pObj)
    {
        typedef int (*tfn)(char*);
        tfn pFn = *(tfn*)(*(char**)pObj + 0x458);
        bVisible = pFn(pObj) != 0;
    }
    if (!bVisible)
    {
        pThis[0x19C] = 0;
        return;
    }
    char* pGame = (char*)g_pUnknown82DE3F3C;
    bool bSuppressed = false;
    if (pGame)
    {
        char* pField = *(char**)(pGame + 0x124);
        if (pField)
        {
            pField -= 0x20;
            if (pField)
                bSuppressed = ((unsigned char)pField[0x234E] >> 4) & 1;
        }
    }
    if (bSuppressed)
    {
        pThis[0x19C] = 0;
        return;
    }
    pThis[0x19C] = 1;
    pObj = sub_823E57C8(*(char**)(pThis + 0x28));
    int nValue = 0;
    if (pObj)
    {
        typedef int (*tfn)(char*);
        tfn pFn = *(tfn*)(*(char**)pObj + 0x458);
        nValue = pFn(pObj);
    }
    *(Fun_Runtime::cString*)(pThis + 0x220) = Fun_Runtime::cString::Format(L"%d", nValue);
}

extern int sub_82AB9D98(const wchar_t* a, const wchar_t* b); // retail 82AB9D98 (wide string compare, 0 when equal), declared only

// retail 823E5100 (PROVISIONAL name): maps a weapon display name to its index (0..15), 16 when unknown.
int HUDWeaponNameToIndex(const wchar_t* pName)
{
    if (sub_82AB9D98(pName, L"Watson HE79 'Grenadier'") == 0)
        return 0;
    if (sub_82AB9D98(pName, L"Watson HE99-X 'Firefly'") == 0)
        return 1;
    if (sub_82AB9D98(pName, L"Watson HE99 'Hotshot'") == 0)
        return 2;
    if (sub_82AB9D98(pName, L"Harman MP-50") == 0)
        return 3;
    if (sub_82AB9D98(pName, L"Ankram MG-60") == 0)
        return 4;
    if (sub_82AB9D98(pName, L"Harlington HMG-90") == 0)
        return 5;
    if (sub_82AB9D98(pName, L"Bastion S600 'Hawkeye'") == 0)
        return 6;
    if (sub_82AB9D98(pName, L"Bastion SX900 'Longshot'") == 0)
        return 7;
    if (sub_82AB9D98(pName, L"Volk_Revolver") == 0)
        return 8;
    if (sub_82AB9D98(pName, L"Smithson 'Punisher'") == 0)
        return 9;
    if (sub_82AB9D98(pName, L"Dempsey 190 'Equalizer'") == 0)
        return 10;
    if (sub_82AB9D98(pName, L"Colby Enforcer Pistol") == 0)
        return 11;
    if (sub_82AB9D98(pName, L"Colby EAR50 Machine Gun") == 0)
        return 12;
    if (sub_82AB9D98(pName, L"Ishkov 'Diktat'") == 0)
        return 13;
    if (sub_82AB9D98(pName, L"Ankram X80 SMG") == 0)
        return 14;
    return (sub_82AB9D98(pName, L"Dempsey SO-6 'Stub'") != 0) + 15;
}

extern char Vtbl_820A82D0[];
extern char Vtbl_820A7B0C[];
extern void sub_823D2488(char* pThis); // retail 823D2488 (sprite sub-object constructor at +0x3C), declared only
extern char* sub_823E8280(char* pThis, int pOwner, int nIndex); // retail 823E8280 (vehicle dial constructor), declared only
extern void sub_823E8148(char* pThis); // retail 823E8148, declared only

// retail 823E7EB8 (PROVISIONAL name): vehicle HUD element constructor; sprite sheet "vehicle.png" at +0x3C plus 7 child elements.
char* HUDVehicleElementInit_823E7EB8(char* pThis, int pOwner)
{
    char* pTimer = pThis + 0x18;
    char* pChildren = pThis + 0x2C;
    char* pSheet = pThis + 0x3C;
    *(int*)(pTimer + 4) = 0;
    *(int*)(pTimer + 8) = 0;
    *(int*)(pTimer + 0xC) = 0;
    pThis[0xC] = 1;
    *(float*)(pThis + 4) = 0.0f;
    *(float*)(pThis + 8) = 0.0f;
    *(char**)pThis = Vtbl_820A82D0;
    *(float*)(pThis + 0x10) = 1.0f;
    *(float*)(pThis + 0x14) = 0.0f;
    *(int*)(pChildren + 4) = 0;
    *(int*)(pChildren + 8) = 0;
    *(int*)(pChildren + 0xC) = 0;
    sub_823D2488(pSheet);
    *(int*)(pThis + 0x28) = pOwner;
    {
        std::wstring sName(L"vehicle.png");
        sub_823D0550(pSheet, reinterpret_cast<std::wstring*>(&sName), 0, 0);
    }
    char* pItem = pSheet;
    *(int*)(pThis + 0xB8) = 0x88;
    float fW = (float)*(int*)(pSheet + 0x4C);
    float fStride = (float)*(int*)(pSheet + 0x7C);
    *(float*)(pSheet + 0x70) = fStride * 8.0f / fW;
    *(float*)(pSheet + 0x78) = fStride * 9.0f / fW;
    sub_82400520(pTimer, &pItem);
    for (int i = 1; i <= 7; i++)
    {
        char* pRaw = (char*)new((eMemType)0x33, "z:\\rtw\\depts\\prog\\libraries\\shared\\hud\\component/HUD_cVehicle.cpp", 0x1d5) char[0xdc];
        if (pRaw)
            pItem = sub_823E8280(pRaw, pOwner, i);
        else
            pItem = 0;
        sub_82400520(pChildren, &pItem);
        pItem = *(char**)(*(char**)(pThis + 0x34) - 4);
        sub_82400520(pTimer, &pItem);
    }
    char* pOwnerObj = *(char**)(pThis + 0x28);
    unsigned* pCb = (unsigned*)new((eMemType)0x33, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cObserver.h", 0x39) char[0xC];
    if (pCb)
    {
        pItem = (char*)pCb;
        pCb[1] = (unsigned)pThis;
        pCb[0] = (unsigned)Vtbl_820A7B0C;
        pCb[2] = (unsigned)sub_823E8148;
    }
    else
        pItem = 0;
    sub_82400520(pOwnerObj + 0x34, &pItem);
    sub_823E8148(pThis);
    return pThis;
}

extern char Vtbl_820A8234[];
extern void sub_823D6838(char* pThis); // retail 823D6838 (dial component constructor at +0x370), declared only
extern void sub_82406830(char* pThis, int pOwner, void (*pFunc)(), char* pTarget, void (*pUpdate)(), std::wstring* pName, std::wstring* pDialName); // retail 82406830 (registers the "vehicle.speed.dial" variation callbacks), declared only

typedef float (*HUDSpeedVfn_t)(void* pThis);

// retail 823E8888 - the speedometer dial's value: |speed| of the tracked vehicle.
float HUD_GetVehicleSpeed_823E8888() // PROVISIONAL name
{
    char* pVehicle = HUD_GetTrackedVehicle_823E87D0();
    if (!pVehicle)
        return 0.0f;
    return fabsf((*(HUDSpeedVfn_t**)pVehicle)[0x358 / 4](pVehicle));
}

// retail 823E70E8 (PROVISIONAL name): vehicle speed dial element ("vehicle.speed.dial"): two "vehicle.png" sprites (+0x2C, +0x178), Monospace readout (+0x2C4).
char* HUDVehicleSpeedElementInit_823E70E8(char* pThis, int pOwner)
{
    char* pTimer = pThis + 0x18;
    char* pSheet1 = pThis + 0x2C;
    char* pSheet2 = pThis + 0x178;
    char* pFont = pThis + 0x2C4;
    char* pDial = pThis + 0x370;
    *(int*)(pTimer + 4) = 0;
    *(int*)(pTimer + 8) = 0;
    *(int*)(pTimer + 0xC) = 0;
    pThis[0xC] = 1;
    *(float*)(pThis + 4) = 0.0f;
    *(float*)(pThis + 8) = 0.0f;
    *(char**)pThis = Vtbl_820A8234;
    *(float*)(pThis + 0x10) = 1.0f;
    *(float*)(pThis + 0x14) = 0.0f;
    sub_823D2488(pSheet1);
    sub_823D2488(pSheet2);
    sub_823D5660(pFont);
    sub_823D6838(pDial);
    *(int*)(pThis + 0x28) = pOwner;
    {
        std::wstring sName(L"vehicle.png");
        sub_823D0550(pSheet1, reinterpret_cast<std::wstring*>(&sName), 0, 0);
    }
    *(int*)(pThis + 0xA8) = 0x88;
    {
        float fW = (float)*(int*)(pSheet1 + 0x4C);
        float fStride = (float)*(int*)(pSheet1 + 0x7C);
        *(float*)(pSheet1 + 0x70) = fStride * 4.0f / fW;
        *(float*)(pSheet1 + 0x78) = fStride * 5.0f / fW;
    }
    {
        std::wstring sName(L"vehicle.png");
        sub_823D0550(pSheet2, reinterpret_cast<std::wstring*>(&sName), 0, 0);
    }
    *(int*)(pThis + 0x1F4) = 0x88;
    char* pItem = pSheet2;
    {
        float fW = (float)*(int*)(pSheet2 + 0x4C);
        float fStride = (float)*(int*)(pSheet2 + 0x7C);
        *(float*)(pSheet2 + 0x70) = fStride * 4.0f / fW;
        *(float*)(pSheet2 + 0x78) = fStride * 5.0f / fW;
    }
    *(float*)(pThis + 0x188) = 0.3f;
    pSheet2[0xEC] = 1;
    *(float*)(pSheet2 + 0xF0) = 0.001f;
    *(float*)(pSheet2 + 0xF4) = 1.0f;
    *(float*)(pSheet2 + 0xF8) = 1.0f;
    *(float*)(pSheet2 + 0xFC) = 1.0f;
    *(float*)(pSheet2 + 0x100) = 1.0f;
    sub_82400520(pTimer, &pItem);
    pItem = pSheet1;
    sub_82400520(pTimer, &pItem);
    sub_823D5848(pFont, L"Monospace");
    *(float*)(pThis + 0x330) = 1.0f;
    *(float*)(pThis + 0x334) = 1.0f;
    *(float*)(pThis + 0x338) = 1.0f;
    pThis[0x34C] = 1;
    pFont[0x28] = 1;
    *(float*)(pFont + 0x2C) = 61.0f;
    *(float*)(pFont + 0x30) = 45.0f;
    *(float*)(pThis + 0x2CC) = 50.0f;
    *(float*)(pThis + 0x2C8) = 68.0f;
    long long vSize = *(long long*)(pThis + 0x2C8);
    *(float*)(pThis + 0x350) = 68.0f - *(float*)((char*)&vSize + 4);
    *(float*)(pFont + 0x64) = HUD_GetFontScale_823D5E78(0xB);
    *(int*)(pFont + 0x44) = 0;
    sub_8240A788();
    pItem = pFont;
    *(int*)(pFont + 0x44) = g_i_82D94CBC;
    sub_82400520(pTimer, &pItem);
    {
        std::wstring sDialName(L"vehicle.speed.dial");
        std::wstring sName(L"vehicle");
        sub_82406830(pDial, *(int*)(pThis + 0x28), (void (*)())HUD_GetVehicleSpeed_823E8888, pThis, (void (*)())HUDVehicleSpeed_Update, &sName, &sDialName);
    }
    return pThis;
}

// retail 823E5C40 (PROVISIONAL name): clears the manager's visible flag (+0x15) and calls its vtable slot 1
void HUD_cManager_ClearVisible_823E5C40()
{
    char* pMgr = (char*)HUD_cManager_GetInstance();
    if (pMgr[0x15] != 0)
    {
        void (*pFunc)(char*) = *(void (**)(char*))(*(int*)pMgr + 4);
        pMgr[0x15] = 0;
        pFunc(pMgr);
    }
}

extern const float Glob_82C626C0;                                    // retail 82C626C0

// retail 823E88E0 (PROVISIONAL name): value from vtable slot 9 of the tracked vehicle's sub-object at +0x146C
float HUD_GetVehicleSubValue_823E88E0()
{
    char* pVehicle = HUD_GetTrackedVehicle_823E87D0();
    if (pVehicle == 0)
        return 0.0f;
    char* pSub = *(char**)(pVehicle + 0x146C);
    if (pSub == 0)
        return Glob_82C626C0;
    return (*(float (**)(char*))(*(int*)pSub + 0x24))(pSub);
}

// retail 823E8960 (PROVISIONAL name): the tracked vehicle's sub-object byte at +0xD1, plus one (0 if none)
char HUD_GetVehicleSubLevel_823E8960()
{
    char* pVehicle = HUD_GetTrackedVehicle_823E87D0();
    if (pVehicle == 0)
        return 0;
    char* pSub = *(char**)(pVehicle + 0x146C);
    if (pSub == 0)
        return 0;
    return *(char*)(pSub + 0xD1) + 1;
}

// retail 823E89D0 (PROVISIONAL name): the tracked vehicle's sub-object flag at +0xD0
bool HUD_GetVehicleSubFlag_823E89D0()
{
    char* pVehicle = HUD_GetTrackedVehicle_823E87D0();
    if (pVehicle == 0 || *(char**)(pVehicle + 0x146C) == 0)
        return false;
    return *(char*)(*(char**)(pVehicle + 0x146C) + 0xD0) != 0;
}

// ---- HUD timed-element copy constructors (PROVISIONAL names; vtable chain 820A7B4C -> 820A7B70 -> 820A7CD4 -> 820A7D04 / 820A7E54) ----
extern char Vtbl_820A7B4C[];
extern char Vtbl_820A7B70[];
extern char Vtbl_820A7CD4[];
extern char Vtbl_820A7D04[];
extern char Vtbl_820A7E54[];
extern char sub_82402950(char* pVec, int nCount); // retail 82402950 (std::vector _Buy), declared only

// retail 82403C40 (PROVISIONAL name): copy constructor of the base timed element (two vtable stages, 82403D18 copies the vector at +0x18).
char* HUDTimedElementBase_Copy_82403C40(char* pThis, char* pOther);

// retail 82403D18 (PROVISIONAL name): copy constructor of a vector of 4-byte entries (begin +4, end +8, capacity +0xC).
char* HUDIntVector_Copy_82403D18(char* pThis, char* pOther)
{
    char cOk = 0;
    int nCount;
    if (*(int*)(pOther + 4) == 0)
        nCount = 0;
    else
        nCount = (*(int*)(pOther + 8) - *(int*)(pOther + 4)) >> 2;
    *(int*)(pThis + 0xC) = 0;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    if (nCount != 0)
        cOk = sub_82402950(pThis, nCount);
    if (cOk != 0)
    {
        int* pEnd = *(int**)(pOther + 8);
        int* pDst = *(int**)(pThis + 4);
        for (int* pSrc = *(int**)(pOther + 4); pEnd != pSrc; pSrc++)
        {
            if (pDst != 0)
                *pDst = *pSrc;
            pDst++;
        }
        *(int**)(pThis + 8) = pDst;
    }
    return pThis;
}

char* HUDTimedElementBase_Copy_82403C40(char* pThis, char* pOther)
{
    *(char**)pThis = Vtbl_820A7B4C;
    *(int*)(pThis + 4) = *(int*)(pOther + 4);
    *(int*)(pThis + 8) = *(int*)(pOther + 8);
    *(char*)(pThis + 0xC) = *(char*)(pOther + 0xC);
    *(int*)(pThis + 0x10) = *(int*)(pOther + 0x10);
    *(int*)(pThis + 0x14) = *(int*)(pOther + 0x14);
    HUDIntVector_Copy_82403D18(pThis + 0x18, pOther + 0x18);
    *(char**)pThis = Vtbl_820A7B70;
    *(char*)(pThis + 0x28) = *(char*)(pOther + 0x28);
    *(int*)(pThis + 0x2C) = *(int*)(pOther + 0x2C);
    *(int*)(pThis + 0x30) = *(int*)(pOther + 0x30);
    *(int*)(pThis + 0x34) = *(int*)(pOther + 0x34);
    *(char*)(pThis + 0x38) = *(char*)(pOther + 0x38);
    *(int*)(pThis + 0x3C) = *(int*)(pOther + 0x3C);
    *(int*)(pThis + 0x40) = *(int*)(pOther + 0x40);
    return pThis;
}

// retail 82403B58 (PROVISIONAL name)
char* HUDTimedElement_Copy_82403B58(char* pThis, char* pOther)
{
    HUDTimedElementBase_Copy_82403C40(pThis, pOther);
    *(char**)pThis = Vtbl_820A7CD4;
    for (int i = 0; i < 8; i++)
        *(int*)(pThis + 0x44 + i * 4) = *(int*)(pOther + 0x44 + i * 4);
    *(int*)(pThis + 0x64) = *(int*)(pOther + 0x64);
    *(char*)(pThis + 0x68) = *(char*)(pOther + 0x68);
    *(char*)(pThis + 0x69) = *(char*)(pOther + 0x69);
    *(int*)(pThis + 0x6C) = *(int*)(pOther + 0x6C);
    *(int*)(pThis + 0x70) = *(int*)(pOther + 0x70);
    *(int*)(pThis + 0x74) = *(int*)(pOther + 0x74);
    *(int*)(pThis + 0x78) = *(int*)(pOther + 0x78);
    *(int*)(pThis + 0x7C) = *(int*)(pOther + 0x7C);
    *(int*)(pThis + 0x80) = *(int*)(pOther + 0x80);
    *(int*)(pThis + 0x84) = *(int*)(pOther + 0x84);
    *(int*)(pThis + 0x88) = *(int*)(pOther + 0x88);
    memcpy(pThis + 0x8C, pOther + 0x8C, 0x60);
    return pThis;
}

// retail 82408D88 (PROVISIONAL name): placement copy (null this is skipped)
void HUDTimedElementA_Copy_82408D88(char* pThis, char* pOther)
{
    if (pThis != 0)
    {
        HUDTimedElement_Copy_82403B58(pThis, pOther);
        *(char**)pThis = Vtbl_820A7D04;
        *(char*)(pThis + 0xEC) = *(char*)(pOther + 0xEC);
        *(int*)(pThis + 0xF0) = *(int*)(pOther + 0xF0);
        *(int*)(pThis + 0xF4) = *(int*)(pOther + 0xF4);
        *(int*)(pThis + 0xF8) = *(int*)(pOther + 0xF8);
        *(char*)(pThis + 0xFC) = *(char*)(pOther + 0xFC);
        for (int i = 0; i < 8; i++)
            *(int*)(pThis + 0x100 + i * 4) = *(int*)(pOther + 0x100 + i * 4);
        memcpy(pThis + 0x120, pOther + 0x120, 0x40);
        *(char*)(pThis + 0x160) = *(char*)(pOther + 0x160);
    }
}

// retail 82408E48 (PROVISIONAL name): placement copy (null this is skipped)
void HUDTimedElementB_Copy_82408E48(char* pThis, char* pOther)
{
    if (pThis != 0)
    {
        HUDTimedElement_Copy_82403B58(pThis, pOther);
        *(char**)pThis = Vtbl_820A7E54;
        for (int i = 0; i < 8; i++)
            *(int*)(pThis + 0xEC + i * 4) = *(int*)(pOther + 0xEC + i * 4);
    }
}

extern char* sub_82408438(char* pThis, char* pOther); // retail 82408438 (vector assign), declared only

// retail 82408218 (PROVISIONAL name): assignment of the timed-element fields (no vtable change); the vector at +0x18 goes through 82408438.
char* HUDTimedElement_Assign_82408218(char* pThis, char* pOther)
{
    *(int*)(pThis + 4) = *(int*)(pOther + 4);
    *(int*)(pThis + 8) = *(int*)(pOther + 8);
    *(char*)(pThis + 0xC) = *(char*)(pOther + 0xC);
    *(int*)(pThis + 0x10) = *(int*)(pOther + 0x10);
    *(int*)(pThis + 0x14) = *(int*)(pOther + 0x14);
    sub_82408438(pThis + 0x18, pOther + 0x18);
    *(char*)(pThis + 0x28) = *(char*)(pOther + 0x28);
    *(int*)(pThis + 0x2C) = *(int*)(pOther + 0x2C);
    *(int*)(pThis + 0x30) = *(int*)(pOther + 0x30);
    *(int*)(pThis + 0x34) = *(int*)(pOther + 0x34);
    *(char*)(pThis + 0x38) = *(char*)(pOther + 0x38);
    *(int*)(pThis + 0x3C) = *(int*)(pOther + 0x3C);
    *(int*)(pThis + 0x40) = *(int*)(pOther + 0x40);
    for (int i = 0; i < 8; i++)
        *(int*)(pThis + 0x44 + i * 4) = *(int*)(pOther + 0x44 + i * 4);
    *(int*)(pThis + 0x64) = *(int*)(pOther + 0x64);
    *(char*)(pThis + 0x68) = *(char*)(pOther + 0x68);
    *(char*)(pThis + 0x69) = *(char*)(pOther + 0x69);
    *(int*)(pThis + 0x6C) = *(int*)(pOther + 0x6C);
    *(int*)(pThis + 0x70) = *(int*)(pOther + 0x70);
    *(int*)(pThis + 0x74) = *(int*)(pOther + 0x74);
    *(int*)(pThis + 0x78) = *(int*)(pOther + 0x78);
    *(int*)(pThis + 0x7C) = *(int*)(pOther + 0x7C);
    *(int*)(pThis + 0x80) = *(int*)(pOther + 0x80);
    *(int*)(pThis + 0x84) = *(int*)(pOther + 0x84);
    *(int*)(pThis + 0x88) = *(int*)(pOther + 0x88);
    *(int*)(pThis + 0x8C) = *(int*)(pOther + 0x8C);
    *(int*)(pThis + 0x90) = *(int*)(pOther + 0x90);
    *(int*)(pThis + 0x94) = *(int*)(pOther + 0x94);
    *(int*)(pThis + 0x98) = *(int*)(pOther + 0x98);
    *(int*)(pThis + 0x9C) = *(int*)(pOther + 0x9C);
    *(int*)(pThis + 0xA0) = *(int*)(pOther + 0xA0);
    *(int*)(pThis + 0xA4) = *(int*)(pOther + 0xA4);
    *(int*)(pThis + 0xA8) = *(int*)(pOther + 0xA8);
    *(int*)(pThis + 0xAC) = *(int*)(pOther + 0xAC);
    *(int*)(pThis + 0xB0) = *(int*)(pOther + 0xB0);
    *(int*)(pThis + 0xB4) = *(int*)(pOther + 0xB4);
    *(int*)(pThis + 0xB8) = *(int*)(pOther + 0xB8);
    *(int*)(pThis + 0xBC) = *(int*)(pOther + 0xBC);
    *(int*)(pThis + 0xC0) = *(int*)(pOther + 0xC0);
    *(int*)(pThis + 0xC4) = *(int*)(pOther + 0xC4);
    *(int*)(pThis + 0xC8) = *(int*)(pOther + 0xC8);
    *(int*)(pThis + 0xCC) = *(int*)(pOther + 0xCC);
    *(int*)(pThis + 0xD0) = *(int*)(pOther + 0xD0);
    *(int*)(pThis + 0xD4) = *(int*)(pOther + 0xD4);
    *(int*)(pThis + 0xD8) = *(int*)(pOther + 0xD8);
    *(int*)(pThis + 0xDC) = *(int*)(pOther + 0xDC);
    *(int*)(pThis + 0xE0) = *(int*)(pOther + 0xE0);
    *(int*)(pThis + 0xE4) = *(int*)(pOther + 0xE4);
    *(int*)(pThis + 0xE8) = *(int*)(pOther + 0xE8);
    return pThis;
}

// retail 82408198 (PROVISIONAL name): assignment of the extended element (adds 0xEC..0x108).
char* HUDTimedElementB_Assign_82408198(char* pThis, char* pOther)
{
    HUDTimedElement_Assign_82408218(pThis, pOther);
    for (int i = 0; i < 8; i++)
        *(int*)(pThis + 0xEC + i * 4) = *(int*)(pOther + 0xEC + i * 4);
    return pThis;
}

// retail 824080C0 (PROVISIONAL name): assignment of the extended element A (adds the 0xEC..0x160 block, three 8-word runs at 0x100/0x120/0x140).
char* HUDTimedElementA_Assign_824080C0(char* pThis, char* pOther)
{
    HUDTimedElement_Assign_82408218(pThis, pOther);
    *(char*)(pThis + 0xEC) = *(char*)(pOther + 0xEC);
    *(int*)(pThis + 0xF0) = *(int*)(pOther + 0xF0);
    *(int*)(pThis + 0xF4) = *(int*)(pOther + 0xF4);
    *(int*)(pThis + 0xF8) = *(int*)(pOther + 0xF8);
    *(char*)(pThis + 0xFC) = *(char*)(pOther + 0xFC);
    for (int i = 0; i < 8; i++)
        *(int*)(pThis + 0x100 + i * 4) = *(int*)(pOther + 0x100 + i * 4);
    for (int i = 0; i < 8; i++)
        *(int*)(pThis + 0x120 + i * 4) = *(int*)(pOther + 0x120 + i * 4);
    for (int i = 0; i < 8; i++)
        *(int*)(pThis + 0x140 + i * 4) = *(int*)(pOther + 0x140 + i * 4);
    *(char*)(pThis + 0x160) = *(char*)(pOther + 0x160);
    return pThis;
}

// retail 823E29A0 (PROVISIONAL name; vtable 820A80BC slot 29): clears byte +0xC and sets +0xE10 from the float at
// offset 0x14 of the constant block at 82C432B0.
extern float g_82C432B0[]; // retail 82C432B0
void HUD_cElement_Slot29_823E29A0(char* pThis)
{
    pThis[0xC] = 0;
    *(float*)(pThis + 0xE10) = g_82C432B0[0x14 / 4];
}

// retail 823D1310 (PROVISIONAL name): writes the (+0x48, +0x7C) integer pair of the source as two floats, or 0.0f/0.0f if +0x44 is null.
extern float g_f820722DC;
void HUD_cElement_GetIntPairAsFloats_823D1310(float* pOut, char* pSrc)
{
    if (*(int*)(pSrc + 0x44) == 0)
    {
        pOut[0] = g_f820722DC;
        pOut[1] = g_f820722DC;
        return;
    }
    pOut[0] = (float)*(int*)(pSrc + 0x48);
    pOut[1] = (float)*(int*)(pSrc + 0x7C);
}

// retail 823D1378 (PROVISIONAL name; tail call): releases the image resources of the element's image at +0x64.
extern void HUDImage_ReleaseResources_823D1838(void* pThis);
void HUD_cElement_ReleaseImage_823D1378(char* pThis)
{
    HUDImage_ReleaseResources_823D1838(*(void**)(pThis + 0x64));
}

// retail 823D1368 (PROVISIONAL name; vtable 820A7CD4 slot 5): clears the global at 82DE2804.
extern int g_82DE2804; // retail 82DE2804
void HUD_cElement_Slot5_823D1368(char* pThis)
{
    g_82DE2804 = 0;
}

// retail 823D2478 / 823D2AC8 / 823D2B48 (PROVISIONAL names): slots returning the address of a global shutdown routine.
extern int ShutdownGlobal_823D2408(int nArg);
extern int ShutdownGlobal_823D2A58(int nArg);
extern int ShutdownGlobal_823D2AD8(int nArg);

void* HUD_cElement_Slot13_823D2478(char* pThis)
{
    return (void*)ShutdownGlobal_823D2408;
}

// retail 823D2538 (PROVISIONAL name): sets up band n (stride 0x18 from +0xEC): enabled flag, lo clamped to the epsilon at 820722D0,
// hi, and a 3-float colour copied from pVec.
extern float g_f820722D0;
extern float g_f820722CC;
void HUD_cElement_SetBand_823D2538(char* pThis, int n, float fLo, float fHi, const float* pVec)
{
    char* pBand = pThis + n * 0x18;
    float* pLo = (float*)(pThis + (n + 10) * 0x18);
    *(char*)(pBand + 0xEC) = 1;
    *pLo = fLo;
    if (fLo < g_f820722D0)
        *pLo = g_f820722D0;
    *(float*)(pBand + 0xF4) = fHi;
    *(float*)(pBand + 0xF8) = pVec[0];
    *(float*)(pBand + 0xFC) = pVec[1];
    *(float*)(pBand + 0x100) = pVec[2];
}

void* HUD_cElement_Slot13_823D2AC8(char* pThis)
{
    return (void*)ShutdownGlobal_823D2A58;
}

void* HUD_cElement_Slot25_823D2B48(char* pThis)
{
    return (void*)ShutdownGlobal_823D2AD8;
}

// retail 823D2B58 (PROVISIONAL name): constructor of the HUD element class with vtable 820A7D94 (slots 13/25 at 823D2AC8/823D2B48).
extern char Vtbl_820A7D94[];
extern void* HUD_cDynamicImage_GetInstance();
char* HUD_cElement_Construct_823D2B58(char* pThis)
{
    void* pImage = HUD_cDynamicImage_GetInstance();
    float fZero = g_f820722DC;
    float fOne = g_f820722CC;
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    *(char*)(pThis + 0x0C) = 1;
    *(float*)(pThis + 0x04) = fZero;
    *(float*)(pThis + 0x08) = fZero;
    *(char*)(pThis + 0x28) = 0;
    *(float*)(pThis + 0x10) = fOne;
    *(char*)(pThis + 0x38) = 0;
    *(float*)(pThis + 0x14) = fZero;
    *(float*)(pThis + 0x34) = fZero;
    *(int*)(pThis + 0x44) = 0;
    *(void**)(pThis + 0x64) = pImage;
    *(int*)(pThis + 0x7C) = 0;
    *(char*)(pThis + 0x68) = 0;
    *(char**)pThis = Vtbl_820A7D94;
    *(int*)(pThis + 0x108) = 0;
    return pThis;
}

// retail 823D36F0 (PROVISIONAL name; vtable 820A7E54 slot 26): copies four 4-float runs from +0x68..+0xA4 into the device
// constant block (+0x700, +0x710, +0x720, +0x1700) and sets the dirty bit 63 of each of the four 64-bit masks.
extern char g_Device_82D07F98[];
void HUD_cElement_Slot26_823D36F0(char* pThis)
{
    char* pDev = *(char**)(g_Device_82D07F98 + 4);
    *(float*)(pDev + 0x700) = *(float*)(pThis + 0x68);
    *(float*)(pDev + 0x704) = *(float*)(pThis + 0x6C);
    *(float*)(pDev + 0x708) = *(float*)(pThis + 0x70);
    *(float*)(pDev + 0x70C) = *(float*)(pThis + 0x74);
    *(unsigned long long*)(pDev + 0) |= 0x8000000000000000ULL;
    pDev = *(char**)(g_Device_82D07F98 + 4);
    *(float*)(pDev + 0x710) = *(float*)(pThis + 0x78);
    *(float*)(pDev + 0x714) = *(float*)(pThis + 0x7C);
    *(float*)(pDev + 0x718) = *(float*)(pThis + 0x80);
    *(float*)(pDev + 0x71C) = *(float*)(pThis + 0x84);
    *(unsigned long long*)(pDev + 0) |= 0x8000000000000000ULL;
    pDev = *(char**)(g_Device_82D07F98 + 4);
    *(float*)(pDev + 0x720) = *(float*)(pThis + 0x88);
    *(float*)(pDev + 0x724) = *(float*)(pThis + 0x8C);
    *(float*)(pDev + 0x728) = *(float*)(pThis + 0x90);
    *(float*)(pDev + 0x72C) = *(float*)(pThis + 0x94);
    *(unsigned long long*)(pDev + 0) |= 0x8000000000000000ULL;
    pDev = *(char**)(g_Device_82D07F98 + 4);
    *(float*)(pDev + 0x1700) = *(float*)(pThis + 0x98);
    *(float*)(pDev + 0x1704) = *(float*)(pThis + 0x9C);
    *(float*)(pDev + 0x1708) = *(float*)(pThis + 0xA0);
    *(float*)(pDev + 0x170C) = *(float*)(pThis + 0xA4);
    *(unsigned long long*)(pDev + 8) |= 0x8000000000000000ULL;
}

// ---- scalar deleting destructors of HUD element classes (PROVISIONAL names; vtable 820A7B4C base chain) ----
// Evidence: s_vt3c vtable-slot scan lists HUD_cElement.cpp as the only owner (vtables 820A7B70/820A7CD4/820A7D64/820A7E54/820A80BC/820A827C/820A82D0).
extern void sub_821FF1D0(void* pVector);          // retail 821FF1D0 (cVector dtor)
extern void DtorBodyVT7BD8(unsigned* p);          // retail 82404800
extern int LinearHelper_823D57E0(int);            // retail 823D57E0
extern int Linear_823D6A58(int p0);               // retail 823D6A58
extern char Vtbl_820A7BDC[];                      // retail 820A7BDC

// retail 823D0350
char* HUD_cElement_DeletingDtor_823D0350(char* pThis, unsigned nFlags)
{
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 823DE3C8
char* HUD_cElement_DeletingDtor_823DE3C8(char* pThis, unsigned nFlags)
{
    char* pSub = pThis + 0x1A0;
    *(char**)pSub = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    pSub = pThis + 0x180;
    *(char**)pSub = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    pSub = pThis + 0x160;
    *(char**)pSub = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    LinearHelper_823D57E0((int)(pThis + 0xA8));
    Dtor_82403E00(pThis + 0xA0);
    Dtor_82403E00(pThis + 0x98);
    pSub = pThis + 0x68;
    *(char**)pSub = Vtbl_820A7BDC;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x24));
    DtorBodyVT7BD8((unsigned*)(pSub + 0x1C));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    Linear_823D6A58((int)(pThis + 0x30));
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 823DFFB0
char* HUD_cElement_DeletingDtor_823DFFB0(char* pThis, unsigned nFlags)
{
    LinearHelper_823D57E0((int)(pThis + 0xC0));
    Dtor_82403E00(pThis + 0xB8);
    Dtor_82403E00(pThis + 0xB0);
    char* pSub = pThis + 0x90;
    *(char**)pSub = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    pSub = pThis + 0x60;
    *(char**)pSub = Vtbl_820A7BDC;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x24));
    DtorBodyVT7BD8((unsigned*)(pSub + 0x1C));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    Linear_823D6A58((int)(pThis + 0x28));
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 823E0718
char* HUD_cElement_DeletingDtor_823E0718(char* pThis, unsigned nFlags)
{
    char* pSub = pThis + 0x1AC;
    *(char**)pSub = Vtbl_820A7B4C;
    sub_821FF1D0(pSub + 0x18);
    pSub = pThis + 0x48;
    *(char**)pSub = Vtbl_820A7B4C;
    sub_821FF1D0(pSub + 0x18);
    pSub = pThis + 0x28;
    *(char**)pSub = Vtbl_820A7BC8;
    DtorBodyVT7BD8((unsigned*)(pSub + 0x18));
    HUDElementBase_Term_823D6078((sHUDElementBase*)pSub);
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 823E80A8
char* HUD_cElement_DeletingDtor_823E80A8(char* pThis, unsigned nFlags)
{
    char* pSub = pThis + 0x3C;
    *(char**)pSub = Vtbl_820A7B4C;
    sub_821FF1D0(pSub + 0x18);
    char* pVec = pThis + 0x2C;
    if (*(void**)(pVec + 4) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(pVec + 4), Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    *(int*)(pVec + 4) = 0;
    *(int*)(pVec + 8) = 0;
    *(int*)(pVec + 0xC) = 0;
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}

// retail 823E8470
char* HUD_cElement_DeletingDtor_823E8470(char* pThis, unsigned nFlags)
{
    LinearHelper_823D57E0((int)(pThis + 0x30));
    *(char**)pThis = Vtbl_820A7B4C;
    sub_821FF1D0(pThis + 0x18);
    if ((nFlags & 1) && pThis)
        operator delete(pThis);
    return pThis;
}
