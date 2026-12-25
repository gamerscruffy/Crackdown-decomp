// z:\rtw\depts\prog\libraries\shared\vfx\ParticleSystem\cParticleEffectManager.h
// VFX::cParticleEffectManager : cNonGameBase, GDb::cDebugPageHandler (retail 0x3F0). Names and member order from
// RuffKing's PDB. Offsets are RuffKing's + 0x34 (cNonGameBase is 0x100 here, 0xCC there) up to m_EffectResourceMap;
// m_LightDir is 16-byte aligned, which absorbs 4 bytes, so from there on they are RuffKing's + 0x30. The size 0x3F0 is
// the end of m_AttachParticlesCmd (0x3EC) rounded up to the class's 16-byte alignment.
// Layout from the constructor 825E01D0, the destructor 825E0670, FreeParticleBuffer 825E0BC8, SetMaxParticles
// 825E0CE8, SetMaxInstances 825E0EC0, HandleEvents 825E11D0 and the console command enable_particles 825E4428.
// Vtables: 820D8BD8 (primary), 820D8CDC (CEventHandler), 820D8CF4, 820D8D0C (cRegisteredClass: RetClass/IsA),
// 820D8D14 and 820D8D2C (cDebugPageHandler).
#ifndef VFX_CPARTICLEEFFECTMANAGER_H
#define VFX_CPARTICLEEFFECTMANAGER_H

#include <xtl.h>
#include <map>
#include "gameobjectmanager/cNonGameBase.h"
#include "graphicaldebug/cDebugPageHandler.h"
#include "commandprocessor/cConsoleCommand.h"
#include "fundamental/cClass.h"
#include "fundamental/cString.h"
#include "fundamental/cVector.h"
#include "fundamental/Vector.h"
#include "fundamental/Memory.h"

namespace RWS
{
class CAttributePacket;
class CMsg;
}

namespace Renderer
{
class cCamera;
}

// cTrailNode.cpp
void* cTrailNode_Construct_825EFFD0(void* pThis, void* pArg);
void* cTrailNode_Destroy_825F0128(void* pThis, unsigned int nFlags);
// cMeshTrailNode.cpp
void* cMeshTrailNode_Construct_825F0F00(void* pThis, void* pArg);
void* cMeshTrailNode_Destroy_825F10A0(void* pThis, unsigned int nFlags);

namespace VFX
{

class cParticleEffectInstance;
class cParticleEffectResource;
struct ParticleEffectParentPtr;

// One particle in the shared particle buffer, 0x30 bytes (SetMaxParticles sizes the buffer with it). Members not
// modelled yet.
struct Particle
{
    unsigned char m_Unknown0[0x30];
};

// A range of the particle buffer kept for one user, 0x10 bytes (RuffKing's layout, confirmed by ReserveParticles
// 825E48D0); SetMaxParticles pre-allocates 150 of them on a free list linked through Next.
struct ReservedParticleRange
{
    Particle* Start;             // +0x00
    Particle* End;               // +0x04
    ReservedParticleRange* Prev; // +0x08
    ReservedParticleRange* Next; // +0x0C
};

// PROVISIONAL: the object AttachParticles reaches through the handle at +0x124 of the local player's object.
extern int g_nUnknown82DE2708; // retail 82DE2708

struct cUnknownEffectTarget
{
    // One attached effect (0x20 bytes).
    struct sEffectSlot
    {
        cParticleEffectInstance* m_pInstance; // +0x00
        unsigned char m_Unknown04[4];
        float m_fAlpha;                        // +0x08
        bool m_bUnknown0C;
        bool m_bUnknown0D;
        unsigned char m_Unknown0E[0x20 - 0x0E];
    };

    void Unknown822A5190(int nEffectId, float fPriority, bool bUnknown, cParticleEffectInstance** ppInstance); // retail 822A5190
    int Unknown822A4CF0(float fPriority); // retail 822A4CF0, finds a slot to reuse; declared only

    unsigned char m_Unknown000[0x170];
    unsigned char* m_pUnknown170;          // +0x170 array of 0x340-byte records
    unsigned char m_Unknown174[4];
    float m_fUnknown178;                   // +0x178
    unsigned char m_Unknown17C[0x1110 - 0x17C];
    sEffectSlot m_aEffects[10];            // +0x1110
};
struct cUnknownEffectTargetRef
{
    unsigned char m_Unknown000[0x124];
    char* m_pTarget124; // +0x124, 0x20 past the object
};

class cParticleEffectManager : public cNonGameBase, public GDb::cDebugPageHandler
{
    friend class cParticleEffectInstance;
    friend class cParticleEffectNode; // SetGlobalLighting reads the level lighting
    // cTrailNode.cpp: these count their vertex buffers in m_TrailMemoryAllocated.
    friend void* ::cTrailNode_Construct_825EFFD0(void* pThis, void* pArg);
    friend void* ::cTrailNode_Destroy_825F0128(void* pThis, unsigned int nFlags);
    friend void* ::cMeshTrailNode_Construct_825F0F00(void* pThis, void* pArg);
    friend void* ::cMeshTrailNode_Destroy_825F10A0(void* pThis, unsigned int nFlags);

public:
    enum LoadParameterTypes
    {
        CMD_MaxParticles = 0,
        CMD_MaxInstances = 1,
        SIZE_ATTRIBUTE = 2,
        LAST_ATTRIBUTE = 0x7fffffff
    };

    cParticleEffectManager(const RWS::CAttributePacket& attr); // retail 825E01D0
    virtual ~cParticleEffectManager();                         // retail 825E0670 (deleting 825E0608)

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 825E10E0
    virtual const char* RetName();                                  // +0x2C, retail 825A72E0 (no .pdata)
    virtual const Fun_Runtime::cClass& RetClass() const;            // retail 825A71F8 (no .pdata)
    virtual bool IsA(const Fun_Runtime::cClass& TestClass) const;   // retail 825A7208 (no .pdata)

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825A7278
    // retail 825DD628. Builds the class descriptor on first use: class ID 4711, size 0x3F0.
    static Fun_Runtime::cClass& StaticCreateClass();
    static const Fun_Runtime::cClass* ms_pcParticleEffectManagerClass; // retail 83198498

    // Reads ms_pInstance instead of this. Unlike RuffKing's there is no fFadeInTime.
    bool SpawnParticleEffect(int nEffectId, const Fun_Runtime::Mtx* pWorldMatrix, ParticleEffectParentPtr* pParent,
                             cParticleEffectInstance** ppInstance, float fPriority, bool bUsePriority); // retail 825E3AD8
    void TerminateParticleEffect(cParticleEffectInstance* instance); // retail 825E3F38 (no .pdata)
    void Synchronise(); // retail 825E1860, reads ms_pInstance instead of this
    int RetEffectId(const char* szEffectName); // retail 825E3E60
    static void SetParticleStreamSource(void* pUnused, Particle* pParticle); // retail 825FEEE0 PROVISIONAL name, reads ms_pInstance

    // All three are inlined.
    unsigned int GetNumFreeParticles() const { return m_nMaxParticles - m_nAllocatedParticles; }
    unsigned int GetNumActiveInstances() const
    {
        return (m_pNextNewEffectInstance - m_aNewEffectInstances) + (m_pNextFreeEffectInstance - m_aEffectInstances) -
               m_nTerminatedInstances;
    }
    unsigned int GetNumFreeNodeBlocks() const
    {
        return m_NumTerminatedNodeBlocks - m_NumReservedNodeBlocks + m_NumFreeNodeBlocks;
    }
    // PROVISIONAL name: inlined into cParticleEffectInstance::AllocNodes; takes one node block off the free list.
    void* AllocNodeBlock()
    {
        ParticleNodeBlock* nodeBlock = m_pFreeNodeBlocks;
        --m_NumFreeNodeBlocks;
        m_pFreeNodeBlocks = nodeBlock->Next;
        return nodeBlock;
    }
    // PROVISIONAL name: inlined into cParticleEffectInstance::FreeNodes; returns one node block to the free list.
    void FreeNodeBlock(void* block)
    {
        ParticleNodeBlock* nodeBlock = static_cast<ParticleNodeBlock*>(block);
        nodeBlock->Next = m_pFreeNodeBlocks;
        m_pFreeNodeBlocks = nodeBlock;
        ++m_NumFreeNodeBlocks;
    }
    // Both read ms_pInstance instead of this.
    int RegisterParticleEffectResource(const char* name, cParticleEffectResource* resource); // retail 825E0A08
    void UnregisterParticleEffectResource(const char* name);                                // retail 825E0B50

    void SetMaxParticles(const unsigned int max_particles); // retail 825E0CE8
    void SetMaxInstances(const unsigned int max_instances); // retail 825E0EC0

    Particle* LockParticles(const unsigned int num); // retail 825E4768
    // Reads ms_pInstance instead of this.
    ReservedParticleRange* ReserveParticles(const unsigned int sz); // retail 825E48D0
    void ReleaseParticles(ReservedParticleRange* pRange);           // retail 825E49D0

    // retail 825E1BA8 (todo): loads d:\vfx\shader_particles_gpu.fx and the other particle shaders.
    static void InitShaders();
    // Inlined into the destructor: releases every texture of ms_TextureMap and empties it.
    static void FlushTextures();
    // The texture loaded from d:\Textures\<name>, loaded once and kept in ms_TextureMap.
    static D3DTexture* GetTexture(const char* name); // retail 825E4510 (keyed without the extension; the caller gets a reference)

    static cParticleEffectManager* ms_pInstance; // retail 82D9D8F0

private:
    struct InstanceRender
    {
        float Distance;                    // +0x0
        cParticleEffectInstance* Instance; // +0x4
    };

    struct ParticleBufferFence
    {
        Particle* Ptr;             // +0x0
        unsigned long Fence;       // +0x4
        ParticleBufferFence* Next; // +0x8
    };

    struct ParticleNodeBlock
    {
        ParticleNodeBlock* Next;  // +0x000
        unsigned char Data[1020]; // +0x004
    };

    typedef Fun_Runtime::cVector<cParticleEffectResource*,
                                 Fun_Runtime::cAllocator<cParticleEffectResource*, eMem_Game> > tEffectResourceVector;
    typedef std::map<Fun_Runtime::cString, int, std::less<Fun_Runtime::cString>,
                     Fun_Runtime::cAllocator<std::pair<const Fun_Runtime::cString, int>, eMem_Effects> > tEffectResourceMap;
    typedef std::map<Fun_Runtime::cString, D3DTexture*, std::less<Fun_Runtime::cString>,
                     Fun_Runtime::cAllocator<std::pair<const Fun_Runtime::cString, D3DTexture*>, eMem_Effects> > tTextureMap;

    static const unsigned int msc_NumDownsampleBufferSizes = 5;

    bool TerminateLowestPriorityInstance(const float fBelowPriority); // retail 825E3D08
    void FreeParticleBuffer();           // retail 825E0BC8
    void TermDownsampleBuffers();        // inlined into the destructor
    bool WaitBufferRange(Particle* start, Particle* end); // retail 825E4688

    static void UnloadParticles(void* pObjectUntyped, wchar_t* sArgs); // retail 825E43F0
    static void EnableParticles(void* pObjectUntyped, wchar_t* sArgs); // retail 825E4428
    static void TestParticles(void* pObjectUntyped, wchar_t* sArgs);   // retail 825E3FC8 (todo)
    static void LoadParticles(void* pObjectUntyped, wchar_t* sArgs);   // retail 825E4298
    static void AttachParticles(void* pObjectUntyped, wchar_t* sArgs); // retail 825E4468

    static tTextureMap ms_TextureMap; // retail 8319849C

    unsigned int m_nMaxInstances;            // +0x104
    unsigned int m_nMaxParticles;            // +0x108
    unsigned int m_nTerminatedInstances;     // +0x10C
    unsigned int m_nAllocatedParticles;      // +0x110
    unsigned int m_nParticleBufferSegments;  // +0x114
    unsigned int m_nParticlesPerSegment;     // +0x118
    unsigned int m_TrailMemoryAllocated;     // +0x11C
    Particle* m_pParticleBuffer;             // +0x120
    Particle* m_pParticleBufferEnd;          // +0x124
    Particle* m_pParticleBufferPtr;          // +0x128
    Particle* m_pRenderBufferPtr;            // +0x12C
    Particle* m_pUpdateBufferPtr;            // +0x130
    unsigned long m_RenderFence;             // +0x134
    D3DVertexBuffer* m_pParticleVertexBuffers; // +0x138 one per buffer segment
    ParticleBufferFence* m_pBufferFenceHead; // +0x13C
    ParticleBufferFence* m_pBufferFenceTail; // +0x140
    ParticleBufferFence* m_pFreeFences;      // +0x144
    unsigned int m_NumBufferFences;          // +0x148
    ReservedParticleRange* m_pReservedParticleHead; // +0x14C
    ReservedParticleRange* m_pReservedParticleTail; // +0x150
    ReservedParticleRange* m_pReservedParticlePtr;  // +0x154
    ReservedParticleRange* m_pFreeReservedRanges;   // +0x158
    unsigned int m_NumReservedRanges;        // +0x15C
    cParticleEffectInstance** m_aEffectInstances;        // +0x160
    cParticleEffectInstance** m_pNextFreeEffectInstance; // +0x164
    cParticleEffectInstance** m_pEffectInstancesEnd;     // +0x168
    cParticleEffectInstance** m_aNewEffectInstances;     // +0x16C
    cParticleEffectInstance** m_pNextNewEffectInstance;  // +0x170
    InstanceRender* m_aInstancePreRenderOrder;  // +0x174
    InstanceRender* m_aInstanceRenderOrder;     // +0x178
    InstanceRender* m_aInstancePostRenderOrder; // +0x17C
    tEffectResourceVector m_vEffectResources;   // +0x180
    tEffectResourceMap m_EffectResourceMap;     // +0x190
    Fun_Runtime::Vec3 m_LightDir;            // +0x1A0
    Fun_Runtime::Vec3 m_LightColour;         // +0x1B0
    Fun_Runtime::Vec3 m_AmbientLight;        // +0x1C0
    D3DTexture* m_pScreenTexture;            // +0x1D0
    bool m_bDidUpdate;                       // +0x1D4
    bool m_bNeedScreenCapture;               // +0x1D5
    bool m_bDidRenderOffscreen;              // +0x1D6
    D3DTexture m_DownsampleBuffer[msc_NumDownsampleBufferSizes];       // +0x1D8
    D3DSurface* m_pDownsampleBufferRT[msc_NumDownsampleBufferSizes];   // +0x2DC
    D3DSurface* m_pDownsampleBufferDS[msc_NumDownsampleBufferSizes];   // +0x2F0
    void* m_pDownsampleBufferMemory;         // +0x304
    D3DSurface* m_pOldRenderTarget;          // +0x308
    D3DSurface* m_pOldDepthTarget;           // +0x30C
    ParticleNodeBlock* m_pNodeBlocks;        // +0x310
    ParticleNodeBlock* m_pFreeNodeBlocks;    // +0x314
    unsigned int m_NumFreeNodeBlocks;        // +0x318
    unsigned int m_NumReservedNodeBlocks;    // +0x31C
    unsigned int m_NumTerminatedNodeBlocks;  // +0x320
    Renderer::cCamera* m_pUpdateCamera;      // +0x324
    unsigned int m_NumFenceBlocks;           // +0x328
    CRITICAL_SECTION ms_RenderCriticalSection; // +0x32C (RuffKing's name, although it is a member)
    bool m_EffectSpawnEnabled;               // +0x348
    Cmd::cConsoleCommand m_TestParticlesCmd;    // +0x34C
    Cmd::cConsoleCommand m_LoadParticleEffectCmd;   // +0x36C
    Cmd::cConsoleCommand m_UnloadParticleEffectCmd; // +0x38C
    Cmd::cConsoleCommand m_EnableParticlesCmd;  // +0x3AC
    Cmd::cConsoleCommand m_AttachParticlesCmd;  // +0x3CC
};

} // namespace VFX

#endif // VFX_CPARTICLEEFFECTMANAGER_H
