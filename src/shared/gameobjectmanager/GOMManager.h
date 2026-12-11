// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\GOMManager.h (Burn path; implemented in cGameObjectManager.cpp,
// the file name in retail's assert strings)
// GOM::cGameObjectManager (Burn: derives RWS::CEventHandler, size 0x2C090). The global pointer is named in retail's
// assert string L"GOM::g_pGameObjectManager". CD1's object is 0x24 bytes larger than Burn's: its factory vector sits
// at +0x2C090 where Burn's m_Factories is at +0x2C070.
#ifndef GOMMANAGER_H
#define GOMMANAGER_H

#include "rws/eventhandler.h"
#include "rws/attributes.h"
#include "fundamental/cHashTable.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cManagerBase.h"
#include "rws/message.h"
#include "commandprocessor/cConsoleCommand.h"

class cNonGameBase;

class cNonGameBase;
namespace Fun_Runtime { struct Mtx; }

// Spawns an object of a class at a transform.
extern cNonGameBase* SpawnClassAtMatrix(Fun_Runtime::cClass* pClass, const char* pName, const Fun_Runtime::Mtx& m, int a,
    bool b, int c, int d, int e, float f); // retail 8213B9D8 PROVISIONAL name

namespace GOM
{

class cObjectPrototype;
class cSpawner;

class cGameObjectManager : public RWS::CEventHandler
{
public:
    typedef Fun_Runtime::cVector<cManagerBase*, Fun_Runtime::cAllocator<cManagerBase*, eMem_Game> > tGOMFactoryVec;

    void RegisterPrototype(cObjectPrototype* pPrototype);      // retail 823918F0
    void UnRegisterPrototype(cObjectPrototype* pPrototype);    // retail 82391AB0
    // retail 823925C0 (no .pdata) PROVISIONAL name; the body never reads this.
    cObjectPrototype* FindPrototype(const char* pName, const Fun_Runtime::cClass& cls);
    void RegisterGameObject(cNonGameBase* pNGB);               // retail 82391CB0 (no .pdata); forwards to the class's factory, vcall +0x3C
    void UnRegisterGameObject(cNonGameBase* pNGB);             // retail 82391D60; factory vcall +0x40
    cNonGameBase* Spawn(cSpawner& spawner);                    // retail 82391F58
    void ListPrototypesOfClass(const Fun_Runtime::cClass& cls); // retail 82392BD8 PROVISIONAL name (not in Burn): the "listpt" output for one class
    void DestroyGameObject(cNonGameBase* pObject);             // retail 82392058 PROVISIONAL name (not in Burn); `this` unused
    void SpawnGameObject(cSpawner* pSpawner);                  // retail 823926E0 PROVISIONAL name: handler of iMsgSpawnGameObject (also called directly)
    virtual void HandleEvents(RWS::CMsg& msg);                 // retail 823928F8; vtable +0x14 of the CEventHandler base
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
    // retail 8213BD68 PROVISIONAL name: the live object list of the factory for cls, 0 when there is none.
    cManagerBase::tObjectList* RetObjectList(const Fun_Runtime::cClass& cls);

    unsigned char m_Unknown08[8];                  // +0x08
    // Burn's names (cPrototypeGUIDList / cPrototypeNameList): 2048 nodes, 1024 buckets each.
    typedef Fun_Runtime::cHashTable<RWS::RWSGUID, cObjectPrototype*, 10, 2048, RWS::RWSGUIDhash, std::equal_to<RWS::RWSGUID> > cPrototypeGUIDList;
    typedef Fun_Runtime::cHashTable<const char*, cObjectPrototype*, 10, 2048, Fun_Runtime::cstrhash, Fun_Runtime::cstrequal> cPrototypeNameList;

    cPrototypeGUIDList m_PrototypesByGUID;         // +0x10 (size 0x19030)
    cPrototypeNameList m_PrototypesByName;         // +0x19040 (size 0x13030)
    Cmd::cConsoleCommand m_ListPrototypesCommand;  // +0x2C070 the "listpt" console command (retail ctor 823921D8 registers it with the manager as its object)
    tGOMFactoryVec m_Factories;                    // +0x2C090 (begin +0x2C094, end +0x2C098)
};

extern cGameObjectManager* g_pGameObjectManager; // retail 82DE267C

// Console commands of the same file (retail registers them in the manager's constructor, 823921D8; names are the
// registration strings "sizeof" and "classhierarchy"), and the recursive printer 82393390 behind the second.
void ConsoleCmd_listpt(void* pObject, wchar_t* pArgs);          // retail 82392D88
void ConsoleCmd_sizeof(void* pObject, wchar_t* pArgs);          // retail 82393560
void ConsoleCmd_classhierarchy(void* pObject, wchar_t* pArgs);  // retail 823934C0
void PrintClassHierarchy(const Fun_Runtime::cClass* pClass, int nIndent); // retail 82393390 PROVISIONAL name

// Free functions of the same file with PROVISIONAL names (not in Burn); they use the global instance.
cNonGameBase* FindObjectByUniqueID(int nUniqueID, const Fun_Runtime::cClass& cls); // retail 82391680
cNonGameBase* FindObjectByName(const char* pName);                                 // retail 823917B0
void ResetGameObjectManager();                                                      // retail 82391E60

} // namespace GOM

#endif // GOMMANAGER_H
