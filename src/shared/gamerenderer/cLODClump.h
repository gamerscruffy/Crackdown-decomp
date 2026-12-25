// z:\rtw\depts\prog\libraries\shared\gamerenderer\cLODClump.h (Burn: GameRenderer::cLODClump, 0x1420 there; CD1's is 0x710).
// Layout from retail: two cClumps (game / render copy, g_nGameIndex / g_nRenderIndex pick one) at +0x10, then the state below.
// Member names are Burn's where the offsets line up, otherwise PROVISIONAL. Only the functions that exist in retail are declared.
#ifndef CLODCLUMP_H
#define CLODCLUMP_H

#include "gamerenderer/cClump.h"
#include <xtl.h>

class cGameBase;

namespace GameRenderer
{

void StopRenderThread();   // retail 826A6918 PROVISIONAL name: takes the render-thread lock and parks it (shared with cOutlines/cGlobalLightManager)
void StartRenderThread();  // retail 826A69D0 PROVISIONAL name: releases it again
extern unsigned int g_nGameIndex;   // retail 82DE2708 (name from the "m_LODClumps[(GameRenderer::g_nGameIndex)]" assert string)
extern unsigned int g_nRenderIndex; // retail 82BA9060 (PROVISIONAL name: the other index)
// PROVISIONAL name: retail reads it as the member at +4 of an unnamed RW4 graphics object at 82D07F98.
extern D3DDevice* g_pD3DDevice; // retail 82D07F9C
// render thread handshake (PROVISIONAL names)
extern unsigned char g_b_82DE450A; // retail 82DE450A the render thread is running
extern unsigned char g_b_82D7AFE3; // retail 82D7AFE3 it has been asked to park
extern char g_Data_82CFE508[];     // retail 82CFE508 critical section
extern void* g_h_82CFE528;         // retail 82CFE528
extern void* g_h_82CFE530;         // retail 82CFE530 wake event
extern void* g_h_82CFE5BC;         // retail 82CFE5BC

class cLODClump
{
public:
    // Burn: cLODClump::eDirtyFlags (only the ones retail's functions set).
    enum eDirtyFlags
    {
        eDF_cLODClump_TermLOD = (1 << 0),
        eDF_cLODClump_InitLOD = (1 << 5),
        eDF_cLODClump_RefreshGraphics = (1 << 6),
        eDF_cLODClump_RemoveGraphics = (1 << 7),
        eDF_cLODClump_SetMorphAnimTime = (1 << 9),
        eDF_cLODClump_SetAnimTime = (1 << 13),
    };

    enum LODType
    {
        LODTYPE_DEFAULT = 0,
        LODTYPE_ENVIRONMENT,
        LODTYPE_VEHICLE,
        LODTYPE_CHARACTER,
        LODTYPE_PROP,
        LODTYPE_MAX,
    };

    cLODClump();  // retail 823A2EB0
    ~cLODClump(); // retail 823A30A0

    void StopUsing();                                                      // retail 823A3188 (PROVISIONAL which Burn function: it detaches both clumps from the renderer)
    void Reset();                                                          // retail 823A32D8
    void TermLOD();                                                        // retail 823A33A8
    void calcPerFrameInfo(const Fun_Runtime::Vec3& camPos, const Fun_Runtime::Vec3& camLook); // retail 823A3458
    float Unknown823A3620(unsigned int nHash);                             // retail 823A3620 (PROVISIONAL name): damage fraction of a morph section by name hash
    // retail 823A36F8. bAddToWorld is Burn's name; cGameBase::InitClump passes true, retail's body never reads it.
    Fun_Runtime::RetVal InitLOD(cGameBase* pGameBase, cClumpInfo* pClumpInfo, unsigned char nRootNode, bool bAddToWorld);
    void RefreshGraphics(Renderer::RuffianMesh** apMeshes);               // retail 823A3828
    void RemoveGraphics();                                                 // retail 823A3B90
    void Synchronise(unsigned int IdxFrom, unsigned int IdxTo);           // retail 823A3CB8
    void SetMorphAnimTime(float fTime);                                    // retail 823A3DC0
    void SetAnimTime(float fTime);                                         // retail 823A3E10 (PROVISIONAL: the float parameter's meaning)
    static void ProcessQueries();                                          // retail 823A3E60
    D3DQuery* IssueQueryStart();                                           // retail 823A3F38 (GetQuery inlined)

    unsigned int m_nID;                                 // +0x000
    unsigned char m_Unknown04[0x10 - 0x04];             // +0x004 (never written; keeps the clumps 16-byte aligned)
    cClump m_LODClumps[2];                              // +0x010
    LODType m_LODType;                                  // +0x690
    unsigned int m_pCrowdSkinResource;                  // +0x694 Burn: cSkinCharacterResources*; only tested against 0
    Renderer::RuffianMesh* m_pMeshes[2][4];             // +0x698 per clump index and LOD; tagged pointer (bit 0 = not owned, malloc'd mesh data otherwise)
    unsigned int m_nDirtyFlags;                         // +0x6B8
    unsigned int m_nLastDirtyFlags;                     // +0x6BC
    bool m_bSynchroniseCopyAll;                         // +0x6C0 PROVISIONAL: set by Synchronise when it had to copy the whole clump
    unsigned char m_Unknown6C1[3];
    unsigned int m_nUnknown6C4;                         // +0x6C4 cleared by the constructor and Reset
    bool m_bIsAddedToRenderer;                          // +0x6C8 Burn: m_bIsAddedToRenderer
    bool m_bToBeDeleted;                                // +0x6C9 PROVISIONAL (Burn: m_bToBeDeleted)
    bool m_bClipped;                                    // +0x6CA PROVISIONAL (Burn: m_bClipped); ORIGINAL BUG: the constructor never initialises it
    bool m_bFlag6CB;                                    // +0x6CB
    bool m_bFlag6CC;                                    // +0x6CC (constructor only)
    bool m_bFlag6CD;                                    // +0x6CD
    bool m_bFlag6CE;                                    // +0x6CE
    bool m_bFlag6CF;                                    // +0x6CF
    int m_nUnknown6D0;                                  // +0x6D0 starts as -1
    float m_LODOffsets[4];                              // +0x6D4 Burn: m_LODOffsets (cGameBase::InitFromPrototype fills them)
    float m_camDistanceSq;                              // +0x6E4 Burn: m_camDistanceSq
    float m_zCamDistance;                               // +0x6E8 Burn: m_zCamDistance, starts as 1000000.0
    bool m_bFlag6EC;                                    // +0x6EC
    unsigned char m_Unknown6ED[3];
    unsigned int m_nUnknown6F0;                         // +0x6F0 cleared by the constructor and Reset
    unsigned int m_Unknown6F4[4];                       // +0x6F4 (constructor only)
    unsigned int m_numVisiblePixels;                    // +0x704 Burn: m_numVisiblePixels (the occlusion query result lands here)
    unsigned int m_LastQueryEpoch;                      // +0x708 Burn: m_LastQueryEpoch, starts as -1
    cGameBase* m_pGameBase;                             // +0x70C Burn: m_pGameBase

    static unsigned int nID;                            // retail 82DE26CC (Burn: cLODClump::nID)

private:
    struct Query
    {
        cLODClump* pLODClump; // +0
        D3DQuery* pD3DQuery;  // +4
    };

    static void InitQueries();                          // inlined into the constructor in retail

    static Query* ms_QueryList;                         // retail 82D8527C
    static bool ms_bQueriesInitialised;                 // retail 82DE26C3
    static unsigned int ms_QueryHead;                   // retail 82DE26D0 (oldest outstanding query)
    static unsigned int ms_QueryTail;                   // retail 82DE26D4 (next free slot)
    static unsigned int ms_NumFreeQueries;              // retail 82DE26D8
    static unsigned int ms_QueryEpoch;                  // retail 82DE26DC
    static bool ms_bQueryAllocFailed;                   // retail 82DE26E0 (set when no query was free; the epoch then does not advance)

    static void FreeMeshData(Renderer::RuffianMesh* pMesh); // frees the malloc'd data of an owned (bit 0 clear) tagged pointer
};
} // namespace GameRenderer

#endif // CLODCLUMP_H
