#ifndef WATERZONEMANAGER_H
#define WATERZONEMANAGER_H

class cWaterZone;

struct sWaterZoneManager // PROVISIONAL name; 0x360 bytes
{
    void* m_pVtbl;                    // +0x000
    unsigned char m_Unknown04[0x10 - 4];
    cWaterZone* m_apZones[100];       // +0x010
    void* m_apUnknown1A0[100];        // +0x1a0
    int m_nUnknown330;                // +0x330
    unsigned char m_Unknown334[0x340 - 0x334];
    float m_afUnknown340[4];          // +0x340
    float m_fUnknown350;              // +0x350
    int m_nZones;                     // +0x354
    unsigned char m_Unknown358[0x360 - 0x358];
};
extern sWaterZoneManager* g_pWaterZoneManager_82DE3F28; // retail 82DE3F28 (PROVISIONAL name)

#endif
