// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cSelectDevice.h
// Storage device selection (0x30 bytes, vtable 820C7DD4). Retail has no SG_X_cSelectDevice.cpp: the class lives
// in this header; its singleton accessor (retail 8254F088, built at line 40 of this file) and destructor
// (retail 82551938, deleting 825518D0) are emitted out of line by their users.
#ifndef SG_X_CSELECTDEVICE_H
#define SG_X_CSELECTDEVICE_H

#include "fundamental/Memory.h"

namespace SaveGame
{

class cSelectDevice
{
public:
    cSelectDevice() : m_bFlag04(false), m_nWord28(0), m_pBuffer(0) {}
    virtual ~cSelectDevice()
    {
        if (m_pBuffer)
        {
            delete m_pBuffer;
            m_pBuffer = 0;
        }
    }

    static cSelectDevice* RetInstance() // PROVISIONAL name
    {
        static cSelectDevice* s_pInstance = new(eMem_System, __FILE__, 40) cSelectDevice;
        return s_pInstance;
    }

    bool m_bFlag04;                      // +0x04 cleared when a save is found corrupt
    unsigned char m_Unknown05[0x28 - 0x05];
    unsigned int m_nWord28;              // +0x28
    unsigned char* m_pBuffer;            // +0x2C allocated with new
};

} // namespace SaveGame

#endif // SG_X_CSELECTDEVICE_H
