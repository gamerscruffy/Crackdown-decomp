// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionEffect.cpp
// Retail 82371C00..82372070 (constructor, deleting destructor, Initialise, destructor). The rest of the
// class (823724C0, 82372830 done, 82372958, 82372B88, 82372130) is not decompiled yet.
#include "cExplosionEffect.h"
#include "cExplosionLevelInfo.h"

// PROVISIONAL stand-ins until gameobjectmanager / character are decompiled. Only the one fact this file
// relies on is modelled: retail's cGameBase has its Fun_Runtime::cSafeDeletable base at +0x20 (Burn's
// cNonGameBase: +0x1c), so a pointer to it is target+0x20 with a null check, and CHARACTER::cCharacter
// derives from cGameBase at +0 (Initialise converts both the same way).
class cGameBase_ProvisionalBases
{
public:
    virtual ~cGameBase_ProvisionalBases();
    unsigned char m_Unknown04[0x1c];
};
class cGameBase : public cGameBase_ProvisionalBases, public Fun_Runtime::cSafeDeletable
{
};
namespace CHARACTER
{
class cCharacter : public cGameBase
{
};
} // namespace CHARACTER

// This file's copy of the shared constant block (int 0, 1, 2, 100, float 0, 1, 2, 100, ...; every
// explosionmanager function reads the copy at 82C3E364). Retail reloads it after every store, so it is
// not a compile-time constant here; see cClass.cpp's g_nZero (82C3E3F0) for the cClass copy. Names
// provisional.
extern int g_nZero;   // retail 82C3E364
extern float g_fZero; // retail 82C3E374

// PROVISIONAL stand-in: retail's physics cBody has its cSafeDeletable base at +0x20 (82372830 tests/stores body+0x20).
namespace PHYSICS
{
class cBody_ProvisionalBases
{
public:
    virtual ~cBody_ProvisionalBases();
    unsigned char m_Unknown04[0x1c];
};
class cBody : public cBody_ProvisionalBases, public Fun_Runtime::cSafeDeletable
{
};
} // namespace PHYSICS

namespace ExplosionManager
{

// retail 82371C00
cExplosionEffect::cExplosionEffect()
    : m_pNextEffect(0),
      m_pPrevEffect(0),
      m_vDirectionOffset(g_fZero, g_fZero, g_fZero),
      m_fAccumulationRadius(g_fZero),
      m_fVFXScale(g_fZero),
      m_fMaxDamage(g_fZero),
      m_fMinDamage(g_fZero),
      m_fMaxForce(g_fZero),
      m_fDamageRadius(g_fZero),
      m_fDecalRadius(g_fZero),
      m_fExplosionSoundVolume(g_fZero),
      m_nExplosionTime(g_nZero),
      m_nEndTime_msec(0),
      m_nExplosionEffectLevel(-1),
      m_nWaterExplosionVFXID(-1),
      m_nMaterialId((unsigned short)g_nZero),
      m_bVisible(false),
      m_bApplyDecal(false),
      m_bDetonating(false),
      m_bForCrowd(false),
      m_nLevel(0),
      m_eDetType(eDT_Unknown2)
{
    // m_mtxTransform: Mtx's default constructor writes the identity (retail stores 1.0/0.0 literals).
}

// retail 82372070 (the members and cExplosionBodyCollector's vectors are destroyed implicitly)
cExplosionEffect::~cExplosionEffect()
{
}

// retail 82371DE0
void cExplosionEffect::Initialise(cGameBase* pInstigator, CHARACTER::cCharacter* pAttacker, bool bForCrowd,
                                  const cExplosionLevelInfo& info, const Fun_Runtime::Mtx& mtxTransform,
                                  eDetonationType eDetType, unsigned short nMaterialId, bool bVisible,
                                  bool bApplyDecal)
{
    m_pInstigator = pInstigator;
    m_pAttacker = pAttacker;
    m_bForCrowd = bForCrowd;
    m_mtxTransform = mtxTransform;
    m_eDetType = eDetType;
    m_nMaterialId = nMaterialId;
    m_bVisible = bVisible;
    m_vDirectionOffset = info.m_vDirectionOffset;
    m_fAccumulationRadius = info.m_fAccumulationRadius;
    m_fDamageRadius = info.m_fDamageRadius;
    m_fExplosionSoundVolume = info.m_fExplosionSoundVolume;
    m_fDecalRadius = info.m_fDecalRadius;
    m_fMaxDamage = info.m_fMaxDamage;
    m_fMinDamage = info.m_fMinDamage;
    // ORIGINAL BUG: the time is truncated to whole seconds before the scale to msec (fctiwz, then
    // mulli 1000), so 0.5 s gives 0 ms and 1.5 s gives 1000 ms.
    m_nExplosionTime = (int)info.m_fExplosionTime * 1000;
    m_fMaxForce = info.m_fMaxForce;
    m_nExplosionEffectLevel = info.m_nExplosionEffectLevel;
    m_fVFXScale = info.m_fVFXScale;
    m_nWaterExplosionVFXID = info.m_nWaterExplosionVFXID;
    m_bDetonating = false;
    m_nEndTime_msec = 0;
    m_bApplyDecal = bApplyDecal;
}

// retail 82372830 (no .pdata): remembers each body once, up to 255.
void cExplosionEffect::BodyFoundCallback(PHYSICS::cBody* pBody)
{
    BodyList::iterator it = m_vpBodiesCollected.begin();
    for (; it != m_vpBodiesCollected.end(); ++it)
    {
        if (it->m_pPtr == (pBody ? static_cast<Fun_Runtime::cSafeDeletable*>(pBody) : 0))
        {
            break;
        }
    }
    if (it != m_vpBodiesCollected.end())
    {
        return;
    }
    if (m_vpBodiesCollected.size() >= 255)
    {
        return;
    }
    m_vpBodiesCollected.push_back(Fun_Runtime::cSafeDeletablePointer<PHYSICS::cBody>(pBody));
}

} // namespace ExplosionManager
