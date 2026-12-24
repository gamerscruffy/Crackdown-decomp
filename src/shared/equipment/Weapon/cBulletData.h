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
    // retail 8236A290 - PROVISIONAL name: narrows the wide name at +0x80 (max 99 chars) and looks it up in the bullet-name
    // map 8306BCD4; stores the slot index (or -1) at +0x9C.
    void ResolveSlotIndex();
    const char* RetName() const; // retail 82358308 (non-virtual here: the base chain is unmodelled)
};

#endif // CBULLETDATA_H
