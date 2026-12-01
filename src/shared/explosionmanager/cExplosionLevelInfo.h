// z:\rtw\depts\prog\libraries\shared\explosionmanager\cExplosionLevelInfo.h
// Per-level explosion tuning, loaded as an RWS entity (Burn: ExplosionManager::cExplosionLevelInfo, 0x80).
// Retail's class is 0x60 (operator new size in its MakeNew, retail 82371B08) and predates Burn's
// UV/acid/freak-death VFX and camera shake. The attribute IDs below come from retail's HandleAttributes
// (823733A0): 0..10 keep Burn's order, then DecalRadius and ExplosionSoundVolume follow directly. Field
// order follows the offsets those IDs write.
// Not decompiled yet: MakeNew 82371B08 (inlined constructor with the defaults noted below),
// HandleAttributes 823733A0 (it also registers the level in the manager's level table).
#ifndef CEXPLOSIONLEVELINFO_H
#define CEXPLOSIONLEVELINFO_H

#include "fundamental/Vector.h"

// PROVISIONAL stand-in until the RenderWare Studio framework is decompiled: retail's CAttributeHandler is
// 0x18 bytes like Burn's (vtable, m_Flags, a 16-byte RWSGUID); MakeNew zeroes words 1..5.
namespace RWS
{
class CAttributePacket;
class CAttributeHandler
{
public:
    virtual ~CAttributeHandler();
    unsigned int m_Flags;             // +0x04
    unsigned char m_InstanceId[0x10]; // +0x08 RWSGUID
};
} // namespace RWS

namespace ExplosionManager
{

class cExplosionLevelInfo : public RWS::CAttributeHandler
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82371B08
    enum LoadParameterTypes
    {
        CMD_Level = 0,
        CMD_ExplosionTime = 1,
        CMD_MaxDamage = 2,
        CMD_MinDamage = 3,
        CMD_MaxForce = 4,
        CMD_AccumulationRadius = 5,
        CMD_DamageRadius = 6,
        CMD_Direction_Offset = 7,
        CMD_ExplosionEffectlevel = 8,
        CMD_ExplosionVFXScale = 9,
        CMD_ExplosionWaterVFX = 10,
        CMD_DecalRadius = 11,
        CMD_ExplosionSoundVolume = 12,
        SIZE_ATTRIBUTE = 13,
        LAST_ATTRIBUTE = 0x7fffffff
    };

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 823733A0

    //                                         MakeNew default
    unsigned int m_nLevel;                  // +0x18  0
    float m_fExplosionTime;                 // +0x1c  1.0 (seconds)
    float m_fVFXScale;                      // +0x20  1.0
    float m_fAccumulationRadius;            // +0x24  5.0
    float m_fMaxDamage;                     // +0x28  0.0
    float m_fMinDamage;                     // +0x2c  0.0
    float m_fMaxForce;                      // +0x30  0.0
    float m_fDamageRadius;                  // +0x34  10.0
    float m_fDecalRadius;                   // +0x38  5.0
    int m_nExplosionEffectLevel;            // +0x3c  0
    Fun_Runtime::Vec3 m_vDirectionOffset;   // +0x40  (0, 0, 0)
    float m_fExplosionSoundVolume;          // +0x50  0.0
    int m_nWaterExplosionVFXID;             // +0x54  -1 (looked up by name, 825E3E60)
};

} // namespace ExplosionManager

#endif // CEXPLOSIONLEVELINFO_H
