// z:\rtw\depts\prog\libraries\shared\ai\cCharacterEntityIF.h (partial)
#ifndef CCHARACTERENTITYIF_H
#define CCHARACTERENTITYIF_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cMission;
class cGameBase;

class cCharacterEntityIF
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8213F2E0
    // retail 82151088. Builds the class descriptor on first use: class ID 1521, size 0xAB0.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8213F358 (no .pdata)

    void SetMission(cMission* pMission); // retail 82159F78 PROVISIONAL name

    // retail 82155BB8, PROVISIONAL name, declared only (not decompiled: 672 bytes; tests the target's class IDs, calls
    // 82155E58 / 82160698 and a raycast 82494600). this = the observer's cGameBase minus 0x20; pTarget is the target
    // cGameBase (0 gives false); pOut is a 16-byte result buffer. Returns whether the observer can see the target.
    bool CanSee(cGameBase* pTarget, void* pOut);

    // FILLER EXCEPTION (user-approved, session 93): the base chain cCharacterInterface (0x150) up to 0xAB0 is not
    // modelled and CD2's layout (0x540) differs, so everything before the first known field is filler.
    unsigned char m_Unknown00[0xA84];
    void* m_pRooftopInfo;       // +0xA84 PROVISIONAL type (82159258 asserts "pRooftopInfo" on it; cAiTargetInfo::SetFlags reads it)
    unsigned char m_UnknownA88[0xA90 - 0xA88];
    bool m_bMissionIsCMission;  // +0xA90 PROVISIONAL name: the mission is a cMission (IsA)
    cMission* m_pMission;       // +0xA94 PROVISIONAL name
    unsigned char m_UnknownA98[0xA9C - 0xA98];
    float m_fTargetTrackingTimeout; // +0xA9C PROVISIONAL name: seconds a target stays tracked after it was last seen
                                    // (cAiTargetInfo::CanUpdateLastKnownTargetInfo 821EFD60)
    unsigned char m_UnknownAA0[0xAB0 - 0xAA0]; // filler up to the class size 0xAB0 (same exception)
};

#endif // CCHARACTERENTITYIF_H
