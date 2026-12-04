// z:\rtw\depts\prog\libraries\shared\vfx\ParticleSystem\cParticleEffectResource.h
// VFX::cParticleEffectResource: one loaded particle effect (.pfx), reference counted. Retail is 0x3C bytes
// (cParticleEffectManager's load_particles command allocates it); RuffKing's 0x44 layout has the count at +0x1C too.
// Members not modelled yet: only the methods other modules call are declared.
#ifndef VFX_CPARTICLEEFFECTRESOURCE_H
#define VFX_CPARTICLEEFFECTRESOURCE_H

namespace VFX
{

class cParticleEffectResource
{
public:
    void Release() const; // retail 825DCF68: drops the reference count, destroys and frees itself at zero
};

} // namespace VFX

#endif // VFX_CPARTICLEEFFECTRESOURCE_H
