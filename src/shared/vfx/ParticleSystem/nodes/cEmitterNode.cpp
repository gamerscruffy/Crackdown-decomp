// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\nodes\cemitternode.cpp
// VFX::cEmitterNode. Only the spawn parameter buffer so far.
#include "vfx/ParticleSystem/nodes/cEmitterNode.h"
#include "fundamental/Memory.h"
#include "vfx/ParticleSystem/cParticleEffectManager.h"
#include <xtl.h>
#include <xgraphics.h>

namespace VFX
{

cEmitterNode::ParticleSpawnParams* cEmitterNode::ms_pSpawnParams;     // retail 82DE445C
cEmitterNode::ParticleSpawnParams* cEmitterNode::ms_pNextSpawnParams; // retail 82DE4460
unsigned int cEmitterNode::ms_MaxEffectEmitters;                      // retail 82DE4464

void cEmitterNode::SetMaxEffectEmitters(const unsigned int num)
{
    if (num > ms_MaxEffectEmitters)
    {
        delete[] ms_pSpawnParams;
        ms_pSpawnParams = 0;
        ms_MaxEffectEmitters = num;
    }
}

// retail 825EA468. Called once a frame by the manager: allocates the spawn buffer for the current limit if it was
// dropped, and starts filling it from the front.
void cEmitterNode::GlobalUpdate()
{
    if (ms_pSpawnParams == 0 && ms_MaxEffectEmitters != 0)
    {
        ms_pSpawnParams = new(eMem_Effects, __FILE__, 678) ParticleSpawnParams[ms_MaxEffectEmitters];
        ms_pNextSpawnParams = ms_pSpawnParams;
    }
}

} // namespace VFX

// ---- constructor (retail 825E94E0) ----
using VFX::cParticleEffectManager;
using VFX::ReservedParticleRange;
extern char Vtbl_820DA42C[];       // retail 820DA42C (cEmitterNode vtable)
extern const float Glob_820ED660;  // retail 820ED660
extern const float Glob_82071A84;  // retail 82071A84
extern const float Glob_820ED6E4;  // retail 820ED6E4 (size scale)
extern const float Glob_820EE360;  // retail 820EE360
extern const float Glob_820EE35C;  // retail 820EE35C
extern char Glob_82C63FD0[];       // retail 82C63FD0 (threshold float at +0x10)

// PROVISIONAL name: node constructor. Reads a 0x70+ byte stream block from the cursor, derives the vertex/index buffer
// sizes from the block's particle count (+0x00) and size factor (+0x40) and reserves them from the particle manager.
void* cEmitterNode_Construct_825E94E0(char* pThis, unsigned int* pCursor, unsigned int nSize)
{
    *(float*)(pThis + 0x48) = Glob_820ED660;
    *(float*)(pThis + 0x4C) = Glob_82071A84;
    *(void**)pThis = Vtbl_820DA42C;
    *(int*)(pThis + 0x04) = 0;
    *(int*)(pThis + 0x08) = 0;
    *(int*)(pThis + 0x50) = 0;
    *(int*)(pThis + 0x58) = 0;
    *(int*)(pThis + 0x5C) = 0;
    *(int*)(pThis + 0x60) = 0;
    *(int*)(pThis + 0x64) = 0;
    *(int*)(pThis + 0x84) = 0;
    *(int*)(pThis + 0x88) = 0;
    *(int*)(pThis + 0x68) = 0;
    *(int*)(pThis + 0x6C) = 0;
    *(int*)(pThis + 0x70) = 0;
    *(int*)(pThis + 0x74) = 0;
    *(int*)(pThis + 0x78) = 0;
    *(int*)(pThis + 0x7C) = 0;
    *(int*)(pThis + 0x8C) = 0;
    *(int*)(pThis + 0x90) = 0;
    *(unsigned int*)(pThis + 0x9C) = *pCursor;
    *pCursor += nSize;
    char* pData = *(char**)(pThis + 0x9C);
    *(int*)(pThis + 0x30) = *(int*)(pData + 0x04);
    *(int*)(pThis + 0x34) = *(int*)(pData + 0x0C);
    *(int*)(pThis + 0x38) = *(int*)(pData + 0x14);
    *(int*)(pThis + 0x3C) = *(int*)(pData + 0x1C);
    *(int*)(pThis + 0x40) = *(int*)(pData + 0x24);
    *(int*)(pThis + 0x44) = *(int*)(pData + 0x2C);
    float fFactor = *(float*)(pData + 0x40);
    if (fFactor > *(float*)(Glob_82C63FD0 + 0x10))
    {
        unsigned int nCount = *(unsigned int*)pData;
        int nSegments = 4 - (int)(fFactor * Glob_820ED6E4);
        unsigned int nTotal = (unsigned int)nSegments * nCount;
        if ((nTotal & 0x7FFFFFFF) > 0x8000)
        {
            *(float*)(pData + 0x40) = Glob_820EE360 / (float)nCount - Glob_820EE35C; // ORIGINAL BUG: overflow recovery rescales the file data in place
            nCount = *(unsigned int*)pData;
            nSegments = 4 - (int)(*(float*)(pData + 0x40) * Glob_820ED6E4);
            nTotal = (unsigned int)nSegments * nCount;
        }
        unsigned int nVBSize = nTotal << 5;
        unsigned int nIBSize = nTotal << 3;
        unsigned int nBoth = nVBSize + nIBSize;
        ReservedParticleRange* pRange = cParticleEffectManager::ms_pInstance->ReserveParticles((nBoth + 0x30) / 0x30);
        *(ReservedParticleRange**)(pThis + 0x94) = pRange;
        if (pRange && pRange->Start)
        {
            char* pStart = (char*)pRange->Start;
            *(unsigned int*)(pThis + 0x98) = nBoth;
            *(unsigned int*)((char*)cParticleEffectManager::ms_pInstance + 0x11C) += nBoth; // m_TrailMemoryAllocated
            IDirect3DVertexBuffer9* pVB = (IDirect3DVertexBuffer9*)new((eMemType)0x2C,
                "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\ParticleSystem/Nodes/cEmitterNode.cpp", 0x90) char[0x20];
            *(IDirect3DVertexBuffer9**)(pThis + 0x8C) = pVB;
            XGSetVertexBufferHeader(nVBSize, 0, 0, 0, pVB);
            XGOffsetResourceAddress(*(IDirect3DVertexBuffer9**)(pThis + 0x8C), pStart);
            IDirect3DIndexBuffer9* pIB = (IDirect3DIndexBuffer9*)new((eMemType)0x2C,
                "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\ParticleSystem/Nodes/cEmitterNode.cpp", 0x98) char[0x20];
            *(IDirect3DIndexBuffer9**)(pThis + 0x90) = pIB;
            XGSetIndexBufferHeader(nIBSize, 0, D3DFMT_INDEX16, 0, nVBSize, pIB);
            XGOffsetResourceAddress(*(IDirect3DIndexBuffer9**)(pThis + 0x90), pStart);
            *(char**)(pThis + 0x68) = pStart;
            *(char**)(pThis + 0x70) = pStart;
            *(char**)(pThis + 0x6C) = pStart + nVBSize;
            *(char**)(pThis + 0x74) = pStart + nVBSize;
            *(char**)(pThis + 0x7C) = pStart + nVBSize;
            *(char**)(pThis + 0x78) = pStart + nVBSize + nIBSize;
        }
    }
    return pThis;
}
