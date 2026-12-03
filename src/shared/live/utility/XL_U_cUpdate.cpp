// Z:\RTW\Depts\Prog\Libraries\Shared\Live/Utility/XL_U_cUpdate.cpp
#include "live/utility/XL_U_cUpdate.h"

namespace Live
{

cUpdate::cUpdate()
{
    cUpdateManager::Instance().Add(this);
}

void cUpdateManager::Remove(cUpdate* pUpdate)
{
    for (std::list<cUpdate*, Fun_Runtime::cAllocator<cUpdate*, eMem_XboxLive> >::iterator it = m_Updates.begin();
         it != m_Updates.end(); ++it)
    {
        if (*it == pUpdate)
        {
            m_Updates.erase(it);
            m_bChanged = true;
            return;
        }
    }
}

} // namespace Live
