#include "fundamental/Memory.h"
#include <xtl.h>
#include <xboxmath.h>
#include "gameobjectmanager/cGameBase.h"

// Crowd cache (Crowd/Crowd/crowdCacheRTW.cpp). The class is not modeled yet; the cache objects are 0x700 bytes each.
extern int g_nCrowdObj_82D7C620;                              // retail 82D7C620
extern int g_nCrowdObj_82D7C624;                              // retail 82D7C624
extern float g_fCrowdCache_82D7C634;                          // retail 82D7C634
extern int g_nCrowdCache_82D7FFA0;                            // retail 82D7FFA0
extern int g_nCrowdCache_82D7FFB0;                            // retail 82D7FFB0
extern char g_aCrowdCacheRecs_82D7C650[];                     // retail 82D7C650, 0x132 records of 0x30 bytes (vector at +0, zero words at -0x10 and +0x10)
extern int g_nCrowdObj_82D7C628;                              // retail 82D7C628
extern int g_nCrowdObj_82D7C630;                              // retail 82D7C630
extern float g_fCrowdCacheCfg_82BAA140;                       // retail 82BAA140 (writable data, copied into the config)

struct sCrowdCacheConfig
{
    int m_nType;           // 2
    int m_nCount;          // 1000
    float m_fEpsilon;      // retail 8206F4AC (about 9.2465e-12)
    float m_fData;         // 82BAA140
    float m_f100;          // 100.0f
    float m_f400;          // 400.0f
    float m_f04;           // 0.4f
};

extern int sub_823337E8(void* pMem, int nKind, sCrowdCacheConfig* pConfig); // retail 823337E8, constructor of the cache object, declared only

// retail 823355F8 - PROVISIONAL name: creates the two crowd cache objects 82D7C620 (kind 1) and 82D7C624 (kind 2) from one default configuration, then resets the flag 82D7C630, the counters 82D7FFA0/82D7FFB0 and the 0x132 cache records (vector 1,1,1,1 each).
void CrowdCache_Create_823355F8()
{
    sCrowdCacheConfig cfg;
    cfg.m_fEpsilon = 2.0f;
    cfg.m_fData = 580.0f;
    cfg.m_f100 = 50.0f;
    cfg.m_f400 = 150.0f;
    cfg.m_f04 = 1.0f;
    cfg.m_nType = 1;
    g_fCrowdCache_82D7C634 = 1.0f;
    cfg.m_nCount = 1500;
    void* pMem = Fun_Runtime::FunMalloc(0x700, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0x128B);
    if (pMem == 0)
        g_nCrowdObj_82D7C620 = 0;
    else
        g_nCrowdObj_82D7C620 = sub_823337E8(pMem, 1, &cfg);
    pMem = Fun_Runtime::FunMalloc(0x700, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0x128C);
    if (pMem == 0)
        g_nCrowdObj_82D7C624 = 0;
    else
        g_nCrowdObj_82D7C624 = sub_823337E8(pMem, 2, &cfg);
    g_nCrowdObj_82D7C630 = 1;
    g_nCrowdCache_82D7FFB0 = 0;
    g_nCrowdCache_82D7FFA0 = 0;
    char* pRec = g_aCrowdCacheRecs_82D7C650;
    for (int i = 0x132; i != 0; --i)
    {
        float* pVec = reinterpret_cast<float*>(pRec);
        pVec[0] = 1.0f;
        pVec[1] = 1.0f;
        pVec[2] = 1.0f;
        pVec[3] = 1.0f;
        *reinterpret_cast<int*>(pRec - 0x10) = 0;
        *reinterpret_cast<int*>(pRec + 0x10) = 0;
        pRec += 0x30;
    }
}

// retail 82335750 - PROVISIONAL name: creates the crowd cache object 82D7C628 (kind 1) with its default configuration, after raising the 82D7C630 flag.
void CrowdCache_CreateKind1_82335750()
{
    sCrowdCacheConfig cfg;
    cfg.m_fEpsilon = 9.246519348804494e-12f;
    cfg.m_fData = g_fCrowdCacheCfg_82BAA140;
    cfg.m_f100 = 100.0f;
    cfg.m_f400 = 400.0f;
    cfg.m_f04 = 0.4f;
    g_nCrowdObj_82D7C630 = 1;
    cfg.m_nType = 2;
    cfg.m_nCount = 1000;
    void* pMem = Fun_Runtime::FunMalloc(0x700, 0, (eMemType)0x2F, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0x12F2);
    if (pMem == 0)
        g_nCrowdObj_82D7C628 = 0;
    else
        g_nCrowdObj_82D7C628 = sub_823337E8(pMem, 1, &cfg);
}

char* CrowdCache_AllocNode_82334E60(char* pCache);
extern int sub_82340268(__vector4 vPos, const void* pList, int* pnCount, int nMax, unsigned short nFlags, float fRadius); // retail 82340268
void CrowdCache_AssignCell_82335418(char* pNode);

extern void* g_pUnknown82DE44F8;                              // retail 82DE44F8 (PROVISIONAL name: spatial grid)
extern unsigned char sub_826A5018(void* pGrid, float fX, float fZ); // retail 826A5018
extern float g_fCrowdCacheCellW_820722CC;                     // retail 820722CC
extern float g_f820722DC;                                     // retail 820722DC (0.0f)

struct __declspec(align(16)) sCrowdCacheVec
{
    float x, y, z, w;
};

// retail 82335418 (PROVISIONAL name): picks the node's cell record (+0x2C) from the grid cell under its position (+0x10) offset by
// the first cache object's centre (+0x638/+0x63C); cell 0xFF maps to the overflow record
void CrowdCache_AssignCell_82335418(char* pNode)
{
    void* pGrid = g_pUnknown82DE44F8;
    if (pGrid == 0)
        return;
    char* pGlobals = reinterpret_cast<char*>(&g_nCrowdObj_82D7C620);
    char* pCache = *reinterpret_cast<char**>(pGlobals);
    XMVECTOR vOffset = XMVectorSet(*reinterpret_cast<float*>(pCache + 0x638), g_f820722DC,
                                   *reinterpret_cast<float*>(pCache + 0x63C), g_fCrowdCacheCellW_820722CC);
    sCrowdCacheVec vPos;
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A*>(&vPos), XMVectorAdd(*reinterpret_cast<XMVECTOR*>(pNode + 0x10), vOffset));
    unsigned int nCell = sub_826A5018(pGrid, vPos.x, vPos.z);
    if (nCell != 0xFF)
        *reinterpret_cast<char**>(pNode + 0x2C) = pGlobals + 0x39A0 + nCell * 48;
    else
        *reinterpret_cast<char**>(pNode + 0x2C) = pGlobals + 0x3F48;
}

struct sCrowdCacheNodeList
{
    char* m_pHead;
    int m_nCount;
};

extern void sub_82334180(void* pThis, void* pEntry, int nUnknown);   // retail 82334180 (releases an expired node; arg 3 is its bucket)

// retail 82334E60 - PROVISIONAL name (owner: only called by CrowdCache_Add_82334C98): pops a free node (list at +0x164),
// first expiring nodes further than the cache radius (+0x654, squared) from +0x40 when the list is empty.
char* CrowdCache_AllocNode_82334E60(char* pCache)
{
    char* pNode = *reinterpret_cast<char**>(pCache + 0x164);
    if (pNode)
    {
        *reinterpret_cast<char**>(pCache + 0x164) = *reinterpret_cast<char**>(pNode + 0x30);
        *reinterpret_cast<char**>(pNode + 0x30) = 0;
        return pNode;
    }
    for (unsigned int i = 0; i < *reinterpret_cast<unsigned int*>(pCache + 0x67C); ++i)
    {
        char** ppHead = reinterpret_cast<char**>(*reinterpret_cast<char**>(pCache + 0x568) + i * 8);
        char** ppPrev = ppHead;
        for (char* pItem = *ppHead; pItem != 0;)
        {
            __vector4 vDelta = __vsubfp(__lvx(pCache + 0x40, 0), __vaddfp(__lvx(pItem + 0x10, 0), __lvx(pCache + 0x580, 0)));
            char** ppNext = reinterpret_cast<char**>(pItem + 0x30);
            char* pNext = *ppNext;
            __declspec(align(16)) float aSq[4];
            __stvx(__vmsum3fp(vDelta, vDelta), aSq, 0);
            if (aSq[0] > *reinterpret_cast<float*>(pCache + 0x654))
            {
                *ppPrev = pNext;
                sub_82334180(pCache, pItem, reinterpret_cast<int>(ppHead));
            }
            else
                ppPrev = ppNext;
            pItem = pNext;
        }
    }
    pNode = *reinterpret_cast<char**>(pCache + 0x164);
    if (pNode)
    {
        *reinterpret_cast<char**>(pCache + 0x164) = *reinterpret_cast<char**>(pNode + 0x30);
        *reinterpret_cast<char**>(pNode + 0x30) = 0;
    }
    return pNode;
}

// retail 82334C98 - PROVISIONAL name: adds an item at vPos (plus the cache's offset at +0x580) to the cache.
char* CrowdCache_Add_82334C98(char* pCache, int nId, sCrowdCacheNodeList* pList, int nFlags, __vector4 vPos)
{
    char* pNode = CrowdCache_AllocNode_82334E60(pCache);
    *(int*)pNode = nId;
    *(__vector4*)(pNode + 0x10) = vPos;
    *(unsigned short*)(pNode + 0x28) = (unsigned short)(nFlags | 1);
    *(char**)(pNode + 0x30) = pList->m_pHead;
    pList->m_pHead = pNode;
    *(unsigned short*)(pNode + 0x34) = 0;
    pList->m_nCount++;

    __vector4 vQuery = __vaddfp(vPos, *(__vector4*)(pCache + 0x580));
    char* pGlobals = (char*)&g_nCrowdObj_82D7C620;
    int nFound = 0;
    if (*(unsigned int*)(pGlobals + 0x3988) == 1) {
        int nCount;
        sub_82340268(vQuery, pCache + 0x168, &nCount, 0x100, *(unsigned short*)(pCache + 0x60A),
                     *(float*)(pCache + 0x638));
        nFound = nCount;
        if (nFound != 0)
            *(void**)(pNode + 0x20) = Fun_Runtime::FunMalloc(nFound * 4, 0, (eMemType)0x2F, false,
                                                            Fun_Runtime::eMemCtorType_None, __FILE__, 0xB26);
    } else if (*(unsigned int*)(pGlobals + 0x398C) != 0) {
        int nRec = *(int*)(pGlobals + 0x3980);
        if ((unsigned int)(nRec + 6) < 0x132) {
            __declspec(align(16)) unsigned __int64 aRec[6];
            *(char**)&aRec[0] = pNode;
            *(__vector4*)&aRec[2] = vQuery;
            *(char**)&aRec[4] = pCache;
            unsigned __int64* pDst = (unsigned __int64*)(pGlobals + 0x20 + (nRec + 6) * 0x30);
            for (int i = 0; i < 6; i++)
                pDst[i] = aRec[i];
            *(int*)(pGlobals + 0x3980) += 1;
        }
    }

    *(unsigned short*)(pNode + 0x26) = 0;
    *(unsigned short*)(pNode + 0x24) = (unsigned short)nFound;
    for (int i = 0; i < nFound; i++)
        (*(int**)(pNode + 0x20))[i] = ((int*)(pCache + 0x168))[i];

    unsigned int nTotal = *(unsigned short*)(pNode + 0x24) + *(unsigned int*)(pCache + 0x1C);
    *(unsigned int*)(pCache + 0x1C) = nTotal;
    if (nTotal > *(unsigned int*)(pCache + 0x20))
        *(unsigned int*)(pCache + 0x20) = nTotal;
    CrowdCache_AssignCell_82335418(pNode);
    return pNode;
}

// retail 82335928 (PROVISIONAL name): resolves every queued cell query (records of 0x30 bytes from +0x140, count at +0x3980):
// gathers the cache's ids around the query position, stores a copy on the node and updates the cache's running totals
int CrowdCache_ResolveQueued_82335928()
{
    char* pGlobals = reinterpret_cast<char*>(&g_nCrowdObj_82D7C620);
    *(int*)(pGlobals + 0x3988) = 1;
    char* pRecord = pGlobals + 0x160;
    for (unsigned int i = 0; i < *(unsigned int*)(pGlobals + 0x3980); ++i, pRecord += 0x30) {
        char* pCache = *(char**)pRecord;
        char* pNode = *(char**)(pRecord - 0x20);
        void** pIds = (void**)(pCache + 0x168);
        int nCount;
        sub_82340268(*(__vector4*)(pRecord - 0x10), pIds, &nCount, 0x100, *(unsigned short*)(pCache + 0x60A),
                     *(float*)(pCache + 0x638));
        unsigned int nFound = nCount;
        if (nFound != 0)
            *(void**)(pNode + 0x20) = Fun_Runtime::FunMalloc(nFound * 4, 0, (eMemType)0x30, false,
                                                            Fun_Runtime::eMemCtorType_None, __FILE__, 0x53);
        *(unsigned short*)(pNode + 0x26) = 0;
        *(unsigned short*)(pNode + 0x24) = (unsigned short)nFound;
        for (unsigned int k = 0; k < nFound; ++k)
            (*(void***)(pNode + 0x20))[k] = pIds[k];
        unsigned int nTotal = *(unsigned short*)(pNode + 0x24) + *(unsigned int*)(pCache + 0x1C);
        *(unsigned int*)(pCache + 0x1C) = nTotal;
        if (nTotal > *(unsigned int*)(pCache + 0x20))
            *(unsigned int*)(pCache + 0x20) = nTotal;
    }
    *(int*)(pGlobals + 0x3988) = 0;
    return 1;
}
