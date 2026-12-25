// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\cParticleEffectInstance.h
// VFX::cParticleEffectInstance: one running particle effect, 0x150 bytes (SpawnParticleEffect 825E3AD8 allocates it).
// Names and member order from RuffKing's/Burn's PDB, offsets from the constructor 825E5040. Retail differs from them in
// two places: 0x20 unknown bytes after the matrix (not written by the constructor), and five floats set to 1.0 where
// RuffKing has six (SpawnRateMod .. RecipLightFadeTime): which one is missing is not known yet.
#ifndef VFX_CPARTICLEEFFECTINSTANCE_H
#define VFX_CPARTICLEEFFECTINSTANCE_H

#include <xtl.h>
#include "vfx/ParticleSystem/ParticleEffectParent.h"

namespace Renderer
{
class cCamera;
}

namespace VFX
{

class cParticleEffectNode;
class cParticleEffectResource;
class cParticleEffectDataStream;
struct ParticleEffectHeader;

class cParticleEffectInstance
{
    friend struct cUnknownEffectTarget;

    friend class cParticleEffectManager;

public:
    // Bits of m_StatusFlags. The low four bits are replaced together when the instance is terminated.
    // PROVISIONAL names: taken from RuffKing's accessor names, matched to the bits by how retail uses them.
    enum
    {
        Status_StateMask = 0xF,
        Status_Running = 0x1,           // PROVISIONAL name: set by Synchronise when an instance leaves Status_Initial
        Status_Stopping = 0x2,          // PROVISIONAL name: still live (Synchronise keeps 1, 2 and 8)
        Status_Terminated = 0x4,        // TerminateParticleEffect 825E3F38; IsTerminated()
        Status_Initial = 0x8,           // the state the constructor starts in
        Status_HasPreRenderers = 0x40,  // header NumPreRenderers != 0
        Status_HasPostRenderers = 0x80, // header NumPostRenderers != 0
        Status_Downsample = 0x100,      // header Flag_Downsample
        Status_NeedNodeAlloc = 0x200    // not enough free node blocks at construction; NeedNodeAlloc()
    };

    cParticleEffectInstance(const cParticleEffectResource* resource, const cParticleEffectDataStream* stream,
                            const float priority, ParticleEffectParentPtr* parent); // retail 825E5040
    ~cParticleEffectInstance(); // inlined into the scalar deleting destructor 822052C8

    void AddRef() { ++m_RefCount; }
    // Inlined at each caller; the delete goes through the scalar deleting destructor 822052C8.
    void Release()
    {
        if (--m_RefCount == 0)
        {
            delete this;
        }
    }
    // Inline in Burn; retail 8229AE88 is the compiler's out-of-line copy. Keeps the matrix affine: w column (0, 0, 0, 1).
    void SetMatrix(const Fun_Runtime::Mtx* mtx)
    {
        const XMVECTOR zero = XMVectorZero();
        const XMVECTOR one = XMVectorReplicate(1.0f);
        m_Matrix.r[0] = XMVectorInsert(mtx->m_Matrix.r[0], zero, 0, 0, 0, 0, 1);
        m_Matrix.r[1] = XMVectorInsert(mtx->m_Matrix.r[1], zero, 0, 0, 0, 0, 1);
        m_Matrix.r[2] = XMVectorInsert(mtx->m_Matrix.r[2], zero, 0, 0, 0, 0, 1);
        m_Matrix.r[3] = XMVectorInsert(mtx->m_Matrix.r[3], one, 0, 0, 0, 0, 1);
    }
    // Which of the header's renderer lists Render draws (PROVISIONAL names: Burn passes one unsigned int, unnamed).
    enum
    {
        Render_PreRenderers = 0x1,
        Render_PostRenderers = 0x2
    };
    void Render(Renderer::cCamera* camera, const unsigned int pass); // retail 825E59D8
    bool Synchronise();                          // retail 825E5B38
    void FreeNodes();
    void CreateNode(const cParticleEffectDataStream* stream, cParticleEffectNode** node, cParticleEffectNode**& nodelist,
                    void** blocks, unsigned int*& allocinfo); // retail 825E5550                            // retail 825E5448
    void AllocNodes();                           // retail 825E5278 (bool in Burn; retail returns nothing)
    void SetAsOrphan();                          // retail 82205280

    bool IsTerminated() const { return (m_StatusFlags & Status_Terminated) != 0; }
    // PROVISIONAL name: bit 5 (0x20) of the status flags; cParticleEffectManager::Synchronise turns it into m_bNeedScreenCapture.
    bool NeedsScreenCapture() const { return (m_StatusFlags & 0x20) != 0; }
    bool NeedNodeAlloc() const { return (m_StatusFlags & Status_NeedNodeAlloc) != 0; }
    float GetPriority() const { return m_Priority; }
    const cParticleEffectResource* GetResource() const { return m_pResource; }

private:
    void Terminate() { m_StatusFlags = (m_StatusFlags & ~Status_StateMask) | Status_Terminated; }

    static cParticleEffectInstance* ms_pOrphanRoot; // retail 82DE4448

    XMMATRIX m_Matrix;                           // +0x000
    unsigned char m_Unknown40[0x60 - 0x40];      // +0x040
    const cParticleEffectResource* m_pResource;  // +0x060
    cParticleEffectNode* m_pRoot;                // +0x064
    cParticleEffectNode** m_pNodes;              // +0x068
    const ParticleEffectHeader* m_pHeader;       // +0x06C
    float m_Priority;                            // +0x070
    float m_Time;                                // +0x074
    float m_SpawnRateMod;                        // +0x078 (RuffKing order)
    float m_Alpha;                               // +0x07C (RuffKing order)
    float m_MaxAlpha;                            // +0x080 (RuffKing order)
    float m_LightBrightness;                     // +0x084 (RuffKing order)
    float m_Unknown88;                           // +0x088 1.0 at construction
    unsigned int m_RefCount;                     // +0x08C
    unsigned int m_StatusFlags;                  // +0x090
    unsigned int* m_pBoneMapping;                // +0x094
    cParticleEffectParent m_Parent;              // +0x0A0
    cParticleEffectInstance** m_ppPrevOrphan;    // +0x140
    cParticleEffectInstance* m_pNextOrphan;      // +0x144
};

} // namespace VFX

#endif // VFX_CPARTICLEEFFECTINSTANCE_H
