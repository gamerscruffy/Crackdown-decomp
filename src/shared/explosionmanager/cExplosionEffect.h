// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionEffect.h
// One live explosion: collects the physics bodies it hits and applies damage over its lifetime (Burn:
// ExplosionManager::cExplosionEffect). Retail size 0x20E0, the same as Burn (the pool stride in 82373048 /
// 82375FA8), but the fields after +0x2060 differ: no decal position, and the VFX scale, decal radius,
// effect level and water VFX ID from cExplosionLevelInfo are copied in. Layout from retail 82371C00
// (constructor), 82371DE0 (Initialise) and 82373288 (the manager's checksum, which reads every scalar).
// Vtable retail 8209DEA4: { BodyFoundCallback 82372830, deleting destructor 82371D78 }.
#ifndef CEXPLOSIONEFFECT_H
#define CEXPLOSIONEFFECT_H

#include "fundamental/cVectorip.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "fundamental/Matrix.h"

class cGameBase;
namespace CHARACTER { class cCharacter; }
class hkAabbPhantom;

// PROVISIONAL stand-in until physics is decompiled: the callback interface cPhysicsUniverse's body search
// calls (Burn: one pure virtual, size 4).
namespace PHYSICS
{
class cBody;
class cPhysicsUniverse
{
public:
    class cFindBodiesCallback
    {
    public:
        virtual void BodyFoundCallback(cBody* pBody) = 0;
    };
};
} // namespace PHYSICS

namespace ExplosionManager
{

class cExplosionLevelInfo;

// PROVISIONAL names. Burn's PDB (CD2-era) has eDT_None/Explosion/UV/Acid/FreakDeath/Water/HERound, which are
// CD2 content (UV, acid, freak deaths) and must not be used here. No CD1 build, log or data file names the
// values, so they are named by value until a CD1 source turns up. What retail shows:
enum eDetonationType
{
    eDT_Unknown0 = 0,
    eDT_Unknown1 = 1, // the only value retail tests (m_eDetType == 1 in 823724C0)
    eDT_Unknown2 = 2, // cExplosionEffect constructor default (82371C00)
};

// Burn size 0x2010. Retail destroys m_vpBodiesCollected, then m_vpBodiesDamaged (82375D48 each).
class cExplosionBodyCollector : public PHYSICS::cPhysicsUniverse::cFindBodiesCallback
{
public:
    typedef Fun_Runtime::cVectorip<Fun_Runtime::cSafeDeletablePointer<PHYSICS::cBody>, 255> BodyList;

    BodyList m_vpBodiesDamaged;   // +0x0010
    BodyList m_vpBodiesCollected; // +0x1010
};

class cExplosionEffect : public cExplosionBodyCollector
{
public:
    cExplosionEffect();                         // retail 82371C00
    virtual ~cExplosionEffect();                // retail 82372070 (deleting: 82371D78)

    // retail 82371DE0. Retail's signature, not Burn's (levelInfo, tExplosionData).
    void Initialise(cGameBase* pInstigator, CHARACTER::cCharacter* pAttacker, bool bForCrowd,
                    const cExplosionLevelInfo& info, const Fun_Runtime::Mtx& mtxTransform,
                    eDetonationType eDetType, unsigned short nMaterialId, bool bVisible, bool bApplyDecal);

    void UpdateExplosion(); // retail 82372958 PROVISIONAL name
    void Unknown82372130(); // retail 82372130, declared only

    bool IsExploding() const { return m_bDetonating; }

    virtual void BodyFoundCallback(PHYSICS::cBody* pBody); // retail 82372830 (no .pdata; not decompiled)

    cExplosionEffect* m_pNextEffect;                                       // +0x2010
    cExplosionEffect* m_pPrevEffect;                                       // +0x2014
    Fun_Runtime::Mtx m_mtxTransform;                                       // +0x2020
    Fun_Runtime::Vec3 m_vDirectionOffset;                                  // +0x2060
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pInstigator;           // +0x2070
    Fun_Runtime::cSafeDeletablePointer<CHARACTER::cCharacter> m_pAttacker; // +0x2080
    hkAabbPhantom* m_pExplosionPhantom;                                    // +0x2090 (not set by the constructor)
    float m_fAccumulationRadius;                                           // +0x2094
    float m_fVFXScale;                                                     // +0x2098
    float m_fMaxDamage;                                                    // +0x209c
    float m_fMinDamage;                                                    // +0x20a0
    float m_fMaxForce;                                                     // +0x20a4
    float m_fDamageRadius;                                                 // +0x20a8
    float m_fDecalRadius;                                                  // +0x20ac
    float m_fExplosionSoundVolume;                                         // +0x20b0
    int m_nExplosionTime;                                                  // +0x20b4 msec
    int m_nEndTime_msec;                                                   // +0x20b8
    int m_nExplosionEffectLevel;                                           // +0x20bc
    int m_nWaterExplosionVFXID;                                            // +0x20c0
    unsigned short m_nMaterialId;                                          // +0x20c4
    bool m_bVisible;                                                       // +0x20c6
    bool m_bApplyDecal;                                                    // +0x20c7
    bool m_bDetonating;                                                    // +0x20c8
    bool m_bForCrowd;                                                      // +0x20c9
    unsigned char m_nActivationType;                                       // +0x20ca (not set by the constructor)
    unsigned int m_nLevel;                                                 // +0x20cc
    eDetonationType m_eDetType;                                            // +0x20d0
};

} // namespace ExplosionManager

#endif // CEXPLOSIONEFFECT_H
