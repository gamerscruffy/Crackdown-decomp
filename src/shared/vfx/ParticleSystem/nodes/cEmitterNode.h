#pragma once
// z:\rtw\depts\prog\libraries\shared\vfx\particlesystem\nodes\cemitternode.h
// VFX::cEmitterNode: the node that spawns particles. Only the spawn parameter buffer so far; the base
// (Burn: cTrailEmitterNode) and the members are not modelled yet.
#include "vfx/ParticleSystem/particleeffectdata.h"
#include <xboxmath.h>

namespace VFX
{

class cEmitterNode
{
public:
    // One spawn request, queued until DoSpawn (Burn PDB layout, 0xD0 bytes).
    struct ParticleSpawnParams
    {
        XMMATRIX Matrix;                                    // +0x00
        XMVECTOR EmitStartPos;                              // +0x40
        XMVECTOR EmitEndPos;                                // +0x50
        XMVECTOR EmitPosOffset;                             // +0x60
        XMVECTOR EmitPosDelta;                              // +0x70
        float TimeDelta;                                    // +0x80
        float LocalTime;                                    // +0x84
        unsigned int NumParticles;                          // +0x88
        float HalfEmitAngle;                                // +0x8C
        ValuePlusVariance<Fun_Runtime::Vec3> InitialPosition; // +0x90
        ValuePlusVariance<float> EmitVelocity;              // +0xB0
        ValuePlusVariance<float> ParticleLifetime;          // +0xB8
        bool IsFirstFrame;                                  // +0xC0
        unsigned char ParticleSize;                         // +0xC1
    };

    // Grows the limit on spawn requests per effect; the buffer is reallocated at its next use.
    static void SetMaxEffectEmitters(const unsigned int num); // inlined into cParticleEffectResource::Fixup
    static void GlobalUpdate(); // retail 825EA468

private:
    static ParticleSpawnParams* ms_pSpawnParams;     // retail 82DE445C
    static ParticleSpawnParams* ms_pNextSpawnParams; // retail 82DE4460
    static unsigned int ms_MaxEffectEmitters;        // retail 82DE4464
};

} // namespace VFX
