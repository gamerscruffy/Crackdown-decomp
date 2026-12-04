#pragma once
// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\nodes\cparticleeffectnode.h
// VFX::cParticleEffectNode: base of the nodes of a running effect (Burn PDB layout; only what retail uses so far).
#include <xtl.h>

namespace Renderer
{
class cCamera;
}

namespace VFX
{

class cParticleEffectInstance;
class cParticleEffectResource;
class cParticleEffectDataStream;
struct ParticleEffectHeader;

// Precedes each node's data in a .pfx (Burn PDB layout).
struct NodeTemplate
{
    unsigned int Type;          // +0x0: index into cParticleEffectNodeFactory::ms_pFactoryMap
    unsigned short NumChildren; // +0x4
    unsigned short Size;        // +0x6: bytes of node data that follow
};

class cParticleEffectNode
{
    friend class cParticleEffectInstance;

public:
    struct Attributes;

    virtual ~cParticleEffectNode();
    virtual void Update(const float dt, Attributes& attr); // vtable +0x4
    virtual void Synchronise();                            // vtable +0x8 (inline in Burn)

    // The instance and node table being updated or rendered, set by cParticleEffectInstance.
    static cParticleEffectInstance* ms_pUpdateInstance;       // retail 82DE4468
    static cParticleEffectInstance* ms_pRenderInstance;       // retail 82DE446C
    static cParticleEffectNode** ms_pUpdateNodes;             // retail 82DE4470
    static cParticleEffectNode** ms_pRenderNodes;             // retail 82DE4474
    static const cParticleEffectResource* ms_pRenderResource; // retail 82DE4478
    static Renderer::cCamera* ms_pUpdateCamera;               // retail 82DE447C
    static float ms_fRenderScaleFactor;                       // retail 82BA73C0: the rendered instance's scale

    // The point lights handed to the particle shaders (Burn PDB layout).
    struct PointLightVars
    {
        __vector4 Position; // +0x00: w = 1
        __vector4 Colour;   // +0x10: w = 1
        __vector4 Falloff;  // +0x20: x = 1 / scaled radius
    };
    struct ShaderLightVars
    {
        PointLightVars PointLight[8];
    };
    static const unsigned int sc_MaxPointLights = 8;
    static ShaderLightVars ms_LightVars; // retail 82D9D700: vertex/pixel shader constants 36 on
    static int ms_NumLights[4];          // retail 82BA73C4: integer loop constant 0 {count, start, step, 0}

    // Called by cParticleEffectInstance::Render before its renderer nodes draw; also sets up the effect's lights.
    static void BeginRender(cParticleEffectInstance* instance, cParticleEffectNode** nodes, const float scale);
    static void SetRenderLights(const ParticleEffectHeader* header); // retail 825F0BC0
    // The ambient and directional light handed to the particle shaders (Burn PDB layout).
    struct DirLightVars
    {
        __vector4 Direction; // +0x00
        __vector4 Colour;    // +0x10
    };
    struct ShaderGlobalLightVars
    {
        __vector4 AmbientLight; // +0x00
        DirLightVars DirLight;  // +0x10
        __vector4 _padding;     // +0x30: sent to the shaders unset
    };
    static void SetGlobalLighting(const __vector4 ambient_scale, const bool use_level_lighting); // retail 825F0D70

protected:
    cParticleEffectNode* m_pNext;     // +0x4
    cParticleEffectNode* m_pChildren; // +0x8
};

// Builds the nodes of one type; registered in ms_pFactoryMap by class id (Burn PDB layout, vtable order from Burn).
class cParticleEffectNodeFactory
{
public:
    virtual void Fixup(cParticleEffectDataStream*) = 0;
    virtual cParticleEffectNode* CreateInstance(const cParticleEffectDataStream*, void*) const = 0; // vtable +0x4
    virtual cParticleEffectNode* CreateInstance(const cParticleEffectDataStream*) const = 0;
    virtual bool NeedSync() const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual ~cParticleEffectNodeFactory();

    static cParticleEffectNodeFactory* ms_pFactoryMap[34]; // retail 82D9D678 (size from Burn)
};

} // namespace VFX
