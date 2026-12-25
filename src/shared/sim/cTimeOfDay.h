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
namespace SaveGame { class cSaveStream; class cLoadStream; }

class cScriptTypeRegistration;
class cTODNotification : public cScriptHost
{
public:
    // retail 825653B0. Builds the class descriptor on first use: class ID 1018, size 0x2C.
    static Fun_Runtime::cClass* StaticCreateClass();

    cTODNotification(unsigned int nUnknown1C, float fTime, bool bUnknown28); // retail 82565B00

    const Fun_Runtime::cClass& RetClass() const; // retail 82565018 (non-virtual here)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82565028 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 82565098 (non-virtual here; PROVISIONAL slot)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C639E8 PROVISIONAL name. Declared only.
    unsigned int RetID() const; // retail 825650A8 PROVISIONAL name: returns m_nID
    unsigned int RetUnknown1C() const; // retail 825650B0 PROVISIONAL name: returns m_nUnknown1C
    bool RetUnknown28() const; // retail 825650B8 PROVISIONAL name: returns m_bUnknown28
    bool operator<(const cTODNotification& rhs) const { return m_fTime < rhs.m_fTime; }
    bool Load(SaveGame::cLoadStream& stream); // retail 825671F8 PROVISIONAL name (reads m_fTime + m_nID; stream Read result returned)
    void Save(SaveGame::cSaveStream& stream) const; // retail 82567210 PROVISIONAL name (writes m_fTime + m_nID)

    unsigned int m_nUnknown1C;
    float m_fTime; // +0x20 PROVISIONAL name: the set's ordering key
    unsigned int m_nID; // +0x24 PROVISIONAL name: the argument of Ret/RemoveTimeOfDayEvent
    bool m_bUnknown28;
};

class cScriptTypeRegistration;
class cTimeOfDay
{
public:
    void Unknown82565230(); // retail 82565230 PROVISIONAL name: sets the byte at +0x50
    const Fun_Runtime::cClass& RetClass() const; // retail 825650C8 (non-virtual here)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 825650D8 (non-virtual here)
    const char* RetName() const; // retail 825651B0 (non-virtual here: the base chain is unmodelled)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 825651C0 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C63A0C PROVISIONAL name. Declared only.
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82565148
    // retail 82565458. Builds the class descriptor on first use: class ID 1017, size 0x90.
    static Fun_Runtime::cClass* StaticCreateClass();

    bool RemoveTimeOfDayEvent(unsigned int nID);                         // retail 825670C8 (script name)
    const cTODNotification* RetTimeOfDayEvent(unsigned int nID) const;   // retail 82567160 (script name)

    unsigned int AddTimeOfDayEvent(unsigned int nUnknown1C, float fTime, bool bUnknown28); // retail 82567018 (script name)
    void SetPhase(float fPhase);                                         // retail 82566D00 (script name)
    void Unknown82566E18(float fDelta);                                      // retail 82566E18 PROVISIONAL name
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 825665D8 (non-virtual here: the base chain is unmodelled)
    void Unknown82565218(bool bValue); // retail 82565218 PROVISIONAL name: stores (bValue == 0) at +0x50
    static cTimeOfDay* RetTimeOfDayManager(); // retail 822642E8 (script)
    float RetPhase() const; // retail 822642F8 (script name; body folded with other classes' float getters): m_fPhase
    bool IsNightTime() const; // retail 823A41A0 (script name): not (dawn < phase < dusk)
    bool Unknown82565240() const; // retail 82565240 PROVISIONAL name: byte at +0x50 == 0
    void OnDawn(); // retail 82566E28 PROVISIONAL name, declared only
    void OnDusk(); // retail 82566F20 PROVISIONAL name, declared only
    bool Unknown82567260(SaveGame::cLoadStream* pStream, unsigned int nIndex); // retail 82567260 PROVISIONAL name: reads the 8-byte entry nIndex of the array at +0x2C (counterpart of Virtual_080)
    void Virtual_080(SaveGame::cSaveStream* pStream, unsigned int nIndex); // retail 82567280 (vtable +0x80; non-virtual here: the base chain is unmodelled) PROVISIONAL name
    bool IsDaylight(float fPhase) const { return fPhase > m_fDawn && fPhase < m_fDusk; } // PROVISIONAL name

    unsigned char m_Unknown00[0x48];
    float m_fPhase;                 // +0x48 (CD1 offsets, see above)
    unsigned char m_Unknown4C[0x54 - 0x4C];
    float m_fDawn;                  // +0x54
    float m_fDusk;                  // +0x58
    unsigned char m_Unknown5C[0x80 - 0x5C];
    std::multiset<cTODNotification> m_Events; // +0x80
};

// retail 82DE4044: the time-of-day instance (defined in the legacy cDebugConsoleCommands4.cpp until cTimeOfDay.cpp
// owns it). Typed void* until the class layout is modelled.
extern void* g_pTimeOfDay;

#endif // SIM_CTIMEOFDAY_H
