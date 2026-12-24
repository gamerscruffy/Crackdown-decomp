// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionEffectManager.cpp
// Retail 82372F58..82373288 (deleting destructor, destructor, CreateExplosionEffect, Update, checksum).
#include "cExplosionEffectManager.h"

// PROVISIONAL names: the game clock, the physics world and the engine calls Update makes.
struct sExplosionClock
{
    BYTE m_Unknown00[0x20];
    int m_nTime_msec; // +0x20
};
struct sExplosionClockOwner
{
    BYTE m_Unknown00[0x274];
    sExplosionClock* m_pClock; // +0x274
};
class cExplosionEventSink
{
public:
    void AddExplosion(const Fun_Runtime::Vec3& vPosition, const float& fRadius); // retail 82414E50
};
extern sExplosionClockOwner* g_pExplosionClockOwner;                                  // retail 82DE2674
extern void* g_pExplosionPhysicsWorld;                                                // retail 82DE3EEC
extern cExplosionEventSink g_ExplosionEventSink;                                      // retail 82C434C0
extern void ExplosionQueryPhantom(hkAabbPhantom* pPhantom, ExplosionManager::cExplosionEffect* pEffect); // retail 82492ED8
extern void RemoveExplosionPhantom(void* pWorld, hkAabbPhantom* pPhantom);            // retail 82981F68
extern void ReleaseExplosionPhantom(hkAabbPhantom* pPhantom);                         // retail 82987B38

namespace ExplosionManager
{

// retail 82372FC0. The active list is only unlinked; the pool's destructor (cPool::Reset) destroys the
// effects that are still live.
cExplosionEffectManager::~cExplosionEffectManager()
{
    cExplosionEffect* pEffect = m_pFirstActive;
    while (pEffect != 0)
    {
        cExplosionEffect* pThis = pEffect;
        pEffect = pEffect->m_pNextEffect;
        pThis->m_pPrevEffect = 0;
        pThis->m_pNextEffect = 0;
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

// retail 82373160. Detonating effects are stepped until their end time, then drop their phantom; a finished
// effect is unlinked and returned to the pool.
void cExplosionEffectManager::Update()
{
    cExplosionEffect* pNext;
    for (cExplosionEffect* pEffect = m_pFirstActive; pEffect != 0; pEffect = pNext)
    {
        pNext = pEffect->m_pNextEffect;
        if (pEffect->m_bDetonating)
        {
            ExplosionQueryPhantom(pEffect->m_pExplosionPhantom, pEffect);
            pEffect->UpdateExplosion();
            if (g_pExplosionClockOwner->m_pClock->m_nTime_msec >= pEffect->m_nEndTime_msec)
            {
                pEffect->m_bDetonating = false;
                RemoveExplosionPhantom(g_pExplosionPhysicsWorld, pEffect->m_pExplosionPhantom);
                ReleaseExplosionPhantom(pEffect->m_pExplosionPhantom);
                pEffect->m_pExplosionPhantom = 0;
            }
            Fun_Runtime::Vec3 vPosition = *reinterpret_cast<const Fun_Runtime::Vec3*>(
                reinterpret_cast<const BYTE*>(&pEffect->m_mtxTransform) + 0x30);
            g_ExplosionEventSink.AddExplosion(vPosition, pEffect->m_fDamageRadius);
        }
        else
        {
            if (m_pFirstActive == pEffect)
                m_pFirstActive = pEffect->m_pNextEffect;
            else if (pEffect->m_pPrevEffect != 0)
                pEffect->m_pPrevEffect->m_pNextEffect = pEffect->m_pNextEffect;
            if (pEffect->m_pNextEffect != 0)
                pEffect->m_pNextEffect->m_pPrevEffect = pEffect->m_pPrevEffect;
            pEffect->m_pPrevEffect = 0;
            pEffect->m_pNextEffect = 0;
            m_EffectPool.ReturnOne(pEffect);
        }
    }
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

// retail 82414E50 (cExplosionEventSink is the object at 82C434C0; PROVISIONAL name). Picks a slot by radius
// (<=7: 0x1E, <=10: 0x1F, else 0x20) from the table at this+0x10, and if the explosion is within that slot's
// radius (+0x144) of the listener, arms the slot with the falloff (+0x148), zeroes +0x14E and sets +0x14C.
void cExplosionEventSink::AddExplosion(const Fun_Runtime::Vec3& vPosition, const float& fRadius)
{
    int nSlot = 0x1E;
    if (fRadius > *(float*)0x8200505C)
    {
        nSlot = 0x1F;
        if (fRadius > *(float*)0x82072890)
            nSlot = 0x20;
    }
    __declspec(align(16)) float vListener[4];
    void* pListenerOwner = (char*)(*(void**)0x82DE3F3C) + 0x20;
    (*(void (**)(float*, void*))(*(char**)pListenerOwner + 0xC))(vListener, pListenerOwner);
    float dx = vListener[0] - vPosition.X();
    float dy = vListener[1] - vPosition.Y();
    float dz = vListener[2] - vPosition.Z();
    char* pSlot = ((char**)((char*)this + 0x10))[nSlot];
    float fRange = *(float*)(pSlot + 0x144);
    float fFalloff = (dx * dx + dy * dy + dz * dz) / (fRange * fRange);
    if (fFalloff <= *(float*)0x820722CC)
    {
        fFalloff = *(float*)0x820722CC - fFalloff;
        if (fFalloff > *(float*)0x820722D0)
        {
            *(float*)(pSlot + 0x148) = fFalloff;
            *(short*)(pSlot + 0x14E) = 0;
            *(char*)(pSlot + 0x14C) = 1;
        }
    }
}
