// z:\rtw\depts\prog\libraries\shared\gamerenderer\cClump.cpp
// Retail 8239F4E0..823A0A48 (+ 823B7C88/823B7D08 further on). PARTIAL: only the functions written so far.
#include "gamerenderer/cClump.h"
#include "gamerenderer/cFrameManager.h"
#include "gameobjectmanager/cGameBase.h"
#include "gamerenderer/cMorphBufferManager.h"

namespace GameRenderer
{
// Burn declares these per translation unit (cClump.cpp has its own copies: retail 83076354 / 82C4309C).
static Fun_Runtime::RetVal Ret_OK;
static Fun_Runtime::RetVal Ret_FAIL(-1);

// retail 8239F630 (Burn 829889F0). Counts the node and everything below it (children and their siblings, recursively).
unsigned char CountNodesInHierarchy(cClumpInfo* pInfo, unsigned char nRootNode)
{
    unsigned char nCount = 1;
    for (unsigned char nChild = pInfo->m_pNodes[nRootNode].m_nFirstChild; nChild != 0xFF; nChild = pInfo->m_pNodes[nChild].m_nNextSibling)
    {
        nCount += CountNodesInHierarchy(pInfo, nChild);
    }
    return nCount;
}

// retail 8239F6A8
Fun_Runtime::RetVal cClump::Init(cClumpInfo* pInfo, unsigned char nRootNode)
{
    m_pClumpInfo = pInfo;
    m_Unknown2F8[0] = 0;
    m_Unknown2F8[1] = 0;
    m_Unknown2F8[2] = 0;
    m_Unknown2F8[3] = 0;
    m_nLODMask = 0;
    m_eFadeOverrideType = 0;
    m_nFadeAlpha = 0xFF;
    m_bVisible = true;
    if (pInfo->m_nNumNodes > 130)
    {
        pInfo->m_nNumNodes = 130; // ORIGINAL BUG (quirk): clamps the shared clump info itself, not just this clump's frame count
    }
    m_nRootNode = nRootNode;
    unsigned char nNumFrames = (unsigned char)m_pClumpInfo->m_nNumNodes;
    if (nRootNode != 0)
    {
        nNumFrames = CountNodesInHierarchy(m_pClumpInfo, nRootNode);
    }
    if (!g_pFrameManager->SetupClump(this, nNumFrames))
    {
        return Ret_FAIL;
    }
    unsigned char nNode = nRootNode;
    for (unsigned int i = 0; i < m_nNumFrames; ++i)
    {
        cFrameData* pFrame = m_Frames[i];
        pFrame->m_nNodeIndex = nNode;
        pFrame->m_pClump = this;
        pFrame->m_Transform = m_pClumpInfo->m_pNodes[nNode].m_OrigTransform;
        ++nNode;
        pFrame->m_nFlags = 0;
        pFrame->m_pUnknown58 = 0;
        pFrame->m_nFlags = (pFrame->m_nFlags & ~cFrameData::eFlag_Bit3) | ((m_pClumpInfo->m_pNodes[i + nRootNode].m_nType == 0) ? cFrameData::eFlag_Bit3 : 0);
    }
    m_byte324 = 0;
    m_byte325 = 0;
    m_byte326 = 0xFF;
    m_byte327 = 0;
    return Ret_OK;
}

// retail 8239FE60. LOD 0 also gives up the frames' morph vertex buffers.
void cClump::ShutdownGraphics(unsigned char nLOD)
{
    if (nLOD == 0)
    {
        for (unsigned int i = 0; i < m_nNumFrames; ++i)
        {
            m_Frames[i]->m_pMesh[0] = 0;
            if ((int)m_Frames[i]->m_pMorphVertexBuffer != 0)
            {
                m_Frames[i]->m_pMorphVertexBuffer->RemoveOwner(m_Frames[i]);
            }
        }
    }
    else
    {
        for (unsigned int i = 0; i < m_nNumFrames; ++i)
        {
            m_Frames[i]->m_pMesh[nLOD] = 0;
        }
    }
    m_Unknown2F8[nLOD] = 0;
    m_nLODMask &= ~(1 << nLOD);
    m_Unknown2E8[nLOD] = 0;
    m_MorphManager.ClearMorphSections();
}

// retail 8239FFB8, PROVISIONAL name, declared only: walks a mesh's command buffer, counting the draw
// packets that need alpha blending and those that do not.
extern int sub_82939BF0(unsigned int* pPacket);              // retail 82939BF0 (packet type query)
extern int sub_829399F0(unsigned int* pPacket, int nQuery);  // retail 829399F0 (packet value query)
void CountAlphaPackets(void* pMesh, int* pnAlpha, int* pnOpaque)
{
    unsigned int nCursor = (unsigned int)pMesh + 0x7F;
    unsigned short* pEnd = *(unsigned short**)((char*)pMesh + 8);
    for (;;)
    {
        unsigned int* pPacket = (unsigned int*)(nCursor & 0xFFFFFFF0);
        if (pPacket != 0)
        {
            bool bAlpha = false;
            if ((*pPacket & 0x400000) != 0)
            {
                int nType = sub_82939BF0(pPacket);
                int nValue = sub_829399F0(pPacket, 0x68);
                if (nType == 0x10001 || nType == 0x70006 || nValue > 0)
                    bAlpha = true;
            }
            if (bAlpha)
                *pnAlpha = *pnAlpha + 1;
            else
                *pnOpaque = *pnOpaque + 1;
        }
        unsigned short* pNext = (unsigned short*)(pPacket[7] + (unsigned int)pPacket);
        if ((*pPacket & 0x200000) != 0)
            pNext = (unsigned short*)((unsigned int)*pNext + (unsigned int)pNext);
        if (pEnd <= pNext)
            return;
        nCursor = (unsigned int)pNext + 0xF;
    }
}

// retail 823A00A8 (PROVISIONAL name): caches in each frame's flags which of its meshes have alpha or
// opaque packets (meshes 0, 2 and 3; mesh 1 is not looked at).
void cClump::SetupAlphaFlags()
{
    for (unsigned int i = 0; i < m_nNumFrames; i++)
    {
        cFrameData* pFrame = m_Frames[i];
        if (!pFrame)
            continue;

        int nAlpha = 0;
        int nOpaque = 0;
        if (pFrame->m_pMesh[0])
            CountAlphaPackets(pFrame->m_pMesh[0], &nAlpha, &nOpaque);
        pFrame->m_nFlags = (pFrame->m_nFlags & ~0x01) | (nAlpha > 0 ? 0x01 : 0);
        pFrame->m_nFlags = (pFrame->m_nFlags & ~0x02) | (nOpaque > 0 ? 0x02 : 0);

        nAlpha = 0;
        nOpaque = 0;
        if (pFrame->m_pMesh[2])
            CountAlphaPackets(pFrame->m_pMesh[2], &nAlpha, &nOpaque);
        pFrame->m_nFlags = (pFrame->m_nFlags & ~0x20) | (nOpaque > 0 ? 0x20 : 0);

        nAlpha = 0;
        nOpaque = 0;
        if (pFrame->m_pMesh[3])
            CountAlphaPackets(pFrame->m_pMesh[3], &nAlpha, &nOpaque);
        pFrame->m_nFlags = (pFrame->m_nFlags & ~0x40) | (nOpaque > 0 ? 0x40 : 0);
    }
}

// retail 823A0218
void cClump::Term()
{
    m_Unknown30C = 0;
    for (int i = 0; i < 4; ++i)
    {
        m_Unknown2E8[i] = 0;
    }
    m_pClumpInfo = 0;
    for (int i = 0; i < 4; ++i)
    {
        m_Unknown2F8[i] = 0;
    }
    for (unsigned int i = 0; i < m_nNumFrames; ++i)
    {
        m_Frames[i]->Term();
    }
    g_pFrameManager->ShutDownClump(this);
    m_pAnimEvents = 0;
    m_nUnknownD4 = 0;
    m_Unknown308 = 0;
    m_nNumFrames = 0;
    m_nLODMask = 0;
    m_eFadeOverrideType = 0;
    m_nFadeAlpha = 0xFF;
    m_bVisible = false;
    m_byte324 = 0;
    m_byte325 = 0;
    m_byte326 = 0xFF;
    m_byte327 = 0;
}

} // namespace GameRenderer

// retail 823A0338 - PROVISIONAL name: walks the 4 geometry-list slots at this+0x2E8 and, for every record of the
// matching atomic blob (variable-length records, 16-byte aligned, size from +0x1C and flag 0x200000), calls the
// 82939720 helper with kind 6 and copies the sub-object's field +0x10 from the block at this+0x30C.
extern int gap_82939720(unsigned int* pRec, int nKind);
void sub_823A0338(char* pThis)
{
    if (*(int*)(pThis + 0x30C) == 0)
        return;
    int* pSlot = (int*)(pThis + 0x2E8);
    for (int n = 4; n != 0; --n, ++pSlot)
    {
        if (*pSlot == 0 || *(char*)(pThis + 0x321) == 0)
            continue;
        int* pIdx = (int*)(pThis + 0xE0);
        for (unsigned int i = 0; i < *(unsigned char*)(pThis + 0x321); ++i, ++pIdx)
        {
            int nBlob = *(int*)((char*)pSlot + *pIdx - 0x2A8);
            if (*(int*)(*pSlot + 0x14) != nBlob)
                continue;
            int nSrc = *(int*)(pThis + 0x30C);
            unsigned short* pEnd = *(unsigned short**)(nBlob + 8);
            unsigned int nCur = nBlob + 0x7F;
            for (;;)
            {
                unsigned int* pRec = (unsigned int*)(nCur & 0xFFFFFFF0);
                int r = gap_82939720(pRec, 6);
                if (r != 0)
                    *(int*)(r + 0x10) = *(int*)(nSrc + 0x10);
                unsigned short* pNext = (unsigned short*)(pRec[7] + (int)pRec);
                if ((*pRec & 0x200000) != 0)
                    pNext = (unsigned short*)((unsigned int)*pNext + (int)pNext);
                if (pEnd <= pNext)
                    break;
                nCur = (int)pNext + 0xF;
            }
        }
    }
}

// retail 823A0430 - PROVISIONAL name: maps the FNV hash of a "DMG_BODY*" zone name to its zone index
// (F=5, FL=1, FR=2, BL=3, BR=4, B=6). The hash table is built on first use; returns 0 when the table is
// disabled (82BAA3C8 clear) or the hash is unknown. Global (not in GameRenderer): called from the damage manager.
extern unsigned int sub_8292D500(const char* pStr, unsigned int nSeed); // FNV-1 string hash
extern char g_bDamageZonesEnabled_82BAA3C8;
static unsigned int g_nZoneInit_835AC70C;
static int g_aZoneTable_835AA6CC[6][2];
int sub_823A0430(unsigned int nHash)
{
    if (g_bDamageZonesEnabled_82BAA3C8 != 0)
    {
        if ((g_nZoneInit_835AC70C & 1) == 0)
        {
            g_nZoneInit_835AC70C |= 1;
            g_aZoneTable_835AA6CC[0][0] = (int)sub_8292D500("DMG_BODYF", 0x811C9DC5);  g_aZoneTable_835AA6CC[0][1] = 5;
            g_aZoneTable_835AA6CC[1][0] = (int)sub_8292D500("DMG_BODYFL", 0x811C9DC5); g_aZoneTable_835AA6CC[1][1] = 1;
            g_aZoneTable_835AA6CC[2][0] = (int)sub_8292D500("DMG_BODYFR", 0x811C9DC5); g_aZoneTable_835AA6CC[2][1] = 2;
            g_aZoneTable_835AA6CC[3][0] = (int)sub_8292D500("DMG_BODYBL", 0x811C9DC5); g_aZoneTable_835AA6CC[3][1] = 3;
            g_aZoneTable_835AA6CC[4][0] = (int)sub_8292D500("DMG_BODYBR", 0x811C9DC5); g_aZoneTable_835AA6CC[4][1] = 4;
            g_aZoneTable_835AA6CC[5][0] = (int)sub_8292D500("DMG_BODYB", 0x811C9DC5);  g_aZoneTable_835AA6CC[5][1] = 6;
        }
        for (int i = 0; i < 6; ++i)
        {
            if ((int)nHash == g_aZoneTable_835AA6CC[i][0])
                return g_aZoneTable_835AA6CC[i][1];
        }
    }
    return 0;
}

// retail 823A0580 - PROVISIONAL name: sets the damage-morph weight for the zone with the given hash in the
// block's morph-entry list (+0xC0, next at +4, hash +0x10, weight +8, group byte +0x14, dirty +0x15), then
// repacks the group's max weight as a 4-bit nibble (indexed by the zone from 823A0430) into the slot word +0x58.
extern float g_f82BAE024;
static char* ClumpMorph_NodeAt(char* pBlock, unsigned int nIdx)
{
    char* n = *(char**)(pBlock + 0xC0);
    for (; nIdx != 0; --nIdx)
        n = *(char**)(n + 4);
    return n;
}
void sub_823A0580(float fWeight, char* pBlock, unsigned int nHash)
{
    unsigned int nIdx = 0;
    char* n;
    for (n = *(char**)(pBlock + 0xC0); n != 0; n = *(char**)(n + 4))
    {
        if (*(int*)(n + 0x10) == (int)nHash)
            goto found;
        nIdx = (nIdx + 1) & 0xFFFF;
    }
    nIdx = 0xFFFFFFFF;
found:
    int nZone = sub_823A0430(nHash);
    nIdx &= 0xFFFF;
    if (nIdx == 0xFFFF)
        return;
    {
        float fCur = *(float*)(ClumpMorph_NodeAt(pBlock, nIdx) + 8);
        bool bSame = !(fCur < fWeight - 0.0001f || fWeight + 0.0001f < fCur);
        if (!bSame)
        {
            char* e = ClumpMorph_NodeAt(pBlock, nIdx);
            *(float*)(e + 8) = fWeight;
            *(char*)(e + 0x15) = 1;
            *(char*)(pBlock + 0xCC) = 1;
        }
    }
    unsigned int nGroup;
    if (nIdx < *(unsigned int*)(pBlock + 200))
        nGroup = *(unsigned char*)(ClumpMorph_NodeAt(pBlock, nIdx) + 0x14);
    else
        nGroup = 0xFF;
    if (nGroup != 0xFF)
    {
        float fMax = g_f82BAE024;
        for (char* e = *(char**)(pBlock + 0xC0); e != 0; e = *(char**)(e + 4))
        {
            if (*(unsigned char*)(e + 0x14) == nGroup && fMax < *(float*)(e + 8))
                fMax = *(float*)(e + 8);
        }
        char* pSlot = *(char**)(pBlock + (((int)nGroup - *(unsigned char*)(pBlock + 0x320)) + 0x38) * 4);
        unsigned int sh = (nZone << 2) & 0x3C;
        *(unsigned int*)(pSlot + 0x58) = ((unsigned int)(int)(fMax * 15.0f) << sh) | (*(unsigned int*)(pSlot + 0x58) & ~(0xFu << sh));
    }
}

// retail 823A0778 - PROVISIONAL name: submits this clump's block (this+0x30C) for rendering. With an active
// material set on the context (ctx+0x694) it temporarily patches the block's +0x18/+0x20 and calls 8233BE28;
// otherwise it swaps the +4 word of the current object with that of the +0x2E8 entry's +0x10 object around 8233C020.
extern void sub_8233BE28(int pBlock);
extern void sub_8233C020(int pBlock);
extern unsigned int g_aTable_83057BA0[];
void sub_823A0778(char* pThis, char* pCtx)
{
    char* pSet = *(char**)(pCtx + 0x694);
    bool bActive = true;
    if (pSet == 0 || *pSet == '\0')
        bActive = false;
    if (*(int*)(pThis + 0x30C) == 0)
        return;
    if (bActive)
    {
        int nObj;
        if (pSet[2] == '\0')
            nObj = *(int*)(pSet + 0x13C);
        else
        {
            int nIdx = *(int*)(pThis + 0x328);
            if (nIdx < 0)
                nIdx = 0;
            nObj = *(int*)(pSet + (nIdx + 0x2E) * 4);
        }
        unsigned int nVal = g_aTable_83057BA0[*(int*)(nObj + 0x10)];
        *(int*)(*(int*)(pThis + 0x30C) + 0x18) = nObj;
        *(unsigned int*)(*(int*)(pThis + 0x30C) + 0x20) = nVal;
        sub_8233BE28(*(int*)(pThis + 0x30C));
        *(int*)(*(int*)(pThis + 0x30C) + 0x18) = 0;
        *(int*)(*(int*)(pThis + 0x30C) + 0x20) = 0;
    }
    else if (*(int*)(pThis + 0x2E8) != 0)
    {
        int nCur = *(int*)(*(int*)(pThis + 0x30C) + 0x18);
        unsigned int nSaved = *(unsigned int*)(nCur + 4);
        *(unsigned int*)(nCur + 4) = *(unsigned int*)(*(int*)(*(int*)(pThis + 0x2E8) + 0x10) + 4);
        sub_8233C020(*(int*)(pThis + 0x30C));
        *(unsigned int*)(*(int*)(*(int*)(pThis + 0x30C) + 0x18) + 4) = nSaved;
    }
}

namespace GameRenderer {

// retail 823A0918
void cClump::CopyGraphicsFrom(cClump& other)
{
    for (int i = 0; i < 4; ++i)
    {
        m_Unknown2F8[i] = other.m_Unknown2F8[i];
        m_Unknown2E8[i] = other.m_Unknown2E8[i];
    }
    for (unsigned int i = 0; i < m_nNumFrames; ++i)
    {
        cFrameData* pDst = m_Frames[i];
        cFrameData* pSrc = other.m_Frames[i];
        for (int j = 0; j < 4; ++j)
        {
            pDst->m_pMesh[j] = pSrc->m_pMesh[j];
        }
        pDst->m_nFlags = pSrc->m_nFlags;
        pDst->m_pUnknown58 = pSrc->m_pUnknown58;
    }
    m_bVisible = other.m_bVisible;
    m_eFadeOverrideType = other.m_eFadeOverrideType;
    m_nFadeAlpha = other.m_nFadeAlpha;
    m_MorphManager.CopyMorphDamageInfo(other.m_MorphManager);
    m_nLODMask = other.m_nLODMask;
}

// retail 823A0A48 (operator=): makes this clump a copy of other, frame by frame. Frame and clump-info internals
// are unmodelled here, so they are reached by raw offset.
extern void sub_82A01228(); // retail 82A01228 (called without arguments in the decompile)
static inline void CopyQuad(char* pDst, const char* pSrc)
{
    unsigned int* d = (unsigned int*)((unsigned int)pDst & 0xFFFFFFF0);
    const unsigned int* s = (const unsigned int*)((unsigned int)pSrc & 0xFFFFFFF0);
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
static inline void CopyMatrix(char* pDst, const char* pSrc)
{
    CopyQuad(pDst, pSrc);
    CopyQuad(pDst + 0x10, pSrc + 0x10);
    CopyQuad(pDst + 0x20, pSrc + 0x20);
    CopyQuad(pDst + 0x30, pSrc + 0x30);
}

cClump& cClump::operator=(cClump& other)
{
    char* pThis = reinterpret_cast<char*>(this);
    char* pOther = reinterpret_cast<char*>(&other);
    if (m_nNumFrames != 0 && other.m_pClumpInfo != m_pClumpInfo)
    {
        Term();
    }
    cFrameManager* pManager = g_pFrameManager;
    if (other.m_pClumpInfo != m_pClumpInfo)
    {
        pManager->SetupClump(this, other.m_nNumFrames);
    }
    if (m_nNumFrames < other.m_nNumFrames)
    {
        do
        {
            if (!pManager->AddExtraFrame(this))
            {
                break;
            }
            unsigned char nIndex = (unsigned char)(m_nNumFrames - 1);
            char* pFrame = reinterpret_cast<char*>(m_Frames[m_nNumFrames - 1]);
            *(unsigned char*)(pFrame + 0x5C) = nIndex;
            *(cClump**)(pFrame + 0x54) = this;
            char* pSrcMtx = *(char**)((char*)m_pClumpInfo + 0x24) + nIndex * 0x70;
            CopyMatrix(pFrame, pSrcMtx);
            *(unsigned char*)(pFrame + 0x5D) = 0;
            *(unsigned int*)(pFrame + 0x58) = 0;
        } while (m_nNumFrames < other.m_nNumFrames);
    }
    m_pClumpInfo = other.m_pClumpInfo;
    for (unsigned int i = 0; i < m_nNumFrames; ++i)
    {
        char* pDst = reinterpret_cast<char*>(m_Frames[i]);
        char* pSrc = reinterpret_cast<char*>(other.m_Frames[i]);
        *(cClump**)(pDst + 0x54) = this;
        CopyMatrix(pDst, pSrc);
        char* pMorph = *(char**)(pDst + 0x50);
        *(unsigned int*)(pDst + 0x40) = *(unsigned int*)(pSrc + 0x40);
        *(unsigned int*)(pDst + 0x44) = *(unsigned int*)(pSrc + 0x44);
        *(unsigned int*)(pDst + 0x48) = *(unsigned int*)(pSrc + 0x48);
        *(unsigned int*)(pDst + 0x4C) = *(unsigned int*)(pSrc + 0x4C);
        *(unsigned char*)(pDst + 0x5C) = *(unsigned char*)(pSrc + 0x5C);
        *(unsigned char*)(pDst + 0x5D) = *(unsigned char*)(pSrc + 0x5D);
        *(unsigned int*)(pDst + 0x58) = *(unsigned int*)(pSrc + 0x58);
        if (pMorph != 0 && *(char**)(pSrc + 0x50) == 0)
        {
            // Give the frame's morph buffer slot back.
            bool bReleased = false;
            if (*(char**)(pMorph + 0x70) == pDst)
            {
                *(unsigned int*)(pMorph + 0x70) = 0;
                bReleased = true;
            }
            else if (*(char**)(pMorph + 0x74) == pDst)
            {
                *(unsigned int*)(pMorph + 0x74) = 0;
                bReleased = true;
            }
            if (bReleased)
            {
                *(char*)(pMorph + 0x78) = (char)(*(char*)(pMorph + 0x78) - 1);
                *(unsigned int*)(pDst + 0x50) = 0;
            }
            if (*(char*)(pMorph + 0x78) == 0)
            {
                g_pMorphBufferManager->ReturnBuffer((cMorphVertexBuffer*)pMorph);
            }
        }
    }
    m_Unknown2E8[0] = other.m_Unknown2E8[0];
    m_Unknown2F8[0] = other.m_Unknown2F8[0];
    m_Unknown2E8[1] = other.m_Unknown2E8[1];
    m_Unknown2F8[1] = other.m_Unknown2F8[1];
    m_Unknown2E8[2] = other.m_Unknown2E8[2];
    m_Unknown2F8[2] = other.m_Unknown2F8[2];
    m_Unknown2E8[3] = other.m_Unknown2E8[3];
    m_Unknown2F8[3] = other.m_Unknown2F8[3];
    m_Unknown30C = other.m_Unknown30C;
    if (other.m_Unknown308 != 0)
    {
        if (*(int*)(*(char**)&other.m_Unknown308 + 0x1C) != *(int*)(*(char**)&m_Unknown308 + 0x1C))
        {
            sub_82A01228();
        }
        if (*(float*)(*(char**)&other.m_Unknown308 + 0x20) != *(float*)(*(char**)&m_Unknown308 + 0x20))
        {
            SetAnimTime(*(float*)(*(char**)&other.m_Unknown308 + 0x20), 0);
        }
    }
    CopyMatrix(pThis, pOther);
    m_MorphManager.CopyMorphDamageInfo(other.m_MorphManager);
    m_eFadeOverrideType = other.m_eFadeOverrideType;
    m_nLODMask = other.m_nLODMask;
    m_pAnimEvents = other.m_pAnimEvents;
    m_nFadeAlpha = other.m_nFadeAlpha;
    m_bVisible = other.m_bVisible;
    return *this;
}

// No retail copy: inlined into cLODClump::SetMorphAnimTime (823A3DC0).
void cClump::SetMorphAnimTime(float fTime)
{
    m_MorphManager.SetMorphAnimTime(fTime);
}

// retail 823A0DC0: advances the animation and reports the span of time passed, lowest first.
void cClump::SetAnimTime(float fTime, cGameBase* pGameBase)
{
    char* pAnim = reinterpret_cast<char*>(m_Unknown308);
    if (pAnim)
    {
        float fFrom = *reinterpret_cast<float*>(pAnim + 0x20);
        SignedDelta(pAnim, fTime);
        typedef void (*tApply)(void*);
        (*reinterpret_cast<tApply*>(*reinterpret_cast<char**>(pAnim + 8) + 4))(pAnim);
        Unknown82A02150(&m_nUnknownD4);
        float fTo = *reinterpret_cast<float*>(pAnim + 0x20);
        if (fFrom > fTo)
        {
            float fSwap = fFrom;
            fFrom = fTo;
            fTo = fSwap;
        }
        Unknown823A0E60(fFrom, fTo, pGameBase);
    }
}

// retail 823A0E60: raises every event the span (fFrom, fTo] passes over.
void cClump::Unknown823A0E60(float fFrom, float fTo, cGameBase* pGameBase)
{
    sAnimEventList* pList = m_pAnimEvents;
    if (!pList || !pGameBase || !pList->m_nCount)
    {
        return;
    }
    unsigned char i = 0;
    do
    {
        const sAnimEvent& event = pList->m_aEvents[i];
        float fTime = event.m_fTime;
        bool bFire = fTime > fFrom && fTime <= fTo;
        if (!bFire && fTo < fFrom && fTime < fFrom)
        {
            // The playing time wrapped round: the anim's duration hangs off +0x1C of the interpolator.
            char* pAnim = reinterpret_cast<char*>(m_Unknown308);
            float fDuration = *reinterpret_cast<float*>(*reinterpret_cast<char**>(pAnim + 0x1C) + 0x20);
            bFire = fTime <= fTo - fDuration;
        }
        if (!bFire)
        {
            bFire = fTime < 0.0001f && fFrom < 0.0001f && fTo - fFrom > 0.0f;
        }
        if (bFire)
        {
            pGameBase->Virtual_144(event.m_nType);
        }
    } while (++i < pList->m_nCount);
}
} // namespace GameRenderer
