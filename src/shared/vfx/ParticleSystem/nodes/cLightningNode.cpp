// cLightningNode.cpp - z:\rtw\depts\prog\libraries\shared\vfx\ParticleSystem/Nodes/cLightningNode.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"
#include <new>

extern char Glob_820DAE24[]; // vtable

struct sLightningPoint { float m_afPosition[4]; int m_Unknown10; int m_nUnknown14; int m_Unknown18[2]; }; // 0x20 bytes

// 825EA930 - PROVISIONAL name: constructor; consumes a 0x34-byte, 4-aligned definition from the data cursor.
void* cLightningNode_Construct_825EA930(void* pMem, void* pArg)
{
    char* pThis = (char*)pMem;
    unsigned int* pCursor = (unsigned int*)pArg;
    *(void**)pThis = Glob_820DAE24;
    *(int*)(pThis + 4) = 0;
    *(int*)(pThis + 8) = 0;
    *(int*)(pThis + 0x98) = 0;
    *(int*)(pThis + 0x9c) = 0;
    *(int*)(pThis + 0xa0) = 0;
    *(int*)(pThis + 0xa4) = 0;
    pThis[0x94] = 1;
    *pCursor = (*pCursor + 3) & ~3u;
    *(unsigned int*)(pThis + 0xc) = *pCursor;
    *pCursor += 0x34;
    unsigned int nCount = (*(unsigned int**)(pThis + 0xc))[1] + 1;
    size_t nSize = nCount <= 0x7ffffff ? nCount * sizeof(sLightningPoint) : (size_t)-1;
    sLightningPoint* pPoints = (sLightningPoint*)operator new(nSize, (eMemType)0x2c,
        "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\ParticleSystem/Nodes/cLightningNode.cpp", 0x8a);
    *(sLightningPoint**)(pThis + 0x90) = pPoints;
    pPoints->m_afPosition[0] = 0.0f;
    pPoints->m_afPosition[1] = 0.0f;
    pPoints->m_afPosition[2] = 0.0f;
    (*(sLightningPoint**)(pThis + 0x90))->m_nUnknown14 = -1;
    return pThis;
}
