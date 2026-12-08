// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cCheckPointMissionProfile.cpp (part: only the RWS class registration so far; which .cpp registers it is a guess)
#include "cCheckPointMissionProfile.h"

int cCheckPointMissionProfile::ms_aEffectIds[4]; // retail 82D333A4

// retail 82B0E310: static initialiser registering the class with the RWS class factory (object 82E07350).
RWS_REGISTERCLASS(cCheckPointMissionProfile, 0x18);
