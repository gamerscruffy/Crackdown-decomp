// atexit destructors of global vector containers (PROVISIONAL names; owner modules unidentified).
#include "fundamental/Memory.h"
#include "core/StaticVectorGlobals.h"

// retail 821D0630
void StaticVectorDtor_821D0630()
{
    sStaticVector* pVec = &g_StaticVector_82DF3D78;
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = 0;
    pVec->m_pEnd = 0;
    pVec->m_pCapEnd = 0;
}

// retail 82370598
void StaticVectorDtor_82370598()
{
    sStaticVector* pVec = &g_StaticVector_8306D7C8;
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = 0;
    pVec->m_pEnd = 0;
    pVec->m_pCapEnd = 0;
}

// retail 82390270
void StaticVectorDtor_82390270()
{
    sStaticVector* pVec = &g_StaticVector_83071088;
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = 0;
    pVec->m_pEnd = 0;
    pVec->m_pCapEnd = 0;
}

struct sPtrCount { char* m_pData; unsigned m_nCount; };

// retail 8243B780: releases a counted buffer (PROVISIONAL name; owner unidentified)
void ReleaseCountedBuffer_8243B780(sPtrCount* pThis)
{
    if (pThis->m_nCount)
    {
        char* pData = pThis->m_pData;
        unsigned zero = 0;
        if (pData)
        {
            Fun_Runtime::cMemoryBlock block(pData, (Fun_Runtime::eMemCtorType)2);
            block.Deallocate();
            pThis->m_pData = (char*)zero;
        }
        pThis->m_nCount = zero;
    }
}

namespace {
struct sPtrAt4 { int m_Unknown0; char* m_pData; };
}

sPtrAt4* ReplaceBuffer_82407DD0(sPtrAt4* pThis, char* pNew)
{
    if (pThis->m_pData)
    {
        Fun_Runtime::cMemoryBlock block(pThis->m_pData, (Fun_Runtime::eMemCtorType)1);
        block.Deallocate();
        pThis->m_pData = 0;
    }
    pThis->m_pData = pNew;
    return pThis;
}

// retail 825FAC38
void StaticVectorDtor_825FAC38()
{
    sStaticVector* pVec = &g_StaticVector_83194EDC;
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = 0;
    pVec->m_pEnd = 0;
    pVec->m_pCapEnd = 0;
}

// retail 826A90B0
void StaticVectorDtor_826A90B0()
{
    sStaticVector* pVec = &g_StaticVector_831A4650;
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = 0;
    pVec->m_pEnd = 0;
    pVec->m_pCapEnd = 0;
}

// retail 82B62FF0
void StaticVectorDtor_82B62FF0()
{
    sStaticVector* pVec = &g_StaticVector_835D4464;
    if (pVec->m_pBegin)
    {
        Fun_Runtime::cMemoryBlock block(pVec->m_pBegin, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    pVec->m_pBegin = 0;
    pVec->m_pEnd = 0;
    pVec->m_pCapEnd = 0;
}
