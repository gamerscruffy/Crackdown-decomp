// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionEffectManager.cpp
// Retail 82372F58..82373288 (deleting destructor, destructor, CreateExplosionEffect, checksum). Update
// (82373160) is not decompiled yet: it inlines cExplosionEffect's per-frame update (Havok phantom removal,
// timer at *(82DE2674)+0x274 -> +0x20) and needs physics first.
#include "cExplosionEffectManager.h"

namespace ExplosionManager
{

// retail 82372FC0. The active list is only unlinked; the pool's destructor (cPool::Reset) destroys the
// effects that are still live.
cExplosionEffectManager::~cExplosionEffectManager()
{
    cExplosionEffect* pEffect = m_pFirstActive;
    while (pEffect != 0)
    {
        cExplosionEffect* pNext = pEffect->m_pNextEffect;
        pEffect->m_pPrevEffect = 0;
        pEffect->m_pNextEffect = 0;
        pEffect = pNext;
    }
    m_pFirstActive = 0;
}

// retail 82373048. A new effect goes on the front of the active list.
cExplosionEffect* cExplosionEffectManager::CreateExplosionEffect(cGameBase* pInstigator,
                                                                 CHARACTER::cCharacter* pAttacker,
                                                                 bool bForCrowd,
                                                                 const cExplosionLevelInfo& info,
                                                                 const Fun_Runtime::Mtx& mtxTransform,
                                                                 eDetonationType eDetType,
                                                                 unsigned short nMaterialId, bool bVisible,
                                                                 bool bApplyDecal)
{
    cExplosionEffect* pEffect = m_EffectPool.GetOne();
    if (pEffect != 0)
    {
        pEffect->Initialise(pInstigator, pAttacker, bForCrowd, info, mtxTransform, eDetType, nMaterialId,
                            bVisible, bApplyDecal);
        pEffect->m_pPrevEffect = 0;
        pEffect->m_pNextEffect = m_pFirstActive;
        if (m_pFirstActive != 0)
        {
            m_pFirstActive->m_pPrevEffect = pEffect;
        }
        m_pFirstActive = pEffect;
    }
    return pEffect;
}

// retail 82373288 (name provisional). Sum of every scalar of every active effect; its only caller
// (82374298, in cExplosionManager) folds it into a running double with a counter, which looks like a
// desync check. The terms are added in this order (last member first), each converted to float on its
// own, and the running total last.
float cExplosionEffectManager::RetChecksum()
{
    float fSum = 0.0f;
    for (cExplosionEffect* pEffect = m_pFirstActive; pEffect != 0; pEffect = pEffect->m_pNextEffect)
    {
        fSum = (float)pEffect->m_bDetonating + (float)pEffect->m_nMaterialId +
               (float)pEffect->m_nExplosionEffectLevel + (float)pEffect->m_nEndTime_msec +
               (float)pEffect->m_nExplosionTime + pEffect->m_fDecalRadius + pEffect->m_fDamageRadius +
               pEffect->m_fMaxForce + pEffect->m_fMinDamage + pEffect->m_fMaxDamage + pEffect->m_fVFXScale +
               pEffect->m_fAccumulationRadius + pEffect->m_vDirectionOffset.Z() +
               pEffect->m_vDirectionOffset.Y() + pEffect->m_vDirectionOffset.X() + fSum;
    }
    return fSum;
}

} // namespace ExplosionManager
