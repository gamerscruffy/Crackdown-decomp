// z:\rtw\depts\prog\libraries\shared\gamerenderer\cLODClump.cpp
// Retail 823A2EB0..823A3F38 (all of the file's functions that survive in retail; the rest of Burn's class is inlined or absent in this build).
#include "gamerenderer/cLODClump.h"
#include "gamerenderer/cTestRenderer.h"
#include "gameobjectmanager/cGameBase.h"
#include "fundamental/Memory.h"
#include <stdlib.h>

namespace GameRenderer
{
unsigned int g_nGameIndex;   // retail 82DE2708
unsigned int g_nRenderIndex; // retail 82BA9060
cTestRenderer* g_pTestRenderer; // retail 82DE2704


// retail 826A6918: parks the render thread and takes over the device
void StopRenderThread()
{
    if (!g_b_82DE450A)
        return;
    CRITICAL_SECTION* pLock = (CRITICAL_SECTION*)g_Data_82CFE508;
    EnterCriticalSection(pLock);
    g_b_82D7AFE3 = 1;
    LeaveCriticalSection(pLock);
    if (g_h_82CFE528 != INVALID_HANDLE_VALUE)
        WaitForSingleObject(g_h_82CFE528, INFINITE);
    if (g_h_82CFE5BC != INVALID_HANDLE_VALUE)
        WaitForSingleObject(g_h_82CFE5BC, INFINITE);
    // the device's owning thread id
    DWORD* pOwner = (DWORD*)((char*)g_pD3DDevice + 0x2A08);
    if (*pOwner)
        GetCurrentThreadId();
    *pOwner = GetCurrentThreadId();
}

// retail 826A69D0: wakes the render thread and gives up the device
void StartRenderThread()
{
    if (!g_b_82DE450A)
        return;
    CRITICAL_SECTION* pLock = (CRITICAL_SECTION*)g_Data_82CFE508;
    EnterCriticalSection(pLock);
    SetEvent(g_h_82CFE530);
    g_b_82D7AFE3 = 0;
    LeaveCriticalSection(pLock);
    __eieio();
    *(DWORD*)((char*)g_pD3DDevice + 0x2A08) = 0;
}

unsigned int cLODClump::nID;                    // retail 82DE26CC
cLODClump::Query* cLODClump::ms_QueryList;      // retail 82D8527C
bool cLODClump::ms_bQueriesInitialised;         // retail 82DE26C3
unsigned int cLODClump::ms_QueryHead;           // retail 82DE26D0
unsigned int cLODClump::ms_QueryTail;           // retail 82DE26D4
unsigned int cLODClump::ms_NumFreeQueries;      // retail 82DE26D8
unsigned int cLODClump::ms_QueryEpoch;          // retail 82DE26DC
bool cLODClump::ms_bQueryAllocFailed;           // retail 82DE26E0

static const unsigned int NUM_QUERIES = 256;
static const int NUM_LODS = 4;

void cLODClump::FreeMeshData(Renderer::RuffianMesh* pMesh)
{
    if (((unsigned int)pMesh & 1) == 0)
    {
        free((void*)((unsigned int)pMesh & ~3u));
    }
}

// retail 823A2EB0 (InitQueries is inlined at the end).
cLODClump::cLODClump()
{
    m_pCrowdSkinResource = 0;
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < NUM_LODS; ++j)
        {
            m_pMeshes[i][j] = 0;
        }
    }
    m_nID = nID++;
    m_nDirtyFlags = 0;
    m_nLastDirtyFlags = 0;
    m_bSynchroniseCopyAll = false;
    m_nUnknown6C4 = 0;
    m_bIsAddedToRenderer = false;
    m_bToBeDeleted = false;
    m_bFlag6CB = false;
    m_bFlag6CC = false;
    m_bFlag6CD = false;
    m_bFlag6CE = false;
    m_bFlag6CF = false;
    m_nUnknown6D0 = -1;
    for (int i = 0; i < 4; ++i)
    {
        m_LODOffsets[i] = 0.0f;
    }
    m_camDistanceSq = 0.0f;
    m_zCamDistance = 1000000.0f;
    m_bFlag6EC = false;
    m_nUnknown6F0 = 0;
    m_Unknown6F4[0] = 0;
    m_Unknown6F4[1] = 0;
    m_Unknown6F4[2] = 0;
    m_Unknown6F4[3] = 0;
    m_numVisiblePixels = 0;
    m_LastQueryEpoch = (unsigned int)-1;
    m_pGameBase = 0;
    m_LODType = LODTYPE_DEFAULT;

    if (!ms_bQueriesInitialised)
    {
        InitQueries();
    }
}

void cLODClump::InitQueries()
{
    ms_bQueriesInitialised = true;
    StopRenderThread();
    D3DDevice* pDevice = g_pD3DDevice;
    ms_QueryList = (Query*)operator new(NUM_QUERIES * sizeof(Query), eMem_Scene_Graph, __FILE__, 1154);
    for (unsigned int i = 0; i < NUM_QUERIES; ++i)
    {
        ms_QueryList[i].pD3DQuery = D3DDevice_CreateQueryTiled(pDevice, D3DQUERYTYPE_OCCLUSION, 2);
    }
    ms_QueryHead = 0;
    ms_QueryTail = 0;
    ms_NumFreeQueries = NUM_QUERIES;
    StartRenderThread();
}

// retail 823A30A0 (the clump array destructors are inlined after the loop).
cLODClump::~cLODClump()
{
    if (ms_NumFreeQueries < NUM_QUERIES)
    {
        unsigned int nRemaining = NUM_QUERIES - ms_NumFreeQueries;
        unsigned int nIndex = ms_QueryHead;
        while (nRemaining != 0)
        {
            unsigned int nCount = NUM_QUERIES - nIndex;
            if (nRemaining < nCount)
            {
                nCount = nRemaining;
            }
            nRemaining -= nCount;
            for (Query* pQuery = &ms_QueryList[nIndex]; nCount != 0; --nCount, ++pQuery)
            {
                if (pQuery->pLODClump == this)
                {
                    pQuery->pLODClump = 0;
                }
            }
            nIndex = 0;
        }
    }
}

// retail 823A3188
void cLODClump::StopUsing()
{
    m_bIsAddedToRenderer = false;
    for (int nLOD = 0; nLOD < NUM_LODS; ++nLOD)
    {
        m_LODClumps[g_nRenderIndex].ShutdownGraphics((unsigned char)nLOD);
    }
    for (int nLOD = 0; nLOD < NUM_LODS; ++nLOD)
    {
        m_LODClumps[g_nGameIndex].ShutdownGraphics((unsigned char)nLOD);
    }
    for (int nLOD = 0; nLOD < NUM_LODS; ++nLOD)
    {
        for (int nIndex = 0; nIndex < 2; ++nIndex)
        {
            Renderer::RuffianMesh*& pMesh = m_pMeshes[nIndex][nLOD];
            if (pMesh != 0)
            {
                FreeMeshData(pMesh);
                pMesh = 0;
            }
        }
    }
}

// retail 823A32D8
void cLODClump::Reset()
{
    if (m_LODClumps[g_nGameIndex].IsInitialised())
    {
        m_LODClumps[g_nGameIndex].Term();
    }
    if (m_LODClumps[g_nRenderIndex].IsInitialised())
    {
        m_LODClumps[g_nRenderIndex].Term();
    }
    m_pGameBase = 0;
    m_nDirtyFlags = 0;
    m_nLastDirtyFlags = 0;
    m_bIsAddedToRenderer = false;
    m_bToBeDeleted = false;
    m_bFlag6CD = false;
    m_bFlag6CE = false;
    m_bFlag6CF = false;
    m_nUnknown6C4 = 0;
    m_bFlag6EC = false;
    m_nUnknown6F0 = 0;
    m_pCrowdSkinResource = 0;
    m_bFlag6CB = false;
    m_bSynchroniseCopyAll = false;
    m_numVisiblePixels = 0;
    m_LastQueryEpoch = (unsigned int)-1;
}

// retail 823A33A8
void cLODClump::TermLOD()
{
    if (m_bIsAddedToRenderer)
    {
        g_pTestRenderer->RemoveRenderable(this);
    }
    cLODClump** pFound = g_pTestRenderer->m_ClumpList2060.begin();
    Fun_Runtime::cVectorip<cLODClump*, 256>& list = g_pTestRenderer->m_ClumpList2060;
    while (pFound != list.end() && *pFound != this)
    {
        ++pFound;
    }
    if (pFound != list.end())
    {
        list.erase(pFound);
    }
    m_LODClumps[g_nGameIndex].Term();
    m_nDirtyFlags |= eDF_cLODClump_TermLOD;
}

// retail 823A3458: squared distance and depth along the look vector from the camera to the centre of the render clump's bounds.
void cLODClump::calcPerFrameInfo(const Fun_Runtime::Vec3& camPos, const Fun_Runtime::Vec3& camLook)
{
    cClump* pClump = m_LODClumps[g_nRenderIndex].IsInitialised() ? &m_LODClumps[g_nRenderIndex] : 0;
    if (pClump != 0)
    {
        const cClumpInfo* pInfo = pClump->m_pClumpInfo;
        XMVECTOR vCentre = XMVectorScale(XMVectorAdd(pInfo->m_vBoundsMax, pInfo->m_vBoundsMin), 0.5f);
        if (m_LODType != LODTYPE_ENVIRONMENT)
        {
            vCentre = XMVector3Transform(vCentre, pClump->m_BaseMatrix.m_Matrix);
        }
        XMVECTOR vDelta = XMVectorSubtract(camPos.m_Vector, vCentre);
        m_camDistanceSq = XMVector3Dot(vDelta, vDelta).x;
        m_zCamDistance = XMVector3Dot(vDelta, camLook.m_Vector).x;
    }
    else
    {
        m_camDistanceSq = 10000000000.0f; // retail 0x501502F9: 1.0e10f is 0x501502F9
        m_zCamDistance = 10000000.0f;     // retail 0x4B189680
    }
}

extern const float g_f82BA9090; // retail 82BA9090 (value returned when the section id is not in the list)
extern const float g_f82BAE028; // retail 82BAE028 (its negation is returned when the index is past the count)

// retail 823A3620 PROVISIONAL name: damage fraction of the morph section whose name hash is nHash, in the current game-side clump's
// morph section list (list head at clump +0xC0, count at +0xC8, node: next +4, damage +8, hash +0x10); 0 when the clump's flag byte
// (+0x321) is clear. The lookup walks the list twice (index search, then index walk), as retail does.
float cLODClump::Unknown823A3620(unsigned int nHash)
{
    char* pBlock = reinterpret_cast<char*>(this) + g_nGameIndex * 0x340;
    if (pBlock[0x331] == 0)
        return 0.0f;
    unsigned int nIndex = 0;
    char* pNode = *reinterpret_cast<char**>(pBlock + 0xD0);
    for (; pNode != 0; pNode = *reinterpret_cast<char**>(pNode + 4))
    {
        if (*reinterpret_cast<unsigned int*>(pNode + 0x10) == nHash)
            break;
        nIndex = (nIndex + 1) & 0xFFFF;
    }
    if (pNode == 0)
        nIndex = 0xFFFFFFFF;
    nIndex &= 0xFFFF;
    if (nIndex == 0xFFFF)
        return g_f82BA9090;
    if (*reinterpret_cast<unsigned int*>(pBlock + 0xD8) <= nIndex)
        return -g_f82BAE028;
    pNode = *reinterpret_cast<char**>(pBlock + 0xD0);
    for (; nIndex != 0; nIndex--)
        pNode = *reinterpret_cast<char**>(pNode + 4);
    return *reinterpret_cast<float*>(pNode + 8);
}

// retail 823A36F8 (returns the status through a hidden pointer). Burn's InitLOD overload with the game base.
Fun_Runtime::RetVal cLODClump::InitLOD(cGameBase* pGameBase, cClumpInfo* pClumpInfo, unsigned char nRootNode, bool bAddToWorld)
{
    m_pCrowdSkinResource = 0;
    Fun_Runtime::RetVal result = m_LODClumps[g_nGameIndex].Init(pClumpInfo, nRootNode);
    if (result.m_nCode != Fun_Runtime::Ret_OK.m_nCode)
    {
        return result;
    }
    result = m_LODClumps[g_nRenderIndex].Init(pClumpInfo, nRootNode);
    if (result.m_nCode == Fun_Runtime::Ret_OK.m_nCode)
    {
        m_pGameBase = pGameBase;
        m_nDirtyFlags |= eDF_cLODClump_InitLOD;
        g_pTestRenderer->m_ClumpList2060.push_back(this);
        return Fun_Runtime::Ret_OK;
    }
    m_LODClumps[g_nGameIndex].Term();
    return result;
}

// retail 823A3828
void cLODClump::RefreshGraphics(Renderer::RuffianMesh** apMeshes)
{
    if (m_pGameBase != 0 && apMeshes != 0)
    {
        if ((m_pGameBase->Virtual_8C() & 2) == 0)
        {
            apMeshes[0] = 0;
        }
        if ((m_pGameBase->Virtual_8C() & 4) == 0)
        {
            apMeshes[1] = 0;
        }
        if ((m_pGameBase->Virtual_8C() & 8) == 0)
        {
            apMeshes[2] = 0;
        }
    }

    bool bHasRenderData = m_pCrowdSkinResource != 0;
    for (unsigned int nLOD = 0; nLOD < NUM_LODS; ++nLOD)
    {
        Renderer::RuffianMesh* pMesh = apMeshes[nLOD];
        if (pMesh == 0)
        {
            if (m_LODClumps[g_nGameIndex].HasLOD((unsigned char)nLOD))
            {
                Renderer::RuffianMesh*& pSlot = m_pMeshes[g_nGameIndex][nLOD];
                if (pSlot != 0)
                {
                    if (m_pMeshes[g_nRenderIndex][nLOD] == 0)
                    {
                        FreeMeshData(pSlot);
                    }
                    pSlot = 0;
                }
                m_LODClumps[g_nGameIndex].ShutdownGraphics((unsigned char)nLOD);
            }
        }
        else if (!m_LODClumps[g_nGameIndex].HasLOD((unsigned char)nLOD))
        {
            unsigned char nClumpLOD = (unsigned char)nLOD;
            if (m_LODType == LODTYPE_ENVIRONMENT && nLOD == 2)
            {
                nClumpLOD = (unsigned char)(nClumpLOD + 4);
            }
            Renderer::RuffianMesh*& pSlot = m_pMeshes[g_nGameIndex][nLOD];
            if (pSlot != 0 && m_pMeshes[g_nRenderIndex][nLOD] == 0)
            {
                FreeMeshData(pSlot);
                pSlot = 0;
            }
            m_LODClumps[g_nGameIndex].SetupGraphics(pMesh, nClumpLOD, &pSlot);
        }
        // ORIGINAL BUG?: retail sets the flag on every pass whatever the mesh was, so the crowd test above never matters
        // and the else branch below is dead.
        bHasRenderData = true;
    }

    if (bHasRenderData)
    {
        m_LODClumps[g_nGameIndex].SetupAlphaFlags();
        cLODClumpListChange change = { this, 0 };
        g_pTestRenderer->m_LODClumpListChanges.push_back(change);
    }
    else
    {
        g_pTestRenderer->RemoveRenderable(this);
    }

    if (m_LODClumps[g_nGameIndex].IsInitialised() == m_LODClumps[g_nRenderIndex].IsInitialised())
    {
        m_nDirtyFlags |= eDF_cLODClump_RefreshGraphics;
    }
    else
    {
        m_nDirtyFlags |= eDF_cLODClump_InitLOD;
    }
}

// retail 823A3B90
void cLODClump::RemoveGraphics()
{
    for (int nLOD = 0; nLOD < NUM_LODS; ++nLOD)
    {
        m_LODClumps[g_nGameIndex].ShutdownGraphics((unsigned char)nLOD);
    }
    for (unsigned int nLOD = 0; nLOD < NUM_LODS; ++nLOD)
    {
        Renderer::RuffianMesh*& pSlot = m_pMeshes[g_nGameIndex][nLOD];
        if (pSlot != 0)
        {
            if (m_pMeshes[g_nRenderIndex][nLOD] == 0)
            {
                FreeMeshData(pSlot);
            }
            pSlot = 0;
        }
    }
    g_pTestRenderer->RemoveRenderable(this);
    m_nDirtyFlags |= eDF_cLODClump_RemoveGraphics;
}

// retail 823A3CB8: copies the game-side state to the render side. Retail only copies a whole clump when flagged state changed.
void cLODClump::Synchronise(unsigned int IdxFrom, unsigned int IdxTo)
{
    if ((m_nDirtyFlags & 0xFFD9FC21) == 0)
    {
        m_LODClumps[IdxTo].CopyGraphicsFrom(m_LODClumps[IdxFrom]);
    }
    else
    {
        m_LODClumps[IdxTo] = m_LODClumps[IdxFrom];
        m_bSynchroniseCopyAll = true;
    }

    if ((m_nDirtyFlags & (eDF_cLODClump_InitLOD | eDF_cLODClump_RefreshGraphics | eDF_cLODClump_RemoveGraphics)) != 0)
    {
        for (int nLOD = 0; nLOD < NUM_LODS; ++nLOD)
        {
            Renderer::RuffianMesh*& pTo = m_pMeshes[IdxTo][nLOD];
            Renderer::RuffianMesh* pFrom = m_pMeshes[IdxFrom][nLOD];
            if (pTo != 0 && pFrom == 0)
            {
                FreeMeshData(pTo);
                pTo = 0;
            }
            pTo = pFrom;
        }
    }

    m_nLastDirtyFlags = m_nDirtyFlags;
    m_nDirtyFlags = 0;
}

// retail 823A3DC0
void cLODClump::SetMorphAnimTime(float fTime)
{
    m_LODClumps[g_nGameIndex].SetMorphAnimTime(fTime);
    m_nDirtyFlags |= eDF_cLODClump_SetMorphAnimTime;
}

// retail 823A3E10
void cLODClump::SetAnimTime(float fTime)
{
    m_LODClumps[g_nGameIndex].SetAnimTime(fTime, m_pGameBase);
    m_nDirtyFlags |= eDF_cLODClump_SetAnimTime;
}

// retail 823A3E60: collects finished occlusion queries (the result lands in the owner's m_numVisiblePixels) and advances the epoch.
void cLODClump::ProcessQueries()
{
    if (ms_bQueriesInitialised)
    {
        while (ms_NumFreeQueries < NUM_QUERIES)
        {
            Query& query = ms_QueryList[ms_QueryHead];
            unsigned char dummy[16];
            void* pResult = query.pLODClump != 0 ? (void*)&query.pLODClump->m_numVisiblePixels : (void*)dummy;
            if (D3DQuery_GetData(query.pD3DQuery, pResult, 4, 9) != 0) // 9 = D3DGETDATA_FLUSH | 8
            {
                break;
            }
            ++ms_NumFreeQueries;
            ms_QueryHead = (ms_QueryHead + 1) & 0xFF;
        }
        if (!ms_bQueryAllocFailed)
        {
            ++ms_QueryEpoch;
            if (ms_QueryEpoch == (unsigned int)-1)
            {
                ms_QueryEpoch = 0;
            }
        }
        ms_bQueryAllocFailed = false;
    }
}

// retail 823A3F38 (Burn's GetQuery is inlined)
D3DQuery* cLODClump::IssueQueryStart()
{
    unsigned int nEpoch = ms_QueryEpoch;
    D3DQuery* pD3DQuery = 0;
    if (m_LastQueryEpoch != nEpoch)
    {
        if (ms_NumFreeQueries == 0)
        {
            ms_bQueryAllocFailed = true;
        }
        else
        {
            Query& query = ms_QueryList[ms_QueryTail];
            --ms_NumFreeQueries;
            pD3DQuery = query.pD3DQuery;
            query.pLODClump = this;
            ms_QueryTail = (ms_QueryTail + 1) & 0xFF;
        }
        if (pD3DQuery != 0)
        {
            m_LastQueryEpoch = nEpoch;
            D3DQuery_Issue(pD3DQuery, 2);
        }
    }
    return pD3DQuery;
}
} // namespace GameRenderer
