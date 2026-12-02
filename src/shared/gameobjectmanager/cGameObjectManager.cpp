// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cGameObjectManager.cpp (name from retail's assert strings;
// Burn's class lives in GOMManager.h). Retail 82391680..82393390.
// Not written yet (listed in HANDOFF.md): the prototype hash table functions (RegisterPrototype 823918F0,
// UnRegisterPrototype 82391AB0), which need the cHashTable/cPool templates, and the console commands
// (823921D8..82392D88). 82391C30 (sorted insert into a vector of unsigned ints, 2 callers outside this file)
// belongs to another module.
#include <string.h>
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "gameobjectmanager/cSpawner.h"

extern int g_iUnknown82BA9AA0; // retail 82BA9AA0, set to -1000 by the reset

namespace GOM
{

// retail 82391680 PROVISIONAL name (not in Burn): the object with this unique ID, among the factories of cls (or all
// factories when cls is the null class).
cNonGameBase* FindObjectByUniqueID(int nUniqueID, const Fun_Runtime::cClass& cls)
{
    cGameObjectManager::tGOMFactoryVec& factories = g_pGameObjectManager->m_Factories;
    for (cGameObjectManager::tGOMFactoryVec::iterator itFactory = factories.begin(); itFactory != factories.end(); ++itFactory)
    {
        cGOMFactory* pFactory = *itFactory;
        if (cls == Fun_Runtime::cClass::ms_NullClass || cls == *pFactory->m_pClass)
        {
            for (cGOMFactory::tObjectList::iterator itObject = pFactory->m_Objects.begin(); itObject != pFactory->m_Objects.end(); ++itObject)
            {
                cNonGameBase* pObject = *itObject;
                if (pObject != 0 && static_cast<RWS::CEventHandler*>(pObject)->Virtual_04() == (unsigned int)nUniqueID)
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
        cGOMFactory* pFactory = *itFactory;
        for (cGOMFactory::tObjectList::iterator itObject = pFactory->m_Objects.begin(); itObject != pFactory->m_Objects.end(); ++itObject)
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
            cGOMFactory* pFactory = *itFactory;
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

// retail 82391FE0
void cGameObjectManager::DeleteGameObject(cNonGameBase* pObject)
{
    int nIndex = RetFactoryIndex(pObject->m_pSpawnableClass != 0 ? *pObject->m_pSpawnableClass : Fun_Runtime::cClass::ms_NullClass);
    m_Factories[nIndex]->DeleteGameObject(pObject);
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
        (*it)->FreeLists();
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
    cGOMFactory* pFactory = pGOM->m_Factories[pGOM->RetFactoryIndex(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass)];
    unsigned int nObjects = pFactory->m_Objects.size();
    pBase = pGOM->SpawnableBaseClassOf(cls);
    return nObjects < pGOM->RetCapacity(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass);
}

// retail 823932F0
unsigned int cGameObjectManager::RetNumFreeSlots(const Fun_Runtime::cClass& cls)
{
    cGameObjectManager* pGOM = g_pGameObjectManager;
    const Fun_Runtime::cClass* pBase = pGOM->SpawnableBaseClassOf(cls);
    cGOMFactory* pFactory = pGOM->m_Factories[pGOM->RetFactoryIndex(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass)];
    unsigned int nObjects = pFactory->m_Objects.size();
    return pGOM->RetCapacity(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass) - nObjects;
}

} // namespace GOM
