// z:\rtw\depts\prog\libraries\shared\ai\agents\ (partial: only what cCharacterEntityIF's script methods touch).
#ifndef CMOVETOANDACTIVATEAGENTS_H
#define CMOVETOANDACTIVATEAGENTS_H

#include "ai/agents/cMoveAgent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

// PROVISIONAL: only the layout the safe pointer needs (a 4-byte polymorphic base, then cSafeDeletable at +4).
class cPatrolHeader
{
public:
    virtual void vf00();
};
class cPatrol : public cPatrolHeader, public Fun_Runtime::cSafeDeletable
{
};

namespace AI
{
    // PROVISIONAL class and member names: shared base of the pick-up and enter-vehicle agents.
    class cMoveToAndActivateAgent : public cMoveAgent
    {
    public:
        // retail 821936D0, PROVISIONAL name, declared only: sets the target pointer and returns this.
        cAgent* SetTargetObject(cGameBase* pObject);

        unsigned char m_Unknown9C[0x1C4 - 0x9C];
        Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pTargetObject; // +0x1C4 (its pointer is at +0x1D0)
        unsigned char m_Unknown1D4[0x230 - 0x1D4];
    };

    // PROVISIONAL class and member names: agent +0x13C of the brain.
    class cMoveToAndPickUpItemAgent : public cMoveToAndActivateAgent
    {
    public:
        int m_nPickUpType;  // +0x230 1 for cEquipment, else 2
        bool m_bUnknown234; // +0x234
    };

    // CD2 name (cmovetoandentervehicleagent.cpp); member names PROVISIONAL.
    class cMoveToAndEnterVehicleAgent : public cMoveToAndActivateAgent
    {
    public:
        int m_nDoorSelection; // +0x230
        unsigned char m_Unknown234[0x244 - 0x234];
        bool m_bUnknown244;   // +0x244
    };

    // PROVISIONAL member names: agent +0x110 of the brain.
    class cFollowPatrolAgent : public cMoveAgent
    {
    public:
        // retail 8218F890, PROVISIONAL name, declared only: sets the safe pointer at +0xD0.
        void SetTargetObject(cGameBase* pObject);

        // PROVISIONAL name (inline guess).
        void SetPatrol(cPatrol* pPatrol) { m_pPatrol = pPatrol; }

        unsigned char m_Unknown9C[0xE0 - 0x9C];
        Fun_Runtime::cSafeDeletablePointer<cPatrol> m_pPatrol; // +0xE0
        float m_fUnknownF0; // +0xF0
        int m_nUnknownF4;   // +0xF4
        int m_nUnknownF8;   // +0xF8
        int m_nUnknownFC;   // +0xFC
    };
}

#endif // CMOVETOANDACTIVATEAGENTS_H
