// Destructor bodies of cVector-like containers that destroy each element then free the buffer (PROVISIONAL grouping/names).
// Layout: +4 begin, +8 end, +0xC capacity end.
#include "fundamental/Memory.h"

extern char Vtbl_820C7748[]; // retail 820C7748
struct cVectorBody { int m_Unknown0; char* m_pBegin; char* m_pEnd; char* m_pCapEnd; };

extern void Dtor_821BF3C0(void* pThis); // retail 821BF3C0
extern void Dtor_821CA788(void* pThis); // retail 821CA788
extern void Dtor_821CD0D8(void* pThis); // retail 821CD0D8

// retail 821D1658: element stride 0x20, element destroyed at +8
void VectorDtor_821D1658(cVectorBody* pThis)
{
    char* p = pThis->m_pBegin;
    if (p)
    {
        char* e = pThis->m_pEnd;
        for (; p != e; p += 0x20)
            Dtor_821BF3C0(p + 8);
        if (pThis->m_pBegin)
        {
            Fun_Runtime::cMemoryBlock block(pThis->m_pBegin, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
    }
    pThis->m_pBegin = 0;
    pThis->m_pEnd = 0;
    pThis->m_pCapEnd = 0;
}

// retail 821D1850: element stride 0x48, element destroyed at +0x18
void VectorDtor_821D1850(cVectorBody* pThis)
{
    char* p = pThis->m_pBegin;
    if (p)
    {
        char* e = pThis->m_pEnd;
        for (; p != e; p += 0x48)
            Dtor_821CA788(p + 0x18);
        if (pThis->m_pBegin)
        {
            Fun_Runtime::cMemoryBlock block(pThis->m_pBegin, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
    }
    pThis->m_pBegin = 0;
    pThis->m_pEnd = 0;
    pThis->m_pCapEnd = 0;
}

// retail 821D1A00: element stride 0x40, element destroyed at +0x20
void VectorDtor_821D1A00(cVectorBody* pThis)
{
    char* p = pThis->m_pBegin;
    if (p)
    {
        char* e = pThis->m_pEnd;
        for (; p != e; p += 0x40)
            Dtor_821BF3C0(p + 0x20);
        if (pThis->m_pBegin)
        {
            Fun_Runtime::cMemoryBlock block(pThis->m_pBegin, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
    }
    pThis->m_pBegin = 0;
    pThis->m_pEnd = 0;
    pThis->m_pCapEnd = 0;
}

// retail 821D1D38: element stride 0x38, element destroyed at +0x8
void VectorDtor_821D1D38(cVectorBody* pThis)
{
    char* p = pThis->m_pBegin;
    if (p)
    {
        char* e = pThis->m_pEnd;
        for (; p != e; p += 0x38)
            Dtor_821CD0D8(p + 0x8);
        if (pThis->m_pBegin)
        {
            Fun_Runtime::cMemoryBlock block(pThis->m_pBegin, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
    }
    pThis->m_pBegin = 0;
    pThis->m_pEnd = 0;
    pThis->m_pCapEnd = 0;
}

// retail 821D1ED8: element stride 0x38, element destroyed at +0x8
void VectorDtor_821D1ED8(cVectorBody* pThis)
{
    char* p = pThis->m_pBegin;
    if (p)
    {
        char* e = pThis->m_pEnd;
        for (; p != e; p += 0x38)
            Dtor_821CA788(p + 0x8);
        if (pThis->m_pBegin)
        {
            Fun_Runtime::cMemoryBlock block(pThis->m_pBegin, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
    }
    pThis->m_pBegin = 0;
    pThis->m_pEnd = 0;
    pThis->m_pCapEnd = 0;
}

// retail 8244A608: clears a word at +0 then releases the plain buffer of the vector at +4
void VectorBufferDtor_8244A608(cVectorBody* pThis)
{
    char* pZero = 0;
    pThis->m_Unknown0 = (int)pZero;
    cVectorBody* pVec = (cVectorBody*)((char*)pThis + 4);
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = pZero;
    pVec->m_pEnd = pZero;
    pVec->m_pCapEnd = pZero;
}

// retail 82542FE8: stores vtable 820C7748 at +0 then releases the plain buffer of the vector at +4
void VectorBufferDtor_82542FE8(cVectorBody* pThis)
{
    pThis->m_Unknown0 = (int)Vtbl_820C7748;
    cVectorBody* pVec = (cVectorBody*)((char*)pThis + 4);
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = 0;
    pVec->m_pEnd = 0;
    pVec->m_pCapEnd = 0;
}

// Inlined std::basic_string<wchar_t> storage (VC8 layout: SSO buffer/ptr union, size at +0x10, capacity at +0x14).
struct sWStrBody { wchar_t* m_pPtr; char m_Pad[0x10 - 4]; unsigned m_nSize; unsigned m_nRes; };

// retail 821D6688: std::_Destroy over [first,last) of 0x54-byte elements whose wstring sits at +0x20
void DestroyRange_821D6688(char* pUnused, char* pFirst, char* pLast)
{
    if (pFirst == pLast)
        return;
    sWStrBody* pStr = (sWStrBody*)(pFirst + 0x20);
    do
    {
        if (pStr->m_nRes >= 8 && pStr->m_pPtr)
        {
            Fun_Runtime::cMemoryBlock block(pStr->m_pPtr, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
        pStr->m_nRes = 7;
        pStr->m_nSize = 0;
        *(short*)pStr = 0;
        pStr = (sWStrBody*)((char*)pStr + 0x54);
    } while ((char*)pStr - 0x20 != pLast);
}
