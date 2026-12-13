// z:\rtw\depts\prog\libraries\shared\ai\DangerousObjectManager/cDangerousObjectManager.cpp (path from retail 82173800)
#include "cDangerousObjectManager.h"
#include "physics/vehiclepartnames.h"
#include "fundamental/Memory.h"
#include "fundamental/Vector.h"
#include "gameobjectmanager/cNonGameBase.h"

cDangerousObjectManager* cDangerousObjectManager::ms_pInstance;

cDangerousObjectManager::~cDangerousObjectManager()
{
    while (m_pHead != 0)
    {
        cDangerousObject* pObject = m_pHead;
        m_pHead = pObject->m_pNext;
        delete pObject;
    }
    ms_pInstance = 0;
}

cDangerousObject* cDangerousObjectManager::AddDangerousObject(cNonGameBase* pObject)
{
    m_pHead = new((eMemType)38, __FILE__, 49) cDangerousObject(pObject, m_pHead);
    m_nCount++;
    return m_pHead;
}

void cDangerousObjectManager::Update()
{
    cDangerousObject* pObject = m_pHead;
    while (pObject != 0 && pObject->m_nRefCount == 0)
    {
        m_pHead = pObject->m_pNext;
        m_nCount--;
        delete pObject;
        pObject = m_pHead;
    }
    while (pObject != 0)
    {
        cDangerousObject* pNext = pObject->m_pNext;
        if (pNext != 0 && pNext->m_nRefCount == 0)
        {
            pObject->m_pNext = pNext->m_pNext;
            m_nCount--;
            delete pNext;
        }
        else
        {
            pObject = pNext;
        }
    }
}

bool cDangerousObject::IsCloserThan(cNonGameBase* pOther, const Fun_Runtime::Vec3& vPosition)
{
    if (m_pObject == 0 || !m_pObject->IsAlive())
    {
        return false;
    }
    if (pOther == 0 || !pOther->IsAlive())
    {
        return true;
    }
    __vector4 vDelta = __vsubfp(m_pObject->Virtual_B8().m_Vector, vPosition.m_Vector);
    float fDistSq = __vmsum3fp(vDelta, vDelta).x;
    __vector4 vOtherDelta = __vsubfp(pOther->Virtual_B8().m_Vector, vPosition.m_Vector);
    return fDistSq < __vmsum3fp(vOtherDelta, vOtherDelta).x;
}
