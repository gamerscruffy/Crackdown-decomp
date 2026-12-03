// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cDevice.cpp
// Retail 8254EA68..8254F088 (PARTIAL: 8254ECD8 and 8254EDC8 need the Live player singleton 823C65A0).
#include "savegame/xenon/SG_X_cDevice.h"

namespace SaveGame
{

cDevice* cDeviceManager::ms_pDevice = 0;

cDevice* cDeviceManager::RetDevice()
{
    if (!ms_pDevice)
    {
        ms_pDevice = new(eMem_System, __FILE__, 40) cDevice;
    }
    return ms_pDevice;
}

void cDeviceManager::DestroyDevice()
{
    if (ms_pDevice)
    {
        delete ms_pDevice;
        ms_pDevice = 0;
    }
}

cDevice::~cDevice()
{
    for (std::vector<cPtr<cFile>, Fun_Runtime::cAllocator<cPtr<cFile>, eMem_System> >::iterator it = m_Files.begin();
         it != m_Files.end(); ++it)
    {
        (*it)->Close();
    }
}

cDeviceManager* cDeviceManager::RetInstance()
{
    static cDeviceManager* s_pInstance = new(eMem_System, __FILE__, 218) cDeviceManager;
    return s_pInstance;
}

cCurrentSave* cCurrentSave::RetInstance()
{
    static cCurrentSave* s_pInstance = new(eMem_System, __FILE__, 239) cCurrentSave;
    return s_pInstance;
}

} // namespace SaveGame
