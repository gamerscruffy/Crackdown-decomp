// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cObjectPrototype.cpp (retail 82393738..; written so far: the destructor).
#include "gameobjectmanager/cObjectPrototype.h"
#include "gameobjectmanager/GOMManager.h"
#include "rws/resource.h"
#include "gamerenderer/cLODClump.h"
#include <string.h>
#include "activitymanager/cActivityManager.h"
#include "gameobjectmanager/cNonGameBase.h"

extern float g_fStreamingInit82C3E590; // retail 82C3E590 PROVISIONAL name: the initial streaming priority

namespace GOM
{

// retail 82393830. The packet's first entry holds the class name; type 0 entries name the prototype and its resources, a
// type 1 entry a 16-bit fixed point value; an "INFO" block overrides the default bounds.
cObjectPrototype::cObjectPrototype(const RWS::CAttributePacket& attr, bool bUnknown)
    : m_pName(""), m_pClass(&Fun_Runtime::cClass::ms_NullClass), m_pObjectClass(&Fun_Runtime::cClass::ms_NullClass),
      m_vBoundsMin(-2.0f, -2.0f, -2.0f), m_vBoundsMax(2.0f, 2.0f, 2.0f)
{
    m_fStreamingPriority = g_fStreamingInit82C3E590;
    m_fRenderStreamingPriority = g_fStreamingInit82C3E590;
    m_pObjectClass = &Fun_Runtime::cClass::RetClass(reinterpret_cast<const char*>(attr.m_Data));
    const Fun_Runtime::cClass* pBase = g_pGameObjectManager->SpawnableBaseClassOf(*m_pObjectClass);
    m_pClass = pBase != 0 ? pBase : &Fun_Runtime::cClass::ms_NullClass;

    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "CSystemCommands";
    cursor.Step(0);
    const char* pEntryName = 0;
    const RWS::CAttributePacket* pEntry = &attr;
    while (pEntry->m_nNextOffset != 0)
    {
        if (pEntry->m_nType == 0)
        {
            pEntryName = reinterpret_cast<const char*>(pEntry->m_Data);
        }
        else if (pEntry->m_nType == 1)
        {
            unsigned int nRaw = pEntry->m_Data[0];
            unsigned short nValue = (unsigned short)(((nRaw >> 8) & 0xFF) | ((nRaw & 0xFF) << 8));
            m_fUnknown40 = (float)((double)nValue * 1.5259021893143654e-05);
        }
        pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    if (pEntryName != 0 && pEntryName[0] != 0 && !(pEntryName[0] == ' ' && pEntryName[1] == 0))
    {
        int nSize = (int)strlen(pEntryName) + 1;
        char* pName = new((eMemType)3, __FILE__, 130) char[nSize];
        if (nSize != 0)
        {
            memcpy(pName, pEntryName, nSize - 1);
            pName[nSize - 1] = 0;
        }
        m_pName = pName;
    }
    else
    {
        GenerateName(attr);
    }

    cursor.m_pEntry = &attr;
    cursor.Step(0);
    pEntry = &attr;
    while (pEntry->m_nNextOffset != 0)
    {
        if (pEntry->m_nType == 0)
        {
            RWS::CResource* pResource = RWS::FindResourceByGuid(RWS::ReadEntryGuid(*pEntry));
            if (pResource != 0)
            {
                pResource->AssociatePrototype(this);
            }
        }
        pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        cursor.Step(1);
    }
    ReCalculateResourceState();
    const Fun_Runtime::Vec3* pInfo = static_cast<const Fun_Runtime::Vec3*>(RWS::FindAttributeBlock(attr, "INFO"));
    if (pInfo != 0)
    {
        m_vBoundsMin = pInfo[0];
        m_vBoundsMax = pInfo[1];
    }
    m_bUnknown44 = bUnknown;
    m_nResourceFlags = 0;
}

// retail 82393738 (deleting destructor 8239DEF0): leaves the manager's tables and its class's prototype list, empties the
// resource list and frees the name; the resource vector's storage and the bases are released after the body.
cObjectPrototype::~cObjectPrototype()
{
    g_pGameObjectManager->UnRegisterPrototype(this);
    m_Resources.erase(m_Resources.begin(), m_Resources.end());
    if (m_pName != 0)
    {
        delete[] m_pName;
        m_pName = 0;
    }
}

// retail 82393BB0 (called from the constructor 82393830 and two other places)
void cObjectPrototype::CollectResources(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "CSystemCommands";
    cursor.Step(0);
    while (cursor.m_pEntry->m_nNextOffset != 0)
    {
        if (cursor.m_pEntry->m_nType == 0)
        {
            RWS::CResource* pResource = RWS::FindResourceByGuid(RWS::ReadEntryGuid(*cursor.m_pEntry));
            if (pResource != 0 && pResource->Virtual_1C())
            {
                m_Resources.push_back(pResource);
            }
        }
        cursor.m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(cursor.m_pEntry) + cursor.m_pEntry->m_nNextOffset);
        cursor.Step(1);
    }
}

// retail 82393C90
unsigned int RetResourceTypeBit(RWS::CResource* pResource)
{
    const wchar_t* pName = pResource->m_pInfo->m_szName;
    if (pName[0] == L'R' && pName[1] == L'e' && pName[2] == L'n' && pName[3] == L'_')
    {
        if (pName[4] == L'L' && pName[5] == L'O' && pName[6] == L'D')
        {
            switch (pName[7])
            {
            case L'1':
                return 2;
            case L'2':
                return 4;
            case L'3':
                return 8;
            case L'4':
                return 0x10;
            default:
                return 0x20;
            }
        }
        return 0x1E;
    }
    if (pName[0] == L'P' && pName[1] == L'h' && pName[2] == L'y' && pName[3] == L'_')
    {
        return 1;
    }
    return 0x20;
}

// retail 82393D80
bool DoesTypeBitCover(int nBits, int nOther)
{
    if (nBits == 0x3F || nBits == nOther)
    {
        return true;
    }
    if (nBits == 0x1E)
    {
        switch (nOther)
        {
        case 2:
        case 4:
        case 8:
        case 0x10:
        case 0x1E:
            return true;
        default:
            return false;
        }
    }
    return false;
}

// Global at 82DE3F99, PROVISIONAL name: makes every resource request go through, forced or not.
extern bool g_bRequestAllResources;

// retail 82393E40: asks for every covered resource still waiting (state 7); true when the last one is already
// idle (state 0) and none is in any other state.
bool cObjectPrototype::RequestResources(int nTypeBits, bool bForce)
{
    bool bResult = true;
    for (tResourceVec::iterator it = m_Resources.begin(); it != m_Resources.end(); ++it)
    {
        RWS::CResource* pResource = *it;
        if (pResource->Virtual_0C() == 0)
            continue;

        if (pResource->Virtual_0C() != 7)
        {
            bResult = false;
        }
        else if (DoesTypeBitCover(nTypeBits, (int)RetResourceTypeBit(pResource)))
        {
            if (bForce || g_bRequestAllResources)
                pResource->Virtual_10(bForce);

            if (bForce && pResource->Virtual_0C() == 5)
            {
                GameRenderer::StopRenderThread();
                if (pResource->m_pInfo && pResource->m_pInfo->m_nUnknown16C == 5)
                    pResource->m_pInfo->Release();
                GameRenderer::StartRenderThread();
            }
            bResult = pResource->Virtual_0C() == 0;
        }
    }
    return bResult;
}

// retail 82393FB0
int cObjectPrototype::CheckResources(int nTypeBits)
{
    int nResult = 0;
    for (tResourceVec::iterator it = m_Resources.begin(); it != m_Resources.end(); ++it)
    {
        RWS::CResource* pResource = *it;
        if (pResource != 0 && pResource->Virtual_1C())
        {
            if (DoesTypeBitCover(nTypeBits, (int)RetResourceTypeBit(pResource)))
            {
                int nValue = pResource->Virtual_0C();
                if (nResult < nValue)
                {
                    nResult = nValue;
                }
            }
        }
    }
    return nResult;
}

// PROVISIONAL stand-ins for the objects and the singleton NotifyResourceLoaded walks.
struct sPrototypeClient
{
    BYTE m_Unknown00[0x98];
    cObjectPrototype* m_pPrototype; // +0x98
    BYTE m_Unknown9C[0xBC - 0x9C];
    const Fun_Runtime::cClass* m_pClassBC; // +0xBC
    BYTE m_UnknownC0[0xF8 - 0xC0];
    BYTE m_bUnknownF8;
    void RenderResourcesLoaded();   // retail 82132610
    void PhysicalResourcesLoaded(); // retail 821326B0
};
struct sPrototypeClientList
{
    DWORD m_Unknown00;
    sPrototypeClient** m_pBegin;
    sPrototypeClient** m_pEnd;
};
extern const Fun_Runtime::cClass g_PrototypeDefaultClass;  // retail 82C3E470
extern sPrototypeClientList& RetObjectsOfClass(cGameObjectManager* pManager, const Fun_Runtime::cClass& cls); // retail 8213BD68

// retail 82394358: tells the objects built from this prototype that a resource has arrived.
void cObjectPrototype::NotifyResourceLoaded(RWS::CResource* pResource)
{
    unsigned char nBit = static_cast<unsigned char>(RetResourceTypeBit(pResource));
    ReCalculateResourceState();
    const Fun_Runtime::cClass* pBase = g_pGameObjectManager->SpawnableBaseClassOf(*m_pClass);
    sPrototypeClientList& list =
        RetObjectsOfClass(g_pGameObjectManager, pBase ? *pBase : g_PrototypeDefaultClass);
    sPrototypeClient** pEnd = list.m_pEnd;
    for (sPrototypeClient** it = list.m_pBegin; it != pEnd; ++it)
    {
        sPrototypeClient* pClient = *it;
        if (pClient->m_pPrototype != this)
            continue;
        if (Activity::cActivityManager::RetActivityManager().Unknown821319D0(pClient->m_pClassBC ? *pClient->m_pClassBC : g_PrototypeDefaultClass)
            && pClient->m_bUnknownF8)
        {
            if (nBit & 0x1E)
                pClient->RenderResourcesLoaded();
            if (nBit & 1)
                pClient->PhysicalResourcesLoaded();
        }
    }
}

// PROVISIONAL stand-ins for NotifyResourceUnload: the vehicle and prop classes it filters on.
extern Fun_Runtime::cClass* g_pClass_cVehicle; // retail 8309E218 (cVehicle.cpp)
extern Fun_Runtime::cClass* g_pClass_cProp;    // retail 830A771C (cProp.cpp)
extern Fun_Runtime::cClass* g_pClass_830A7738; // retail 830A7738 PROVISIONAL name: tested on a prop's +0x34 sub-object

// retail 823947E8 (slot +0x08)
bool cObjectPrototype::HasLoadedResources(unsigned char nMask)
{
    return (m_nResourceFlags & nMask) != 0;
}

// retail 82394088 (this is the streaming client at +0x18 of the prototype): clears the type bits of the resource that went
// away, then runs the leave-state handlers of every object built from the prototype, props included.
void cObjectPrototype::NotifyResourceUnload(RWS::CResource* pResource)
{
    cObjectPrototype* pProto = this;
    unsigned char nBit = static_cast<unsigned char>(RetResourceTypeBit(pResource));
    pProto->m_nResourceFlags &= ~nBit;
    sPrototypeClientList* pList = &RetObjectsOfClass(g_pGameObjectManager, *pProto->m_pClass);
    for (sPrototypeClient** it = pList->m_pBegin; it != pList->m_pEnd; ++it)
    {
        ::cNonGameBase* pObject = reinterpret_cast< ::cNonGameBase*>(*it);
        if ((*it)->m_pPrototype == pProto)
        {
            if ((nBit & 0x1E) != 0 && (pObject->m_nNGBFlags & 2) != 0)
                pObject->LeaveRenderableState();
            if ((nBit & 1) != 0 && (pObject->m_nNGBFlags & 1) != 0)
                pObject->Virtual_68();
            Activity::cActivityManager::RetActivityManager().Unknown82131A88(pObject, nBit);
        }
    }
    // list+0x10 is the class the list was built for
    const Fun_Runtime::cClass* pListClass = *reinterpret_cast<const Fun_Runtime::cClass**>(reinterpret_cast<char*>(pList) + 0x10);
    if (pListClass->IsA(*g_pClass_cVehicle))
    {
        pList = &RetObjectsOfClass(g_pGameObjectManager, *g_pClass_cProp);
        for (sPrototypeClient** it = pList->m_pBegin; it != pList->m_pEnd; ++it)
        {
            char* pSub = reinterpret_cast<char*>(*it);
            if (pSub == 0)
                continue;
            pSub += 0x34;
            if (((char (*)(void*, int))(*(void***)pSub)[1])(pSub, (int)g_pClass_830A7738) == 0)
                continue;
            ::cNonGameBase* pObject = reinterpret_cast< ::cNonGameBase*>(*it);
            if (pObject == 0)
                continue;
            if (*reinterpret_cast<void**>(reinterpret_cast<char*>(pObject) + 0x850) != static_cast<void*>(pProto))
                continue;
            if ((nBit & 0x1E) != 0 && (pObject->m_nNGBFlags & 2) != 0)
                pObject->LeaveRenderableState();
            if ((nBit & 1) != 0 && (pObject->m_nNGBFlags & 1) != 0)
                pObject->Virtual_68();
            Activity::cActivityManager::RetActivityManager().Unknown82131A88(pObject, nBit);
        }
    }
}

// retail 82394490 PROVISIONAL name: moves the cursor on to the next entry that refers to a resource (type 0), or to the end.
void AdvanceToResourceEntry(RWS::CAttributeCursor* pCursor)
{
    const RWS::CAttributePacket* pEntry = pCursor->m_pEntry;
    int nNext = pEntry->m_nNextOffset;
    while (nNext != 0)
    {
        pCursor->m_pEntry = reinterpret_cast<const RWS::CAttributePacket*>(reinterpret_cast<const char*>(pEntry) + pEntry->m_nNextOffset);
        pCursor->Step(1);
        pEntry = pCursor->m_pEntry;
        if (pEntry->m_nNextOffset != 0 && pEntry->m_nType == 0)
        {
            break;
        }
        nNext = pCursor->m_pEntry->m_nNextOffset;
    }
}

// retail 82394530: every resource type bit is set, then cleared for each streamable resource that is loaded.
void cObjectPrototype::ReCalculateResourceState()
{
    m_nResourceFlags = 0x3F;
    for (tResourceVec::iterator it = m_Resources.begin(); it != m_Resources.end(); ++it)
    {
        RWS::CResource* pResource = *it;
        if (pResource != 0 && pResource->Virtual_1C())
        {
            unsigned int nBit = RetResourceTypeBit(pResource);
            if (pResource->Virtual_0C() != 0)
            {
                m_nResourceFlags = m_nResourceFlags & ~nBit;
            }
        }
    }
}

// retail 82394600: the prototype's name comes from the first resource whose name contains "_lod" (the part before it, without a
// leading "export_"); a prototype without one is named after its GUID.
void cObjectPrototype::GenerateName(const RWS::CAttributePacket& attr)
{
    RWS::CAttributeCursor cursor;
    cursor.m_pEntry = &attr;
    cursor.m_pTag = "CSystemCommands";
    cursor.Step(0);
    if (cursor.m_pEntry->m_nNextOffset != 0 && cursor.m_pEntry->m_nType != 0)
    {
        AdvanceToResourceEntry(&cursor);
    }
    while (true)
    {
        const RWS::CAttributePacket* pEntry = cursor.m_pEntry;
        if (pEntry->m_nNextOffset == 0)
        {
            char szGuid[0x32];
            RWS::FormatGuid(szGuid, m_InstanceId);
            char* pName = new((eMemType)3, __FILE__, 0x28B) char[0x32];
            memcpy(pName, szGuid, 0x31);
            pName[0x31] = 0;
            m_pName = pName;
            return;
        }
        RWS::CResource* pResource = RWS::FindResourceByGuid(RWS::ReadEntryGuid(*pEntry));
        if (pResource != 0 && pResource->m_pName != 0)
        {
            char szName[0x100];
            strncpy(szName, pResource->m_pName, 0xFF);
            _strlwr(szName);
            char* pLod = strstr(szName, "_lod");
            if (pLod != 0)
            {
                int nSkip = 0;
                if (strstr(szName, "export_") == szName)
                {
                    nSkip = 7;
                }
                int nLength = (int)(pLod - szName) - nSkip;
                char* pName = new((eMemType)3, __FILE__, 0x27D) char[0x20];
                if (nLength + 1 != 0)
                {
                    memcpy(pName, szName + nSkip, nLength);
                    pName[nLength] = 0;
                }
                m_pName = pName;
                return;
            }
        }
        AdvanceToResourceEntry(&cursor);
    }
}

} // namespace GOM
