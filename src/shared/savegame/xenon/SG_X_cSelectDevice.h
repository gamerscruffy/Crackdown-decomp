// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cSelectDevice.h
// Storage device selection (0x30 bytes, vtable 820C7DD4). Retail has no SG_X_cSelectDevice.cpp: the class lives
// in this header; its singleton accessor (retail 8254F088, built at line 40 of this file) and destructor
// (retail 82551938, deleting 825518D0) are emitted out of line by their users. Update (retail 82551998) sits in
// SG_X_cIORequest.cpp's address range and is written there. Not written yet: the device selector UI step
// (retail 82551A88, state 1), which first polls an unidentified Live singleton (retail 824593D8, vtable 820ACBC8).
#ifndef SG_X_CSELECTDEVICE_H
#define SG_X_CSELECTDEVICE_H

#include <xtl.h>
#include "fundamental/Memory.h"
#include "live/utility/XL_U_cUpdate.h"

namespace Live
{

// PROVISIONAL name (class and member): the unidentified 0x18-byte Live singleton (accessor retail 824593D8, vtable
// 820ACBC8) that owns an XNOTIFY_SYSTEM listener. Only what ShowSelector uses is declared.
class cSystemListener : public cSingleton<cSystemListener>, public virtual cUpdate
{
public:
    __forceinline cSystemListener()
    {
        m_hNotification = XNotifyCreateListener(XNOTIFY_SYSTEM);
        m_bUIShowing = false;
    }
    virtual ~cSystemListener();
    virtual void Update(); // declared only

    HANDLE m_hNotification; // +0x08
    bool m_bUIShowing;      // +0x0C PROVISIONAL name: the selector waits while set
};

} // namespace Live

namespace SaveGame
{

// PROVISIONAL name (class and methods): told how a device selection ended. Deleted without a virtual destructor
// (cSelectDevice's destructor frees it as plain memory).
class cSelectDeviceListener
{
public:
    virtual void OnDeviceSelected() = 0; // slot 0
    virtual void OnSelectFailed() = 0;   // slot 1
};

class cSelectDevice
{
public:
    cSelectDevice() : m_bFlag04(false), m_nState(0), m_pListener(0) {}
    virtual ~cSelectDevice()
    {
        if (m_pListener)
        {
            delete m_pListener;
            m_pListener = 0;
        }
    }

    static cSelectDevice* RetInstance() // PROVISIONAL name
    {
        static cSelectDevice* s_pInstance = new(eMem_System, __FILE__, 40) cSelectDevice;
        return s_pInstance;
    }

    // PROVISIONAL name: waits for the device selector UI (state 2) and reports the outcome.
    void Update(); // retail 82551998
    void ShowSelector(); // retail 82551A88 PROVISIONAL name: opens XShowDeviceSelectorUI

    bool m_bFlag04;                      // +0x04 set once a device was chosen; cleared when a save is found corrupt
    XCONTENTDEVICEID m_DeviceID;         // +0x08 PROVISIONAL name: filled by XShowDeviceSelectorUI
    XOVERLAPPED m_Overlapped;            // +0x0C
    unsigned int m_nState;               // +0x28 PROVISIONAL name: 0 = idle, 1 = show the selector, 2 = wait for it
    cSelectDeviceListener* m_pListener;  // +0x2C PROVISIONAL name
};

} // namespace SaveGame

#endif // SG_X_CSELECTDEVICE_H
