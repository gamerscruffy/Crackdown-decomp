// z:\rtw\depts\prog\libraries\shared\zonemanager\cZone.h (part)
#ifndef CZONE_H
#define CZONE_H

#include "fundamental/cClass.h"

class cZone
{
public:
    // retail 826A3818. Builds the class descriptor on first use: class ID 1041, size 0x38.
    static Fun_Runtime::cClass* StaticCreateClass();

    unsigned char m_Unknown00[0x38];
};

#endif // CZONE_H
