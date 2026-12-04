// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\cparticleeffectresource.h
// VFX::cParticleEffectResource: one loaded particle effect (.pfx), reference counted, 0x3C bytes (cParticleEffectManager's
// load_particles command allocates it). Member names and order from Burn's PDB, which agrees with every offset retail
// reads; retail ends after m_NumReservedParticles (Burn adds m_ID and m_pName).
#ifndef VFX_CPARTICLEEFFECTRESOURCE_H
#define VFX_CPARTICLEEFFECTRESOURCE_H

#include <xtl.h>
#include "vfx/ParticleSystem/particleeffectdata.h"

namespace Fun_Runtime
{
class Mtx;
}

namespace VFX
{

class cParticleEffectInstance;
class cParticleEffectDataStream;
struct PFXResource;
struct ParticleEffectParentPtr;

class cParticleEffectResource
{
    friend class cParticleEffectInstance;

public:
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
    unsigned int GetNumNodeBlocks() const { return m_NumNodeBlocks; }

private:
    void Fixup(cParticleEffectDataStream* stream); // retail 825E6350 (todo)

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
