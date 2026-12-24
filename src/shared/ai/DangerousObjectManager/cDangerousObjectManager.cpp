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

extern char* g_pUnknown82DE2674; // retail 82DE2674 (cGameManager instance; +0x274 -> +0x20 is the game time in ms)

bool cDangerousObject::CanBeUsedBy(cNonGameBase* pAsker)
{
    if (m_pObject != 0)
    {
        char* pSide = *(char**)((char*)pAsker + 0x114);
        if (pSide != 0)
        {
            unsigned int nSide = *(unsigned int*)(pSide + 0x64);
            if (nSide < 9)
            {
                int nNow = *(int*)(*(char**)(g_pUnknown82DE2674 + 0x274) + 0x20);
                if (nNow - m_nLastCheckTime[nSide] >= 1000)
                {
                    // vslot 0x3C8 = index 242 of the object's vtable
                    typedef bool (__thiscall *pfnUsable)(cNonGameBase*);
                    pfnUsable pfn = (pfnUsable)(*(void***)m_pObject)[0x3C8 / 4];
                    m_bCanBeUsed[nSide] = pfn(m_pObject);
                    m_nLastCheckTime[nSide] = nNow;
                }
                return m_bCanBeUsed[nSide];
            }
        }
    }
    return true;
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

extern Fun_Runtime::cClass* g_pClass_cCWHeavyWeapon; // retail 8306BC28
extern Fun_Runtime::cClass* g_pClass_cCWFirearm;     // retail 8306BC18

typedef char (*VFuncIsKindOf82173BF0)(void* pThis, void* pClass);

bool cDangerousObject::Unknown82173BF0(void* pWeapon)
{
    char* pSub = (char*)pWeapon + 0x34;
    void** pVtbl = *(void***)pSub;
    if (((VFuncIsKindOf82173BF0)pVtbl[1])(pSub, g_pClass_cCWHeavyWeapon) != 0)
    {
        return true;
    }
    pVtbl = *(void***)pSub;
    if (((VFuncIsKindOf82173BF0)pVtbl[1])(pSub, g_pClass_cCWFirearm) == 0)
    {
        return false;
    }
    char* pInfo = *(char**)((char*)pWeapon + 0x98);
    char* pObj = (char*)m_pObject;
    return *(float*)(pObj + 0x190) <=
        (float)*(unsigned int*)(pInfo + 0x240) * *(float*)(*(char**)(pInfo + 0x310) + 0x2C) *
        *(float*)(*(char**)(pObj + 0x98) + 0xC4);
}
