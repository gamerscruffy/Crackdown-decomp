// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeManager.h (part)
// cAmbientCrimeManager: cNonGameBase-derived (constructor 821F7C80, destructor 821F7E20; layout not modelled). Its
// script library (exposure 821F77D0) works on name-keyed records held in static lists (82E03CA0..). Only the
// static functions called from the crime instance are declared so far.
#ifndef AI_CAMBIENTCRIMEMANAGER_H
#define AI_CAMBIENTCRIMEMANAGER_H

#include "cAmbientCrimeInstanceInfo.h"

class cAmbientCrimeManager
{
public:
    static void SetHasEnded(const char* pName); // retail 821F83E8 (script name "SetHasEnded")
    // retail 821F84C0 (no .pdata). PROVISIONAL name: the record named pName.
    static cAmbientCrimeInstanceInfo* RetInstanceInfo(const char* pName);
};

#endif // AI_CAMBIENTCRIMEMANAGER_H
