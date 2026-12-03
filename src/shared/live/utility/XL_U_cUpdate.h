// Z:\RTW\Depts\Prog\Libraries\Shared\Live/Utility/XL_U_cUpdate.h
// cUpdate (vtable 820AC9CC: destructor, pure Update) registers itself with the update manager for its lifetime;
// Live classes inherit it virtually.
#ifndef XL_U_CUPDATE_H
#define XL_U_CUPDATE_H

#include "live/utility/XL_U_cSingleton.h"
#include "fundamental/Memory.h"
#include <list>

namespace Live
{

class cUpdate;

// PROVISIONAL name: the 0x14-byte singleton (vtable 820AC9D4) holding every live cUpdate.
class cUpdateManager : public cSingleton<cUpdateManager> // Instance() is retail 82458778
{
public:
    cUpdateManager()
    {
        m_bChanged = false;
    }
    virtual ~cUpdateManager() {} // retail 8243C3F0 (deleting)

    void Add(cUpdate* pUpdate)
    {
        m_bChanged = true;
        m_Updates.push_back(pUpdate);
    }
    void Remove(cUpdate* pUpdate); // retail 8243C460 PROVISIONAL name

    std::list<cUpdate*, Fun_Runtime::cAllocator<cUpdate*, eMem_XboxLive> > m_Updates; // +0x04 PROVISIONAL name
    bool m_bChanged; // +0x10 PROVISIONAL name: set on every Add/Remove
};

class cUpdate
{
public:
    cUpdate(); // retail 8243C318
    virtual ~cUpdate() // retail 8243C378 (deleting)
    {
        cUpdateManager::Instance().Remove(this);
    }
    virtual void Update() = 0;
};

} // namespace Live

#endif
