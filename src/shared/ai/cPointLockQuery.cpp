// PROVISIONAL file: the point lock query of cPointLockQuery.h (class name is a placeholder).
#include <math.h>
#include "fundamental/Vector.h"
#include "ai/cPointLockQuery.h"
#include "ai/cSpatialQuery.h"

namespace
{
inline int CellOf(float fValue, float fCellSize)
{
    return fValue < 0.0f ? static_cast<int>(fValue / fCellSize) - 1 : static_cast<int>(fValue / fCellSize);
}

// retail 82A44370: orders by cell, then by id.
int CompareEntries(const sPointLockEntry& a, const sPointLockEntry& b)
{
    if (a.m_nCellX < b.m_nCellX)
        return -1;
    if (a.m_nCellX > b.m_nCellX)
        return 1;
    if (a.m_nCellZ < b.m_nCellZ)
        return -1;
    if (a.m_nCellZ > b.m_nCellZ)
        return 1;
    if (a.m_nId < b.m_nId)
        return -1;
    return b.m_nId < a.m_nId;
}
}

// retail 82A44608: the next lock within the radius.
void** cPointLockQuery::FindNext()
{
    sPointLockEntry key;
    key.m_pLocker = 0;
    key.m_afPosition[0] = 0.0f;
    key.m_afPosition[1] = 0.0f;
    key.m_afPosition[2] = 0.0f;
    key.m_fUnknown10 = 3.4e38f;
    key.m_nCellX = 0x7FFFFFFF;
    key.m_nCellZ = 0x7FFFFFFF;
    key.m_nId = 0xFFFFFFFF;

    for (; m_nCurrentX < m_nMaxX; ++m_nCurrentX)
    {
        for (; m_nCurrentZ < m_nMaxZ; ++m_nCurrentZ)
        {
            key.m_nCellX = m_nCurrentX;
            key.m_nCellZ = m_nCurrentZ;
            int nFound = m_nLow;
            if (nFound == 0x7FFFFFFF)
            {
                m_nLow = 0;
                m_nHigh = g_pSpatialGrid->m_nCount * m_nEntriesPerObject - 1;
                while (m_nHigh - m_nLow > 1)
                {
                    int nMiddle = (m_nHigh + m_nLow) / 2;
                    if (CompareEntries(m_pEntries[m_pSorted[nMiddle]], key) < 0)
                        m_nLow = nMiddle;
                    else
                        m_nHigh = nMiddle;
                }
                nFound = m_nLow;
                if (CompareEntries(m_pEntries[m_pSorted[nFound]], key) > 0)
                    m_nIndex = m_nHigh;
                else
                    m_nIndex = nFound;
                m_bBackwards = true;
            }
            if (m_bBackwards)
            {
                while (m_nIndex >= 0)
                {
                    const sPointLockEntry& entry = m_pEntries[m_pSorted[m_nIndex]];
                    if (entry.m_nCellX != m_nCurrentX || entry.m_nCellZ != m_nCurrentZ)
                        break;
                    if (entry.m_pLocker)
                    {
                        float x = m_afCentre[0] - entry.m_afPosition[0];
                        float y = m_afCentre[1] - entry.m_afPosition[1];
                        float z = m_afCentre[2] - entry.m_afPosition[2];
                        if (z * z + y * y + x * x < m_fRadiusSquared)
                            return &m_pEntries[m_pSorted[m_nIndex--]].m_pLocker;
                    }
                    --m_nIndex;
                }
                m_bBackwards = false;
                m_nIndex = nFound + 1;
            }
            while (m_nIndex < static_cast<int>(g_pSpatialGrid->m_nCount * m_nEntriesPerObject))
            {
                const sPointLockEntry& entry = m_pEntries[m_pSorted[m_nIndex]];
                if (entry.m_nCellX != m_nCurrentX || entry.m_nCellZ != m_nCurrentZ)
                    break;
                if (entry.m_pLocker)
                {
                    float x = m_afCentre[0] - entry.m_afPosition[0];
                    float y = m_afCentre[1] - entry.m_afPosition[1];
                    float z = m_afCentre[2] - entry.m_afPosition[2];
                    if (z * z + y * y + x * x < m_fRadiusSquared)
                        return &m_pEntries[m_pSorted[m_nIndex++]].m_pLocker;
                }
                ++m_nIndex;
            }
            m_nLow = 0x7FFFFFFF;
        }
        m_nLow = 0x7FFFFFFF;
        m_nCurrentZ = m_nMinZ;
    }
    return 0;
}

// retail 82A45058
void** cPointLockQuery::FindFirst(const float* pPosition, float fRadiusSquared)
{
    float fRadius = sqrtf(fRadiusSquared);
    float fMinX = pPosition[0] - fRadius;
    float fMaxX = pPosition[0] + fRadius;
    float fMinZ = pPosition[2] - fRadius;
    float fMaxZ = pPosition[2] + fRadius;
    m_nMinX = CellOf(fMinX, m_fCellSize);
    m_nMaxX = CellOf(fMaxX, m_fCellSize) + 1;
    m_nMinZ = CellOf(fMinZ, m_fCellSize);
    m_nMaxZ = CellOf(fMaxZ, m_fCellSize) + 1;
    m_nCurrentX = m_nMinX;
    m_nCurrentZ = m_nMinZ;
    m_afCentre[0] = pPosition[0];
    m_afCentre[1] = pPosition[1];
    m_afCentre[2] = pPosition[2];
    m_nLow = 0x7FFFFFFF;
    m_fRadiusSquared = fRadiusSquared;
    m_nHigh = 0x7FFFFFFF;
    return FindNext();
}
