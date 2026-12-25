// PROVISIONAL file and layout: the spatial query of cSpatialQuery.h (class name is a placeholder).
#include "fundamental/Vector.h"
#include "ai/cSpatialQuery.h"

// retail 82A19558: the object's slot in the entry table (its node's index, 0x14-byte nodes), -1 when it has no node
extern "C" int sub_82A19558(cSpatialObject* pObject)
{
    unsigned int nNode = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x14);
    if (nNode == 0)
        return -1;
    unsigned int nBase = *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(g_pSpatialGrid->m_pObjects) + 4);
    return (nNode - nBase) / 0x14;
}

// retail 82A16610: qsort comparator of the entries (by cell X, then cell Z)
extern "C" int sub_82A16610(const void* pA, const void* pB)
{
    const sSpatialEntry* pEntryA = static_cast<const sSpatialEntry*>(pA);
    const sSpatialEntry* pEntryB = static_cast<const sSpatialEntry*>(pB);
    if (pEntryA->m_nCellX < pEntryB->m_nCellX)
        return -1;
    if (pEntryA->m_nCellX > pEntryB->m_nCellX)
        return 1;
    if (pEntryA->m_nCellZ < pEntryB->m_nCellZ)
        return -1;
    if (pEntryA->m_nCellZ > pEntryB->m_nCellZ)
        return 1;
    return 0;
}
extern "C" void sub_82AB6A20(void* pBase, unsigned int nCount, unsigned int nSize, int (*pCompare)(const void*, const void*)); // retail qsort

namespace
{
inline int CellOf(float fValue, float fCellSize)
{
    return fValue < 0.0f ? static_cast<int>(fValue / fCellSize) - 1 : static_cast<int>(fValue / fCellSize);
}
}

// retail 82A16D00: the next object within the radius, walking the cells of the range in turn.
cSpatialObject* cSpatialQuery::Next()
{
    for (; m_nCurrentX < m_nMaxX; ++m_nCurrentX)
    {
        for (; m_nCurrentZ < m_nMaxZ; ++m_nCurrentZ)
        {
            int nX = m_nCurrentX;
            int nZ = m_nCurrentZ;
            int nFound = m_nLow;
            if (nFound == -1)
            {
                m_nLow = 0;
                m_nHigh = g_pSpatialGrid->m_nCount - 1;
                while (static_cast<unsigned int>(m_nHigh - m_nLow) > 1)
                {
                    int nMiddle = static_cast<unsigned int>(m_nHigh + m_nLow) >> 1;
                    const sSpatialEntry& entry = m_pEntries[nMiddle];
                    if (entry.m_nCellX < nX || (entry.m_nCellX <= nX && entry.m_nCellZ < nZ))
                        m_nLow = nMiddle;
                    else
                        m_nHigh = nMiddle;
                }
                nFound = m_nLow;
                const sSpatialEntry& entry = m_pEntries[nFound];
                if (entry.m_nCellX < nX || (entry.m_nCellX <= nX && entry.m_nCellZ <= nZ))
                    m_nIndex = nFound;
                else
                    m_nIndex = m_nHigh;
                m_bBackwards = true;
            }
            if (m_bBackwards)
            {
                if (m_pEntries[m_nIndex].m_nCellX == nX)
                {
                    for (;;)
                    {
                        unsigned int nIndex = m_nIndex;
                        const sSpatialEntry& entry = m_pEntries[nIndex];
                        if (entry.m_nCellZ != nZ)
                            break;
                        if (entry.m_pObject && IsInRange(entry.m_pObject))
                        {
                            cSpatialObject* pObject = m_pEntries[m_nIndex].m_pObject;
                            --m_nIndex;
                            return pObject;
                        }
                        if (nIndex == 0)
                            break;
                        m_nIndex = nIndex - 1;
                        if (m_pEntries[m_nIndex].m_nCellX != m_nCurrentX)
                            break;
                    }
                }
                m_bBackwards = false;
                m_nIndex = nFound + 1;
            }
            while (m_nIndex < g_pSpatialGrid->m_nCount)
            {
                const sSpatialEntry& entry = m_pEntries[m_nIndex];
                if (entry.m_nCellX != nX || entry.m_nCellZ != nZ)
                    break;
                if (entry.m_pObject && IsInRange(entry.m_pObject))
                {
                    cSpatialObject* pObject = m_pEntries[m_nIndex].m_pObject;
                    ++m_nIndex;
                    return pObject;
                }
                ++m_nIndex;
            }
            m_nLow = -1;
        }
        m_nLow = -1;
        m_nCurrentZ = m_nMinZ;
    }
    return 0;
}

// retail 82A17098 (PROVISIONAL name): once the refresh time has passed, rebuilds the entry table: every object of the grid
// gets the entry in its slot, with its cell (the position divided by the cell size, rounded away from zero below 0),
// and the table is sorted by cell.
void cSpatialQuery::Refresh()
{
    if (m_fNextRefreshTime <= g_fSpatialTime)
    {
        m_fNextRefreshTime = m_fRefreshInterval + g_fSpatialTime;
        for (unsigned int i = 0; i < g_pSpatialGrid->m_nCount; ++i)
        {
            m_pEntries[i].m_pObject = 0;
            m_pEntries[i].m_nCellX = -1;
            m_pEntries[i].m_nCellZ = -1;
        }
        for (sSpatialNode* pNode = g_pSpatialGrid->m_pObjects->m_pFirst; pNode != 0; pNode = pNode->m_pNext)
        {
            cSpatialObject* pObject = pNode->m_pObject;
            int nSlot = sub_82A19558(pObject);
            m_pEntries[nSlot].m_pObject = pObject;
            m_pEntries[nSlot].m_nCellX = CellOf(pObject->m_afPosition[0], m_fCellSize);
            m_pEntries[nSlot].m_nCellZ = CellOf(pObject->m_afPosition[2], m_fCellSize);
        }
        sub_82AB6A20(m_pEntries, g_pSpatialGrid->m_nCount, sizeof(sSpatialEntry), sub_82A16610);
    }
}

// retail 82A17240
cSpatialObject* cSpatialQuery::Find(const Fun_Runtime::Vec3* pPosition, float fRadius)
{
    Refresh();
    float fMinX = pPosition->m_Vector.x - fRadius;
    float fMaxX = pPosition->m_Vector.x + fRadius;
    float fMinZ = pPosition->m_Vector.z - fRadius;
    float fMaxZ = pPosition->m_Vector.z + fRadius;
    m_nMinX = CellOf(fMinX, m_fCellSize);
    m_nMaxX = CellOf(fMaxX, m_fCellSize) + 1;
    m_nMinZ = CellOf(fMinZ, m_fCellSize);
    m_nMaxZ = CellOf(fMaxZ, m_fCellSize) + 1;
    m_nCurrentX = m_nMinX;
    m_nCurrentZ = m_nMinZ;
    m_afCentre[0] = pPosition->m_Vector.x;
    m_afCentre[1] = pPosition->m_Vector.y;
    m_afCentre[2] = pPosition->m_Vector.z;
    m_nLow = -1;
    m_fRadiusSquared = fRadius * fRadius;
    m_nHigh = -1;
    return Next();
}
