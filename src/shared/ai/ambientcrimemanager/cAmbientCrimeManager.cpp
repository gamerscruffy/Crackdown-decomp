// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeManager.cpp (part)
#include "cAmbientCrimeManager.h"
#include "cAmbientCrimeInstance.h"
#include "ai/cInfo.h"
#include <string.h>

cAmbientCrimeManager::cInstanceInfoVector cAmbientCrimeManager::ms_InstanceInfos;
cAmbientCrimeManager::cInstanceList cAmbientCrimeManager::ms_Instances;
cAmbientCrimeManager::cInstanceInfoList cAmbientCrimeManager::ms_EndedInstanceInfos;
int cAmbientCrimeManager::ms_nUnknown82D333A0;

// retail 821F8290.
void cAmbientCrimeManager::RegisterNewInstance(const char* pTypeName, const char* pName, const char* pInfoName,
                                               int nUnknown)
{
    ms_InstanceInfos.push_back(new(eMem_AI, __FILE__, 210)
                                   cAmbientCrimeInstanceInfo(pTypeName, pName, pInfoName, nUnknown));
    ms_nUnknown82D333A0 = 0;
}

// retail 821F8318.
cAmbientCrimeInstance* cAmbientCrimeManager::NewInstance(unsigned int nIndex)
{
    cAmbientCrimeInstanceInfo* pInfo = nIndex < ms_InstanceInfos.size() ? ms_InstanceInfos[nIndex] : 0;
    // The cInfo's position (its first member) is passed as the spawn position.
    cAmbientCrimeInstance* pInstance = new(eMem_AI, __FILE__, 224) cAmbientCrimeInstance(
        pInfo->m_sName.c_str(), *reinterpret_cast<const Fun_Runtime::Vec3*>(pInfo->m_pInfo->m_vPosition));
    ms_Instances.push_back(pInstance);
    return pInstance;
}

// retail 821F83E8.
void cAmbientCrimeManager::SetHasEnded(const char* pName)
{
    cAmbientCrimeInstanceInfo* pInfo = RetInstanceInfo(pName);
    if (pInfo->m_bUnknown4C)
    {
        for (cInstanceInfoList::iterator it = ms_EndedInstanceInfos.begin(); it != ms_EndedInstanceInfos.end(); ++it)
        {
            if (strcmp((*it)->m_sName.c_str(), pName) == 0)
            {
                return;
            }
        }
        ms_EndedInstanceInfos.push_back(pInfo);
    }
}

// retail 821F84C0 (no .pdata).
cAmbientCrimeInstanceInfo* cAmbientCrimeManager::RetInstanceInfo(const char* pName)
{
    for (cInstanceInfoVector::iterator it = ms_InstanceInfos.begin(); it != ms_InstanceInfos.end(); ++it)
    {
        if (strcmp((*it)->m_sName.c_str(), pName) == 0)
        {
            return *it;
        }
    }
    return 0;
}

// retail 821F87B0.
void cAmbientCrimeManager::EndQueuedInstances()
{
    if (ms_EndedInstanceInfos.size() != 0)
    {
        for (cInstanceInfoList::iterator it = ms_EndedInstanceInfos.begin(); it != ms_EndedInstanceInfos.end(); ++it)
        {
            EndInstance(*it);
        }
        ms_EndedInstanceInfos.clear();
    }
}
