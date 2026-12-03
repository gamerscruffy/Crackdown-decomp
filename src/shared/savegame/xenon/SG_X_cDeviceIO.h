// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cDeviceIO.h
// Save game device I/O state (8 bytes). Class name from the file: the singleton built at line 40 of
// SG_X_cDeviceIO.cpp is taken to be the file's own class (same as cDevice and cSelectDevice); PROVISIONAL.
// The file's second singleton (built at line 103) is the I/O request queue.
#ifndef SG_X_CDEVICEIO_H
#define SG_X_CDEVICEIO_H

#include <xtl.h>
#include "savegame/xenon/SG_X_cSelectDevice.h"
#include "savegame/xenon/SG_X_cDevice.h"
#include "savegame/xenon/SG_X_cIORequest.h"
#include "fundamental/cMultiThreadingLock.h"

namespace SaveGame
{

// PROVISIONAL name: the queue of pending I/O requests (0x30 bytes).
class cIORequestQueue
{
public:
    cIORequestQueue() { m_nWord20 = 0; }

    static cIORequestQueue* RetInstance();       // retail 8254F208 PROVISIONAL name
    cIORequestList::iterator Add(cIORequest* p); // retail 8254F2F0 PROVISIONAL name

    Fun_Runtime::cMutex m_Mutex; // +0x00
    int m_nWord20;               // +0x20 meaning unknown
    cIORequestList m_Requests;   // +0x24
};

class cDeviceIO
{
public:
    cDeviceIO() : m_bFlag04(false), m_bFlag05(false), m_bFlag06(false)
    {
        m_hListener = XNotifyCreateListener(XNOTIFY_SYSTEM);
    }

    static cDeviceIO* RetInstance(); // retail 8254F138 PROVISIONAL name
    // PROVISIONAL name. Inlined wherever a save is found corrupt: drops the current save and the device
    // selection and flags the device I/O.
    static void SignalCorruptSave();

    HANDLE m_hListener; // +0x00 system notification listener
    // The corrupt-save path (cLoadStream::Read/EndChunk) sets +4 and +5; meanings unknown.
    bool m_bFlag04;     // +0x04
    bool m_bFlag05;     // +0x05
    bool m_bFlag06;     // +0x06
};

inline void cDeviceIO::SignalCorruptSave()
{
    cDeviceIO* pDeviceIO = RetInstance();
    cSelectDevice::RetInstance()->m_bFlag04 = false;
    cCurrentSave::RetInstance()->m_pFile = 0;
    pDeviceIO->m_bFlag05 = true;
    pDeviceIO->m_bFlag04 = true;
}

} // namespace SaveGame

#endif // SG_X_CDEVICEIO_H
