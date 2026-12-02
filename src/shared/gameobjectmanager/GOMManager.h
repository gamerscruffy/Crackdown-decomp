// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\GOMManager.h (Burn path; implemented in cGameObjectManager.cpp,
// the file name in retail's assert strings)
// GOM::cGameObjectManager (Burn: derives RWS::CEventHandler, size 0x2C090). The global pointer is named in retail's
// assert string L"GOM::g_pGameObjectManager". CD1's object is 0x24 bytes larger than Burn's: its factory vector sits
// at +0x2C090 where Burn's m_Factories is at +0x2C070.
#ifndef GOMMANAGER_H
#define GOMMANAGER_H

#include "rws/eventhandler.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cGOMFactory.h"

class cNonGameBase;

namespace GOM
{

class cObjectPrototype;
class cSpawner;

class cGameObjectManager : public RWS::CEventHandler
{
public:
    typedef Fun_Runtime::cVector<cGOMFactory*, Fun_Runtime::cAllocator<cGOMFactory*, eMem_Game> > tGOMFactoryVec;

    void RegisterPrototype(cObjectPrototype* pPrototype);      // retail 823918F0
    void UnRegisterPrototype(cObjectPrototype* pPrototype);    // retail 82391AB0
    void RegisterGameObject(cNonGameBase* pNGB);               // retail 82391CB0 (no .pdata); forwards to the class's factory, vcall +0x3C
    void UnRegisterGameObject(cNonGameBase* pNGB);             // retail 82391D60; factory vcall +0x40
    cNonGameBase* Spawn(cSpawner& spawner);                    // retail 82391F58
    void DeleteGameObject(cNonGameBase* pObject);              // retail 82391FE0 PROVISIONAL name (Burn's takes tDeleteArgs&); factory vcall +0x30
    unsigned int RetCapacity(const Fun_Runtime::cClass& cls);  // retail 82392EC8
    void ResetFactories();                                     // retail 82392F38
    bool IsSpawnableBaseClass(const Fun_Runtime::cClass& cls); // retail 82393120 (no .pdata)
    const Fun_Runtime::cClass* SpawnableBaseClassOf(const Fun_Runtime::cClass& cls); // retail 823931A8
    unsigned int RetNumFreeSlots(const Fun_Runtime::cClass& cls); // retail 823932F0
    int RetFactoryIndex(const Fun_Runtime::cClass& cls);       // retail 82393000 (no .pdata) PROVISIONAL name; -1 when no factory has the class

    // CD1 additions with PROVISIONAL names (not in Burn's cGameObjectManager)
    // They read the global instead of `this` (retail ignores r3), except the first two and the reset, which are free functions.
    bool HasFreeSlot(const Fun_Runtime::cClass& cls);          // retail 82393240
    unsigned int RetLargestDerivedSize(const Fun_Runtime::cClass& cls); // retail 82393080 (this is used here)

    unsigned char m_Unknown08[8];                  // +0x08
    unsigned char m_Tables[0x2C090 - 0x10];        // +0x10 hash tables (prototypes by GUID, then by name at +0x19040); layout still to do
    tGOMFactoryVec m_Factories;                    // +0x2C090 (begin +0x2C094, end +0x2C098)
};

extern cGameObjectManager* g_pGameObjectManager; // retail 82DE267C

// Free functions of the same file with PROVISIONAL names (not in Burn); they use the global instance.
cNonGameBase* FindObjectByUniqueID(int nUniqueID, const Fun_Runtime::cClass& cls); // retail 82391680
cNonGameBase* FindObjectByName(const char* pName);                                 // retail 823917B0
void ResetGameObjectManager();                                                      // retail 82391E60

} // namespace GOM

#endif // GOMMANAGER_H
