// PROVISIONAL file: Burn's AI::Squad.
#include "ai/cSquad.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "ai/missionmanager/cBaseMission.h"
#include "script/cScriptHost.h"

extern Fun_Runtime::cClass* g_pClass_cPrismaticProp; // retail 830A77C0 (cPrismaticProp.cpp)
extern Fun_Runtime::cClass* g_pClass_cDynamicBody;   // retail 83098230 (cDynamicBody.cpp)
extern int g_n82BADDC8;                              // retail 82BADDC8
extern void sub_822037F0(AI::Squad* pSquad);         // retail 822037F0

extern void* g_pClass_8309820C;   // retail 8309820C
extern void* g_pClass_82E523F0;   // retail 82E523F0 (CHARACTER::cCharacter)
extern void* g_pClass_8309E218;   // retail 8309E218 (cVehicle)
extern void* g_pClass_830A33AC;   // retail 830A33AC
extern void* g_pClass_82DEC6BC;   // retail 82DEC6BC

// IsA through a registered-class sub-object (vtbl slot 1)
static inline bool SubIsA(void* pSub, void* pClass)
{
    typedef char (*tIsA)(void*, void*);
    return (*reinterpret_cast<tIsA**>(pSub))[1](pSub, pClass) != 0;
}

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

// retail 82202C88 PROVISIONAL name: decides whether the squad's mission may release/keep pObject (the squad's object, +0x60).
// Returns 0 unless flag 0x1000 is clear (compared with g_n82BADDC8); returns 1 if flag 0x2000 is set.
bool Squad::Unknown82202C88(cNonGameBase* pObject)
{
    char* pObj = reinterpret_cast<char*>(pObject);
    if ((m_nFlags & 0x1000) != static_cast<unsigned int>(g_n82BADDC8))
        return false;
    if ((m_nFlags & 0x2000) != static_cast<unsigned int>(g_n82BADDC8))
        return true;
    void* pSub = pObj + 0x34;
    if (SubIsA(pSub, g_pClass_8309820C))
    {
        typedef char* (*tSlot218)(char*);
        char* pOther = (*reinterpret_cast<tSlot218**>(pObj))[0x218 / 4](pObj);
        if (pOther && SubIsA(pOther + 0x34, g_pClass_82E523F0) && (static_cast<unsigned char>(pOther[0x234D]) & 0x80) == 0)
            return false;
    }
    if (SubIsA(pSub, g_pClass_8309E218))
    {
        int* pList = reinterpret_cast<int*>(pObj + 0xC30);
        int* pElems = reinterpret_cast<int*>(pObj + 0xC40);
        for (unsigned int i = 0; i < static_cast<unsigned int>((*pList - reinterpret_cast<int>(pList) - 0x10) >> 2); ++i)
        {
            char* pPart = reinterpret_cast<char*>(*reinterpret_cast<int*>(pElems[i] + 0xBC));
            if (pPart && pPart != reinterpret_cast<char*>(0x20))
            {
                char* pBase = pPart ? pPart - 0x20 : 0;
                if (SubIsA(pBase + 0x34, g_pClass_830A33AC))
                    return false;
            }
        }
    }
    if (m_pMission->IsInside(reinterpret_cast<cScriptHost*>(pObj + 0x20)))
        return true;
    if (SubIsA(reinterpret_cast<char*>(m_pObject) + 0x34, g_pClass_82DEC6BC))
    {
        typedef char (*tSlotC4)(cNonGameBase*);
        if ((*reinterpret_cast<tSlotC4**>(m_pObject))[0xC4 / 4](m_pObject))
            return true;
    }
    return false;
}

} // namespace AI
