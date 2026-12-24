// z:\rtw\depts\prog\libraries\shared\e3_collisionbarrier\cDemoSettings.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cDemoSettings.h"

// retail 823508E8 (no .pdata)
const char* cDemoSettings::RetName() const
{
    return "cDemoSettings";
}

// retail 82B1B438: static initialiser registering the class with the RWS class factory (object 83066788).
RWS_REGISTERCLASS(cDemoSettings, 0x18);
