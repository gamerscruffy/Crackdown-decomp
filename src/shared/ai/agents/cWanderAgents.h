// Partial wander/flee agent classes under z:\rtw\depts\prog\libraries\shared\ai\agents\ (only what
// cCharacterEntityIF's script methods touch).
#ifndef CWANDERAGENTS_H
#define CWANDERAGENTS_H

#include "ai/agents/cMoveAgent.h"

// PROVISIONAL type name: a 12-byte animation reference the script methods pass by value.
struct sAnimID
{
    int m_n0;
    int m_n1;
    int m_n2;
};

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
        // PROVISIONAL name (inline guess).
        void SetLookBehindAnim(bool bUse, sAnimID lookAnim, sAnimID turnAnim, float fMinTime, float fMaxTime)
        {
            m_fLookBehindMinTime = fMinTime;
            m_fLookBehindMaxTime = fMaxTime;
            m_nUseLookBehind = bUse;
            m_LookAnim = lookAnim;
            m_TurnAnim = turnAnim;
        }

        unsigned char m_Unknown9C[0x190 - 0x9C];
        bool m_bUnknown190;  // +0x190
        float m_fUnknown194; // +0x194
        unsigned char m_Unknown198[0x1AC - 0x198];
        sAnimID m_TurnAnim;          // +0x1AC
        sAnimID m_LookAnim;          // +0x1B8
        unsigned char m_Unknown1C4[0x1C8 - 0x1C4];
        int m_nUseLookBehind;        // +0x1C8
        float m_fLookBehindMinTime;  // +0x1CC
        float m_fLookBehindMaxTime;  // +0x1D0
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

    // PROVISIONAL class and member names: agent +0x11C of the brain (script "SetIntelliFlee..." methods).
    class cIntelliFleeAgent : public cMoveAgent
    {
    public:
        // PROVISIONAL names (inline guess).
        void SetLookBehindAnim(bool bUse, sAnimID lookAnim, sAnimID turnAnim, float fMinTime, float fMaxTime)
        {
            m_fLookBehindMinTime = fMinTime;
            m_fLookBehindMaxTime = fMaxTime;
            m_nUseLookBehind = bUse;
            m_LookAnim = lookAnim;
            m_TurnAnim = turnAnim;
        }
        void SetPanicAnim(sAnimID panicAnim) { m_PanicAnim = panicAnim; }
        void SetCowerAnim(sAnimID startAnim, sAnimID loopAnim, sAnimID endAnim)
        {
            m_CowerStartAnim = startAnim;
            m_CowerEndAnim = endAnim;
            m_CowerLoopAnim = loopAnim;
        }

        unsigned char m_Unknown9C[0x108 - 0x9C];
        int m_nUseLookBehind;       // +0x108
        unsigned char m_Unknown10C[0x114 - 0x10C];
        float m_fLookBehindMinTime; // +0x114
        float m_fLookBehindMaxTime; // +0x118
        unsigned char m_Unknown11C[0x124 - 0x11C];
        sAnimID m_CowerStartAnim;   // +0x124
        sAnimID m_CowerLoopAnim;    // +0x130
        sAnimID m_CowerEndAnim;     // +0x13C
        sAnimID m_PanicAnim;        // +0x148 PROVISIONAL name
        unsigned char m_Unknown154[0x160 - 0x154];
        sAnimID m_TurnAnim;         // +0x160
        sAnimID m_LookAnim;         // +0x16C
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
