// z:\rtw\depts\prog\libraries\shared\live\achievements\cAchievementAndLeaderBoardInfoHandler.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CACHIEVEMENTANDLEADERBOARDINFOHANDLER_H
#define CACHIEVEMENTANDLEADERBOARDINFOHANDLER_H

#include "rws/classfactory.h"

class cAchievementAndLeaderBoardInfoHandler
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82442800
    const char* RetName() const; // retail 82442890 (non-virtual here: base chain unmodelled)
};

#endif // CACHIEVEMENTANDLEADERBOARDINFOHANDLER_H
