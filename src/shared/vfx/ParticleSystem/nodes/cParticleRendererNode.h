#pragma once
// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\nodes\cparticlerenderernode.h
// VFX::cParticleRendererNode: base of the nodes that draw (Burn PDB). The header's renderer lists index these nodes.
// Retail's Render takes the camera and sits in vtable slot +0xC (Burn: Render() with no argument, after GetStats).
#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"

namespace VFX
{

class cParticleRendererNode : public cParticleEffectNode
{
public:
    virtual void Render(Renderer::cCamera* camera) = 0; // vtable +0xC
};

} // namespace VFX
