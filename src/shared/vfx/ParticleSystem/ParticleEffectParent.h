// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\ParticleEffectParent.h (retail has ParticleEffectParent.cpp)
// The object a particle effect is attached to. Layouts from RuffKing's and Burn's PDBs; cParticleEffectParent sits at
// cParticleEffectInstance+0xA0 in retail and its constructor is inlined into the instance's (825E5040).
#ifndef VFX_PARTICLEEFFECTPARENT_H
#define VFX_PARTICLEEFFECTPARENT_H

#include "fundamental/Matrix.h"

namespace CHARACTER
{
class cCharacter;
}

namespace PHYSICS
{
class cBody;
}

namespace VFX
{

struct SkinMeshInfo;

// PROVISIONAL names: the attachment bone names of a character parent and, at 83058D00+0x1A4, their bone indices
// (the entry after the matched one, falling back to the one before it when that is -1).
struct sCharacterBoneTable
{
    unsigned char m_Unknown00[0x1A4];
    int m_anBoneIndex[70];            // +0x1A4
};
extern unsigned int g_anCharacterBoneNameHashes[69]; // retail 82BA72A8
extern sCharacterBoneTable g_CharacterBoneTable;     // retail 83058D00

struct ParticleEffectParentPtr
{
    enum
    {
        Type_Unknown = 0,
        Type_Character,
        Type_Body
    } Type; // +0x0
    union
    {
        CHARACTER::cCharacter* Character; // +0x4
        PHYSICS::cBody* Body;             // +0x4
        void* Pointer;                    // +0x4
    };

    ParticleEffectParentPtr() : Type(Type_Unknown), Pointer(0) {}
    operator bool() const { return Pointer != 0; }
};

class cParticleEffectParent
{
public:
    cParticleEffectParent(const ParticleEffectParentPtr* parent)
        : m_NumSkinVertices(0), m_pSkinMeshes(0), m_AnimTime(0.0f)
    {
        if (parent != 0)
        {
            m_Parent = *parent;
        }
    }

    ~cParticleEffectParent()
    {
        if (m_pSkinMeshes)
        {
            delete[] m_pSkinMeshes;
            m_pSkinMeshes = 0;
        }
    }

    // Inlined into cParticleEffectInstance::Synchronise (out of line in Burn).
    void Synchronise() { m_RenderMatrix = m_Matrix; }
    unsigned int FindBone(const unsigned int name) const; // retail 825E70F0

    const ParticleEffectParentPtr& GetParent() const { return m_Parent; }

private:
    ParticleEffectParentPtr m_Parent;  // +0x00
    unsigned int m_NumSkinVertices;    // +0x08
    SkinMeshInfo* m_pSkinMeshes;       // +0x0C
    Fun_Runtime::Mtx m_Matrix;         // +0x10
    Fun_Runtime::Mtx m_RenderMatrix;   // +0x50
    float m_AnimTime;                  // +0x90
};

} // namespace VFX

#endif // VFX_PARTICLEEFFECTPARENT_H
