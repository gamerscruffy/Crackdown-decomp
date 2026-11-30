// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionEffectManager.h (file name assumed from
// cExplosionEffectManager.cpp, which the Release builds name)
// Owns the pool of live explosions and the list of active ones (Burn: ExplosionManager::
// cExplosionEffectManager, size 0x83940, the same in retail). Embedded in cExplosionManager at +0x170.
// Vtable retail 8209DEAC: { deleting destructor 82372F58 }.
#ifndef CEXPLOSIONEFFECTMANAGER_H
#define CEXPLOSIONEFFECTMANAGER_H

#include "fundamental/cPool.h"
#include "cExplosionEffect.h"

namespace ExplosionManager
{

class cExplosionEffectManager
{
public:
    enum { nMAX_EXPLOSION_EFFECTS = 64 };

    cExplosionEffectManager() : m_pFirstActive(0) {} // inlined into cExplosionManager's constructor 82373DD8
    virtual ~cExplosionEffectManager();              // retail 82372FC0

    // retail 82373048. The arguments go straight to cExplosionEffect::Initialise.
    cExplosionEffect* CreateExplosionEffect(cGameBase* pInstigator, CHARACTER::cCharacter* pAttacker,
                                            bool bForCrowd, const cExplosionLevelInfo& info,
                                            const Fun_Runtime::Mtx& mtxTransform, eDetonationType eDetType,
                                            unsigned short nMaterialId, bool bVisible, bool bApplyDecal);
    void Update();                                   // retail 82373160 (not decompiled yet)
    float RetChecksum();                             // retail 82373288 (name provisional)

private:
    Fun_Runtime::cPool<cExplosionEffect, nMAX_EXPLOSION_EFFECTS> m_EffectPool; // +0x10
    cExplosionEffect* m_pFirstActive;                                          // +0x83930
};

} // namespace ExplosionManager

#endif // CEXPLOSIONEFFECTMANAGER_H
