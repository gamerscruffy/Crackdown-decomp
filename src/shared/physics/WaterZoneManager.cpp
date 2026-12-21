// WaterZoneManager.cpp - z:\rtw\depts\prog\libraries\shared\physics\WaterZoneManager.cpp
// Names are PROVISIONAL.
#include "fundamental/Memory.h"
#include "WaterZoneManager.h"
#include "PhysicsDefaults.h"
#include <string.h>
#include <new>

extern char Glob_820B3950[]; // vtable

// retail 824EBED8
void WaterZoneManager_Create_824EBED8()
{
    sWaterZoneManager* p = (sWaterZoneManager*)new((eMemType)5, "z:\\rtw\\depts\\prog\\libraries\\shared\\physics\\WaterZoneManager.cpp", 0x10) char[0x360];
    if (p)
    {
        p->m_pVtbl = Glob_820B3950;
        p->m_afUnknown340[0] = 0.0f;
        p->m_afUnknown340[1] = 0.0f;
        p->m_afUnknown340[2] = 0.0f;
        memset(p->m_apZones, 0, sizeof(p->m_apZones));
        p->m_nZones = 0;
        memset(p->m_apUnknown1A0, 0, sizeof(p->m_apUnknown1A0));
        p->m_nUnknown330 = 0;
        g_pWaterZoneManager_82DE3F28 = p;
        float f = g_Unknown82C626B0.m_fUnknown10;
        p->m_afUnknown340[0] = f;
        p->m_afUnknown340[1] = f;
        p->m_afUnknown340[2] = f;
        p->m_fUnknown350 = -g_Unknown82C626B0.m_fUnknown14;
    }
    else
        g_pWaterZoneManager_82DE3F28 = 0;
}
