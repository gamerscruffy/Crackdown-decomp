// z:\rtw\depts\prog\libraries\shared\gamerenderer\cScreenCapture.h (part; MakeNew is defined inline here in retail, declared only until decompiled)
#ifndef CSCREENCAPTURE_H
#define CSCREENCAPTURE_H

#include "rws/classfactory.h"

class cScreenCapture
{
public:
    const char* RetName() const; // retail 823B05B0 (non-virtual here: the base chain is unmodelled)
    int SaveBMP(const char* pFileName); // retail 823B0B60 (PROVISIONAL name)
    cScreenCapture(); // retail 823B0EE8 (raw stores)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 823B0548
};

#endif // CSCREENCAPTURE_H
