// HUD element registry (PROVISIONAL names): every HUD element base registers itself in a 2000-slot table.
#include <math.h>
#include <string>
#include "fundamental/Memory.h"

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
