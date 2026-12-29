// z:\rtw\depts\prog\libraries\shared\activitymanager\WorldMap/cOctree.cpp (part)
#include <xtl.h>
#include <xboxmath.h>
#include "fundamental/Memory.h"
#include <string.h>
#include <math.h>

extern void* sub_82380F80(void* p, unsigned nSize, int a, int b, const char* pFile, int nLine); // FunRealloc
extern float g_f8207047C; // retail 8207047C (0.5f)
extern float g_f820722CC; // retail 820722CC (1.0f)
void sub_821366D0(void* pOctree, int nIndex, const void* pItem);

struct sOctreeQuery // PROVISIONAL
{
    void (*pfn)(void* pItem, void* pArg); // +0x00
    void* pArg;                           // +0x04
    void* pOwner;                         // +0x08 (object table at +0x24)
};

struct cOctree
{
    char           m_Pad[0x08];
    char*          m_pNodes;    // +0x08 (0x24-byte entries)
    unsigned short m_nNodeCapacity; // +0x0C
    unsigned short m_nNodeCount;    // +0x0E
    char*          m_pItems;    // +0x10 (0x20-byte entries)
    unsigned short m_nCapacity; // +0x14
    unsigned short m_nCount;    // +0x16
    float          m_fSize;     // +0x18
    unsigned char  m_nMaxDepth; // +0x1C

    unsigned short FindChildNode(unsigned short nNode, const float* pMin, const float* pMax, const float* pHalf);
    unsigned short AddNode(const float* pPos, char cFlag);
    void AddItem(int nId, const int* pSrc);
    void RemoveItem(unsigned nId, bool bRenumber);
};

extern char Glob_82074F28[]; // retail 82074F28: cOctree vtable

// retail 82136348 - PROVISIONAL name: constructor; allocates the node block (10000 x 0x24), the item block and the per-level
// size table (+4, 0x10 bytes per level) and seeds the root node. +0x18 = root size, +0x1C = max depth
void* cOctree_Ctor_82136348(char* pThis, float fSize, const float* pRoot, char nMaxDepth, eMemType memType)
{
    *(float*)(pThis + 0x18) = fSize;
    *(void**)pThis = Glob_82074F28;
    *(char*)(pThis + 0x1C) = nMaxDepth;
    *(unsigned short*)(pThis + 0xE) = 0;
    *(unsigned short*)(pThis + 0x16) = 0;
    *(unsigned short*)(pThis + 0xC) = 10000;
    *(unsigned short*)(pThis + 0x14) = 0;
    *(char**)(pThis + 8) = (char*)Fun_Runtime::AllocateNormalForced(0x57E40, 0x10, memType);
    *(unsigned short*)(pThis + 0x14) = (unsigned short)(*(unsigned short*)(pThis + 0x14) + 10000);
    *(char**)(pThis + 0x10) = (char*)Fun_Runtime::AllocateNormalForced((unsigned)*(unsigned short*)(pThis + 0x14) << 5, 0x10, memType);
    *(char**)(pThis + 4) = (char*)Fun_Runtime::AllocateNormalForced(((unsigned)(unsigned char)nMaxDepth + 1) << 4, 0x10, memType);
    for (int i = 0; i < (int)(unsigned char)*(char*)(pThis + 0x1C) + 1; ++i)
    {
        float f = *(float*)(pThis + 0x18) / (float)(1 << (i + 1));
        float* pEntry = (float*)(*(char**)(pThis + 4) + i * 0x10);
        pEntry[0] = f;
        pEntry[1] = f;
        pEntry[2] = f;
    }
    ((cOctree*)pThis)->AddNode(pRoot, 0);
    return pThis;
}

// retail 82136608
void cOctree::AddItem(int nId, const int* pSrc)
{
    if (m_nCount == m_nCapacity)
    {
        unsigned short nNew = m_nCapacity + 10000;
        m_nCapacity = nNew;
        m_pItems = (char*)sub_82380F80(m_pItems, (unsigned)nNew << 5, 0, 0, "z:\\rtw\\depts\\prog\\libraries\\shared\\activitymanager\\WorldMap/cOctree.cpp", 0x161);
    }
    char* pEntry = m_pItems + m_nCount * 0x20;
    const float* pF = (const float*)pSrc;
    *(int*)pEntry = nId;
    ((float*)pEntry)[1] = pF[0];
    ((float*)pEntry)[2] = pF[1];
    ((float*)pEntry)[3] = pF[2];
    ((float*)pEntry)[4] = pF[4];
    ((float*)pEntry)[5] = pF[5];
    float f6 = pF[6];
    *(short*)(pEntry + 0x1C) = (short)0xFFFF;
    ((float*)pEntry)[6] = f6;
    unsigned short nIdx = m_nCount;
    m_nCount = nIdx + 1;
    sub_821366D0(this, nIdx, pSrc);
}

// retail 821366D0 - PROVISIONAL name: links item nIndex into the node found by descending (821367E0) from the root with the item's min (+0x00) / max (+0x10)
// corner and half extent, until the descent stops moving; the item is pushed on the node's chain (+0x20) via its +0x1C link.
void sub_821366D0(void* pOctree, int nIndex, const void* pItem)
{
    const float* pI = (const float*)pItem;
    const float* pMaxP = pI + 4;
    float vMin[4] = { pI[0], pI[1], pI[2], g_f820722CC };
    float vMax[4] = { pMaxP[0], pMaxP[1], pMaxP[2], g_f820722CC };
    float vHalf[4];
    for (int i = 0; i < 4; ++i)
        vHalf[i] = (pMaxP[i] - pI[i]) * g_f8207047C;
    unsigned short nCur = 0;
    unsigned short nPrev;
    do
    {
        nPrev = nCur;
        nCur = ((cOctree*)pOctree)->FindChildNode(nCur, vMin, vMax, vHalf);
    } while (nCur != nPrev);
    cOctree* pO = (cOctree*)pOctree;
    char* pNode = pO->m_pNodes + (unsigned)nCur * 0x24;
    char* pEntry = pO->m_pItems + ((unsigned)(unsigned short)nIndex << 5);
    *(unsigned short*)(pEntry + 0x1C) = *(unsigned short*)(pNode + 0x20);
    *(unsigned short*)(pNode + 0x20) = (unsigned short)nIndex;
}

// PROVISIONAL: squared distance (as its bit pattern) from vPos to the box [vMin, vMax]
static __forceinline int Octree_BoxDistSqBits(const XMVECTOR& vMin, const XMVECTOR& vMax, const XMVECTOR& vPos)
{
    XMVECTOR vDelta = XMVectorSubtract(XMVectorMin(vMax, XMVectorMax(vMin, vPos)), vPos);
    XMVECTOR vDot = XMVector3Dot(vDelta, vDelta);
    return *(int*)&vDot;
}

// retail 82136C90 (PROVISIONAL name): walks the tree from pRoot and calls the query for every item whose box touches the sphere
void cOctree_ForEachInSphere_82136C90(char* pOctree, char* pRoot, const XMVECTOR* pPos, float fRadius, int nUnused, void* pUnused,
                                      const sOctreeQuery* pQuery, int nFlag)
{
    char* apStack[32] = { pRoot };
    float fRadiusSq = fRadius * fRadius;
    int nRadiusSqBits = *(int*)&fRadiusSq;
    char** pSp = apStack + 1;
    do
    {
        char* pNode = *--pSp;
        XMVECTOR vCentre = XMLoadFloat3((const XMFLOAT3*)(pNode + 0x10));
        XMVECTOR vHalf = XMLoadFloat3((const XMFLOAT3*)(*(char**)(pOctree + 4) + *(unsigned char*)(pNode + 0x22) * 0x10));
        if (Octree_BoxDistSqBits(XMVectorSubtract(vCentre, vHalf), XMVectorAdd(vCentre, vHalf), *pPos) >= nRadiusSqBits)
            continue;
        for (unsigned nItem = *(unsigned short*)(pNode + 0x20); nItem != 0xFFFF;)
        {
            char* pItem = *(char**)(pOctree + 0x10) + nItem * 0x20;
            const float* pF = (const float*)pItem;
            XMVECTOR vMin = XMVectorSet(pF[1], pF[2], pF[3], 0.0f);
            XMVECTOR vMax = XMVectorSet(pF[4], pF[5], pF[6], 0.0f);
            if (Octree_BoxDistSqBits(vMin, vMax, *pPos) < nRadiusSqBits)
                pQuery->pfn(((void**)*(void**)((char*)pQuery->pOwner + 0x24))[*(int*)pItem], pQuery->pArg);
            nItem = *(unsigned short*)(pItem + 0x1C);
        }
        for (unsigned short* pChild = (unsigned short*)pNode; pChild != (unsigned short*)(pNode + 0x10); ++pChild)
        {
            if (*pChild != 0xFFFF)
                *pSp++ = *(char**)(pOctree + 8) + *pChild * 0x24;
        }
    } while (pSp != apStack);
}

// retail 821367E0 - PROVISIONAL name: descends one level from nNode; returns the child node (creating it with AddNode when
// absent) that fully contains the box [pMin, pMax] with half extent pHalf, or nNode itself when it is already the best fit.
unsigned short cOctree::FindChildNode(unsigned short nNode, const float* pMin, const float* pMax, const float* pHalf)
{
    char* pNode = m_pNodes + nNode * 0x24;
    if ((unsigned)(unsigned char)pNode[0x22] < (unsigned)m_nMaxDepth)
    {
        unsigned nChildDepth = (unsigned char)pNode[0x22] + 1;
        float fHalfSize = (m_fSize / (float)pow(2.0, (double)(int)nChildDepth)) * g_f8207047C;
        if (pHalf[0] <= fHalfSize && pHalf[1] <= fHalfSize && pHalf[2] <= fHalfSize)
        {
            int ix = 0, iy = 0, iz = 0;
            bool bOut = false;
            float cx = *(float*)(pNode + 0x10);
            float cy = *(float*)(pNode + 0x14);
            float cz = *(float*)(pNode + 0x18);
            if (cx < pMax[0] || cx < pMin[0])
            {
                if (pMax[0] < cx || pMin[0] < cx)
                    bOut = true;
                else
                    ix = 1;
            }
            if (!bOut)
            {
                if (cy < pMax[1] || cy < pMin[1])
                {
                    if (pMax[1] < cy || pMin[1] < cy)
                        bOut = true;
                    else
                        iy = 1;
                }
                else
                    iy = 0;
            }
            if (!bOut)
            {
                if (cz < pMax[2] || cz < pMin[2])
                {
                    if (pMax[2] < cz || pMin[2] < cz)
                        bOut = true;
                    else
                        iz = 1;
                }
                else
                    iz = 0;
            }
            if (!bOut)
            {
                int nSlot = ((ix * 2 + iy) * 2 + iz) * 2;
                unsigned short* pChild = (unsigned short*)(pNode + nSlot);
                if (*pChild == 0xFFFF)
                {
                    float vCenter[3];
                    vCenter[0] = (ix ? fHalfSize : -fHalfSize) + cx;
                    vCenter[1] = (iy ? fHalfSize : -fHalfSize) + cy;
                    vCenter[2] = (iz ? fHalfSize : -fHalfSize) + cz;
                    unsigned short nNew = AddNode(vCenter, (char)nChildDepth);
                    pChild = (unsigned short*)(m_pNodes + nNode * 0x24 + nSlot);
                    *pChild = nNew;
                }
                return *pChild;
            }
        }
    }
    return nNode;
}

// retail 82136A48
unsigned short cOctree::AddNode(const float* pPos, char cFlag)
{
    if (m_nNodeCount == m_nNodeCapacity)
    {
        unsigned short nNew = m_nNodeCapacity + 10000;
        m_nNodeCapacity = nNew;
        m_pNodes = (char*)sub_82380F80(m_pNodes, (unsigned)nNew * 9 * 4, 0, 0, "z:\\rtw\\depts\\prog\\libraries\\shared\\activitymanager\\WorldMap/cOctree.cpp", 0x150);
    }
    char* pNode = m_pNodes + m_nNodeCount * 0x24;
    pNode[0x22] = cFlag;
    *(short*)(pNode + 0x20) = (short)0xFFFF;
    ((float*)pNode)[4] = pPos[0];
    ((float*)pNode)[5] = pPos[1];
    ((float*)pNode)[6] = pPos[2];
    ((int*)pNode)[0] = -1;
    ((int*)pNode)[1] = -1;
    ((int*)pNode)[2] = -1;
    ((int*)pNode)[3] = -1;
    unsigned short nIdx = m_nNodeCount;
    m_nNodeCount = nIdx + 1;
    return nIdx;
}

// retail 82136B10 - PROVISIONAL name: removes the item whose id (+0x00) equals nId, closes the gap, then repairs the
// per-item (+0x1C) and per-node (+0x20) chain links; with bRenumber set, ids above nId are decremented.
void cOctree::RemoveItem(unsigned nId, bool bRenumber)
{
    unsigned nFound = 0xFFFF;
    unsigned* pItems = (unsigned*)m_pItems;
    unsigned* pIt = pItems;
    for (; pIt != pItems + (unsigned)m_nCount * 8; pIt += 8)
    {
        if (*pIt == nId)
        {
            nFound = (unsigned)(((char*)pIt - (char*)pItems) >> 5) & 0xFFFF;
            break;
        }
    }
    if (nFound == 0xFFFF)
    {
        return;
    }
    unsigned* pRemoved = pItems + nFound * 8;
    unsigned short nLink = *(unsigned short*)(pRemoved + 7);
    memmove(pRemoved, pRemoved + 8, ((((char*)(pItems + (unsigned)m_nCount * 8) - 0x20 - (char*)pRemoved) >> 5)) << 5);
    pItems = (unsigned*)m_pItems;
    unsigned short nNewCount = m_nCount - 1;
    unsigned* pEnd = pItems + (unsigned)nNewCount * 8;
    m_nCount = nNewCount;
    for (unsigned* p = pItems; p != pEnd; p += 8)
    {
        unsigned nCur = *(unsigned short*)(p + 7);
        if (nCur == nFound)
        {
            *(unsigned short*)(p + 7) = nLink;
        }
        else if (nCur != 0xFFFF && nFound < nCur)
        {
            *(unsigned short*)(p + 7) = *(unsigned short*)(p + 7) - 1;
        }
        if (bRenumber && *p != 0xFFFF && nId < *p)
        {
            *p = *p - 1;
        }
    }
    char* pNode = m_pNodes;
    char* pNodeEnd = pNode + (unsigned)m_nNodeCount * 0x24;
    for (; pNode != pNodeEnd; pNode += 0x24)
    {
        unsigned nCur = *(unsigned short*)(pNode + 0x20);
        if (nCur == nFound)
        {
            *(unsigned short*)(pNode + 0x20) = nLink;
        }
        else if (nCur != 0xFFFF && nFound < nCur)
        {
            *(unsigned short*)(pNode + 0x20) = *(unsigned short*)(pNode + 0x20) - 1;
        }
    }
}

// retail 82603540 - PROVISIONAL name: tail-calls cOctree::RemoveItem(nId, true) (bRenumber = 1)
void cOctree_Thunk_82603540(cOctree* pThis, unsigned nId)
{
    pThis->RemoveItem(nId, true);
}
