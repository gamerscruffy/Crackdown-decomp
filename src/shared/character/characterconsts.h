// z:\rtw\depts\prog\libraries\shared\character\characterconsts.h (name from the Crackdown 2 decomp's
// include/CHARACTER/characterconsts.h, which declares the same header-static generator). Every including TU gets
// its own cRandGen and an 84-byte dynamic initialiser (e.g. 82AF87F0: inline cRandGen() Create/Register + atexit).
#ifndef CHARACTER_CHARACTERCONSTS_H
#define CHARACTER_CHARACTERCONSTS_H

#include "fundamental/cRandGen.h"

namespace CHARACTER
{
    static cRandGen gRandGen;
}

#endif // CHARACTER_CHARACTERCONSTS_H
