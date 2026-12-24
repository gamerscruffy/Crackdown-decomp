// \Rtw\Depts\Prog\Libraries\Shared\SaveGame\Xenon\SG_X_cDLC.cpp
// Retail 82553D98..8255436C (cContentFileIterator<XCONTENTTYPE_SAVEDGAME>::Skip 82553D10 is placed just before it).
#include "savegame/xenon/SG_X_cDLC.h"
#include "fundamental/cFile.h"
#include <stdlib.h>

namespace SaveGame
{

template void cContentFileIterator<XCONTENTTYPE_SAVEDGAME>::Skip(); // retail 82553D10

typedef cContentFileIterator<XCONTENTTYPE_MARKETPLACE> cPackageIterator;
template void cContentFileIterator<XCONTENTTYPE_MARKETPLACE>::Skip(); // retail 82554370

cDLC* cDLC::ms_pInstance = 0;

cDLC* cDLC::RetInstance()
{
    if (!ms_pInstance)
        ms_pInstance = new(eMem_System, __FILE__, 38) cDLC;
    return ms_pInstance;
}

void cDLC::OnDevicesEnumerated()
{
    m_bOpening = true;
    for (cPackageIterator it(cDeviceManager::RetDevice()->m_Files.begin());
         it != cPackageIterator(cDeviceManager::RetDevice()->m_Files.end()); ++it)
    {
        it->Open();
    }
}

bool cDLC::IsReady()
{
    if (!cDeviceManager::RetDevice()->m_bFlag24)
        return false;
    if (m_bOpening)
    {
        for (cPackageIterator it(cDeviceManager::RetDevice()->m_Files.begin());
             it != cPackageIterator(cDeviceManager::RetDevice()->m_Files.end()); ++it)
        {
            if (!it->IsOpen() && !it->m_bFlag145)
                return false;
        }
        m_bOpening = false;
    }
    return true;
}

unsigned int cDLC::RetCapabilities()
{
    unsigned int nCapabilities = 0;
    for (cPackageIterator it(cDeviceManager::RetDevice()->m_Files.begin());
         it != cPackageIterator(cDeviceManager::RetDevice()->m_Files.end()); ++it)
    {
        if (it->IsOpen())
        {
            Fun_Runtime::cFile file;
            if (file.Open((Fun_Runtime::cString(it->GetPath()) + L"Capabilities.txt").c_str(), GENERIC_READ, 0,
                          Fun_Runtime::eByteOrder_Native))
            {
                Fun_Runtime::cString text;
                while (!file.IsEOF_Inlined())
                    text.push_back(file.ReadChar());
                nCapabilities |= wcstoul(text.c_str(), NULL, 0);
            }
        }
    }
    return nCapabilities;
}

} // namespace SaveGame
