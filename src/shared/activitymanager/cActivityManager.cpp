// z:\rtw\depts\prog\libraries\shared\activitymanager\cactivitymanager.cpp (part)
#include "activitymanager/cActivityManager.h"
#include "gameobjectmanager/cNonGameBase.h"

extern void sub_82137B68(void* pSlot); // retail 82137B68
void ClearFlag8C(int p);               // retail 82137C10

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
