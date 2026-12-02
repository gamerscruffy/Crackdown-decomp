// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\GOMManager.h (Burn path; only what decompiled code needs)
// GOM::cGameObjectManager (Burn: derives RWS::CEventHandler). The global pointer is named in retail's assert
// string L"GOM::g_pGameObjectManager".
#ifndef GOMMANAGER_H
#define GOMMANAGER_H

class cNonGameBase;

namespace GOM
{

class cObjectPrototype;

class cGameObjectManager
{
public:
    void RegisterPrototype(cObjectPrototype* pPrototype); // retail 823918F0
    void RegisterGameObject(cNonGameBase* pNGB);          // retail 82391CB0 (no .pdata); forwards to the class's factory, vcall +0x3C
    void UnRegisterGameObject(cNonGameBase* pNGB);        // retail 82391D60; factory vcall +0x40
};

extern cGameObjectManager* g_pGameObjectManager; // retail 82DE267C

} // namespace GOM

#endif // GOMMANAGER_H
