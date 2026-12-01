// z:\rtw\depts\prog\libraries\shared\character\cGameDamageProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "cGameDamageProfile.h"

// retail 82B151E8: static initialiser registering the class with the RWS class factory (object 82E52AB0).
RWS_REGISTERCLASS(cGameDamageProfile, 0x88);
