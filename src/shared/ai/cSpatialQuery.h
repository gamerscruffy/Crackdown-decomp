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

    unsigned char m_Unknown04[0x128 - 0x04];
    cCharacterInterface* m_pCharacter; // +0x128
};
class cSpatialQuery
{
public:
    cSpatialObject* Find(const Fun_Runtime::Vec3* pPosition, float fRadius); // retail 82A17240
    cSpatialObject* FindAround(const Fun_Runtime::Vec3& position, float fRadius)
    {
        Fun_Runtime::Vec3 vPosition(position.m_Vector.x, position.m_Vector.y, position.m_Vector.z);
        return Find(&vPosition, fRadius);
    }
    cSpatialObject* Next();                                                  // retail 82A16D00
};

#endif // CSPATIALQUERY_H
