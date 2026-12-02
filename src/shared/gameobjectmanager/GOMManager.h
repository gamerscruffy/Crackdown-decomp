// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\GOMManager.h (Burn path; only what decompiled code needs)
// GOM::cGameObjectManager (Burn: derives RWS::CEventHandler). The global pointer is named in retail's assert
// string L"GOM::g_pGameObjectManager".
#ifndef GOMMANAGER_H
#define GOMMANAGER_H

namespace GOM
{

class cObjectPrototype;

class cGameObjectManager
{
public:
    void RegisterPrototype(cObjectPrototype* pPrototype); // retail 823918F0
};

extern cGameObjectManager* g_pGameObjectManager; // retail 82DE267C

} // namespace GOM

#endif // GOMMANAGER_H
