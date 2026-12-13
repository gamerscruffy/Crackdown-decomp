// z:\rtw\depts\prog\libraries\shared\gamemanager\jammergame\cJammerZone.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CJAMMERZONE_H
#define CJAMMERZONE_H

#include "rws/classfactory.h"

class cJammerZone
{
public:
    cJammerZone(const RWS::CAttributePacket& attr); // retail 8238E078
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8238D7D0
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 8238E230 (non-virtual here: the base chain is unmodelled)
};

#endif // CJAMMERZONE_H
