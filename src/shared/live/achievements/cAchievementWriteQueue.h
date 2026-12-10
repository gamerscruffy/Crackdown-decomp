// cAchievementWriteQueue.h (partial)
#ifndef CACHIEVEMENTWRITEQUEUE_H
#define CACHIEVEMENTWRITEQUEUE_H

#include "live/utility/XL_U_cSingleton.h"

namespace Live
{

// PROVISIONAL name: its constructor lies among the cAchievementWriteQueue.cpp path asserts
// Instance() is retail 82459568, constructor 8243F148, vtable -. Only the size is modelled.
class cAchievementWriteQueue : public cSingleton<cAchievementWriteQueue>
{
public:
    cAchievementWriteQueue(); // retail 8243F148 todo

    unsigned char m_Unknown04[0x128 - 4];
};

} // namespace Live

#endif
