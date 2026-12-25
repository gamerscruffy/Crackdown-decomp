// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cLimboListManager.cpp (retail 8239AD38..; written so far: RetClass and the
// limbo list flush; the rest is listed in HANDOFF.md). A cManagerBase (see cManagerBase.h) with one more vector: the limbo
// list at +0x44 of 12-byte entries (class ID 1949478495, size 0x54 = 0x44 + 0x10).
#include "fundamental/cClass.h"
#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cSpawner.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "fundamental/cRegisteredClass.h"

// PROVISIONAL: one entry of the limbo list (objects waiting to be reused); only the object pointer is known.
struct sLimboEntry
{
    cNonGameBase* pObject;           // +0x00
    GOM::cObjectPrototype* pPrototype;   // +0x04 the object's prototype (+0x98)
    const Fun_Runtime::cClass* pClass;   // +0x08 the object's class; compared with the prototype's m_pObjectClass (retail 8239B118)
};

class cLimboListManager : public cManagerBase
{
public:
    typedef Fun_Runtime::cVector<sLimboEntry, Fun_Runtime::cAllocator<sLimboEntry, eMem_Game> > tLimboList;

    // retail 8239AD38. Builds the class descriptor on first use: class ID 1949478495, size 0x54.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821F3368 (non-virtual here)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821F3378 (non-virtual here)

    void AddToLimbo(cNonGameBase* pObject);                      // retail 8239AEC8 PROVISIONAL name
    cNonGameBase* TakeObjectWithPrototype(GOM::cObjectPrototype* pPrototype); // retail 8239AF78 PROVISIONAL name
    cNonGameBase* SpawnFromObject(GOM::cSpawner* pSpawner, cNonGameBase* pObject); // retail 8239B030 PROVISIONAL name
    cNonGameBase* ReuseObject(GOM::cSpawner* pSpawner, cNonGameBase* pObject);     // retail 8239B0B0 PROVISIONAL name
    cNonGameBase* TakeMatchingObject(GOM::cSpawner* pSpawner);   // retail 8239B118 PROVISIONAL name (Burn: RetMatchingObjectFromLimboList)
    bool HasSpareCapacity(); // retail 8239B278 PROVISIONAL name
    void DestroyLimboObjects(); // retail 8239B2E0 PROVISIONAL name

    tLimboList m_LimboList; // +0x44 (begin +0x48, end +0x4C)
};

Fun_Runtime::cClass* cLimboListManager::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 22) Fun_Runtime::cClass(1949478495, "cLimboListManager", 0x54);
    return s_pClass;
}

// retail 82B219F0: static initialiser caching the class descriptor in 830747D8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cLimboListManager = cLimboListManager::StaticCreateClass();

// retail 82B21A18: cLimboListManager inherits cManagerBase (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cLimboListManager_cManagerBase(*cLimboListManager::StaticCreateClass(), *cManagerBase::StaticCreateClass());

// retail 8239AEC8: parks a live object: it is cleaned up and remembered with its prototype and class.
void cLimboListManager::AddToLimbo(cNonGameBase* pObject)
{
    if (pObject != 0)
    {
        pObject->Virtual_68();
        pObject->LeaveRenderableState();
        sLimboEntry entry;
        entry.pObject = pObject;
        entry.pPrototype = pObject->m_pPrototype;
        entry.pClass = &static_cast<Fun_Runtime::cRegisteredClass*>(pObject)->RetClass();
        m_LimboList.push_back(entry);
        pObject->TermForReuse();
    }
}

// retail 8239AF78 PROVISIONAL name: removes the first parked entry made with pPrototype and returns its object (0 when none).
cNonGameBase* cLimboListManager::TakeObjectWithPrototype(GOM::cObjectPrototype* pPrototype)
{
    for (tLimboList::iterator it = m_LimboList.begin(); it != m_LimboList.end(); ++it)
    {
        if (it->pPrototype == pPrototype)
        {
            cNonGameBase* pObject = it->pObject;
            m_LimboList.erase(it);
            return pObject;
        }
    }
    return 0;
}

// retail 8239B030
cNonGameBase* cLimboListManager::SpawnFromObject(GOM::cSpawner* pSpawner, cNonGameBase* pObject)
{
    pSpawner->m_pObject = 0;
    Virtual_38(pSpawner, pObject);
    pObject->Virtual_94(pSpawner->m_pLocation);
    return pObject;
}

// retail 8239B0B0
cNonGameBase* cLimboListManager::ReuseObject(GOM::cSpawner* pSpawner, cNonGameBase* pObject)
{
    pObject->Virtual_90(pSpawner->m_pLocation, pSpawner->m_pPrototype);
    Virtual_38(pSpawner, pObject);
    return pObject;
}

// retail 8239B118: takes the first parked object of the spawner's prototype class out of the list and sets it up again.
cNonGameBase* cLimboListManager::TakeMatchingObject(GOM::cSpawner* pSpawner)
{
    if (!m_LimboList.empty())
    {
        for (tLimboList::iterator it = m_LimboList.begin(); it != m_LimboList.end(); ++it)
        {
            if (pSpawner->m_pPrototype->m_pObjectClass == it->pClass)
            {
                cNonGameBase* pObject = it->pObject;
                m_LimboList.erase(it);
                if (pObject != 0)
                {
                    pObject->Virtual_90(pSpawner->m_pLocation, pSpawner->m_pPrototype);
                    Virtual_38(pSpawner, pObject);
                    return pObject;
                }
                break;
            }
        }
    }
    return 0;
}

// retail 8239B278 PROVISIONAL name: true while the live objects plus the parked ones still fit in the manager's capacity.
bool cLimboListManager::HasSpareCapacity()
{
    return m_Objects.size() + m_LimboList.size() < m_nCapacity;
}

// retail 8239B2E0 PROVISIONAL name: destroys every object waiting in the limbo list, then empties it.
void cLimboListManager::DestroyLimboObjects()
{
    for (tLimboList::iterator it = m_LimboList.begin(); it != m_LimboList.end(); ++it)
    {
        GOM::g_pGameObjectManager->DestroyGameObject(it->pObject);
    }
    m_LimboList.erase(m_LimboList.begin(), m_LimboList.end());
}

// retail 821F3368 (no .pdata)
const Fun_Runtime::cClass& cLimboListManager::RetClass() const
{
    return *g_pClass_cLimboListManager;
}

// retail 821F3378 (no .pdata)
bool cLimboListManager::IsA(const Fun_Runtime::cClass& testClass) const
{
    return g_pClass_cLimboListManager->IsA(testClass);
}
