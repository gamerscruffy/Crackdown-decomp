// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRooftopRaceMission.h (partial: size from retail's class descriptor)
#ifndef CROOFTOPRACEMISSION_H
#define CROOFTOPRACEMISSION_H

#include "ai/missionmanager/cMission.h"
#include "fundamental/Vector.h"

class cScriptTypeRegistration;
class cRooftopRaceMission : public cMission
{
public:
    // retail 82207FA8. Builds the class descriptor on first use: class ID 1031, size 0x180.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821FECC0 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FECD0 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821FED40 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADF04 PROVISIONAL name. Declared only.

    cRooftopRaceMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName, int n5, int n6); // retail 822084E0

    void InitRace();                                                      // retail 82208908
    void UpdateRace();                                                    // retail 82208E90 PROVISIONAL name (no direct callers: virtual in retail)

    void Virtual_80(); // retail 8220A198: vtable slot 32 (+0x80), PROVISIONAL name (non-virtual here: the base chain is unmodelled)
    Fun_Runtime::Vec3 RetStartingLinePosition(); // retail 82209488 (script; hidden return pointer)
    void SetMinimumAgilityLevel(int nLevel) const;                        // retail 8220BEF0 (script name)

    unsigned char m_Unknown0D0[0xDC - 0xD0];
    unsigned char m_Unknown0DC[0x180 - 0xDC];
};

#endif // CROOFTOPRACEMISSION_H
