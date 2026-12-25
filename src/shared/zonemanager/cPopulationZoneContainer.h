// z:\rtw\depts\prog\libraries\shared\zonemanager\cPopulationZoneContainer.h (part)
#ifndef CPOPULATIONZONECONTAINER_H
#define CPOPULATIONZONECONTAINER_H

#include "zonemanager/cPopulationZone.h"

// The pool of population zones; only what MakeNew uses is modelled.
class cPopulationZoneContainer
{
public:
    void sub_826A4820(cPopulationZone* pZone); // retail 826A4820 (add zone to the 20x20 grid cells it overlaps)
    void sub_826A4B58(cPopulationZone* pZone); // retail 826A4B58 (remove zone from the grid cells)

    // PROVISIONAL name (inlined into cPopulationZone::MakeNew).
    cPopulationZone* NewZone(sZonePoint vMin, sZonePoint vMax)
    {
        if (m_nZones >= 32)
            return 0;
        cPopulationZone* pZone = &m_aZones[m_nZones++];
        pZone->m_vMin = vMin;
        pZone->m_vMax = vMax;
        sub_826A4820(pZone);
        return pZone;
    }

    unsigned char m_Unknown00[0xCE0];
    cPopulationZone m_aZones[32]; // +0x00CE0 PROVISIONAL names
    unsigned char m_nZones;       // +0x110E0
};

extern cPopulationZoneContainer* g_pPopulationZoneContainer; // retail 82DE44F8 (PROVISIONAL name)

#endif // CPOPULATIONZONECONTAINER_H
