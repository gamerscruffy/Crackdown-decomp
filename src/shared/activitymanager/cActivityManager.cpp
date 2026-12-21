// z:\rtw\depts\prog\libraries\shared\activitymanager\cactivitymanager.cpp (part)
#include "activitymanager/cActivityManager.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cSpawner.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "fundamental/Matrix.h"

extern void sub_821CFDC0(void* pResult, void* pList, void* pNode); // retail 821CFDC0 (std::list erase), declared only

// retail 82137B68 - PROVISIONAL name: erase from the +4 list every node whose +0x14 is zero
void sub_82137B68(void* pSlot)
{
    char* p = (char*)pSlot;
    char* pNode = **(char***)(p + 8);
    while (pNode != *(char**)(p + 8))
    {
        if (*(int*)(pNode + 0x14) == 0)
        {
            char* pErase = pNode;
            pNode = *(char**)pNode;
            void* pResult;
            sub_821CFDC0(&pResult, p + 4, pErase);
        }
        else
            pNode = *(char**)pNode;
    }
}
void ClearFlag8C(int p);               // retail 82137C10

// retail 82131198: the factory for the prototype's class builds the object, which then gets streaming priorities.
void Activity::cActivityManager::Unknown82131198(GOM::cSpawner& spawner)
{
    if (spawner.m_pPrototype != 0)
    {
        int nFactory = GOM::g_pGameObjectManager->RetFactoryIndex(*spawner.m_pPrototype->m_pClass);
        GOM::g_pGameObjectManager->m_Factories[nFactory]->Virtual_2C(spawner);
    }

    cNonGameBase* pObject = spawner.m_pObject;
    if (pObject != 0 && m_bUnknown509)
    {
        float fRenderPriority;
        float fPriority;
        Unknown821348D8(pObject, &fRenderPriority, &fPriority);

        spawner.m_pObject->m_fUnknownE4 = fPriority;
        GOM::cObjectPrototype* pPrototype = spawner.m_pObject->m_pPrototype;
        if (pPrototype != 0 && !(pPrototype->m_fStreamingPriority - fPriority >= 0.0f))
            pPrototype->m_fStreamingPriority = fPriority;

        spawner.m_pObject->m_fUnknownE8 = fRenderPriority;
        pPrototype = spawner.m_pObject->m_pPrototype;
        if (pPrototype != 0 && !(pPrototype->m_fRenderStreamingPriority - fRenderPriority >= 0.0f))
            pPrototype->m_fRenderStreamingPriority = fRenderPriority;
    }
}

// retail 821323C0: of the live objects of cls's spawnable base whose m_UnknownE0 is zero, the one with the lowest
// Virtual_D4 value. ORIGINAL BUG: the object list is used without a null check.
cNonGameBase* Activity::cActivityManager::Unknown821323C0(const Fun_Runtime::cClass& cls)
{
    ::cNonGameBase* pVictim = 0;
    const Fun_Runtime::cClass* pBase = GOM::g_pGameObjectManager->SpawnableBaseClassOf(cls);
    cManagerBase::tObjectList* pObjects =
        GOM::g_pGameObjectManager->RetObjectList(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass);
    for (cManagerBase::tObjectList::iterator it = pObjects->begin(); it != pObjects->end(); ++it)
    {
        ::cNonGameBase* pObject = *it;
        if (pObject->m_UnknownE0 == 0 && (pVictim == 0 || !(pObject->Virtual_D4() > pVictim->Virtual_D4())))
            pVictim = pObject;
    }
    return pVictim;
}

// retail 82134978: the streaming priority of what the spawner would build. ORIGINAL BUG: m_pLocation is used without
// a null check.
float GOM::cSpawner::Unknown82134978()
{
    float fPriority = 0.0f;
    float fRenderPriority;
    Fun_Runtime::Vec3 vPosition = m_pLocation->GetPos();
    Activity::Unknown821349D8(vPosition, m_nUnknown10, &fRenderPriority, &fPriority);
    return fPriority;
}

// retail 82138170: sets one slot's maximum and drops the objects above it.
#pragma inline_depth(0)
void Activity::cPersistenceSlots::SetMaximum(unsigned int nMaximum, int nSlot)
{
    sSlot* pSlot = &m_aSlots[nSlot];
    sub_82137B68(pSlot);
    int nExcess = pSlot->m_nCount - (int)nMaximum;
    pSlot->m_nMaximum = nMaximum;
    if (nExcess > 0)
    {
        unsigned int nRemaining = nExcess;
        do
        {
            ClearFlag8C((int)pSlot);
        } while (--nRemaining != 0);
    }
}
#pragma inline_depth()

// retail 821300D0: forgets a held object.
void Activity::cPersistenceController::RemovePersistingObject(cNonGameBase* pObject)
{
    std::map<int, cNonGameBase*>::iterator it = m_Objects.find((int)pObject->RetUniqueID());
    if (it != m_Objects.end())
        m_Objects.erase(it);
}

extern void* sub_821309C0(void* pThis);  // retail 821309C0: cActivityManager constructor (declared only)
extern void sub_82138FC8(void* pThis);   // retail 82138FC8 (declared only), run on the member at +0x2914

Activity::cActivityManager* Activity::cActivityManager::ms_pActivityManager; // retail 82DE2338

// retail 821324A8: despite the header's name this builds the manager (callers test ms_pActivityManager first).
void Activity::cActivityManager::ActivityManagerMissing()
{
    void* pMem = new((eMemType)3, "z:\\rtw\\depts\\prog\\libraries\\shared\\activitymanager\\cActivityManager.cpp", 0x391) char[0x2CC0];
    cActivityManager* pManager = 0;
    if (pMem)
        pManager = (cActivityManager*)sub_821309C0(pMem);
    ms_pActivityManager = pManager;
    sub_82138FC8((char*)pManager + 0x2914);
    char aBuffer[16];
    typedef void (*tSlot40)(void*, cActivityManager*);
    ((tSlot40)(*(void***)pManager)[0x40 / 4])(aBuffer, pManager);
}
