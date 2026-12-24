// z:\rtw\depts\prog\libraries\shared\activitymanager\WorldMap/cOctree.cpp (part)
#include "fundamental/Memory.h"
#include <string.h>

extern void* sub_82380F80(void* p, unsigned nSize, int a, int b, const char* pFile, int nLine); // FunRealloc
extern void sub_821366D0(void* pOctree, int nIndex, const void* pItem);                         // retail 821366D0

struct cOctree
{
    char           m_Pad[0x08];
    char*          m_pNodes;    // +0x08 (0x24-byte entries)
    unsigned short m_nNodeCapacity; // +0x0C
    unsigned short m_nNodeCount;    // +0x0E
    char*          m_pItems;    // +0x10 (0x20-byte entries)
    unsigned short m_nCapacity; // +0x14
    unsigned short m_nCount;    // +0x16

    void AddNode(const float* pPos, char cFlag);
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

// retail 82136A48
void cOctree::AddNode(const float* pPos, char cFlag)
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
    m_nNodeCount = m_nNodeCount + 1;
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
