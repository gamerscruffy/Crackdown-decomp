// z:\rtw\depts\prog\libraries\shared\sim\cTimeOfDay.h (part). Retail class size 0x90 (class ID 1017). CD2's cTimeOfDay
// derives from CAttributeHandler, CEventHandler, cScriptHost, cDebugPageHandler, cLoadSaveObject, cReplicatedClass and
// cNetRoleObject; that base chain isn't modelled yet, so no data members are declared. Fields read through
// g_pTimeOfDay by other modules (CD1 offsets): +0x48 m_fPhase, +0x50 m_bActive, +0x54 m_fDawn, +0x58 m_fDusk.
#ifndef SIM_CTIMEOFDAY_H
#define SIM_CTIMEOFDAY_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "script/cScriptHost.h"
#include <set>

// A scripted time-of-day event, kept in cTimeOfDay's set ordered by time (0x2C bytes).
class cTODNotification : public cScriptHost
{
public:
    // retail 825653B0. Builds the class descriptor on first use: class ID 1018, size 0x2C.
    static Fun_Runtime::cClass* StaticCreateClass();

    bool operator<(const cTODNotification& rhs) const { return m_fTime < rhs.m_fTime; }

    unsigned int m_nUnknown1C;
    float m_fTime; // +0x20 PROVISIONAL name: the set's ordering key
    unsigned int m_nID; // +0x24 PROVISIONAL name: the argument of Ret/RemoveTimeOfDayEvent
    unsigned int m_nUnknown28;
};

class cTimeOfDay
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82565148
    // retail 82565458. Builds the class descriptor on first use: class ID 1017, size 0x90.
    static Fun_Runtime::cClass* StaticCreateClass();

    bool RemoveTimeOfDayEvent(unsigned int nID);                         // retail 825670C8 (script name)
    const cTODNotification* RetTimeOfDayEvent(unsigned int nID) const;   // retail 82567160 (script name)

    unsigned char m_Unknown00[0x80];
    std::set<cTODNotification> m_Events; // +0x80
};

// retail 82DE4044: the time-of-day instance (defined in the legacy cDebugConsoleCommands4.cpp until cTimeOfDay.cpp
// owns it). Typed void* until the class layout is modelled.
extern void* g_pTimeOfDay;

#endif // SIM_CTIMEOFDAY_H
