// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cDeviceIO.cpp
// Retail 8254F138..8254F348 (PARTIAL: the singleton accessors and cIORequestQueue::Add).
#include "savegame/xenon/SG_X_cDeviceIO.h"
#include "fundamental/Memory.h"

namespace SaveGame
{

cDeviceIO* cDeviceIO::RetInstance()
{
    static cDeviceIO* s_pInstance = new(eMem_System, __FILE__, 40) cDeviceIO;
    return s_pInstance;
}

cIORequestQueue* cIORequestQueue::RetInstance()
{
    static cIORequestQueue* s_pInstance = new(eMem_System, __FILE__, 103) cIORequestQueue;
    return s_pInstance;
}

cIORequestList::iterator cIORequestQueue::Add(cIORequest* p)
{
    m_Requests.push_back(p);
    return --m_Requests.end();
}

} // namespace SaveGame
