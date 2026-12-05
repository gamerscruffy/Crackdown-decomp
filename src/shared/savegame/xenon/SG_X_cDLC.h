// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cDLC.h
// PROVISIONAL name (class and methods, from SG_X_cDLC.cpp): downloadable content. Once the device has listed its
// content (8 bytes, vtable 820C7E44), every marketplace package is opened; IsReady reports when that has finished.
#ifndef SG_X_CDLC_H
#define SG_X_CDLC_H

#include "savegame/xenon/SG_X_cDevice.h"

namespace SaveGame
{

class cDLC : public cDeviceListener
{
public:
    cDLC() : m_bFlag04(false), m_bOpening(true) {}

    static cDLC* RetInstance(); // retail 82553D98 PROVISIONAL name

    virtual void OnDevicesEnumerated(); // retail 82553E68: opens every marketplace package
    bool IsReady();                     // retail 82553F30 PROVISIONAL name
    // PROVISIONAL name: ORs together the number in each open package's Capabilities.txt.
    unsigned int RetCapabilities();     // retail 82554058

    static cDLC* ms_pInstance; // retail 82DE3FBC

    bool m_bFlag04;  // +0x04
    bool m_bOpening; // +0x05 PROVISIONAL name: packages opened, not all of them open yet
};

} // namespace SaveGame

#endif // SG_X_CDLC_H
