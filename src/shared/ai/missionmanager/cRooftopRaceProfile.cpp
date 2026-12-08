// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRooftopRaceProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cRooftopRaceProfile.h"

int cRooftopRaceProfile::ms_aEffectIds[10]; // retail 82D335D8
float cRooftopRaceProfile::ms_fUnknown;      // retail 82D333D4

// retail 82B0DFB0: static initialiser registering the class with the RWS class factory (object 82E07341).
RWS_REGISTERCLASS(cRooftopRaceProfile, 0x18);
