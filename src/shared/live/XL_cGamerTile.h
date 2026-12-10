// XL_cGamerTile.h (partial)
#ifndef CGAMERTILE_H
#define CGAMERTILE_H

#include "live/utility/XL_U_cSingleton.h"

namespace Live
{

// PROVISIONAL name: its constructor and virtuals lead into the XL_cGamerTile.cpp path asserts
// Instance() is retail 82458DF8, constructor 8243A0A8, vtable 820ACB48. Only the size is modelled.
class cGamerTile : public cSingleton<cGamerTile>
{
public:
    cGamerTile(); // retail 8243A0A8 todo

    unsigned char m_Unknown04[0x58 - 4];
};

} // namespace Live

#endif
