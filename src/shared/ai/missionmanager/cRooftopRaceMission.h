// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRooftopRaceMission.h (partial: size from retail's class descriptor)
#ifndef CROOFTOPRACEMISSION_H
#define CROOFTOPRACEMISSION_H

#include "ai/missionmanager/cMission.h"

class cRooftopRaceMission : public cMission
{
public:
    // retail 82207FA8. Builds the class descriptor on first use: class ID 1031, size 0x180.
    static Fun_Runtime::cClass* StaticCreateClass();

    cRooftopRaceMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName, int n5, int n6); // retail 822084E0 (not decompiled yet)

    unsigned char m_Unknown0D0[0x180 - 0xD0];
};

#endif // CROOFTOPRACEMISSION_H
