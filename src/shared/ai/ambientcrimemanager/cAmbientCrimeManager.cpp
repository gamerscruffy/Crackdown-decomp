// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeManager.cpp (part)
#include "cAmbientCrimeManager.h"
#include "cAmbientCrimeInstance.h"
#include "cAmbientCrimeType.h"
#include "ai/cInfo.h"
#include "script/cScriptManager.h"
#include <string.h>

cAmbientCrimeManager::cTypeList cAmbientCrimeManager::ms_Types;
cAmbientCrimeManager::cInstanceInfoVector cAmbientCrimeManager::ms_InstanceInfos;
cAmbientCrimeManager::cInstanceList cAmbientCrimeManager::ms_Instances;
cAmbientCrimeManager::cInstanceInfoList cAmbientCrimeManager::ms_EndedInstanceInfos;
int cAmbientCrimeManager::ms_anUnknown82D30F84[9];
int cAmbientCrimeManager::ms_nUnknown82D33398;
int cAmbientCrimeManager::ms_nUnknown82D333A0;

// retail 821F7EE8.
cAmbientCrimeType* cAmbientCrimeManager::NewType(const char* pName)
{
    cAmbientCrimeType* pType = new(eMem_AI, __FILE__, 142) cAmbientCrimeType(pName);
    ms_Types.push_front(pType);
    return pType;
}

// retail 821F7FE0.
void cAmbientCrimeManager::DeleteType(cAmbientCrimeType* pType)
{
    EndQueuedInstances();
    // ORIGINAL BUG: no end check; pType must be in ms_Types.
    cTypeList::iterator itType = ms_Types.begin();
    while (*itType != pType)
    {
        ++itType;
    }
    // ORIGINAL BUG: the body runs once before the end check, so an empty ms_InstanceInfos reads past its end.
    cInstanceInfoVector::iterator it = ms_InstanceInfos.begin();
    do
    {
        if (strcmp((*it)->m_sTypeName.c_str(), pType->m_sName.c_str()) == 0)
        {
            if ((*it)->m_bUnknown4C)
            {
                EndInstance(*it);
            }
            delete *it;
            *it = 0;
            it = ms_InstanceInfos.erase(it);
        }
        else
        {
            ++it;
        }
    } while (it != ms_InstanceInfos.end());
    delete *itType;
    *itType = 0;
    ms_Types.erase(itType);
}

// retail 821F81E0 (no .pdata).
cAmbientCrimeType* cAmbientCrimeManager::RetType(const char* pName)
{
    for (cTypeList::iterator it = ms_Types.begin(); it != ms_Types.end(); ++it)
    {
        if (strcmp((*it)->m_sName.c_str(), pName) == 0)
        {
            return *it;
        }
    }
    return 0;
}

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

// retail 821F8570.
void cAmbientCrimeManager::EndInstance(cAmbientCrimeInstanceInfo* pInfo)
{
    RetType(pInfo->m_sTypeName.c_str())->DestroyInstance(pInfo->m_sName.c_str());
    pInfo->SetUnknown4C(false);
    for (cInstanceList::iterator it = ms_Instances.begin(); it != ms_Instances.end(); ++it)
    {
        if (strcmp(pInfo->m_sName.c_str(), (*it)->m_sName.c_str()) == 0)
        {
            ms_nUnknown82D33398 -= pInfo->m_nUnknown40;
            ms_anUnknown82D30F84[pInfo->m_nUnknown50] -= pInfo->m_nUnknown40;
            if (cScriptManager::ms_pInstance && cScriptManager::ms_pInstance->RetLuaState())
            {
                (*it)->TerminateInstanceTable(cScriptManager::ms_pInstance->RetLuaState());
            }
            delete *it;
            *it = 0;
            ms_Instances.remove(*it);
            return;
        }
    }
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

extern char Vtbl_820827B8[]; // retail 820827B8
extern char Vtbl_820828BC[]; // retail 820828BC
extern char Vtbl_820828D4[]; // retail 820828D4
extern char Vtbl_820A15F4[]; // retail 820A15F4
extern char Vtbl_820828EC[]; // retail 820828EC
extern void sub_82398E60(void* pThis); // retail 82398E60 (cNonGameBase::~cNonGameBase)
// retail 821F7E20 (PROVISIONAL name): destructor body; deletes every registered crime type.
void cAmbientCrimeManager_DestroyBody(char* pThis)
{
    *(int*)pThis = (int)Vtbl_820827B8;
    *(int*)(pThis + 0x18) = (int)Vtbl_820828BC;
    *(int*)(pThis + 0x20) = (int)Vtbl_820828D4;
    *(int*)(pThis + 0x34) = (int)Vtbl_820A15F4;
    *(int*)(pThis + 0x40) = (int)Vtbl_820828EC;
    while (cAmbientCrimeManager::ms_Types.size() != 0)
        cAmbientCrimeManager::DeleteType(*cAmbientCrimeManager::ms_Types.begin());
    sub_82398E60(pThis);
}

extern char* g_p82DE2338;          // retail 82DE2338
extern int g_n82D33394;            // retail 82D33394, number of records checked per call
extern char sub_82136200(void* pObject, void* pPosition); // retail 82136200 (cPersistenceController::IsPositionInside)
extern void sub_821F89A0(char* pThis, char* pInfo, int nIndex);

// retail 821F8848 PROVISIONAL name: round-robin over ms_InstanceInfos (cursor ms_nUnknown82D333A0, g_n82D33394 steps); when a record's
// in-volume flag (+0x3C) changes it is stored, and on entering sub_821F89A0 runs (ending the loop) and pThis+0x100 is incremented, else decremented.
void sub_821F8848(char* pThis)
{
    int nCount = (int)cAmbientCrimeManager::ms_InstanceInfos.size();
    if (nCount == 0)
        return;
    bool bDone = false;
    int nStep = 0;
    int aPos[4];
    char* pPlayer = g_p82DE2338;
    if (g_n82D33394 > 0)
    {
        do
        {
            if (bDone)
                return;
            char* pInfo = (char*)cAmbientCrimeManager::ms_InstanceInfos[cAmbientCrimeManager::ms_nUnknown82D333A0];
            char cOld = pInfo[0x3C];
            char cNew = sub_82136200(pPlayer + 0x120, aPos);
            if (cOld != cNew)
            {
                if (cNew != pInfo[0x3C])
                    pInfo[0x3C] = cNew;
                if (cNew == 0)
                    *(int*)(pThis + 0x100) = *(int*)(pThis + 0x100) - 1;
                else
                {
                    sub_821F89A0(pThis, pInfo, cAmbientCrimeManager::ms_nUnknown82D333A0);
                    bDone = true;
                    *(int*)(pThis + 0x100) = *(int*)(pThis + 0x100) + 1;
                }
            }
            cAmbientCrimeManager::ms_nUnknown82D333A0++;
            if (cAmbientCrimeManager::ms_nUnknown82D333A0 == nCount)
            {
                cAmbientCrimeManager::ms_nUnknown82D333A0 = 0;
                if (nCount < g_n82D33394)
                    bDone = true;
            }
            nStep++;
        } while (nStep < g_n82D33394);
    }
}

extern void* g_p82DE3EA8;          // retail 82DE3EA8
extern char* g_p82DE27E4;          // retail 82DE27E4
extern char* XUIFE_SingletonInstance_821FA2D0();
extern char* XL_SingletonInstance_821FA3D8();

// retail 821F91B8
bool cAmbientCrimeManager::RetDoBossAndFinaleCrimeChecks()
{
    if (g_p82DE3EA8)
    {
        char* pObject = *(char**)(g_p82DE27E4 + 0x4dc);
        if (!pObject)
            return false;
        return pObject[0x13d] == 0;
    }
    if (XUIFE_SingletonInstance_821FA2D0()[0x12] && XL_SingletonInstance_821FA3D8()[0x6bf])
        return false;
    return true;
}
