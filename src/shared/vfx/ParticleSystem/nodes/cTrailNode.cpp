// cTrailNode: particle trail node with its own vertex buffer (class name from the source path string at 820D7FC0).
#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "fundamental/Memory.h"
#include <float.h>
#include <xtl.h>
#include <xgraphics.h>

using VFX::cParticleEffectManager;
using VFX::ReservedParticleRange;

extern char g_Unknown820DB0AC[]; // retail 820DB0AC (cTrailNode vtable)
extern char g_Unknown820D9E08[]; // retail 820D9E08 (node base vtable)

// retail 825EFFD0 - PROVISIONAL name: node constructor. 0x24-byte stream block, segment count from its +8 rate.
void* cTrailNode_Construct_825EFFD0(void* pThis, void* pArg)
{
    char* p = (char*)pThis;
    unsigned int* pCursor = (unsigned int*)pArg;
    *(float*)(p + 0x44) = -FLT_MAX;
    *(int*)(p + 4) = 0;
    *(int*)(p + 8) = 0;
    *(int*)(p + 0x38) = 0;
    *(void**)p = g_Unknown820DB0AC;
    *pCursor = (*pCursor + 3) & ~3;
    *(unsigned int*)(p + 0xC) = *pCursor;
    *pCursor += 0x24;
    const char* pData = *(const char**)(p + 0xC);
    *(int*)(p + 0x10) = *(const int*)(pData + 0xC);
    *(int*)(p + 0x14) = *(const int*)(pData + 0x14);
    *(int*)(p + 0x18) = *(const int*)(pData + 0x1C);
    const int nSegments = 4 - (int)(*(const float*)(pData + 8) * -0.03f);
    const unsigned int nSize = nSegments << 5;
    *(unsigned int*)(p + 0x40) = nSize;
    ReservedParticleRange* pRange = cParticleEffectManager::ms_pInstance->ReserveParticles((nSize + 0x30) / 0x30);
    *(ReservedParticleRange**)(p + 0x3C) = pRange;
    if (pRange && pRange->Start)
    {
        char* pStart = (char*)pRange->Start;
        cParticleEffectManager::ms_pInstance->m_TrailMemoryAllocated += nSize;
        IDirect3DVertexBuffer9* pVB = (IDirect3DVertexBuffer9*)new((eMemType)0x2C,
            "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\ParticleSystem/Nodes/cTrailNode.cpp", 0x87) char[0x20];
        *(IDirect3DVertexBuffer9**)(p + 0x38) = pVB;
        XGSetVertexBufferHeader(nSize, 0, 0, 0, pVB);
        XGOffsetResourceAddress(*(IDirect3DVertexBuffer9**)(p + 0x38), pStart);
        *(char**)(p + 0x1C) = pStart;
        *(char**)(p + 0x24) = pStart;
        *(int*)(p + 0x2C) = 0;
        *(char**)(p + 0x20) = pStart + nSize;
        *(int*)(p + 0x30) = (nSegments - 4) * 2;
    }
    return pThis;
}

// retail 825F0128 - PROVISIONAL name: scalar deleting destructor.
void* cTrailNode_Destroy_825F0128(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = g_Unknown820DB0AC;
    void* pVB = *(void**)(p + 0x38);
    if (pVB)
    {
        Fun_Runtime::cMemoryBlock block(pVB, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        *(void**)(p + 0x38) = 0;
        cParticleEffectManager::ms_pInstance->ReleaseParticles(*(ReservedParticleRange**)(p + 0x3C));
        cParticleEffectManager::ms_pInstance->m_TrailMemoryAllocated -= *(int*)(p + 0x40);
    }
    *(void**)p = g_Unknown820D9E08;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}
