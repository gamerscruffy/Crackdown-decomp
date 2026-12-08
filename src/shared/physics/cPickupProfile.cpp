// z:\rtw\depts\prog\libraries\shared\physics\cPickupProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cPickupProfile.h"

// retail 82B2C4B8: static initialiser registering the class with the RWS class factory (object 8309E251).
RWS_REGISTERCLASS(cPickupProfile, 0x18);

// retail 82D98F08
int cPickupProfile::ms_aEffectIds[7];
