#pragma once
// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\nodes\clightnode.h
// VFX::cLightNode: a point light carried by an effect, 0x40 bytes (Burn PDB layout; offsets agree with
// cParticleEffectNode::SetRenderLights 825F0BC0). The header's Lights list indexes these nodes.
#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"

namespace Fun_Runtime
{
class Vec3;
}

namespace VFX
{

struct LightParams;
template <class T> struct Keyframe;

class cLightNode : public cParticleEffectNode
{
public:
    __vector4 GetPosition() const { return m_Position; }
    __vector4 GetColour() const { return m_Colour; }
    float GetRadius() const { return m_Radius; }

private:
    __vector4 m_Position;                                     // +0x10
    __vector4 m_Colour;                                       // +0x20
    float m_Radius;                                           // +0x30
    const LightParams* m_pParams;                             // +0x34
    const Keyframe<Fun_Runtime::Vec3>* m_pColourKeyIter;      // +0x38
    const Keyframe<float>* m_pRadiusKeyIter;                  // +0x3C
};

} // namespace VFX
