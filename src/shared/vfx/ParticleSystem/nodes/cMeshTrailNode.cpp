// cMeshTrailNode: trail node that draws mesh cross-sections (class name from the source path string at 820D8010).
#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include "vfx/ParticleSystem/cParticleEffectResource.h"
#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"
#include "fundamental/Memory.h"
#include <float.h>
#include <xtl.h>
#include <xgraphics.h>

using VFX::cParticleEffectManager;
using VFX::ReservedParticleRange;

extern char g_Unknown820DB100[]; // retail 820DB100 (cMeshTrailNode vtable)
extern char g_Unknown820D9E08[]; // retail 820D9E08 (node base vtable)
extern void sub_825F4E28(unsigned nAddr, unsigned* pCursor);

// retail 825F0F00 - PROVISIONAL name: node constructor. 0x10-byte stream block; the mesh index at +0 may be -1.
void* cMeshTrailNode_Construct_825F0F00(void* pThis, void* pArg)
{
    char* p = (char*)pThis;
    unsigned int* pCursor = (unsigned int*)pArg;
    *(float*)(p + 0x40) = -FLT_MAX;
    *(int*)(p + 4) = 0;
    *(int*)(p + 8) = 0;
    *(int*)(p + 0x14) = 0;
    *(int*)(p + 0x1C) = 0;
    *(void**)p = g_Unknown820DB100;
    *pCursor = (*pCursor + 3) & ~3;
    *(unsigned int*)(p + 0xC) = *pCursor;
    *pCursor += 0x10;
    const char* pData = *(const char**)(p + 0xC);
    *(int*)(p + 0x10) = *(const int*)(pData + 8);
    const int nMesh = *(const int*)pData;
    if (nMesh == -1)
        return pThis;
    const int nSegments = 4 - (int)(*(const float*)(pData + 4) * -0.03f);
    *(int*)(p + 0x28) = nSegments;
    const char* pResourceData = **(const char***)(*(const char**)((const char*)VFX::cParticleEffectNode::ms_pUpdateInstance + 0x60) + 4);
    const int nShape = *(const int*)(*(const char**)(pResourceData + 0x9C) + nMesh * 8 + 4);
    const unsigned int nVerts = *(const unsigned int*)(*(const char**)(pResourceData + 0xA0) + nShape * 0x1C + 0xC) >> 1;
    *(unsigned int*)(p + 0x3C) = nVerts;
    const unsigned int nSize = (nSegments * nVerts) << 5;
    *(unsigned int*)(p + 0x18) = nSize;
    ReservedParticleRange* pRange = cParticleEffectManager::ms_pInstance->ReserveParticles((nSize + 0x30) / 0x30);
    *(ReservedParticleRange**)(p + 0x14) = pRange;
    if (pRange && pRange->Start)
    {
        char* pStart = (char*)pRange->Start;
        cParticleEffectManager::ms_pInstance->m_TrailMemoryAllocated += *(int*)(p + 0x18);
        IDirect3DVertexBuffer9* pVB = (IDirect3DVertexBuffer9*)new((eMemType)0x2C,
            "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\ParticleSystem/Nodes/cMeshTrailNode.cpp", 0x96) char[0x20];
        *(IDirect3DVertexBuffer9**)(p + 0x1C) = pVB;
        XGSetVertexBufferHeader(nSize, 0, 0, 0, pVB);
        XGOffsetResourceAddress(*(IDirect3DVertexBuffer9**)(p + 0x1C), pStart);
        *(char**)(p + 0x20) = pStart;
        *(int*)(p + 0x2C) = 0;
        *(int*)(p + 0x24) = 0;
        *(int*)(p + 0x30) = (*(int*)(p + 0x28) - 4) * 2;
    }
    return pThis;
}

// retail 825F10A0 - PROVISIONAL name: scalar deleting destructor.
void* cMeshTrailNode_Destroy_825F10A0(void* pThis, unsigned int nFlags)
{
    char* p = (char*)pThis;
    *(void**)p = g_Unknown820DB100;
    void* pVB = *(void**)(p + 0x1C);
    if (pVB)
    {
        Fun_Runtime::cMemoryBlock block(pVB, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
        *(void**)(p + 0x1C) = 0;
        cParticleEffectManager::ms_pInstance->ReleaseParticles(*(ReservedParticleRange**)(p + 0x14));
        cParticleEffectManager::ms_pInstance->m_TrailMemoryAllocated -= *(int*)(p + 0x18);
    }
    *(void**)p = g_Unknown820D9E08;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

// retail 825F1160 - PROVISIONAL name: load fixup; adds the node's particle count to the resource's reservation.
void cMeshTrailNode_Fixup_825F1160(unsigned int* pCursor)
{
    const unsigned int nBlock = (*pCursor + 3) & ~3;
    *pCursor = nBlock + 0x10;
    sub_825F4E28(nBlock + 8, pCursor);
    const int nMesh = *(const int*)nBlock;
    const int nSegments = 4 - (int)(*(const float*)(nBlock + 4) * -0.03f);
    VFX::cParticleEffectResource* pResource = VFX::cParticleEffectResource::ms_pFixupResource;
    const char* pResourceData = *(const char**)pResource->m_pData;
    const int nShape = *(const int*)(*(const char**)(pResourceData + 0x9C) + nMesh * 8 + 4);
    const unsigned int nVerts = *(const unsigned int*)(*(const char**)(pResourceData + 0xA0) + nShape * 0x1C + 0xC) >> 1;
    pResource->m_NumReservedParticles += (((nVerts * nSegments) << 5) + 0x30) / 0x30;
}
