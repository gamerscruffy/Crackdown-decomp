// z:\rtw\depts\prog\libraries\shared\live\achievements\cAchievementAndLeaderBoardInfoHandler.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "physics/vehiclepartnames.h" // header statics: this TU's initialiser run includes them
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "core/datadrive.h" // header statics: this TU's initialiser run includes them
#include "cAchievementAndLeaderBoardInfoHandler.h"

// retail 82B26840: static initialiser registering the class with the RWS class factory (object 8308A7E8).
RWS_REGISTERCLASS(cAchievementAndLeaderBoardInfoHandler, 0x18);
