// z:\rtw\depts\prog\libraries\shared\zonemanager\cPopulationZone.h (part)
#ifndef CPOPULATIONZONE_H
#define CPOPULATIONZONE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "zonemanager/cZone.h"
#include "fundamental/cClass.h"
#include "gangmanager/cGangInfo.h" // sGangCivilianTypes, sGangEnforcerSetup

// An x/z point, copied as 16 bytes. PROVISIONAL name.
struct __declspec(align(16)) sZonePoint
{
    sZonePoint() {}
    sZonePoint(float fX, float fZ) : x(fX), y(fZ) {}
    float x, y;
};

class cScriptTypeRegistration;
class cPopulationZone : public cZone
{
public:
    void Unknown826A3410(cGangInfo* pGang); // retail 826A3410 PROVISIONAL name: stores pGang in m_pGangInControl (+0x58) and, while +0x54 is unset, there too
    void Unknown826A3428(cGangInfo* pGang); // retail 826A3428 PROVISIONAL name: stores pGang at +0x54 and, while +0x58 (m_pGangInControl) is unset, there too
    static const char* Unknown826A2A50(); // retail 826A2A50 PROVISIONAL name: the exposed enum type name "ePopTOD"
    void Unknown826A3440(int nBase); // retail 826A3440 PROVISIONAL name: stores nBase + 0x148 at +0x5C
    const char* RetName() const; // retail 826A29B0 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 826A3180
    // retail 826A2B08. Builds the class descriptor on first use: class ID 1043, size 0x820.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 826A29C0 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 826A29D0 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 826A2A40 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82CFE278 PROVISIONAL name. Declared only.

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 826A3088
    void SetupCivPedestrian(unsigned char nSetup, unsigned char nType, float fChance, const char* pName); // retail 826A3450 (script name)
    void ResetSetups(); // retail 826A3740 (PROVISIONAL name): clears the civilian type pointer and both setups' pedestrian/vehicle counts
    void SetupCivVehicle(unsigned char nSetup, unsigned char nType, float fChance, const char* pName);    // retail 826A35C0 (script name)

    Fun_Runtime::cStringc m_Name;         // +0x34 PROVISIONAL name
    unsigned char m_Unknown50[0x58 - 0x50];
    cGangInfo* m_pGangInControl;          // +0x58 PROVISIONAL names
    sGangCivilianTypes* m_pCivilianTypes; // +0x5C
    sGangEnforcerSetup m_aSetups[2];      // +0x60
    sZonePoint m_vMin;                    // +0x7F0 PROVISIONAL names: the zone's extents in x/z
    sZonePoint m_vMax;                    // +0x800
    unsigned char m_Unknown810[0x820 - 0x810];
};

#endif // CPOPULATIONZONE_H
