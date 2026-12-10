// Partial wander/flee agent classes under z:\rtw\depts\prog\libraries\shared\ai\agents\ (only what
// cCharacterEntityIF's script methods touch).
#ifndef CWANDERAGENTS_H
#define CWANDERAGENTS_H

#include "ai/agents/cMoveAgent.h"

namespace AI
{
    // PROVISIONAL class name: the agent script "Wander" starts. Slot 22 (+0x58) takes the owner's two words at
    // +0x9C8/+0x9D0, two zero ints and a float.
    class cWanderAgent : public cMoveAgent
    {
    public:
        virtual void vf17();
        virtual void vf18();
        virtual void vf19();
        virtual void vf20();
        virtual void vf21();
        virtual void vf22(int n1, int n2, int n3, float f, int n4); // slot 22
    };

    // CD2 name. Member names are PROVISIONAL (by offset).
    class cWanderFleeAgent : public cWanderAgent
    {
    public:
        unsigned char m_Unknown9C[0x190 - 0x9C];
        bool m_bUnknown190;  // +0x190
        float m_fUnknown194; // +0x194
    };

    // CD2 name (clocalwanderagent.cpp). Member names are PROVISIONAL (by offset).
    class cLocalWanderAgent : public cMoveAgent
    {
    public:
        unsigned char m_Unknown9C[0x140 - 0x9C];
        Fun_Runtime::Vec3 m_vUnknown140; // +0x140
        float m_fUnknown150;             // +0x150
        bool m_bUnknown154;              // +0x154
    };

    // CD2 name (cfleeagent.cpp). Member names are PROVISIONAL (by offset).
    class cFleeAgent : public cMoveAgent
    {
    public:
        unsigned char m_Unknown9C[0xEC - 0x9C];
        bool m_bUnknownEC; // +0xEC
        bool m_bUnknownED; // +0xED
        unsigned char m_UnknownEE[0x140 - 0xEE];
        Fun_Runtime::Vec3 m_vUnknown140; // +0x140
        float m_fUnknown150;             // +0x150
        bool m_bUnknown154;              // +0x154
        unsigned char m_Unknown155[0x1A0 - 0x155];
        float m_fUnknown1A0; // +0x1A0
        int m_nUnknown1A4;   // +0x1A4
    };

    // CD2 name (cmoveandprimaryfireagent.cpp).
    class cMoveAndPrimaryFireAgent : public cMoveAgent
    {
    public:
        // CD2 names (inlined there too).
        void SetSurpressingFireTime(float fTime) { m_fSurpressingFireTime = fTime; }
        void SetFaceTargetWhenNotFiring(bool bFace) { m_bFaceTargetWhenNotFiring = bFace; }

        unsigned char m_Unknown9C[0xE0 - 0x9C];
        float m_fSurpressingFireTime; // +0xE0
        unsigned char m_UnknownE4[0xEC - 0xE4];
        bool m_bFaceTargetWhenNotFiring; // +0xEC
    };
}

#endif // CWANDERAGENTS_H
