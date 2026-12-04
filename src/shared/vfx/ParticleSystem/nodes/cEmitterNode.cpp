// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\nodes\cemitternode.cpp
// VFX::cEmitterNode. Only the spawn parameter buffer so far.
#include "vfx/ParticleSystem/nodes/cEmitterNode.h"
#include "fundamental/Memory.h"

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
        ms_pSpawnParams = new(eMem_Effects, __FILE__, __LINE__) ParticleSpawnParams[ms_MaxEffectEmitters];
        ms_pNextSpawnParams = ms_pSpawnParams;
    }
}

} // namespace VFX
