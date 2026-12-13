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

class cPopulationZone : public cZone
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 826A3180
    // retail 826A2B08. Builds the class descriptor on first use: class ID 1043, size 0x820.
    static Fun_Runtime::cClass* StaticCreateClass();

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 826A3088
    void SetupCivPedestrian(unsigned char nSetup, unsigned char nType, float fChance, const char* pName); // retail 826A3450 (script name)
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
