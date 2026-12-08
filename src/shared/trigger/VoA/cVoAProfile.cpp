// z:\rtw\depts\prog\libraries\shared\trigger\voa\cVoAProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cVoAProfile.h"

// retail 82B3BAB8: static initialiser registering the class with the RWS class factory (object 830CC9D1).
RWS_REGISTERCLASS(cVoAProfile, 0x18);

// retail 82D9D210
unsigned int cVoAProfile::ms_aUnknown[270];
