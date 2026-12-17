// XL_cGamerTile.cpp (partial)
#include "live/XL_cGamerTile.h"

namespace Live
{

// retail 8243A0A8
cGamerTile::cGamerTile()
{
    m_Unknown08 = 0;
    m_Unknown30 = 0;
    m_Unknown34 = 0x100;
}

template class cSingleton<cGamerTile>; // retail 82458DF8

} // namespace Live
