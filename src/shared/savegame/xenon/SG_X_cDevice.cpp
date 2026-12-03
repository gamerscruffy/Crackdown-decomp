// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cDevice.cpp
// Retail 8254EA68..8254EFC8 (PARTIAL: only cCurrentSave's singleton accessor).
#include "savegame/xenon/SG_X_cDevice.h"
#include "fundamental/Memory.h"

namespace SaveGame
{

cCurrentSave* cCurrentSave::RetInstance()
{
    static cCurrentSave* s_pInstance = new(eMem_System, __FILE__, 239) cCurrentSave;
    return s_pInstance;
}

} // namespace SaveGame
