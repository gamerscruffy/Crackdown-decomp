// XL_cSituation.cpp (partial)
#include "live/XL_cSituation.h"

namespace Live
{

template class cSingleton<cSituation>; // retail 8213A868

} // namespace Live

#include "fundamental/Memory.h"

extern char Vtbl_820ACE24[];                 // retail 820ACE24 (reference-pointer slot)
extern char Vtbl_820ACDBC[];                 // retail 820ACDBC (property object)
extern char Vtbl_820ACDEC[];                 // retail 820ACDEC (property object, last slot)
extern void RefPtr_Release_8245B9B8(void* pSlot); // retail 8245B9B8 (releases the reference held at +4)

// 0x18-byte reference-counted property object created by the block constructor below (PROVISIONAL names).
struct sLiveProperty
{
    char* m_pVtbl;      // +0
    int m_nRefCount;    // +4
    char m_bFlag;       // +8
    unsigned m_nId;     // +0xC
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

static __forceinline void SituationAssignProperty(char* pSlot, char* pVtbl, unsigned nId, int nLine)
{
    sLiveProperty* p = new((eMemType)0, __FILE__, nLine) sLiveProperty;
    if (p)
    {
        p->m_nRefCount = 0;
        p->m_bFlag = 0;
        p->m_pVtbl = pVtbl;
        p->m_nId = nId;
    }
    RefPtr_Release_8245B9B8(pSlot);
    *(sLiveProperty**)(pSlot + 4) = p;
    if (p)
        p->m_nRefCount = p->m_nRefCount + 1;
}

// retail 82424DE0 - PROVISIONAL name: constructs four reference-pointer slots (+0,+8,+0x10,+0x18; vtable 820ACE24) and fills
// them with new property objects (ids 0x20000047, 0x20000048, 0x2000004B, 0x2000004C).
char* XL_cSituation_PropertyBlock_Ctor_82424DE0(char* pThis)
{
    *(char**)(pThis + 0x0) = Vtbl_820ACE24;
    *(int*)(pThis + 0x4) = 0;
    *(char**)(pThis + 0x8) = Vtbl_820ACE24;
    *(int*)(pThis + 0xC) = 0;
    *(char**)(pThis + 0x10) = Vtbl_820ACE24;
    *(int*)(pThis + 0x14) = 0;
    *(char**)(pThis + 0x18) = Vtbl_820ACE24;
    *(int*)(pThis + 0x1C) = 0;
    SituationAssignProperty(pThis + 0x0, Vtbl_820ACDBC, 0x20000047, 0x189);
    SituationAssignProperty(pThis + 0x8, Vtbl_820ACDBC, 0x20000048, 0x18A);
    SituationAssignProperty(pThis + 0x10, Vtbl_820ACDBC, 0x2000004B, 0x18B);
    SituationAssignProperty(pThis + 0x18, Vtbl_820ACDEC, 0x2000004C, 0x18C);
    return pThis;
}

extern char Vtbl_820ACD8C[]; // retail 820ACD8C (property object)

// 0x14-byte reference-counted property object (PROVISIONAL name); +0x10 is left unset by the constructors.
struct sLiveProperty14
{
    char* m_pVtbl;
    int m_nRefCount;
    char m_bFlag;
    unsigned m_nId;
    unsigned m_nUnknown10;
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

static __forceinline void SituationAssignProperty14(char* pSlot, unsigned nId, int nLine)
{
    sLiveProperty14* p = new((eMemType)0x40, __FILE__, nLine) sLiveProperty14;
    if (p)
    {
        p->m_nRefCount = 0;
        p->m_bFlag = 0;
        p->m_pVtbl = Vtbl_820ACD8C;
        p->m_nId = nId;
    }
    RefPtr_Release_8245B9B8(pSlot);
    *(sLiveProperty14**)(pSlot + 4) = p;
    if (p)
        p->m_nRefCount = p->m_nRefCount + 1;
}

// retail 82425EB0 - PROVISIONAL name: constructs five reference-pointer slots (+0,+8,+0x10,+0x18,+0x20) and fills them with new
// property objects (ids 0x1000022F, 0x10000232, 0x10000230, 0x10000233, 0x10000231 into +0, +0x18, +8, +0x20, +0x10).
char* XL_cSituation_PropertyBlock5_Ctor_82425EB0(char* pThis)
{
    char* pSlot8 = pThis + 0x8;
    char* pSlot10 = pThis + 0x10;
    char* pSlot18 = pThis + 0x18;
    char* pSlot20 = pThis + 0x20;
    *(char**)pThis = Vtbl_820ACE24;
    *(int*)(pThis + 0xC) = 0;
    *(int*)(pThis + 0x14) = 0;
    *(int*)(pThis + 0x1C) = 0;
    *(int*)(pThis + 0x24) = 0;
    *(int*)(pThis + 0x4) = 0;
    *(char**)pSlot8 = Vtbl_820ACE24;
    *(char**)pSlot10 = Vtbl_820ACE24;
    *(char**)pSlot18 = Vtbl_820ACE24;
    *(char**)pSlot20 = Vtbl_820ACE24;
    SituationAssignProperty14(pThis, 0x1000022F, 0x2A7);
    SituationAssignProperty14(pSlot18, 0x10000232, 0x2A8);
    SituationAssignProperty14(pSlot8, 0x10000230, 0x2A9);
    SituationAssignProperty14(pSlot20, 0x10000233, 0x2AA);
    SituationAssignProperty14(pSlot10, 0x10000231, 0x2AB);
    return pThis;
}
