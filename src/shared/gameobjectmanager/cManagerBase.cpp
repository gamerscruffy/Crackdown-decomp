// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cManagerBase.cpp (retail 8239A198..8239B3B0, written so far:
// RetClass, the tick handlers, DeleteGameObject, UnRegisterGameObject and ClearMemoryBlocks; the rest is listed in HANDOFF.md).
// The class is Burn's GOM::cGOMFactory (see cManagerBase.h); cLimboListManager (cLimboListManager.cpp) follows it.
#include <algorithm>
#include "fundamental/cClass.h"
#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cSpawner.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "fundamental/Matrix.h"
#include "activitymanager/cActivityManager.h"

// retail 82391C30
void InsertSortedObject(cManagerBase::tObjectList& list, cNonGameBase* pObject)
{
    cManagerBase::tObjectList::iterator it = list.begin();
    int nCount = list.end() - list.begin();
    while (nCount > 0)
    {
        int nHalf = nCount / 2;
        if (it[nHalf] < pObject)
        {
            it += nHalf + 1;
            nCount -= nHalf + 1;
        }
        else
        {
            nCount = nHalf;
        }
    }
    list.insert(it, pObject);
}

// retail 8239A198. Builds the class descriptor on first use: class ID 1949478750, size 0x44.
Fun_Runtime::cClass* cManagerBase::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 23) Fun_Runtime::cClass(1949478750, "cManagerBase", 0x44);
    return s_pClass;
}

// retail 82B219C8: static initialiser caching the class descriptor in 830747D4 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cManagerBase = cManagerBase::StaticCreateClass();

// retail 8215CEC0 (vtable +0x00): returns the cached class descriptor.
Fun_Runtime::cClass* cManagerBase::Virtual_00()
{
    return g_pClass_cManagerBase;
}

// retail 8215CED0 (vtable +0x04) PROVISIONAL: IsA against the cached class descriptor.
bool cManagerBase::Virtual_04(const Fun_Runtime::cClass& testClass)
{
    return g_pClass_cManagerBase->IsA(testClass);
}

// retail 8239BE50 (vtable +0x48) PROVISIONAL: if the object at +4 is set, clears +4/+8/+0xC/+0x10 and that object's +0x1C.
void cManagerBase::Virtual_48()
{
    char* pThis = reinterpret_cast<char*>(this);
    char* pOther = *reinterpret_cast<char**>(pThis + 4);
    if (pOther == 0)
        return;
    *reinterpret_cast<int*>(pThis + 0xC) = 0;
    *reinterpret_cast<int*>(pThis + 0x8) = 0;
    *reinterpret_cast<int*>(pThis + 0x10) = 0;
    *reinterpret_cast<int*>(pOther + 0x1C) = 0;
    *reinterpret_cast<int*>(pThis + 0x4) = 0;
}

// retail 8239A328 (body; deleting 8239A2C0, vtable +0x08): only the member vectors' destructors (memory blocks, prototypes,
// objects, in reverse declaration order).
cManagerBase::~cManagerBase()
{
}

// retail 8239A3E0 (vtable +0x18): iMsgRunningPreTick. Every object is ticked with itself recorded as the protected
// object; if its destruction was requested meanwhile it is deleted afterwards and the walk resumes at the same index.
void cManagerBase::PreTickUpdate(float fTime)
{
    tObjectList::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        g_pProtectedObject82DE2688 = *it;
        tObjectList::iterator itFirst = m_Objects.begin();
        (*it)->ResetNetTickTime(); // a member of the cNetRoleObject base: the +0x40 offset is added without a null test
        g_pProtectedObject82DE2688->PreTickUpdate(fTime);
        if (g_bDeleteDeferred82DE2685)
        {
            g_pProtectedObject82DE2688 = 0;
            DeleteGameObject(*it);
            it = m_Objects.begin() + (it - itFirst);
        }
        else
        {
            ++it;
        }
        g_bDeleteDeferred82DE2685 = false;
    }
    g_pProtectedObject82DE2688 = 0;
}

// retail 8239A4F8 (vtable +0x1C): iMsgRunningTick.
void cManagerBase::TickUpdate(float fTime)
{
    tObjectList::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        cNonGameBase* pObject = *it;
        g_pProtectedObject82DE2688 = pObject;
        int nIndex = it - m_Objects.begin();
        if (pObject->m_SafeDeletablePointerCC.m_pPtr == 0)
        {
            pObject->m_UnknownC8 = 0;
        }
        pObject->TickUpdate(fTime);
        g_pProtectedObject82DE2688->Virtual_64();
        if (g_pProtectedObject82DE2688->m_pNetInfo != 0)
        {
            g_pProtectedObject82DE2688->m_pNetInfo->m_fUnknown4C += fTime;
        }
        if (g_bDeleteDeferred82DE2685)
        {
            g_pProtectedObject82DE2688 = 0;
            DeleteGameObject(*it);
            it = m_Objects.begin() + nIndex;
        }
        else
        {
            ++it;
        }
        g_bDeleteDeferred82DE2685 = false;
    }
    g_pProtectedObject82DE2688 = 0;
}

// retail 824EEC88 (vtable +0x20): iMsgRunningPostTick.
void cManagerBase::PostTickUpdate(float fTime)
{
    tObjectList::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        cNonGameBase* pObject = *it;
        g_pProtectedObject82DE2688 = pObject;
        int nIndex = it - m_Objects.begin();
        pObject->PostTickUpdate(fTime);
        if (g_bDeleteDeferred82DE2685)
        {
            g_pProtectedObject82DE2688 = 0;
            DeleteGameObject(*it);
            it = m_Objects.begin() + nIndex;
        }
        else
        {
            ++it;
        }
        g_bDeleteDeferred82DE2685 = false;
    }
    g_pProtectedObject82DE2688 = 0;
}

// retail 8239A648 (vtable +0x24): iMsgPreRenderTick.
void cManagerBase::PreRenderTickUpdate(float fTime)
{
    tObjectList::iterator it = m_Objects.begin();
    while (it != m_Objects.end())
    {
        g_pProtectedObject82DE2688 = *it;
        tObjectList::iterator itFirst = m_Objects.begin();
        g_pProtectedObject82DE2688->PreRenderTickUpdate(fTime);
        if (g_bDeleteDeferred82DE2685)
        {
            g_pProtectedObject82DE2688 = 0;
            DeleteGameObject(*it);
            it = m_Objects.begin() + (it - itFirst);
        }
        else
        {
            ++it;
        }
        g_bDeleteDeferred82DE2685 = false;
    }
    g_pProtectedObject82DE2688 = 0;
}

// retail 8239A748 (vtable +0x28). When the class has no free slot, the activity manager picks an object to delete;
// a spawner with m_nUnknown10 set only replaces one whose value is below its own.
cNonGameBase* cManagerBase::Spawn(GOM::cSpawner& spawner)
{
    if (GOM::g_pGameObjectManager != 0)
    {
        const Fun_Runtime::cClass* pClass = spawner.m_pPrototype->m_pClass;
        if (pClass->RetID() != (unsigned int)-1)
        {
            Activity::cActivityManager* pActivityManager = Activity::cActivityManager::ms_pActivityManager;
            bool bSpawn = true;
            if (!GOM::g_pGameObjectManager->HasFreeSlot(*pClass))
            {
                cNonGameBase* pVictim = pActivityManager->Unknown821323C0(*pClass);
                if (pVictim == 0 || (spawner.m_nUnknown10 != 0 && pVictim->Virtual_D4() >= spawner.Unknown82134978()))
                    bSpawn = false;
                else
                    GOM::g_pGameObjectManager->DeleteGameObject(pVictim);
            }
            if (bSpawn)
                pActivityManager->Unknown82131198(spawner);
        }
    }

    cNonGameBase* pObject = spawner.m_pObject;
    if (pObject != 0 && pObject->m_pNetInfo != 0)
        pObject->m_pNetInfo->m_nUnknown26 = g_pGameManager82DE3EA0->m_pSession->m_nUnknown50;
    return pObject;
}

// retail 8239A868 (no .pdata; vtable +0x30): the destruction itself is the game object manager's (82392058).
void cManagerBase::DeleteGameObject(cNonGameBase* pObject)
{
    GOM::g_pGameObjectManager->DestroyGameObject(pObject);
}

// retail 8239A878 (no .pdata; vtable +0x3C)
void cManagerBase::RegisterGameObject(cNonGameBase* pObject)
{
    InsertSortedObject(m_Objects, pObject);
}

// retail 8239A880 (vtable +0x40). The object list is kept sorted by pointer. ORIGINAL BUG: the element at the lower
// bound is erased without checking that it is this object.
void cManagerBase::UnRegisterGameObject(cNonGameBase* pObject)
{
    tObjectList::iterator it = m_Objects.begin();
    int nCount = m_Objects.end() - m_Objects.begin();
    while (nCount > 0)
    {
        int nHalf = nCount / 2;
        if (it[nHalf] < pObject)
        {
            it += nHalf + 1;
            nCount -= nHalf + 1;
        }
        else
        {
            nCount = nHalf;
        }
    }
    m_Objects.erase(it);
}

// retail 8239A930 (vtable +0x34): fails without a prototype, when the prototype's class has no spawnable base the game
// object manager accepts, or when the location lies 30 units or more outside the world bounds; otherwise refreshes the
// prototype's resource state and fails only if the spawner demands loaded resources (+0x1D) the prototype lacks.
Fun_Runtime::RetVal cManagerBase::Virtual_34(GOM::cSpawner* pSpawner)
{
    if (pSpawner->m_pPrototype != 0)
    {
        GOM::cGameObjectManager* pManager = GOM::g_pGameObjectManager;
        const Fun_Runtime::cClass* pBase = pManager->SpawnableBaseClassOf(*pSpawner->m_pPrototype->m_pClass);
        if (pManager->IsSpawnableBaseClass(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass))
        {
            if (pSpawner->m_pLocation != 0)
            {
                Fun_Runtime::Vec3 vPos = pSpawner->m_pLocation->GetPos();
                __vector4 vClamped = __vminfp(g_pWorldBounds82DE3EEC->m_vMax.m_Vector,
                                             __vmaxfp(g_pWorldBounds82DE3EEC->m_vMin.m_Vector, vPos.m_Vector));
                __vector4 vDelta = __vsubfp(vClamped, vPos.m_Vector);
                bool bNear = __vmsum3fp(vDelta, vDelta).x < 900.0f;
                if (!bNear)
                {
                    return g_RetFailed82C3E5C0;
                }
            }
            static_cast<ResourceManager::cStreamingResourceClient*>(pSpawner->m_pPrototype)->ReCalculateResourceState();
            if (!pSpawner->m_bUnknown1D || (pSpawner->m_pPrototype->m_nResourceFlags & 1) != 0)
            {
                return Fun_Runtime::Ret_OK;
            }
        }
    }
    return g_RetFailed82C3E5C0;
}

// retail 8239AA98 (vtable +0x38): hands the built object to the spawner and finishes it: unique ID (only in a game with
// no helicam blocker (82DE3EA8)), the spawn flag global, +0xE0, owner, and the session byte in its net info.
Fun_Runtime::RetVal cManagerBase::Virtual_38(GOM::cSpawner* pSpawner, cNonGameBase* pObject)
{
    sGameManagerPlaceholder* pGameManager = g_pGameManager82DE3EA0;
    pSpawner->m_pObject = pObject;
    bool bHaveGameManager = pGameManager != 0;
    if (bHaveGameManager && g_pHelicamBlocker == 0 && pSpawner->m_nUniqueID != 0)
    {
        pObject->m_nUniqueID = pSpawner->m_nUniqueID;
    }
    g_bUnknown82DE2684 = pSpawner->m_bUnknown1C;
    pSpawner->m_pObject->m_UnknownE0 = pSpawner->m_nUnknown10;
    pSpawner->m_pObject->SetOwner(pSpawner->m_pOwner);
    if (pSpawner->m_pObject != 0 && pSpawner->m_pObject->m_pNetInfo != 0)
    {
        pSpawner->m_pObject->m_pNetInfo->m_nUnknown26 = pGameManager->m_pSession->m_nUnknown50;
    }
    return Fun_Runtime::Ret_OK;
}

// retail 8239AB50 (vtable +0x44): the first free block of the first memory block list (the class is ignored).
GOM::cMemoryBlock* cManagerBase::GetMemoryBlock(const Fun_Runtime::cClass* /*pClass*/)
{
    for (unsigned int i = 0; i < m_MemoryBlockLists[0]->m_nSize; ++i)
    {
        if (m_MemoryBlockLists[0]->m_pListHead[i].bFree)
        {
            return &m_MemoryBlockLists[0]->m_pListHead[i];
        }
    }
    return 0;
}

// retail 8239ABA8 (vtable +0x14): one list of m_nCapacity blocks, each big enough for the largest class derived from the
// spawnable class.
void cManagerBase::InitMemoryBlocks()
{
    GOM::cMemoryBlockList* pList = new((eMemType)3, __FILE__, 352) GOM::cMemoryBlockList(m_nCapacity);
    m_MemoryBlockLists.push_back(pList);
    tMemoryBlockListVec::iterator itFirst = m_MemoryBlockLists.begin();
    (*itFirst)->Init(GOM::g_pGameObjectManager->RetLargestDerivedSize(*m_pSpawnableClass), (eMemType)3);
}

// retail 82297560: one allocation for all the blocks, then each block's slice of it.
void GOM::cMemoryBlockList::Init(unsigned int nBlockSize, eMemType nMemType)
{
    m_pData = (unsigned char*)Fun_Runtime::AllocateNormalForced(m_nSize * nBlockSize, 16, nMemType);
    for (unsigned int i = 0; i < m_nSize; ++i)
        m_pListHead[i].pMemory = m_pData + i * nBlockSize;
}

// retail 8239AC30
void cManagerBase::ClearMemoryBlocks()
{
    for (tMemoryBlockListVec::iterator it = m_MemoryBlockLists.begin(); it != m_MemoryBlockLists.end(); ++it)
    {
        if (*it != 0)
        {
            delete *it;
            *it = 0;
        }
    }
    m_MemoryBlockLists.erase(m_MemoryBlockLists.begin(), m_MemoryBlockLists.end());
}
