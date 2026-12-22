// PROVISIONAL file: Burn's AI::Squad.
#include "ai/cSquad.h"
#include "gameobjectmanager/cNonGameBase.h"

extern Fun_Runtime::cClass* g_pClass_cPrismaticProp; // retail 830A77C0 (cPrismaticProp.cpp)
extern Fun_Runtime::cClass* g_pClass_cDynamicBody;   // retail 83098230 (cDynamicBody.cpp)
extern int g_n82BADDC8;                              // retail 82BADDC8
extern void sub_822037F0(AI::Squad* pSquad);         // retail 822037F0

namespace AI
{

void Squad::ReleaseFromObject() // retail 822034C0
{
    m_nFlags &= ~0x800;
    if ((m_nFlags & 2) != static_cast<unsigned int>(g_n82BADDC8) ||
        (m_nFlags & 4) != static_cast<unsigned int>(g_n82BADDC8))
    {
        if (!m_pObject->IsAlive())
        {
            typedef const Fun_Runtime::Mtx* (*tRetLocation)(cNonGameBase*);
            const Fun_Runtime::Mtx* pLocation = (*reinterpret_cast<tRetLocation**>(m_pObject))[0xA0 / 4](m_pObject);
            if (pLocation && !m_pObject->IsA(*g_pClass_cPrismaticProp))
                m_mLocation = *pLocation;
            if (m_pObject->IsA(*g_pClass_cDynamicBody))
            {
                typedef bool (*tTest)(cNonGameBase*);
                if ((*reinterpret_cast<tTest**>(m_pObject))[0x32C / 4](m_pObject))
                    m_nFlags |= 0x400;
                else
                    m_nFlags &= ~0x400;
            }
        }
    }
    m_pObject = 0;
    sub_822037F0(this);
}

// retail 82203658: notifies the owning object through two of its virtual slots, then releases it.
void Squad::DetachObject()
{
    typedef void (*tSlotCC)(cNonGameBase*, int);
    typedef void (*tSlot50)(cNonGameBase*, int);
    (*reinterpret_cast<tSlotCC**>(m_pObject))[0xCC / 4](m_pObject, 2);
    (*reinterpret_cast<tSlot50**>(m_pObject))[0x50 / 4](m_pObject, 0);
    ReleaseFromObject();
}

} // namespace AI
