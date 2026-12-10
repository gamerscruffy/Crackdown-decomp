// cAchievementReadQueue.h (partial)
#ifndef CACHIEVEMENTREADQUEUE_H
#define CACHIEVEMENTREADQUEUE_H

#include "live/utility/XL_U_cSingleton.h"

namespace Live
{

// PROVISIONAL name: its constructor lies among the cAchievementReadQueue.cpp path asserts
// Instance() is retail 82211A68, constructor 82440D38, vtable -. Only the size is modelled.
class cAchievementReadQueue : public cSingleton<cAchievementReadQueue>
{
public:
    cAchievementReadQueue(); // retail 82440D38 todo

    unsigned char m_Unknown04[0x15F8 - 4];
};

} // namespace Live

#endif
