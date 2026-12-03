// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cDeviceIO.cpp
// Retail 8254F138..8254F208 (PARTIAL: only the singleton accessor).
#include "savegame/xenon/SG_X_cDeviceIO.h"
#include "fundamental/Memory.h"

namespace SaveGame
{

cDeviceIO* cDeviceIO::RetInstance()
{
    static cDeviceIO* s_pInstance = new(eMem_System, __FILE__, 40) cDeviceIO;
    return s_pInstance;
}

} // namespace SaveGame
