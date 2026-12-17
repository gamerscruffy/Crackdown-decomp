// XL_cGamerTile.h (partial)
#ifndef CGAMERTILE_H
#define CGAMERTILE_H

#include "live/utility/XL_U_cSingleton.h"
#include "live/utility/XL_U_cUpdate.h"
#include <list>
#include <map>

namespace Live
{

// PROVISIONAL names: the tile map's value and the object holding it (a cUpdate with a std::map base, vtable 820ACB3C).
struct sGamerTileEntry
{
    unsigned char m_Unknown00[0x18];
};

class cGamerTileMap : public std::map<int, sGamerTileEntry, std::less<int>,
                                      Fun_Runtime::cAllocator<std::pair<const int, sGamerTileEntry>, eMem_XboxLive> >,
                      public cUpdate
{
public:
    cGamerTileMap() { m_Unknown10 = 0; }
    virtual void Update(); // declared only

    unsigned int m_Unknown10;
};

// PROVISIONAL name: its constructor and virtuals lead into the XL_cGamerTile.cpp path asserts
// Instance() is retail 82458DF8, constructor 8243A0A8, vtable 820ACB48. Member names PROVISIONAL.
class cGamerTile : public cSingleton<cGamerTile>, public cUpdate
{
public:
    cGamerTile(); // retail 8243A0A8
    virtual void Update(); // declared only

    unsigned int m_Unknown08;
    cGamerTileMap m_Map;                                                     // +0x0C
    std::list<int, Fun_Runtime::cAllocator<int, eMem_XboxLive> > m_List20;   // +0x20
    unsigned int m_Unknown2C;
    unsigned int m_Unknown30;
    unsigned int m_Unknown34;
    unsigned char m_Unknown38[0x58 - 0x38];
};

typedef char cGamerTile_SizeCheck[sizeof(cGamerTile) == 0x58 ? 1 : -1];

} // namespace Live

#endif
