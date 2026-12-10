// z:\rtw\depts\prog\libraries\shared\ai\agents\ (partial: only what the script methods of cCharacterEntityIF touch).
// Class and member names are PROVISIONAL.
#ifndef CPROTECTAGENTS_H
#define CPROTECTAGENTS_H

#include "ai/agents/cMoveAgent.h"
#include "gameobjectmanager/cGameBase.h"
#include "fundamental/cSafeDeletablePointer.h"

namespace AI
{
    // Agent +0x15C of the brain (scripts "ProtectPosition" and "ProtectObject").
    class cProtectAgent : public cMoveAgent
    {
    public:
        void SetProtectObject(cGameBase* pObject); // retail 82150E70, declared only

        unsigned char m_Unknown9C[0xE0 - 0x9C];
        float m_fUnknownE0;                  // +0xE0
        unsigned char m_UnknownE4[0xF0 - 0xE4];
        float m_fUnknownF0;                  // +0xF0
        unsigned char m_UnknownF4[0x100 - 0xF4];
        Fun_Runtime::Vec3 m_vPosition;       // +0x100
    };

    // Agent +0x144 of the brain (script "Panic").
    class cPanicAgent : public cMoveAgent
    {
    public:
        unsigned char m_Unknown9C[0x140 - 0x9C];
        Fun_Runtime::Vec3 m_vPosition;       // +0x140
        float m_fUnknown150;                 // +0x150
        bool m_bUnknown154;                  // +0x154
    };

    // Agent +0xEC of the brain (script "SetDriveParrams").
    class cDriveAgent : public cAgent
    {
    public:
        // retail 821A8B68, declared only.
        void SetDriveParrams(int n1, float f1, int n2, float f2, float f3, float f4, int n3);
    };

    // Agent +0xD0 of the brain (script "Chase").
    class cChaseAgent : public cMoveAgent
    {
    public:
        void SetChaseTarget(Fun_Runtime::cSafeDeletable* pTarget) { m_pChaseTarget = pTarget; }

        unsigned char m_Unknown9C[0xD0 - 0x9C];
        bool m_bUnknownD0;                   // +0xD0
        unsigned char m_UnknownD1[0xD4 - 0xD1];
        Fun_Runtime::cSafeDeletablePointer<Fun_Runtime::cSafeDeletable> m_pChaseTarget; // +0xD4
        unsigned char m_UnknownE4[0xF0 - 0xE4];
        Fun_Runtime::Vec3 m_vPosition;       // +0xF0
        float m_fUnknown100;                 // +0x100
    };

    // Agent +0xF8 of the brain (script "EquipItem").
    class cEquipAgent : public cAgent
    {
    public:
        float SetItem(cGameBase* pItem, int nUnknown); // retail 8218D668, declared only

        unsigned char m_Unknown08[0x68 - 0x08];
        float m_fUnknown68; // +0x68
    };

    // Agent +0x170 of the brain (script "DriveTrafficVehicle"). Virtual names are PROVISIONAL.
    class cDriveTrafficAgent : public cAgent
    {
    public:
        virtual void vf15();
        virtual void vf16();
        virtual void vf17();
        virtual void vf18();
        virtual void vf19();
        virtual void StartAt(int n1, int n2, int n3, float f, int n4); // slot 20 (+0x50)
        virtual void Start();                                          // slot 21 (+0x54)
    };
}

#endif // CPROTECTAGENTS_H
