// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cDevice.h
// Storage devices. cDevice itself (0x38 bytes, vtable 820C7DA8, singleton pointer 82DE3FB8 built at line 40 of
// SG_X_cDevice.cpp by retail 8254EA68) is not modelled yet.
#ifndef SG_X_CDEVICE_H
#define SG_X_CDEVICE_H

#include "savegame/xenon/SG_X_cPtr.h"
#include "savegame/xenon/SG_X_cFile.h"
#include "fundamental/cString.h"

namespace SaveGame
{

// PROVISIONAL name: the save file currently in use (singleton built at line 239 of SG_X_cDevice.cpp, 0x28 bytes).
// Releasing m_pFile drops the save after a corrupt read.
class cCurrentSave
{
public:
    cCurrentSave()
    {
        m_bFlag08 = false;
    }

    static cCurrentSave* RetInstance(); // retail 8254EFC8 PROVISIONAL name

    cPtr<cFile> m_pFile;          // +0x00
    bool m_bFlag08;               // +0x08
    Fun_Runtime::cString m_sName; // +0x0C
};

} // namespace SaveGame

#endif // SG_X_CDEVICE_H
