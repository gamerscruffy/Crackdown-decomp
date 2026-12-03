// z:\rtw\depts\prog\libraries\shared\gamerenderer\cClump.h (PARTIAL: only what cLODClump.cpp touches; cClump.cpp is a separate module, not written yet)
// Burn: GameRenderer::cClump is 0x9E0 there; CD1's is 0x340. Retail cClump functions (names from Burn by behaviour, PROVISIONAL):
//   8239F4E0 cClump(), 8239F6A8 Init, 8239F858 SetupGraphics, 8239FE60 ShutdownGraphics, 823A00A8 SetupAlphaFlags(?),
//   823A0218 Term, 823A0918 CopyGraphicsFrom, 823A0A48 operator=, 823A0DC0 SetAnimation(?)-style setter used by SetAnimTime.
// The destructor is inlined into retail's cLODClump dtor (and the base for other callers); here it is declared and defined with cClump.cpp.
#ifndef CCLUMP_H
#define CCLUMP_H

#include "fundamental/result.h"
#include "fundamental/Matrix.h"

class cGameBase;
namespace Renderer { class RuffianMesh; }

namespace GameRenderer
{
// Only the bounds cLODClump::calcPerFrameInfo reads (Burn: cClumpInfo has far more).
class cClumpInfo
{
public:
    __vector4 m_vBoundsMin; // +0x00 PROVISIONAL name: retail sums +0x00 and +0x10 and halves it (the AABB centre)
    __vector4 m_vBoundsMax; // +0x10
};

class cClump
{
public:
    cClump();  // retail 8239F4E0
    ~cClump(); // inlined into retail 823A30A0 (sets the +0xB8 sub-object vtable 820A1900, unlinks +0xBC)

    Fun_Runtime::RetVal Init(cClumpInfo* pInfo, unsigned char nRootNode);                          // retail 8239F6A8
    void SetupGraphics(Renderer::RuffianMesh* pMesh, unsigned char nLOD, Renderer::RuffianMesh** ppSlot); // retail 8239F858 (PROVISIONAL 3rd param: the cLODClump mesh slot)
    void ShutdownGraphics(unsigned char nLOD);                                                      // retail 8239FE60
    void SetupAlphaFlags();                                                                         // retail 823A00A8 (PROVISIONAL name)
    void Term();                                                                                    // retail 823A0218
    void CopyGraphicsFrom(cClump& other);                                                           // retail 823A0918
    cClump& operator=(cClump& other);                                                               // retail 823A0A48
    void SetMorphAnimTime(float fTime);                                                             // PROVISIONAL: stores +0xD0 then runs retail 8224C1F0 on the morph sub-object (inlined into 823A3DC0)
    void SetAnimTime(float fTime, cGameBase* pGameBase);                                            // retail 823A0DC0 (PROVISIONAL name)

    bool IsInitialised() const { return m_bInitialised; } // Burn inline
    bool HasLOD(unsigned char nLOD) const { return nLOD < 4 && (m_nLODMask & (1 << nLOD)) != 0; } // Burn inline (retail 8299E0F8 there)

    Fun_Runtime::Mtx m_BaseMatrix;     // +0x00 (retail ctor writes the identity)
    unsigned char m_Unknown40[0xB8 - 0x40];
    unsigned char m_SubObject[0x10];   // +0xB8 vtable 820A1900, +0xBC target (its +0x1C points back here)
    unsigned char m_Unknown_C8[0xD0 - 0xC8];
    float m_fMorphAnimTime;            // +0xD0 PROVISIONAL name: written by cLODClump::SetMorphAnimTime
    unsigned char m_Unknown_D4[0x310 - 0xD4];
    cClumpInfo* m_pClumpInfo;          // +0x310 Burn: m_pClumpInfo
    int m_eFadeOverrideType;           // +0x314 Burn: eFadeOverrideType (cGameBase's fade code stores 3 = eFO_FadeIn)
    unsigned int m_Unknown318[2];      // +0x318
    unsigned char m_byte320;           // +0x320
    bool m_bInitialised;               // +0x321 Burn: IsInitialised()
    unsigned char m_nLODMask;          // +0x322 bit n set = LOD n has graphics (Burn: m_nLODFlags)
    unsigned char m_nFadeAlpha;        // +0x323 starts 0xFF (cGameBase's fade code writes the alpha here)
    unsigned char m_byte324;           // +0x324
    unsigned char m_byte325;           // +0x325
    unsigned char m_byte326;           // +0x326 starts 0xFF
    unsigned char m_byte327;           // +0x327
    unsigned int m_Unknown328[2];      // +0x328
    bool m_bVisible;                   // +0x330 starts true (Burn: m_bVisible)
    unsigned char m_Unknown331[0x340 - 0x331];
};
} // namespace GameRenderer

#endif // CCLUMP_H
