#ifndef CPOINTLOCKQUERY_H
#define CPOINTLOCKQUERY_H

// PROVISIONAL names throughout: the unmodelled Kynapse query at +0x1C4 of the object at 82DE2368. It walks the
// point locks of the grid cells that a circle covers. Results point at the locker.
struct sPointLockEntry
{
    void* m_pLocker;          // +0x00
    float m_afPosition[3];    // +0x04
    float m_fUnknown10;       // +0x10
    int m_nCellX;             // +0x14
    int m_nCellZ;             // +0x18
    unsigned int m_nId;       // +0x1C
};

class cPointLockQuery
{
public:
    void** FindFirst(const float* pPosition, float fRadiusSquared); // retail 82A45058
    void** FindNext();                                             // retail 82A44608

    unsigned char m_Unknown00[0x04];
    sPointLockEntry* m_pEntries;             // +0x04
    int* m_pSorted;                          // +0x08 entry indices ordered by cell
    int m_nEntriesPerObject;                 // +0x0C
    unsigned char m_Unknown10[0x1C - 0x10];
    float m_fCellSize;                       // +0x1C
    int m_nMinX, m_nMaxX;                    // +0x20 cell range, max is exclusive
    int m_nMinZ, m_nMaxZ;                    // +0x28
    int m_nCurrentX, m_nCurrentZ;            // +0x30
    int m_nLow;                              // +0x38 search bounds; INT_MAX until the cell is looked up
    int m_nHigh;                             // +0x3C
    int m_nIndex;                            // +0x40
    bool m_bBackwards;                       // +0x44
    float m_afCentre[3];                     // +0x48
    float m_fRadiusSquared;                  // +0x54
};

#endif // CPOINTLOCKQUERY_H
