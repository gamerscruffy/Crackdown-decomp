// z:\rtw\depts\prog\libraries\shared\ai\ambientcrimemanager\cAmbientCrimeManager.cpp (part)
#include "cAmbientCrimeManager.h"
#include "cAmbientCrimeInstance.h"
#include "cAmbientCrimeType.h"
#include "ai/cInfo.h"
#include "script/cScriptManager.h"
#include <string.h>
#include <math.h>

cAmbientCrimeManager::cTypeList cAmbientCrimeManager::ms_Types;
cAmbientCrimeManager::cInstanceInfoVector cAmbientCrimeManager::ms_InstanceInfos;
cAmbientCrimeManager::cInstanceList cAmbientCrimeManager::ms_Instances;
cAmbientCrimeManager::cInstanceInfoList cAmbientCrimeManager::ms_EndedInstanceInfos;
int cAmbientCrimeManager::ms_anUnknown82D30F84[9];
int cAmbientCrimeManager::ms_nUnknown82D33398;
int cAmbientCrimeManager::ms_nUnknown82D333A0;

extern int g_n82D33394; // retail 82D33394, number of records checked per call
extern int g_an82D33370[]; // retail 82D33370 PROVISIONAL name

extern int g_n82D3339C; // retail 82D3339C, number of NPC slots (script SetNumberOfNPCSlots)

// retail 821F7030, script "RetNumActiveInstances".
int cAmbientCrimeManager::RetNumActiveInstances()
{
    return ms_Instances.size();
}

// retail 821F7040, script "RetNumInstances".
int cAmbientCrimeManager::RetNumInstances()
{
    return ms_InstanceInfos.size();
}

// retail 821F7070 PROVISIONAL name
unsigned int cAmbientCrimeManager::Unknown821F7070()
{
    return ms_Types.size();
}

// retail 821F7EC8, script "SetNumberOfNPCSlots".
void cAmbientCrimeManager::SetNumberOfNPCSlots(int nSlots)
{
    g_n82D3339C = nSlots;
}

// retail 821F7ED8 PROVISIONAL name
void cAmbientCrimeManager::Unknown821F7ED8(int nCount)
{
    g_n82D33394 = nCount;
}

// retail 821F91A0 PROVISIONAL name
void cAmbientCrimeManager::Unknown821F91A0(int nIndex, int nValue)
{
    g_an82D33370[nIndex] = nValue;
}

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

extern void sub_823989F8(void* pThis); // retail 823989F8 (cNonGameBase::cNonGameBase)
// retail 821F7C80 (PROVISIONAL name): constructor body; sets the five vtables and resets the static crime limits.
void cAmbientCrimeManager_ConstructBody(char* pThis)
{
    sub_823989F8(pThis);
    *(int*)(pThis + 0x18) = (int)Vtbl_820828BC;
    *(int*)(pThis + 0x20) = (int)Vtbl_820828D4;
    *(int*)(pThis + 0x100) = 0;
    cAmbientCrimeManager::ms_nUnknown82D333A0 = 0;
    *(int*)(pThis + 0x34) = (int)Vtbl_820A15F4;
    *(int*)pThis = (int)Vtbl_820827B8;
    g_n82D3339C = 30;
    *(int*)(pThis + 0x40) = (int)Vtbl_820828EC;
    cAmbientCrimeManager::ms_nUnknown82D33398 = 0;
    g_n82D33394 = 20;
    for (int i = 0; i < 9; i++)
        cAmbientCrimeManager::ms_anUnknown82D30F84[i] = 0;
    for (int i = 0; i < 9; i++)
    {
        switch (i)
        {
        case 0:
        case 1:
        case 4:
        case 5:
        case 6:
            g_an82D33370[i] = 30;
            break;
        default:
            g_an82D33370[i] = 0;
            break;
        }
    }
}

extern char* g_p82DE2338;          // retail 82DE2338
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
extern char* sub_8213BD68(void* pMgr, int nType);
extern void* sub_822A30D8(char* p);
extern void sub_821F75F0(char* pInfo, int nValue);

// retail 821F89A0 PROVISIONAL name: tries to spawn one instance for the record (pInfo); bails when the player is near the
// spawn point, a live record overlaps it, or the type's script refuses.
void sub_821F89A0(char* pThis, char* pInfo, int nIndex)
{
    int nCursor = cAmbientCrimeManager::ms_nUnknown82D333A0;
    const char* pName = (*(unsigned int*)(pInfo + 0x18) < 0x10) ? pInfo + 4 : *(char**)(pInfo + 4);
    cAmbientCrimeType* pType = cAmbientCrimeManager::RetType(pName);
    float* pfPos = *(float**)(pInfo + 0x38);

    if (g_p82DE27E4 != 0 && (unsigned int)(*(int*)(g_p82DE27E4 + 0x304) - 3) <= 1)
        return;
    if (pInfo[0x4C] == 1)
        return;
    if (*(float*)(pInfo + 0x48) >
        (float)*(int*)(*(int*)(*(int*)0x82DE2674 + 0x274) + 0x20) * *(float*)0x820722D0)
        return;

    char* pContainer = sub_8213BD68(*(void**)0x82DE267C, *(int*)0x82E523F0);
    void** pIt = *(void***)(pContainer + 4);
    void** pEnd = *(void***)(pContainer + 8);
    for (; pIt != pEnd; pIt++)
    {
        char* pObj = (char*)*pIt;
        if (pObj != 0 && sub_822A30D8(pObj) != 0)
        {
            float vPos[4];
            vPos[0] = *(float*)0x820722DC;
            vPos[1] = *(float*)0x820722DC;
            vPos[2] = *(float*)0x820722DC;
            (*(void (**)(void*, float*))(*(char**)pObj + 0xB4))(pObj, vPos);
            vPos[1] = pfPos[1];
            float dy = vPos[1] - pfPos[1];
            if (dy < 0) dy = -dy;
            if (dy <= pfPos[0xB])
            {
                float dx = vPos[0] - pfPos[0];
                float dz = vPos[2] - pfPos[2];
                if (sqrtf(dx * dx + dz * dz) <= pfPos[0xA])
                    return;
            }
        }
    }

    int nIdx = (unsigned char)pInfo[0x50];
    int nRoom = ((int*)0x82D33370)[nIdx] - cAmbientCrimeManager::ms_anUnknown82D30F84[nIdx];
    int nTotal = *(int*)0x82D3339C - cAmbientCrimeManager::ms_nUnknown82D33398;
    int n = nRoom < nTotal ? nRoom : nTotal;
    if (n <= 0)
        return;
    if (!pType->CanSpawnInstance(nCursor, n))
        return;

    int nCount = *(int*)0x82DE23B8;
    int** pEntries = *(int***)(0x82E03CA0 + 4);
    for (int i = 0; i < nCount; i++)
    {
        char* pOther = (char*)pEntries[i];
        if (pOther[0x4C] == 0)
            continue;
        float* p2 = *(float**)(pOther + 0x38);
        float dx = pfPos[0] - p2[0];
        float dy = pfPos[1] - p2[1];
        float dz = pfPos[2] - p2[2];
        float fSum = p2[0xA] * p2[0xA] + pfPos[0xA] * pfPos[0xA];
        if (dx * dx + dy * dy + dz * dz <= fSum)
            return;
    }

    sub_821F75F0(pInfo, 1);
    int r = pType->CreateInstance(nCursor);
    *(int*)(pInfo + 0x40) = r;
    cAmbientCrimeManager::ms_nUnknown82D33398 += r;
    cAmbientCrimeManager::ms_anUnknown82D30F84[nIdx] += r;
}
// retail 821F8CF8, script "RetInstanceIndex": index of the record named pName in ms_InstanceInfos, or 0x7FFFFFFF.
int cAmbientCrimeManager::RetInstanceIndex(const char* pName)
{
    int nIndex = 0;
    for (cInstanceInfoVector::iterator it = ms_InstanceInfos.begin(); it != ms_InstanceInfos.end(); ++it, ++nIndex)
    {
        if (strcmp((*it)->m_sName.c_str(), pName) == 0)
            return nIndex;
    }
    return 0x7FFFFFFF;
}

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

extern char g_Unknown82BADC8C[]; // retail 82BADC8C (data object)

// retail 821F7020: vtable 820828D4 slot 1 - returns the address of the data object at 82BADC8C (PROVISIONAL name)
void* cAmbientCrimeManager_Slot1_821F7020()
{
    return g_Unknown82BADC8C;
}

// retail 821FAB60 (PROVISIONAL name; vtable 820828BC at +0x18, slot 0): this-adjusting thunk (-0x18) to the scalar deleting destructor DeletingDtor_821F7DB8
extern void* DeletingDtor_821F7DB8(void* pThis, unsigned nFlags);
void* cAmbientCrimeManager_Slot0_821FAB60(char* pThis, unsigned nFlags)
{
    return DeletingDtor_821F7DB8(pThis - 0x18, nFlags);
}


// retail 821FAB50 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x20) tail-calling the scalar deleting destructor
void* cAmbientCrimeManager_Slot0_821FAB50(char* pThis, unsigned nFlags)
{
    return DeletingDtor_821F7DB8(pThis - 0x20, nFlags);
}

// retail 821FAB58 (PROVISIONAL name): secondary vtable slot 0 - this-adjusting thunk (-0x40) tail-calling the scalar deleting destructor
void* cAmbientCrimeManager_Slot0_821FAB58(char* pThis, unsigned nFlags)
{
    return DeletingDtor_821F7DB8(pThis - 0x40, nFlags);
}

// retail 821F8DB0: cAmbientCrimeManager vtable 820828EC slot 3 (PROVISIONAL name): accumulates the container
// sizes, the member at +0xC0 and the nine per-type limit/active pairs into the +0x38 checksum.
void cAmbientCrimeManager_Slot3_821F8DB0(char* pThis)
{
    double* pSum = (double*)(pThis + 0x38);
    unsigned short* pCount = (unsigned short*)(pThis + 0x4A);
    *pSum = (double)(int)cAmbientCrimeManager::ms_InstanceInfos.size() + *pSum;
    *pCount = *pCount + 1;
    *pSum = (double)(int)cAmbientCrimeManager::ms_Types.size() + *pSum;
    *pCount = *pCount + 1;
    *pSum = (double)*(int*)(pThis + 0xC0) + *pSum;
    *pCount = *pCount + 1;
    *pSum = (double)(int)cAmbientCrimeManager::ms_EndedInstanceInfos.size() + *pSum;
    *pCount = *pCount + 1;
    *pSum = (double)(int)cAmbientCrimeManager::ms_Instances.size() + *pSum;
    *pCount = *pCount + 1;
    for (int i = 0; i < 9; ++i)
    {
        *pSum = (double)g_an82D33370[i] + *pSum;
        *pCount = *pCount + 1;
        *pSum = (double)cAmbientCrimeManager::ms_anUnknown82D30F84[i] + *pSum;
        *pCount = *pCount + 1;
    }
}
