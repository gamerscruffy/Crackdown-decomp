// z:\rtw\depts\prog\libraries\shared\gamerenderer\cClump.h (PARTIAL: only what cLODClump.cpp touches; cClump.cpp is a separate module, not written yet)
// Burn: GameRenderer::cClump is 0x9E0 there; CD1's is 0x340. Retail cClump functions (names from Burn by behaviour, PROVISIONAL):
//   8239F4E0 cClump(), 8239F6A8 Init, 8239F858 SetupGraphics, 8239FE60 ShutdownGraphics, 823A00A8 SetupAlphaFlags(?),
//   823A0218 Term, 823A0918 CopyGraphicsFrom, 823A0A48 operator=, 823A0DC0 SetAnimation(?)-style setter used by SetAnimTime.
// The destructor is inlined into retail's cLODClump dtor (and the base for other callers); here it is declared and defined with cClump.cpp.
#ifndef CCLUMP_H
#define CCLUMP_H

#include "fundamental/result.h"
#include "fundamental/Matrix.h"
#include "gamerenderer/cFrameData.h"
#include "damage/cDamageMorphManager.h"

class cGameBase;
namespace Renderer { class RuffianMesh; }

namespace GameRenderer
{
// Burn: GameRenderer::cNodeInfo, 0x70 bytes. Names from Burn; layout confirmed by retail's cLOD0Resource::Load.
// Burn's m_AABB is a Fun_Runtime::tAABB (two Vec3); kept as two vectors here like cClumpInfo's.
struct cNodeInfo
{
    // Inlined into the array new in retail cLOD0Resource::Load (823A2720): identity transform, the AABB's
    // x/y/z zeroed (w left alone), 0xFF for "no node", m_nFlags left alone.
    cNodeInfo()
        : name(0), nHashName(0), m_nNodeIndex(0), m_nParent(0xFF), m_nFirstChild(0xFF), m_nNextSibling(0xFF),
          m_nType(0), m_nHandleIndex(0xFF), m_nCollisionModelIndex(0xFF)
    {
        m_vBoundsMin.x = 0.0f; m_vBoundsMin.y = 0.0f; m_vBoundsMin.z = 0.0f;
        m_vBoundsMax.x = 0.0f; m_vBoundsMax.y = 0.0f; m_vBoundsMax.z = 0.0f;
    }

    Fun_Runtime::Mtx m_OrigTransform; // +0x00 Burn: m_OrigTransform
    __vector4 m_vBoundsMin;           // +0x40 Burn: m_AABB
    __vector4 m_vBoundsMax;           // +0x50
    char* name;                       // +0x60 Burn: name
    unsigned int nHashName;           // +0x64 Burn: nHashName
    unsigned char m_nNodeIndex;       // +0x68 Burn: m_nNodeIndex
    unsigned char m_nParent;          // +0x69 Burn: m_nParent (0xFF = none)
    unsigned char m_nFirstChild;      // +0x6A Burn: m_nFirstChild (0xFF = none)
    unsigned char m_nNextSibling;     // +0x6B Burn: m_nNextSibling (0xFF = none)
    unsigned char m_nType;            // +0x6C Burn: m_nType (cLOD0Resource.cpp's CalculateNodeType)
    unsigned char m_nFlags;           // +0x6D Burn: m_nFlags
    unsigned char m_nHandleIndex;     // +0x6E Burn: m_nHandleIndex
    unsigned char m_nCollisionModelIndex; // +0x6F Burn: m_nCollisionModelIndex
};

// Burn: GameRenderer::tMarkerSetup, 2 bytes.
struct tMarkerSetup
{
    unsigned char m_nNumberOfInstances; // +0x00 Burn
    unsigned char m_nDataOffset;        // +0x01 Burn
};

// Burn: cClumpInfo is 0x40 bytes. Names from Burn; layout confirmed by retail's cLOD0Resource::Load.
class cClumpInfo
{
public:
    // Inlined into retail cLOD0Resource::Load (823A2720): only the bounds' x/y/z are zeroed.
    cClumpInfo()
    {
        m_vBoundsMin.x = 0.0f; m_vBoundsMin.y = 0.0f; m_vBoundsMin.z = 0.0f;
        m_vBoundsMax.x = 0.0f; m_vBoundsMax.y = 0.0f; m_vBoundsMax.z = 0.0f;
    }

    __vector4 m_vBoundsMin; // +0x00 Burn: m_AABB (retail sums +0x00 and +0x10 and halves it: the AABB centre)
    __vector4 m_vBoundsMax; // +0x10
    unsigned int m_nNumNodes; // +0x20 Burn: m_nNumNodes
    cNodeInfo* m_pNodes;      // +0x24 Burn: m_pNodes
    unsigned int m_nType;     // +0x28 Burn: m_nType (the INFO chunk id the data was loaded from, 0x1FF01/0x1FF02)
    unsigned int m_nNumPartNames;   // +0x2C Burn: m_nNumPartNames
    unsigned int m_nNumMarkerNodes; // +0x30 Burn: m_nNumMarkerNodes
    unsigned char* m_aPartNameIndex;    // +0x34 Burn: m_aPartNameIndex
    tMarkerSetup* m_aMarkerNodeSetup;   // +0x38 Burn: m_aMarkerNodeSetup
    unsigned char* m_aMarkerNodeData;   // +0x3C Burn: m_aMarkerNodeData
};

// retail 82A01770 (HandSmall18.cpp; behaves as RtAnimInterpolatorSetCurrentTime, current time at +0x20).
int SignedDelta(char* p, float a);
void Unknown82A02150(void* p); // retail 82A02150, declared only

// PROVISIONAL names: the timed events SetAnimTime raises on its game object.
struct sAnimEvent
{
    float m_fTime;         // +0x00
    unsigned char m_nType; // +0x04
};
struct sAnimEventList
{
    sAnimEvent* m_aEvents; // +0x00
    unsigned char m_nCount; // +0x04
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
    void SetMorphAnimTime(float fTime);                                                             // PROVISIONAL name: stores the morph time, then Damage::cDamageMorphManager::UpdateMorphAnim (inlined into 823A3DC0)
    void SetAnimTime(float fTime, cGameBase* pGameBase);                                            // retail 823A0DC0 (PROVISIONAL name)
    void Unknown823A0E60(float fFrom, float fTo, cGameBase* pGameBase);                                 // retail 823A0E60, declared only

    cFrameData* RetPtrFrame(unsigned int nIndex) { return nIndex < m_nNumFrames ? m_Frames[nIndex] : 0; } // Burn inline
    bool IsInitialised() const { return m_nNumFrames > 0; } // Burn inline (retail tests it with the unsigned carry idiom)
    bool HasLOD(unsigned char nLOD) const { return nLOD < 4 && (m_nLODMask & (1 << nLOD)) != 0; } // Burn inline (retail 8299E0F8 there)

    Fun_Runtime::Mtx m_BaseMatrix;     // +0x00 (retail ctor writes the identity)
    Damage::cDamageMorphManager m_MorphManager; // +0x40..+0xD4 (its list sits at +0xB8, vtable 820A1900; +0xD0 is the float SetMorphAnimTime writes)
    unsigned int m_nUnknownD4;         // +0xD4 cleared by the constructor // TODO typed member
    void (*m_pfnUnknownD8)();          // +0xD8 set to retail 8224B600 by the constructor (PROVISIONAL name; a 1088-byte function not yet identified)
    unsigned int m_nUnknownDC;         // +0xDC cleared by the constructor
    cFrameData* m_Frames[130];         // +0xE0 Burn: m_Frames (130 = the clamp Init applies to the node count)
    unsigned int m_Unknown2E8[4];      // +0x2E8 cleared by the constructor
    unsigned int m_Unknown2F8[4];      // +0x2F8 cleared by the constructor and Init
    unsigned int m_Unknown308;         // +0x308 cleared by the constructor
    unsigned int m_Unknown30C;         // +0x30C cleared by the constructor
    cClumpInfo* m_pClumpInfo;          // +0x310 Burn: m_pClumpInfo
    int m_eFadeOverrideType;           // +0x314 Burn: eFadeOverrideType (cGameBase's fade code stores 3 = eFO_FadeIn)
    sAnimEventList* m_pAnimEvents;     // +0x318 PROVISIONAL name
    float m_fUnknown31C;               // +0x31C cleared by the constructor
    unsigned char m_nRootNode;         // +0x320 Burn: m_nRootNode
    unsigned char m_nNumFrames;        // +0x321 Burn: m_nNumFrames (IsInitialised() is this != 0)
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
