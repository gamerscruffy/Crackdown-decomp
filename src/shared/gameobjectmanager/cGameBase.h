// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cGameBase.h (Burn: cGameBase : cNonGameBase, size 0xf0 there; CD1's is
// 0x1A0, class ID 1007). Member names are Burn's where the retail offsets line up (retail = Burn + 0xA0: m_Transform 0x70 -> 0x110),
// the rest is PROVISIONAL.
#ifndef CGAMEBASE_H
#define CGAMEBASE_H

#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "fundamental/Matrix.h"
#include "fundamental/Vector.h"

namespace GameRenderer { class cClumpInfo; }

// Burn: cGameBase::cGameBasePrototype (a cObjectPrototype). Only the members retail 823960F0 reads are known; names PROVISIONAL.
class cGameBasePrototype : public GOM::cObjectPrototype
{
public:
    unsigned char m_Unknown70[0x80 - 0x70];
    GameRenderer::cClumpInfo* m_pClumpInfo; // +0x80 PROVISIONAL name: InitClump builds the object's clump from it
    float m_fClumpParam84;      // +0x84 copied into the object's clump (+0x6D4)
    float m_fClumpParam88;      // +0x88 (+0x6D8)
    float m_fClumpParam8C;      // +0x8C (+0x6DC)
    float m_fClumpParam90;      // +0x90 (+0x6E0)
    float m_fStartHealthScale;  // +0x94 starting health = this * full health * multiplier
    float m_fFullHealth;        // +0x98
    float m_fFullHealthMultiplier; // +0x9C an integral value (retail converts it through an int)
};

namespace GameRenderer { class cLODClump; }

class cGameBase : public cNonGameBase
{
public:
    cGameBase(const RWS::CAttributePacket& attr); // retail 82395168 (called by the MakeNew of derived classes). 82394FE8 is the
                                                  // other constructor (reached with r4 = 0 from static objects); not written yet

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04 retail 823961B0 (Burn's name; derived parsers call it first)
    virtual Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // +0x44 retail 82395288 (overrides cNonGameBase's 82398F38, which it calls first)
    virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr);   // +0x14 retail 82395438 (overrides cNonGameBase's 82399128, which it calls first)
    virtual Fun_Runtime::RetVal Term();                                  // +0x18 retail 82395E20
    virtual void LeaveRenderableState();                                 // +0x7C retail 823963D8
    virtual Fun_Runtime::RetVal Virtual_94(const Fun_Runtime::Mtx* pLocation); // +0x94 retail 82395F08: clears m_fUnknown180 first
    virtual Fun_Runtime::RetVal TermForReuse();                          // +0x98 retail 82395EC8: clears m_fUnknown180 first
    // The first virtuals cGameBase adds; Burn's names and order (Burn has InitUIClump between them).
    virtual Fun_Runtime::RetVal InitClump();                             // +0x104 retail 82395FD0
    virtual void TermClump();                                            // +0x108 retail 82396068

    void InitFromPrototype(const cGameBasePrototype* pPrototype); // retail 823960F0 PROVISIONAL name
    cNonGameBase* RetCharacterOwner(); // retail 82396CF0 PROVISIONAL name: the owner when it is a cCharacter, else 0

    __declspec(noinline) void SetHealth(float fHealth); // retail 82396898 (no .pdata; Burn's name); retail never inlines it

    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8239DCA0
    // retail 82394B70. Builds the class descriptor on first use: class ID 1007, size 0x1A0.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8239DC80 (no .pdata)

    int m_nUnknown100;                        // +0x100 set to -3 by Init
    unsigned char m_Unknown104[0x0C];         // +0x104
    Fun_Runtime::Mtx m_Transform;             // +0x110
    Fun_Runtime::Vec3 m_LinearVelocity;       // +0x150
    Fun_Runtime::Vec3 m_AngularVelocity;      // +0x160
    GameRenderer::cLODClump* m_pClump;        // +0x170 Burn: m_pClump
    float m_fTargetAlpha;                     // +0x174
    float m_fCurrentAlpha;                    // +0x178
    bool m_bFadeToDeletion;                   // +0x17C
    bool m_bActivateCameraFadeOverride;       // +0x17D
    bool m_bDoFadeIn;                         // +0x17E
    bool m_bRequestingDeath;                  // +0x17F
    float m_fUnknown180;                      // +0x180
    int m_nAudioHandle;                       // +0x184 starts as -8; returned by script "RetAudioHandle" (retail 821865E8)
    int m_nUnknown188;                        // +0x188
    bool m_bUnknown18C;                       // +0x18C
    unsigned char m_Unknown18D[3];            // +0x18D
    float m_fHealth;                      // +0x190
    float m_fFullHealth;                      // +0x194
    float m_fFullHealthMultiplier;                      // +0x198 starts as 1.0
    unsigned char m_Unknown19C[4];            // +0x19C
};

// Script wrapper registered as "SetFullHealthMultiplier" (retail 8239DBF0).
void ScriptSetFullHealthMultiplier(cGameBase* pObject, unsigned int nMultiplier);

extern Fun_Runtime::cClass* g_pClass_cGameBase; // retail 830747B4 (cGameBase.cpp) PROVISIONAL name

#endif // CGAMEBASE_H
