// z:\rtw\depts\prog\libraries\shared\damage\cDamageMorphManager.h (Burn: Damage::cDamageMorphManager; CD1's is a 0x94-byte object embedded at cClump+0x40, laid out differently from Burn's 0x8C)
// Retail 8224BA58 (CopyMorphDamageInfo), 8224BBB8 (ClearMorphSections). Not written yet: 8224BC18 (section set-up from DMG_ names, called by cClump::SetupGraphics),
// 8224B030..8224B600, 8224D398.
#ifndef CDAMAGEMORPHMANAGER_H
#define CDAMAGEMORPHMANAGER_H

#include "fundamental/cQList.h"

namespace GameRenderer
{
struct sMeshVertexBuffer;
class cClump;
}

namespace Damage
{
// Burn: Damage::cMorphSection (16 bytes, different members). CD1: a list node's payload, as read by the retail refresh code.
struct cMorphSection
{
    float m_fDamage;             // +0x00 damage fraction 0..1 (retail refresh scales it by 15 into a 4-bit field)
    char* m_sName;               // +0x04 Burn: m_sName
    unsigned int m_nHashName;    // +0x08 Burn: m_nHashName (FNV-1 offset basis 0x811C9DC5)
    unsigned char m_nFrameIndex; // +0x0C the clump frame (node index) the section morphs
    bool m_bDirty;               // +0x0D Burn: m_bDirty
    unsigned char m_Pad0E[2];
};

typedef Fun_Runtime::cQList<cMorphSection, 1, 0> cMorphSectionList;

// PROVISIONAL: per-slot morph animation data (one per DMG_ source slot). Layout from retail 8224C1F0.
struct sMorphAnimSource
{
    unsigned int m_nNumSections;   // +0x00 consecutive morph sections this slot drives
    unsigned char m_Unknown04[8];
    unsigned int m_nNumKeys;       // +0x0C
    float* m_pKeyTimes;            // +0x10 ascending key times
    float* m_pKeyValues;           // +0x14 [key][section] damage fractions
};

class cDamageMorphManager
{
public:
    cDamageMorphManager(); // inlined into retail 8239F4E0 (cClump::cClump)
    void ClearMorphSections(); // retail 8224BBB8 (PROVISIONAL name: Burn has ClearMorphSections/ClearDamage; this is the shared reset body)
    void CopyMorphDamageInfo(cDamageMorphManager& other); // retail 8224BA58
    // retail 8224BE78 PROVISIONAL name: morph vertex buffers for the frames of every damaged section (true if any was made).
    bool SetupMorphVertexBuffers(GameRenderer::cClump* pClump, GameRenderer::cClump* pOtherClump, float fPriority);
    // retail 8224BF70 PROVISIONAL name: re-morphs the frames whose sections changed, or carries the other block's copy over.
    void UpdateMorphVertexBuffers(GameRenderer::cClump* pClump);
    void UpdateMorphAnim(); // retail 8224C1F0 (PROVISIONAL name: samples every slot's keys at m_fMorphAnimTime)

    sMorphAnimSource* m_apSectionSource[30];                  // +0x00 PROVISIONAL name: per-slot source data from the DMG_ set-up (retail 8224BC18)
    cMorphSectionList m_MorphSections; // +0x78 (vtable 820A1900), list head at +0x80, count at +0x88
    static Fun_Runtime::cPoolBase<cMorphSectionList::QLNode>* ms_pMorphSectionPool; // retail 82DE23F8 (Burn: ms_MorphSectionPool, a cPool<cMorphSection,8000> there)

    bool m_bDirty;                                           // +0x8C set once the sections were built (8224BC18)
    void SetMorphAnimTime(float fTime) // PROVISIONAL name: inlined into retail 823A3DC0
    {
        m_fMorphAnimTime = fTime;
        UpdateMorphAnim();
    }

    float m_fMorphAnimTime;                                  // +0x90 PROVISIONAL name: reset from the global constant at 82BAE024
};

// retail 8224C390 PROVISIONAL name.
// Copies the vertex layout and m_nStride * m_nVertexCount bytes of vertices from pSrc to pDst.
void CopyMorphVertexBuffer(GameRenderer::sMeshVertexBuffer* pDst, GameRenderer::sMeshVertexBuffer* pSrc);
// retail 8224D398 PROVISIONAL name (not written yet): morphs pSrc's vertices into pDst by one slot's section damages.
void ApplyMorphSections(GameRenderer::sMeshVertexBuffer* pDst, GameRenderer::sMeshVertexBuffer* pSrc, sMorphAnimSource* pSource,
                        const float* afDamage, unsigned char nNumSections);
} // namespace Damage

#endif // CDAMAGEMORPHMANAGER_H
