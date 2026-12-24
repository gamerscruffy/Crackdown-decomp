#ifndef CSPATIALQUERY_H
#define CSPATIALQUERY_H

#include <vector>

// PROVISIONAL names: the spatial query at (*82DE2368)+0x1C0 and its hits; only declared.
class cCharacterInterface;
class cGameBase;
namespace Fun_Runtime { class Vec3; }

// PROVISIONAL names: fills the (static) vector with the objects of one kind inside the box; false when none.
bool FindObjectsInBox(const Fun_Runtime::Vec3& position, const Fun_Runtime::Vec3& extents,
                      std::vector<cGameBase*>* pObjects); // retail 824930A0
// PROVISIONAL name: at the character +0x1430; decides which objects it may carry.
class cCarryChecker
{
public:
    bool CanCarry(cGameBase* pObject); // retail 822D8CA0
};
class cSpatialObject
{
public:
    virtual void Virtual_00();
    virtual void Virtual_04();
    virtual void Virtual_08();
    virtual void Virtual_0C();
    virtual const void* RetTypeTag(); // +0x10

    unsigned char m_Unknown04[0x30 - 0x04];
    float m_afPosition[3];              // +0x30
    unsigned char m_Unknown3C[0x128 - 0x3C];
    cCharacterInterface* m_pCharacter; // +0x128
};
// PROVISIONAL names: one entry of the objects sorted by cell, and the grid at *82D1FF2C that counts them.
struct sSpatialEntry
{
    cSpatialObject* m_pObject; // +0x00
    int m_nCellX;              // +0x04
    int m_nCellZ;              // +0x08
};
struct sSpatialNode
{
    unsigned char m_Unknown00[0x04];
    cSpatialObject* m_pObject; // +0x04
    unsigned char m_Unknown08[0x0C - 0x08];
    sSpatialNode* m_pNext;     // +0x0C
};
struct sSpatialObjectList
{
    unsigned char m_Unknown00[0x08];
    sSpatialNode* m_pFirst;    // +0x08
};
struct sSpatialGrid
{
    unsigned char m_Unknown00[0x10];
    unsigned int m_nCount; // +0x10
    sSpatialObjectList* m_pObjects; // +0x14 PROVISIONAL name
};
extern float g_fSpatialTime; // retail 82D1FF14 PROVISIONAL name: the clock the entry table's refresh is timed against
extern sSpatialGrid* g_pSpatialGrid; // retail 82D1FF2C

class cSpatialQuery
{
public:
    cSpatialObject* Find(const Fun_Runtime::Vec3* pPosition, float fRadius); // retail 82A17240
    cSpatialObject* FindAround(const Fun_Runtime::Vec3& position, float fRadius)
    {
        Fun_Runtime::Vec3 vPosition(position.m_Vector.x, position.m_Vector.y, position.m_Vector.z);
        return Find(&vPosition, fRadius);
    }
    bool IsInRange(const cSpatialObject* pObject) const
    {
        float x = m_afCentre[0] - pObject->m_afPosition[0];
        float y = m_afCentre[1] - pObject->m_afPosition[1];
        float z = m_afCentre[2] - pObject->m_afPosition[2];
        return z * z + y * y + x * x < m_fRadiusSquared;
    }
    cSpatialObject* Next();                                                  // retail 82A16D00
    void Refresh();                                                          // retail 82A17098 PROVISIONAL name

    unsigned char m_Unknown00[0x04];
    float m_fCellSize;                       // +0x04 PROVISIONAL names from here on
    float m_fRefreshInterval;                // +0x08 PROVISIONAL name
    sSpatialEntry* m_pEntries;               // +0x0C
    float m_fNextRefreshTime;                // +0x10 PROVISIONAL name
    unsigned char m_Unknown14[0x18 - 0x14];
    int m_nMinX, m_nMaxX;                    // +0x18 cell range, max is exclusive
    int m_nMinZ, m_nMaxZ;                    // +0x20
    int m_nCurrentX, m_nCurrentZ;            // +0x28
    int m_nLow;                              // +0x30 search bounds; -1 until the cell is looked up
    int m_nHigh;                             // +0x34
    unsigned int m_nIndex;                   // +0x38
    bool m_bBackwards;                       // +0x3C walking back from the entry the search found
    float m_afCentre[3];                     // +0x40
    float m_fRadiusSquared;                  // +0x4C
};

#endif // CSPATIALQUERY_H
