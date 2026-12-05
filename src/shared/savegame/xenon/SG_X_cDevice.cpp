// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cDevice.cpp
// Retail 8254EA68..8254F088.
#include "savegame/xenon/SG_X_cDevice.h"
#include "savegame/xenon/SG_X_cIORequest.h"
#include "savegame/xenon/SG_X_cDeviceIO.h"
#include "live/XL_cPlayer.h"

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

void cDevice::Enumerate(DWORD dwContentType, cDeviceListener* pListener)
{
    if (Live::cLocalPlayer::Instance().SignIn() == Live::cLocalPlayer::eSignIn_None)
    {
        m_Files.clear();
        m_bFlag24 = true;
        if (pListener)
        {
            pListener->OnDevicesEnumerated();
        }
        return;
    }

    m_bFlag24 = false;
    m_Listeners.push_back(pListener);
    cEnumerateDevicesRequest* pRequest = new(eMem_System, __FILE__, 75) cEnumerateDevicesRequest(this, dwContentType);
    m_PendingRequests.push_back(cIORequestQueue::RetInstance()->Add(pRequest));
}

cPtr<cFile> cDevice::CreateSave(XCONTENTDEVICEID deviceId, const Fun_Runtime::cString& displayName)
{
    m_Files.push_back(cPtr<cFile>(new(eMem_System, __FILE__, 207) cFile(deviceId, displayName, "Crackdown.sav")));
    if (Live::cLocalPlayer::Instance().SignIn() != Live::cLocalPlayer::eSignIn_None)
    {
        cCreateContainerRequest* pRequest = new(eMem_System, __FILE__, 211) cCreateContainerRequest(m_Files.back());
        m_PendingRequests.push_back(cIORequestQueue::RetInstance()->Add(pRequest));
    }
    return m_Files.back();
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
