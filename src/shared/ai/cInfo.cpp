// z:\rtw\depts\prog\libraries\shared\ai\cInfo.cpp (part: only the RWS class registration so far)
#include "rws/classfactory.h"

class cInfo
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8215A4F0
};

// retail 82AFC858: static initialiser registering the class with the RWS class factory (object 82DEC6E6).
RWS_REGISTERCLASS(cInfo, 0x30);
