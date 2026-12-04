// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\nodes\cparticleeffectnode.cpp
// VFX::cParticleEffectNode. Only the statics so far.
#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"

namespace VFX
{

cParticleEffectInstance* cParticleEffectNode::ms_pUpdateInstance;       // retail 82DE4468
cParticleEffectInstance* cParticleEffectNode::ms_pRenderInstance;       // retail 82DE446C
cParticleEffectNode** cParticleEffectNode::ms_pUpdateNodes;             // retail 82DE4470
cParticleEffectNode** cParticleEffectNode::ms_pRenderNodes;             // retail 82DE4474
const cParticleEffectResource* cParticleEffectNode::ms_pRenderResource; // retail 82DE4478
Renderer::cCamera* cParticleEffectNode::ms_pUpdateCamera;               // retail 82DE447C

cParticleEffectNodeFactory* cParticleEffectNodeFactory::ms_pFactoryMap[34]; // retail 82D9D678

} // namespace VFX
