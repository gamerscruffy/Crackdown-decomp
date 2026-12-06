// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cMission.h (partial: only what callers touch)
#ifndef CMISSION_H
#define CMISSION_H

#include "fundamental/cRegisteredClass.h"

class cMission
{
public:
    static Fun_Runtime::cClass* StaticCreateClass(); // retail 82200820

    // FILLER EXCEPTION (user-approved, session 93): cMission's base chain (cBaseMission and up) is not modelled, so the
    // object is filler. Retail's 82159F78 calls IsA through the cRegisteredClass subobject at +0x14 (PROVISIONAL name).
    Fun_Runtime::cRegisteredClass& Registered() { return *reinterpret_cast<Fun_Runtime::cRegisteredClass*>(m_Unknown00 + 0x14); }
    unsigned char m_Unknown00[0xD0];
};

extern Fun_Runtime::cClass* g_pClass_cMission; // retail 82E07328 PROVISIONAL name

#endif // CMISSION_H
