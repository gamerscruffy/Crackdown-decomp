// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\cparticleeffectresource.h
// VFX::cParticleEffectResource: one loaded particle effect (.pfx), reference counted, 0x3C bytes (cParticleEffectManager's
// load_particles command allocates it). Member names and order from Burn's PDB, which agrees with every offset retail
// reads; retail ends after m_NumReservedParticles (Burn adds m_ID and m_pName).
#ifndef VFX_CPARTICLEEFFECTRESOURCE_H
#define VFX_CPARTICLEEFFECTRESOURCE_H

#include <xtl.h>
#include "vfx/ParticleSystem/particleeffectdata.h"
#include "vfx/renderstateutil.h"
#include "gamerenderer/cLODClump.h"

namespace Fun_Runtime
{
class Mtx;
}

class cParticleEffectResourceHolder;

void cMeshTrailNode_Fixup_825F1160(unsigned int* pCursor);
void ParticleNodeFixup_825F7D38(void* pThis, unsigned int* pCursor);

namespace VFX
{

class cParticleEffectInstance;
class cParticleEffectDataStream;
struct PFXResource;
struct ParticleEffectParentPtr;

class cParticleEffectResource
{
    friend class ::cParticleEffectResourceHolder;
    friend void ::cMeshTrailNode_Fixup_825F1160(unsigned int* pCursor); // cMeshTrailNode.cpp
    friend void ::ParticleNodeFixup_825F7D38(void* pThis, unsigned int* pCursor); // ParticleNodeFactoryVariants.cpp
    friend class cParticleEffectInstance;

public:
    // One node's slot in an instance's node table, filled in by FixupNode (Burn PDB layout).
    struct NodeConstructInfo
    {
        unsigned int Index; // +0x0
        unsigned int Size;  // +0x4: the node factory's GetSize
        unsigned int Block; // +0x8

        // Largest first, so the nodes pack into as few blocks as possible.
        bool operator<(const NodeConstructInfo& other) const { return Size > other.Size; }
    };

    void AddRef() const { ++m_RefCount; }
    void Release() const; // retail 825DCF68: drops the reference count, destroys and frees itself at zero
    cParticleEffectResource(PFXResource* data, const bool owndata); // retail 825E6100 (owndata folded to true)
    ~cParticleEffectResource(); // retail 825E6180

    // Inlined into cParticleEffectManager::SpawnParticleEffect 825E3AD8.
    cParticleEffectInstance* CreateInstance(const Fun_Runtime::Mtx* mtx, const float priority,
                                            ParticleEffectParentPtr* parent) const;

    // The particles one instance can use: the header's count plus half the reserved particles, rounded up.
    unsigned int GetMaxParticles() const
    {
        const ParticleEffectHeader* header = static_cast<const ParticleEffectHeader*>(m_pData->CPUData);
        if (header == 0)
        {
            return 0;
        }
        return (m_NumReservedParticles + 1) / 2 + header->MaxParticleCount;
    }
    const ParticleEffectHeader* GetHeader() const { return static_cast<const ParticleEffectHeader*>(m_pData->CPUData); }
    unsigned int GetNumNodeBlocks() const { return m_NumNodeBlocks; }

    // Const here (Burn: non-const) because instances and nodes hold their resource as a const pointer.
    void SetParameterTexture() const; // retail 825E6B58
    // Inlined into cParticleEffectInstance's render 825E59D8: puts back the samplers SetParameterTexture replaced.
    void UnsetParameterTexture() const
    {
        D3DDevice* device = GameRenderer::g_pD3DDevice;
        for (unsigned int i = 0; i < msc_NumParameterTextureFormats; ++i)
        {
            ms_OldSampler[i].Restore(device, msc_ParameterTextureStage + i);
        }
    }

private:
    // Format of each of the four parameter textures (Burn PDB layout).
    struct ParameterTextureFormat
    {
        D3DFORMAT Format;    // +0x0
        unsigned long Filter; // +0x4
        unsigned long BPP;    // +0x8: bytes per texel
    };
    static const unsigned int msc_NumParameterTextureFormats = 4;
    static const ParameterTextureFormat msc_ParameterTextureFormats[msc_NumParameterTextureFormats]; // retail 8206F4A0
    static cParticleEffectResource* ms_pFixupResource; // retail 82DE4450: the resource being fixed up
    static SamplerState ms_OldSampler[msc_NumParameterTextureFormats]; // retail 82D9D880
    static const unsigned int msc_ParameterTextureStage = 16; // first of the vertex samplers the parameter textures use
    static const unsigned int msc_TextureWidthConstant = 128; // vertex shader constant receiving the texture widths

    void Fixup(cParticleEffectDataStream* stream); // retail 825E6350
    unsigned int* FixupNode(cParticleEffectDataStream* stream, unsigned int* sync_list,
                            NodeConstructInfo* construct_info, unsigned int* node_index); // retail 825E69E0

    float m_fDefaultPriority;               // +0x00
    PFXResource* m_pData;                   // +0x04
    D3DTexture** m_pTextures;               // +0x08
    D3DTexture* m_pParamTexture[4];         // +0x0C
    mutable unsigned int m_RefCount;        // +0x1C
    D3DVertexBuffer* m_pVtxBuffer;          // +0x20
    D3DIndexBuffer* m_pIdxBuffer;           // +0x24
    unsigned int* m_pNodeSyncList;          // +0x28
    unsigned int m_NumSyncNodes;            // +0x2C
    unsigned int m_NumNodeBlocks;           // +0x30
    unsigned int* m_pNodeAllocInfo;         // +0x34
    unsigned int m_NumReservedParticles;    // +0x38
};

} // namespace VFX

#endif // VFX_CPARTICLEEFFECTRESOURCE_H
