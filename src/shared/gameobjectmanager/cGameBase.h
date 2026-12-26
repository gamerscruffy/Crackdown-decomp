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
namespace Renderer { class RuffianMesh; }
class cTeam;

// PROVISIONAL name: the resource behind each prototype LOD slot (Burn: m_apLODResources); only vtable +0x28 is known, it
// returns the loaded mesh.
class cLODMeshResource
{
public:
    virtual void Virtual_00();
    virtual void Virtual_04();
    virtual void Virtual_08();
    virtual void Virtual_0C();
    virtual void Virtual_10();
    virtual void Virtual_14();
    virtual void Virtual_18();
    virtual void Virtual_1C();
    virtual void Virtual_20();
    virtual void Virtual_24();
    virtual Renderer::RuffianMesh* RetMesh(); // +0x28
};

// Burn: cGameBase::cGameBasePrototype (a cObjectPrototype). Only the members retail 823960F0 reads are known; names PROVISIONAL.
// PROVISIONAL names: rows of a body transform; the second is its up axis.
__declspec(align(16)) struct sBodyRow { float x, y, z, w; };
struct sBodyTransform { sBodyRow m_Right; sBodyRow m_Up; };

class cGameBasePrototype : public GOM::cNonGameBasePrototype
{
public:
    cLODMeshResource* m_apLODResources[4]; // +0x70 Burn: m_apLODResources
    GameRenderer::cClumpInfo* m_pClumpInfo; // +0x80 PROVISIONAL name: InitClump builds the object's clump from it
    float m_fClumpParam84;      // +0x84 copied into the object's clump (+0x6D4)
    float m_fClumpParam88;      // +0x88 (+0x6D8)
    float m_fClumpParam8C;      // +0x8C (+0x6DC)
    float m_fClumpParam90;      // +0x90 (+0x6E0)
    float m_fStartHealthScale;  // +0x94 starting health = this * full health * multiplier
    float m_fFullHealth;        // +0x98
    float m_fFullHealthMultiplier; // +0x9C an integral value (retail converts it through an int)
    float m_afScaledAttrs[10];  // +0xA0 PROVISIONAL name: retail 82397BB0 (the constructor) fills all ten from one global; HandleAttributes sets [1] (type 7), [3] and [4] (type 5), [6] (type 4), [7] (type 6), [8] (type 3), each attribute * 0.01

    cGameBasePrototype(const RWS::CAttributePacket& attr); // retail 82397BB0
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82397EA0 (calls CollectResources first)
};

namespace GameRenderer { class cLODClump; }

// PROVISIONAL name: two bounding points.
struct sClumpBounds
{
    float m_fMin[4];
    float m_fMax[4];
};

class cGameBase;
// retail 82DE3F3C. PROVISIONAL type (compared by unique ID; used as the local player's object).
extern cGameBase* g_pUnknown82DE3F3C;

// A named point on an object, returned by cGameBase::Virtual_1A8; owner module unmodelled, names PROVISIONAL.
class cAttachPoint
{
public:
    bool IsAttached() const { return m_pFrame != 0; }
    Fun_Runtime::Vec3 RetWorldPosition(); // retail 8239A070 PROVISIONAL name: the offset, transformed by the frame

    Fun_Runtime::Vec3 m_vecOffset; // +0x00
    void* m_pFrame;                // +0x10
};
extern const unsigned int g_nAttachID_82BADA8C; // retail 82BADA8C PROVISIONAL name
extern const unsigned int g_nAttachID_82BADB14; // retail 82BADB14 PROVISIONAL name

// PROVISIONAL name: the clump pointer and a flag byte, returned through a hidden pointer by cGameBase::Virtual_138 (retail 823972C8)
struct sClumpPair
{
    GameRenderer::cLODClump* m_pClump;
    bool m_bFlag;
};

class cGameBase : public cNonGameBase
{
public:
    cGameBase(const RWS::CAttributePacket& attr); // retail 82395168 (called by the MakeNew of derived classes). 82394FE8 is the
                                                  // other constructor (reached with r4 = 0 from static objects); not written yet

    virtual ~cGameBase();                                              // retail 82395F48
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04 retail 823961B0 (Burn's name; derived parsers call it first)
    virtual Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // +0x44 retail 82395288 (overrides cNonGameBase's 82398F38, which it calls first)
    virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr);   // +0x14 retail 82395438 (overrides cNonGameBase's 82399128, which it calls first)
    virtual Fun_Runtime::RetVal Term();                                  // +0x18 retail 82395E20
    virtual void LeaveRenderableState();                                 // +0x7C retail 823963D8
    virtual Fun_Runtime::RetVal Virtual_94(const Fun_Runtime::Mtx* pLocation); // +0x94 retail 82395F08: clears m_fUnknown180 first
    virtual Fun_Runtime::RetVal TermForReuse();                          // +0x98 retail 82395EC8: clears m_fUnknown180 first
    // The first virtuals cGameBase adds; Burn's names and order (Burn has InitUIClump between them).
    bool IsInCone(sFloat3 vPosition, float fDegrees); // retail 8239DC30 (script name "IsInCone")
    void Unknown82395910(); // retail 82395910 PROVISIONAL name
    void Unknown82395678(); // retail 82395678 PROVISIONAL name, declared only
    void Unknown82396AD8(const Fun_Runtime::Mtx& mtx); // retail 82396AD8 PROVISIONAL name
    bool Unknown821E0510() const; // retail 821E0510 PROVISIONAL name: true when the full health (x multiplier) is 0 or the health is above 0
    void Unknown82396B20(const float* pPosition); // retail 82396B20 PROVISIONAL name
    bool IsInCone(const Fun_Runtime::Vec3& vPosition, float fRadians); // retail 82396BA8
    virtual Fun_Runtime::RetVal InitClump();                             // +0x104 retail 82395FD0
    virtual void TermClump();                                            // +0x108 retail 82396068
    // +0x10C..+0x1C4: slots of cGameBase's own vtable 8207F908, names unknown (placeholders keep later slots in place).
    virtual void Virtual_10C(char* pAttacker); // +0x10C retail 82396910
    virtual void Virtual_110(float fAmount, char* pAttacker, int nUnused, Fun_Runtime::Vec3 vPosition, Fun_Runtime::Vec3 vDirection, int nFlag); // +0x110 retail 823969E8 (applies damage: builds a damage record then Virtual_114)
    virtual float Virtual_114(char* pInfo);                        // +0x114 retail 82396468
    virtual void Virtual_118(char* pInfo);                // +0x118 retail 82396778
    const char* RetName() const; // retail 8239D7D8 (non-virtual here: base chain unmodelled)
    const Fun_Runtime::cClass& RetClass() const; // retail 8239D7C8 (non-virtual here: base chain unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8239D758 (non-virtual here)
    void Unknown823967C0(char* pInfo);                    // retail 823967C0 PROVISIONAL name (type switch over the +0x11C..+0x134 virtuals)
    virtual void Virtual_11C();                           // +0x11C retail 82299000
    virtual void Virtual_120();                           // +0x120 retail 82299000
    virtual void Virtual_124();                           // +0x124 retail 82299000
    virtual void Virtual_128();                           // +0x128 retail 82299000
    virtual void Virtual_12C();                           // +0x12C retail 82299000
    virtual void Virtual_130();                           // +0x130 retail 82299000
    virtual void Virtual_134();                           // +0x134 retail 82299000
    virtual sClumpPair Virtual_138();                        // +0x138 retail 823972C8
    virtual GameRenderer::cLODClump* RetPtrClump();        // +0x13C retail 821E04C8 PROVISIONAL name (returns m_pClump)
    virtual void Virtual_140();                           // +0x140 retail 827B76E8
    virtual void Virtual_144(unsigned char nEvent);        // +0x144 retail 82299000 (receives animation events)
    virtual void Virtual_148(Fun_Runtime::Mtx* pOut);                         // +0x148 retail 823972E0
    virtual void Virtual_14C(Fun_Runtime::Mtx* pOut);      // +0x14C retail 821E04D0 (copies m_Transform out)
    virtual const sBodyTransform* Virtual_150();          // +0x150 retail 821E04C0, PROVISIONAL type: the body's transform
    virtual void Virtual_154();                           // +0x154 retail 82299000
    virtual void Virtual_158();                           // +0x158 retail 82299000
    virtual void Virtual_15C();                           // +0x15C retail 82397B10
    virtual void Virtual_160();                           // +0x160 retail 82397B38
    virtual void Virtual_164();                           // +0x164 retail 82397B90
    virtual void Virtual_168();                           // +0x168 retail 82397BA0
    virtual float Virtual_16C();                          // +0x16C retail 821E04B0 (returns a float constant; also 198/19C slots)
    virtual void Virtual_170();                           // +0x170 retail 821E0488 (zeroes both velocities)
    virtual void Virtual_174(const Fun_Runtime::Vec3* pVel); // +0x174 retail 821E0478 (sets m_LinearVelocity)
    virtual void Virtual_178(Fun_Runtime::Vec3* pOut);    // +0x178 retail 821E0468 (gets m_LinearVelocity)
    virtual void Virtual_17C(const Fun_Runtime::Vec3* pVel); // +0x17C retail 821E0458 (sets m_AngularVelocity)
    virtual void Virtual_180(Fun_Runtime::Vec3* pOut);    // +0x180 retail 821E0448 (gets m_AngularVelocity)
    virtual Fun_Runtime::Vec3* Virtual_184();                         // +0x184 retail 82506608
    virtual void Virtual_188();                           // +0x188 retail 82299000
    virtual void Virtual_18C();                           // +0x18C retail 82299000
    virtual void Virtual_190();                           // +0x190 retail 82299000
    virtual void Virtual_194();                           // +0x194 retail 82299000
    virtual void Virtual_198();                           // +0x198 retail 821E04B0
    virtual void Virtual_19C();                           // +0x19C retail 821E04B0
    virtual void Virtual_1A0();                           // +0x1A0 retail 827B76E8
    virtual void Virtual_1A4();                           // +0x1A4 retail 827B76E8
    virtual cAttachPoint* Virtual_1A8(unsigned int nID);  // +0x1A8 retail 827B76E8; PROVISIONAL signature
    virtual void Virtual_1AC();                           // +0x1AC retail 827B76E8
    virtual void Virtual_1B0();                           // +0x1B0 retail 82A25DD0
    virtual void Virtual_1B4();                           // +0x1B4 retail 82A25DD0
    virtual void Virtual_1B8();                           // +0x1B8 retail 827B76E8
    virtual void Virtual_1BC();                           // +0x1BC retail 82299000
    virtual void Virtual_1C0(void* pUnknown);             // +0x1C0 retail 82397648
    // retail 823976C8 PROVISIONAL: takes the clump's bounds as two points with w = 1.
    void Unknown823976C8(const struct sClumpBounds& Bounds, void* pUnknown);
    virtual void Virtual_1C4();                           // +0x1C4 retail 82A25DD0
    virtual cTeam* RetTeam();                             // +0x1C8 retail 82299000 (default blr); script "RetTeam" (vcall thunk 821848D8, exposure 82151130)

    void InitFromPrototype(const cGameBasePrototype* pPrototype); // retail 823960F0 PROVISIONAL name
    bool RefreshClumpGraphics(const cGameBasePrototype* pPrototype); // retail 823962F0 PROVISIONAL name (calls cLODClump::RefreshGraphics)
    cNonGameBase* RetGameBaseOwner(); // retail 82396C90 PROVISIONAL name: the owner unless it is not a cGameBase
    cNonGameBase* RetCharacterOwner(); // retail 82396CF0 PROVISIONAL name: the owner when it is a cCharacter, else 0

    __declspec(noinline) void SetHealth(float fHealth); // retail 82396898 (no .pdata; Burn's name); retail never inlines it
    // Script-exposed accessors (ExposeMethods_82394C18).
    float RetHealth() const;                    // retail 82186DF0
    float RetFullHealth() const;                // retail 82186E90
    float RetFullHealthMultiplier() const;      // retail 82283550
    int RetAudioHandle() const;                 // retail 821865E8
    void SetFullHealth(float fFullHealth);      // retail 82317D30
    void Kill(char* pAttacker) const;           // retail 8239D708 (tail-calls slot +0x10C)
    void TakeDamage(float fAmount, char* pAttacker, int nUnused, Fun_Runtime::Vec3 vPosition, Fun_Runtime::Vec3 vDirection, int nFlag); // retail 8239D748 (tail-calls slot +0x110; the remaining arguments pass through)
    void Unknown8239D6F8(); // retail 8239D6F8 PROVISIONAL name: tail-calls slot +0x04
    void Unknown8239D728(); // retail 8239D728 PROVISIONAL name: tail-calls slot +0xC0
    void Unknown8239D738(); // retail 8239D738 PROVISIONAL name: tail-calls slot +0xD0
    void Unknown8239D6A0(); // retail 8239D6A0 PROVISIONAL name: tail-calls slot +0xC4
    const sBodyTransform* RetTransform() const; // retail 8239D6B0 (tail-calls slot +0x150)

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
public:
    bool EnterRenderableState(); // retail 82486AD8 PROVISIONAL owner: held by many cGameBase subclass vtables
};

// Script wrapper registered as "SetFullHealthMultiplier" (retail 8239DBF0).
void ScriptSetFullHealthMultiplier(cGameBase* pObject, unsigned int nMultiplier);

extern Fun_Runtime::cClass* g_pClass_cGameBase; // retail 830747B4 (cGameBase.cpp) PROVISIONAL name

#endif // CGAMEBASE_H
