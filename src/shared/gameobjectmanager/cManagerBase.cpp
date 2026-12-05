// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cManagerBase.cpp (retail 8239A198..8239B3B0, written so far:
// RetClass, the tick handlers, DeleteGameObject, UnRegisterGameObject and ClearMemoryBlocks; the rest is listed in HANDOFF.md).
// The class is Burn's GOM::cGOMFactory (see cManagerBase.h); cLimboListManager (cLimboListManager.cpp) follows it.
#include <algorithm>
#include "fundamental/cClass.h"
#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"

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
