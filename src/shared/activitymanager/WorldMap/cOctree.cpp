// z:\rtw\depts\prog\libraries\shared\activitymanager\WorldMap/cOctree.cpp (part)
#include "fundamental/Memory.h"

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
};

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
