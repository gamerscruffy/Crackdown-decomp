// z:\rtw\depts\prog\libraries\shared\gamemanager\rollit\cRollItGoalZone.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CROLLITGOALZONE_H
#define CROLLITGOALZONE_H

#include "rws/classfactory.h"

class cRollItGoalZone
{
public:
    const char* RetName() const; // retail 8238E870 (non-virtual here: the base chain is unmodelled)
    cRollItGoalZone(const RWS::CAttributePacket& attr); // retail 8238EF60
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8238E808
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 8238F100 (non-virtual here: the base chain is unmodelled)
};

#endif // CROLLITGOALZONE_H
