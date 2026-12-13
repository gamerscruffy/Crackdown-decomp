// z:\rtw\depts\prog\libraries\shared\equipment\weapon\cBulletData.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CBULLETDATA_H
#define CBULLETDATA_H

#include "rws/classfactory.h"

class cBulletData
{
public:
    cBulletData(const RWS::CAttributePacket& attr); // retail 8236A0C0 (base chain unmodelled: raw stores)
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 8236A388 (base chain unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 823582A0
};

#endif // CBULLETDATA_H
