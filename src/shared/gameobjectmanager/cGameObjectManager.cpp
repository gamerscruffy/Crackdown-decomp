// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cGameObjectManager.cpp (name from retail's assert strings;
// Burn's class lives in GOMManager.h). Retail 82391680..82393390.
// Not written yet (listed in HANDOFF.md): the prototype hash table functions (RegisterPrototype 823918F0,
// UnRegisterPrototype 82391AB0), which need the cHashTable/cPool templates, and the console commands
// (823921D8..82392D88). 82391C30 (sorted insert into a vector of unsigned ints, 2 callers outside this file)
// belongs to another module.
#include <string.h>
#include "physics/vehiclepartnames.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "gameobjectmanager/cSpawner.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "fundamental/Matrix.h"
#include "fundamental/cString.h"
#include "graphicaldebug/console.h"
#include "equipment/cEquipment.h"

extern Fun_Runtime::cClass* g_pClass_cVehicle;   // retail 8309E218 (cVehicle.cpp)
extern Fun_Runtime::cClass* g_pClass_cCharacter; // retail 82E523F0 (cCharacter.cpp)
extern Fun_Runtime::cClass* g_pClass_cAiPlayer;  // retail 82DEC6BC (cAiPlayer.cpp)
extern Fun_Runtime::cClass* g_pClass_cProp;      // retail 830A771C (cProp.cpp)
extern int g_iUnknown82BA9AA0; // retail 82BA9AA0, set to -1000 by the reset
extern unsigned int g_nMessageCount835AA6C8;    // retail 835AA6C8 PROVISIONAL name: counts the messages the manager handled
extern float g_fMaxTickTime830747B0;            // retail 830747B0 PROVISIONAL name: the longest time step handed to the factories
float RetFrameTime8254C568();                   // retail 8254C568 (no .pdata, other module) PROVISIONAL name: the time step of the running tick

namespace GOM
{

// retail 82391680 PROVISIONAL name (not in Burn): the object with this unique ID, among the factories of cls (or all
// factories when cls is the null class).
cNonGameBase* FindObjectByUniqueID(int nUniqueID, const Fun_Runtime::cClass& cls)
{
    cGameObjectManager::tGOMFactoryVec& factories = g_pGameObjectManager->m_Factories;
    for (cGameObjectManager::tGOMFactoryVec::iterator itFactory = factories.begin(); itFactory != factories.end(); ++itFactory)
    {
        cManagerBase* pFactory = *itFactory;
        if (cls == Fun_Runtime::cClass::ms_NullClass || cls == *pFactory->m_pClass)
        {
            for (cManagerBase::tObjectList::iterator itObject = pFactory->m_Objects.begin(); itObject != pFactory->m_Objects.end(); ++itObject)
            {
                cNonGameBase* pObject = *itObject;
                if (pObject != 0 && static_cast<RWS::CEventHandler*>(pObject)->RetUniqueID() == (unsigned int)nUniqueID)
                {
                    return pObject;
                }
            }
        }
    }
    return 0;
}

// retail 823917B0 PROVISIONAL name (not in Burn): the object whose prototype name (or class name) equals pName.
cNonGameBase* FindObjectByName(const char* pName)
{
    cGameObjectManager::tGOMFactoryVec& factories = g_pGameObjectManager->m_Factories;
    for (cGameObjectManager::tGOMFactoryVec::iterator itFactory = factories.begin(); itFactory != factories.end(); ++itFactory)
    {
        cManagerBase* pFactory = *itFactory;
        for (cManagerBase::tObjectList::iterator itObject = pFactory->m_Objects.begin(); itObject != pFactory->m_Objects.end(); ++itObject)
        {
            cNonGameBase* pObject = *itObject;
            if (strcmp(pObject->RetProtoTypeName(), pName) == 0)
            {
                return pObject;
            }
        }
    }
    return 0;
}

// retail 823918F0. Retail ignores `this` and reads the global (every caller passes it). A prototype whose name is
// already registered is ignored; otherwise it goes into both tables and into the prototype list of its class's factory.
void cGameObjectManager::RegisterPrototype(cObjectPrototype* pPrototype)
{
    if (g_pGameObjectManager->m_PrototypesByName.find(pPrototype->m_pName) != 0)
    {
        return;
    }
    g_pGameObjectManager->m_PrototypesByGUID.Insert(pPrototype->m_InstanceId, pPrototype);
    g_pGameObjectManager->m_PrototypesByName.Insert(pPrototype->m_pName, pPrototype);
    for (tGOMFactoryVec::iterator it = g_pGameObjectManager->m_Factories.begin(); it != g_pGameObjectManager->m_Factories.end(); ++it)
    {
        if (*(*it)->m_pSpawnableClass == *pPrototype->m_pClass)
        {
            (*it)->m_Prototypes.push_back(pPrototype);
            return;
        }
    }
}

// retail 82391AB0 (called from cObjectPrototype's destructor). Reads the global like RegisterPrototype.
void cGameObjectManager::UnRegisterPrototype(cObjectPrototype* pPrototype)
{
    g_pGameObjectManager->m_PrototypesByGUID.Erase(pPrototype->m_InstanceId);
    g_pGameObjectManager->m_PrototypesByName.Erase(pPrototype->m_pName);
    for (tGOMFactoryVec::iterator itFactory = g_pGameObjectManager->m_Factories.begin(); itFactory != g_pGameObjectManager->m_Factories.end(); ++itFactory)
    {
        cManagerBase* pFactory = *itFactory;
        if (*pFactory->m_pSpawnableClass == *pPrototype->m_pClass)
        {
            cManagerBase::tPrototypeList::iterator itProto = pFactory->m_Prototypes.begin();
            while (itProto != pFactory->m_Prototypes.end() && *itProto != pPrototype)
            {
                ++itProto;
            }
            if (itProto != pFactory->m_Prototypes.end())
            {
                pFactory->m_Prototypes.erase(itProto);
            }
            return;
        }
    }
}

// retail 82391CB0 (no .pdata)
void cGameObjectManager::RegisterGameObject(cNonGameBase* pNGB)
{
    const Fun_Runtime::cClass& cls = pNGB->m_pSpawnableClass != 0 ? *pNGB->m_pSpawnableClass : Fun_Runtime::cClass::ms_NullClass;
    for (tGOMFactoryVec::iterator it = m_Factories.begin(); it != m_Factories.end(); ++it)
    {
        if (cls == *(*it)->m_pSpawnableClass)
        {
            (*it)->RegisterGameObject(pNGB);
            return;
        }
    }
}

// retail 82391D60. Unlike RegisterGameObject this asks the object for its class instead of reading +0xBC.
void cGameObjectManager::UnRegisterGameObject(cNonGameBase* pNGB)
{
    const Fun_Runtime::cClass* pBase = g_pGameObjectManager->SpawnableBaseClassOf(static_cast<Fun_Runtime::cRegisteredClass*>(pNGB)->RetClass());
    const Fun_Runtime::cClass& cls = pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass;
    for (tGOMFactoryVec::iterator it = g_pGameObjectManager->m_Factories.begin(); it != g_pGameObjectManager->m_Factories.end(); ++it)
    {
        if (cls == *(*it)->m_pSpawnableClass)
        {
            (*it)->UnRegisterGameObject(pNGB);
            return;
        }
    }
}

// retail 82391E60 PROVISIONAL name: deletes every live object of every factory, then lets each factory reset itself.
void ResetGameObjectManager()
{
    if (g_pGameObjectManager != 0)
    {
        for (cGameObjectManager::tGOMFactoryVec::iterator itFactory = g_pGameObjectManager->m_Factories.begin();
             itFactory != g_pGameObjectManager->m_Factories.end(); ++itFactory)
        {
            cManagerBase* pFactory = *itFactory;
            while (pFactory->m_Objects.begin() != pFactory->m_Objects.end())
            {
                g_pGameObjectManager->DeleteGameObject(*pFactory->m_Objects.begin());
            }
            (*itFactory)->Reset();
        }
        g_iUnknown82BA9AA0 = -1000;
    }
}

// retail 82391F58
cNonGameBase* cGameObjectManager::Spawn(cSpawner& spawner)
{
    if (spawner.m_pPrototype == 0)
    {
        return 0;
    }
    int nIndex = RetFactoryIndex(*spawner.m_pPrototype->m_pClass);
    return m_Factories[nIndex]->Spawn(spawner);
}

// retail 8213BD68
cManagerBase::tObjectList* cGameObjectManager::RetObjectList(const Fun_Runtime::cClass& cls)
{
    for (tGOMFactoryVec::iterator it = m_Factories.begin(); it != m_Factories.end(); ++it)
    {
        if (*(*it)->m_pClass == cls)
        {
            return &(*it)->m_Objects;
        }
    }
    return 0;
}

// retail 82391FE0
void cGameObjectManager::DeleteGameObject(cNonGameBase* pObject)
{
    int nIndex = RetFactoryIndex(pObject->m_pSpawnableClass != 0 ? *pObject->m_pSpawnableClass : Fun_Runtime::cClass::ms_NullClass);
    m_Factories[nIndex]->DeleteGameObject(pObject);
}

// retail 82392058 PROVISIONAL name. Retail ignores `this`. The object the manager is currently working on is only
// flagged; any other one is terminated and either handed back to its memory block's owner or deleted.
void cGameObjectManager::DestroyGameObject(cNonGameBase* pObject)
{
    if (g_pProtectedObject82DE2688 != 0 && pObject == g_pProtectedObject82DE2688)
    {
        g_bDeleteDeferred82DE2685 = true;
        return;
    }
    if (pObject != 0)
    {
        pObject->Term();
        pObject->Virtual_E8();
        if (pObject->m_pMemoryBlock != 0)
        {
            pObject->m_pMemoryBlock->bFree = true;
            pObject->Virtual_30();
            return;
        }
        delete pObject;
    }
}

// retail 823925C0 (no .pdata) PROVISIONAL name. Prototype of that name from the global manager's name table (retail
// ignores the manager passed in r3); with a class other than the null class, only if the prototype spawns exactly it.
cObjectPrototype* cGameObjectManager::FindPrototype(const char* pName, const Fun_Runtime::cClass& cls)
{
    cObjectPrototype** ppPrototype = g_pGameObjectManager->m_PrototypesByName.find(pName);
    if (ppPrototype == 0)
    {
        return 0;
    }
    if (cls == Fun_Runtime::cClass::ms_NullClass || *(*ppPrototype)->m_pClass == cls)
    {
        return *ppPrototype;
    }
    return 0;
}

// retail 823926E0 PROVISIONAL name (iMsgSpawnGameObject's handler; 5 other callers spawn directly). Builds the object of
// the spawner's prototype in a memory block of its class's factory, with the spawn function the class registered.
void cGameObjectManager::SpawnGameObject(cSpawner* pSpawner)
{
    const Fun_Runtime::cClass* pClass = pSpawner->m_pPrototype->m_pClass;
    int nIndex = RetFactoryIndex(*pClass);
    if (nIndex == -1)
    {
        return;
    }
    cMemoryBlock* pBlock = m_Factories[nIndex]->GetMemoryBlock(pSpawner->m_pPrototype->m_pObjectClass);
    if (pBlock == 0 || pSpawner->m_pPrototype == 0)
    {
        return;
    }
    static_cast<ResourceManager::cStreamingResourceClient*>(pSpawner->m_pPrototype)->ReCalculateResourceState();
    cObjectPrototype* pPrototype = pSpawner->m_pPrototype;
    void* pMemory = pBlock->pMemory;
    SpawnFromPrototypeFn* ppSpawnFn = RetSpawnFunctionTable().find(pPrototype->m_pObjectClass->RetID());
    if (ppSpawnFn != 0 && *ppSpawnFn != 0)
    {
        pSpawner->m_pObject = (*ppSpawnFn)(pPrototype, pMemory);
    }
    else
    {
        pSpawner->m_pObject = 0;
    }
    pBlock->bFree = false;
    pSpawner->m_pObject->m_pMemoryBlock = pBlock;
    pSpawner->m_pObject->m_pSpawnableClass = pClass;
    if (pSpawner->m_nUniqueID != 0)
    {
        pSpawner->m_pObject->m_nUniqueID = pSpawner->m_nUniqueID;
    }
    g_bUnknown82DE2684 = pSpawner->m_bUnknown1C;
    pSpawner->m_pObject->m_UnknownE0 = pSpawner->m_nUnknown10;
    if (pSpawner->m_pLocation != 0)
    {
        pSpawner->m_pObject->Virtual_9C(pSpawner->m_pLocation);
    }
    if (pSpawner->m_pObject->Init(pSpawner->m_pPrototype).m_nCode == g_RetFailed82C3E5C0.m_nCode)
    {
        DeleteGameObject(pSpawner->m_pObject);
        pSpawner->m_pObject = 0;
        return;
    }
    pSpawner->m_pObject->SetOwner(pSpawner->m_pOwner);
    pSpawner->m_pObject->Virtual_AC(pSpawner->m_pLocation != 0 ? pSpawner->m_pLocation : &Fun_Runtime::g_mtxIdentity);
    pSpawner->m_pObject->Virtual_34(pSpawner->m_pPrototype);
}

// retail 823928F8. Each tick message passes the (clamped) time step on to every factory; the spawn message spawns.
void cGameObjectManager::HandleEvents(RWS::CMsg& msg)
{
    ++g_nMessageCount835AA6C8;
    if (RWS::iMsgRunningPreTick == msg.Id)
    {
        float fTime = RetFrameTime8254C568();
        if (g_fMaxTickTime830747B0 < fTime)
        {
            fTime = g_fMaxTickTime830747B0;
        }
        for (tGOMFactoryVec::iterator it = m_Factories.begin(); it != m_Factories.end(); ++it)
        {
            (*it)->PreTickUpdate(fTime);
        }
    }
    else if (RWS::iMsgRunningTick == msg.Id)
    {
        float fTime = RetFrameTime8254C568();
        if (g_fMaxTickTime830747B0 < fTime)
        {
            fTime = g_fMaxTickTime830747B0;
        }
        for (tGOMFactoryVec::iterator it = m_Factories.begin(); it != m_Factories.end(); ++it)
        {
            (*it)->TickUpdate(fTime);
        }
    }
    else if (RWS::iMsgRunningPostTick == msg.Id)
    {
        float fTime = RetFrameTime8254C568();
        if (g_fMaxTickTime830747B0 < fTime)
        {
            fTime = g_fMaxTickTime830747B0;
        }
        for (tGOMFactoryVec::iterator it = m_Factories.begin(); it != m_Factories.end(); ++it)
        {
            (*it)->PostTickUpdate(fTime);
        }
    }
    else if (RWS::iMsgPreRenderTick == msg.Id)
    {
        float fTime = RetFrameTime8254C568();
        if (g_fMaxTickTime830747B0 < fTime)
        {
            fTime = g_fMaxTickTime830747B0;
        }
        for (tGOMFactoryVec::iterator it = m_Factories.begin(); it != m_Factories.end(); ++it)
        {
            (*it)->PreRenderTickUpdate(fTime);
        }
    }
    else if (RWS::iMsgSpawnGameObject == msg.Id)
    {
        SpawnGameObject(static_cast<cSpawner*>(msg.pData));
    }
}

// retail 82392BD8 PROVISIONAL name: the "listpt" output for one class: its prototypes' names in two columns of 44 characters.
// ORIGINAL BUG: the finished line is handed to ConsoleOutput as the format string, so a name containing '%' is misread.
void cGameObjectManager::ListPrototypesOfClass(const Fun_Runtime::cClass& cls)
{
    wchar_t szLine[88];
    wchar_t szName[44];
    char nColumn = 0;
    GDb::ConsoleOutput(L"Prototypes of Class %S:", cls.RetName());
    for (cPrototypeGUIDList::iterator it = m_PrototypesByGUID.begin(); it != m_PrototypesByGUID.end(); it++)
    {
        cObjectPrototype* pPrototype = it->DataValue;
        if (pPrototype->m_pClass->RetID() == cls.RetID())
        {
            int nSeparator = nColumn * 44 - 1;
            if (nSeparator < 1)
            {
                nSeparator = 0;
            }
            szLine[nSeparator] = L' ';
            Fun_Runtime::Fun_snwprintf_Count(szName, 44, L"%S", pPrototype->m_pName);
            Fun_Runtime::Fun_snwprintf_Count(szLine + nColumn * 44, 44, Fun_Runtime::cString::Format(L"%%-%ds", 43).c_str(), szName);
            ++nColumn;
            if (nColumn > 1)
            {
                GDb::ConsoleOutput(szLine);
                nColumn = 0;
            }
        }
    }
    if (nColumn > 0)
    {
        GDb::ConsoleOutput(szLine);
    }
    GDb::ConsoleOutput(L"");
}

// retail 82392D88: console command "listpt" (pObject is the manager): lists the prototypes of the class named by the
// first letter of the argument (v, c, a, p, e), or of every factory's class.
void ConsoleCmd_listpt(void* pObject, wchar_t* pArgs)
{
    cGameObjectManager* pManager = static_cast<cGameObjectManager*>(pObject);
    GDb::ConsoleOutput(L"");
    GDb::ConsoleOutput(L"Listing Prototypes...");
    GDb::ConsoleOutput(L"");
    if (pArgs[0] == L'v')
    {
        pManager->ListPrototypesOfClass(*g_pClass_cVehicle);
    }
    else if (pArgs[0] == L'c')
    {
        pManager->ListPrototypesOfClass(*g_pClass_cCharacter);
    }
    else if (pArgs[0] == L'a')
    {
        pManager->ListPrototypesOfClass(*g_pClass_cAiPlayer);
    }
    else if (pArgs[0] == L'p')
    {
        pManager->ListPrototypesOfClass(*g_pClass_cProp);
    }
    else if (pArgs[0] == L'e')
    {
        pManager->ListPrototypesOfClass(*g_pClass_cEquipment);
    }
    else
    {
        for (unsigned int i = 0; i < g_pGameObjectManager->m_Factories.size(); ++i)
        {
            pManager->ListPrototypesOfClass(*pManager->m_Factories[i]->m_pClass);
        }
    }
}

// retail 82392EC8
unsigned int cGameObjectManager::RetCapacity(const Fun_Runtime::cClass& cls)
{
    if (!IsSpawnableBaseClass(cls))
    {
        return 0;
    }
    return m_Factories[RetFactoryIndex(cls)]->m_nCapacity;
}

// retail 82392F38
void cGameObjectManager::ResetFactories()
{
    for (tGOMFactoryVec::iterator it = m_Factories.begin(); it != m_Factories.end(); ++it)
    {
        (*it)->ClearMemoryBlocks();
    }
    m_Factories.erase(m_Factories.begin(), m_Factories.end());
}

// retail 82393000 (no .pdata) PROVISIONAL name
int cGameObjectManager::RetFactoryIndex(const Fun_Runtime::cClass& cls)
{
    for (unsigned int i = 0; i < m_Factories.size(); ++i)
    {
        if (*m_Factories[i]->m_pClass == cls)
        {
            return i;
        }
    }
    return -1;
}

// retail 82393080. Largest class size among the classes derived from cls that are not spawnable base classes
// themselves (starting from cls's own size).
unsigned int cGameObjectManager::RetLargestDerivedSize(const Fun_Runtime::cClass& cls)
{
    unsigned int nSize = cls.RetSize();
    const Fun_Runtime::cClass::cClassVec& children = cls.RetChildren();
    for (Fun_Runtime::cClass::cClassVec::const_iterator it = children.begin(); it != children.end(); ++it)
    {
        if (!g_pGameObjectManager->IsSpawnableBaseClass(**it))
        {
            unsigned int nChildSize = RetLargestDerivedSize(**it);
            if (nSize < nChildSize)
            {
                nSize = nChildSize;
            }
        }
    }
    return nSize;
}

// retail 82393120 (no .pdata)
bool cGameObjectManager::IsSpawnableBaseClass(const Fun_Runtime::cClass& cls)
{
    for (tGOMFactoryVec::iterator it = m_Factories.begin(); it != m_Factories.end(); ++it)
    {
        if (cls == *(*it)->m_pSpawnableClass)
        {
            return true;
        }
    }
    return false;
}

// retail 823931A8. The class itself when it is a spawnable base class, else the first such ancestor (null when none).
const Fun_Runtime::cClass* cGameObjectManager::SpawnableBaseClassOf(const Fun_Runtime::cClass& cls)
{
    if (IsSpawnableBaseClass(cls))
    {
        return &cls;
    }
    const Fun_Runtime::cClass::cClassVec& parents = cls.RetParents();
    for (Fun_Runtime::cClass::cClassVec::const_iterator it = parents.begin(); it != parents.end(); ++it)
    {
        const Fun_Runtime::cClass* pBase = SpawnableBaseClassOf(**it);
        if (pBase != 0)
        {
            return pBase;
        }
    }
    return 0;
}

// retail 82393240 PROVISIONAL name: whether the class's factory still has room. Reads the global, not this.
bool cGameObjectManager::HasFreeSlot(const Fun_Runtime::cClass& cls)
{
    cGameObjectManager* pGOM = g_pGameObjectManager;
    const Fun_Runtime::cClass* pBase = pGOM->SpawnableBaseClassOf(cls);
    cManagerBase* pFactory = pGOM->m_Factories[pGOM->RetFactoryIndex(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass)];
    unsigned int nObjects = pFactory->m_Objects.size();
    pBase = pGOM->SpawnableBaseClassOf(cls);
    return nObjects < pGOM->RetCapacity(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass);
}

// retail 823932F0
unsigned int cGameObjectManager::RetNumFreeSlots(const Fun_Runtime::cClass& cls)
{
    cGameObjectManager* pGOM = g_pGameObjectManager;
    const Fun_Runtime::cClass* pBase = pGOM->SpawnableBaseClassOf(cls);
    cManagerBase* pFactory = pGOM->m_Factories[pGOM->RetFactoryIndex(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass)];
    unsigned int nObjects = pFactory->m_Objects.size();
    return pGOM->RetCapacity(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass) - nObjects;
}

// retail 82393390 PROVISIONAL name: prints the class and, indented by four more spaces, its children, each with
// the spawnable base class it belongs to in brackets (the console text of "classhierarchy").
void PrintClassHierarchy(const Fun_Runtime::cClass* pClass, int nIndent)
{
    wchar_t szLine[256];
    int nSpaces = nIndent < 255 ? nIndent : 255;
    for (int i = 0; i < nSpaces; ++i)
    {
        szLine[i] = L' ';
    }
    const Fun_Runtime::cClass* pBase = g_pGameObjectManager->SpawnableBaseClassOf(*pClass);
    if (pBase == 0)
    {
        pBase = &Fun_Runtime::cClass::ms_NullClass;
    }
    if (*pBase == Fun_Runtime::cClass::ms_NullClass)
    {
        Fun_Runtime::Fun_snwprintf(szLine + nIndent, 254 - nIndent, L"%S", pClass->RetName());
    }
    else
    {
        Fun_Runtime::Fun_snwprintf(szLine + nIndent, 254 - nIndent, L"%S (%S)", pClass->RetName(), pBase->RetName());
    }
    GDb::ConsoleOutput(szLine);
    const Fun_Runtime::cClass::cClassVec& children = pClass->RetChildren();
    for (Fun_Runtime::cClass::cClassVec::const_iterator it = children.begin(); it != children.end(); ++it)
    {
        PrintClassHierarchy(*it, nIndent + 4);
    }
}

// retail 82393560: console command "sizeof".
void ConsoleCmd_sizeof(void* /*pObject*/, wchar_t* pArgs)
{
    char szName[1024];
    Fun_Runtime::Fun_snprintf(szName, 0x3FF, "%S", pArgs);
    const Fun_Runtime::cClass& Class = Fun_Runtime::cClass::RetClass(szName);
    if (!(Class == Fun_Runtime::cClass::ms_NullClass))
    {
        GDb::ConsoleOutput(L"%S - %d bytes.", Class.RetName(), Class.RetSize());
        return;
    }
    GDb::ConsoleOutput(L"Could not find class \"%s\"", pArgs);
}

// retail 823934C0: console command "classhierarchy".
void ConsoleCmd_classhierarchy(void* /*pObject*/, wchar_t* pArgs)
{
    char szName[1024];
    Fun_Runtime::Fun_snprintf(szName, 0x3FF, "%S", pArgs);
    const Fun_Runtime::cClass& Class = Fun_Runtime::cClass::RetClass(szName);
    if (Class == Fun_Runtime::cClass::ms_NullClass)
    {
        GDb::ConsoleOutput(L"Could not find class \"%s\"", pArgs);
        return;
    }
    GDb::ConsoleOutput(L"");
    GDb::ConsoleOutput(L"%s Class Hierarchy:", pArgs);
    GDb::ConsoleOutput(L"");
    PrintClassHierarchy(&Class, 0);
}

} // namespace GOM
