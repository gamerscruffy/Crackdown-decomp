// z:\rtw\depts\prog\libraries\shared\activitymanager\cactivitymanager.cpp (part)
#include "activitymanager/cActivityManager.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cSpawner.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "fundamental/Matrix.h"
#include "fundamental/cRandGen.h"
#include "commandprocessor/cCommandProcessor.h"
#include "commandprocessor/cConsoleCommand.h"

extern void** sub_821CFDC0(void* pResult, void* pList, void* pNode); // retail 821CFDC0 (std::list erase), declared only

// retail 821313B0 - PROVISIONAL name: true when any entry of the manager's +0x108 list has a +0x14 link whose object
// (link - 8) answers slot 1 with the same value as the argument's +0x18 sub-object.
int sub_821313B0(void* pUnused, char* pObject)
{
    using Activity::cActivityManager;
    char* pMgr = (char*)&cActivityManager::RetActivityManager();
    int* pNode = **(int***)(pMgr + 0x108);
    for (;;)
    {
        pMgr = (char*)&cActivityManager::RetActivityManager();
        if (*(int**)(pMgr + 0x108) == pNode)
            break;
        int nLink = pNode[5];
        if (nLink != 0 && nLink != 0x20)
        {
            void* pSubA = pObject + 0x18;
            int nA = ((int (*)(void*))(*(void***)pSubA)[1])(pSubA);
            void* pSubB = (void*)(nLink - 8);
            int nB = ((int (*)(void*))(*(void***)pSubB)[1])(pSubB);
            if (nB == nA)
                return 1;
        }
        pNode = (int*)*pNode;
    }
    return 0;
}

extern cRandGen g_RandGen_82DE6D34;             // retail 82DE6D34
extern void* sub_82133268(void* pObj, int nArg); // retail 82133268, declared only

// retail 82133510 - PROVISIONAL name: gated by flags at +0x41 (bits 6 and 7 both set => nothing), then a 1-in-N random
// roll (N = ((flags >> 1) & 7) + 1); on success, when flag bit 0 is set, creates the object from +0x38 and notifies it
// through virtual 0x4C.
void* sub_82133510(char* p)
{
    unsigned char nFlags = *(unsigned char*)(p + 0x41);
    if ((nFlags & 0x40) == 0 || (nFlags & 0x80) == 0)
    {
        unsigned int nOdds = ((nFlags >> 1) & 7) + 1;
        if (nOdds != 1 && g_RandGen_82DE6D34.Rand(nOdds) != 0)
            return 0;
        if ((*(unsigned char*)(p + 0x41) & 1) == 0)
            return 0;
        void** pResult = (void**)sub_82133268(p, *(int*)(p + 0x38));
        if (pResult)
            ((void (*)(void*, void*))(*(void***)pResult)[0x4C / 4])(pResult, p);
        return pResult;
    }
    return 0;
}

extern void sub_825B9078(void* pObj, int nArg); // retail 825B9078, declared only
extern void sub_825B90F8(void* pObj, int nArg); // retail 825B90F8, declared only
extern Fun_Runtime::cClass* g_pClass_cProp;      // retail 830A771C (cProp.cpp)

// retail 82134620 - PROVISIONAL name: spawns via 82133510 and, when the result is a cProp, installs the two objects held
// at +0x50/+0x54 into its slots (+0x6D4 + 4*i), activating each (and re-activating when the prop's +0x190 equals
// +0x198 * +0x194).
void* sub_82134620(char* p)
{
    char* pProp = (char*)sub_82133510(p);
    if (pProp != 0)
    {
        void* pSub = pProp + 0x34;
        if (((char (*)(void*, int))(*(void***)pSub)[1])(pSub, (int)g_pClass_cProp) != 0)
        {
            for (unsigned int i = 0; (int)i < 2; i++)
            {
                void* pItem = *(void**)(p + 0x50 + i * 4);
                if (pItem != 0)
                {
                    int nOff = ((i & 0xFF) + 0x1B5) * 4;
                    *(void**)(pProp + nOff) = pItem;
                    sub_825B9078(pItem, 1);
                    if (*(float*)(pProp + 400) == *(float*)(pProp + 0x198) * *(float*)(pProp + 0x194))
                        sub_825B90F8(*(void**)(pProp + nOff), 1);
                }
            }
        }
    }
    return pProp;
}

extern Fun_Runtime::cClass* g_pClass_cTrafficLight; // retail 830A7A7C (cTrafficLight.cpp)
extern void** g_ppUnknownBegin_82DF3D7C;                // retail 82DF3D7C (begin of an array of listener pointers)
extern void** g_ppUnknownEnd_82DF3D80;                  // retail 82DF3D80 (end of the same array)
extern void sub_821CE150(void* pListener, long long nValue); // retail 821CE150, declared only

// retail 821341D0 - PROVISIONAL name: spawns via 82134620 and, when the result is a cTrafficLight, copies the 8 bytes at
// +0x60 into its +0x840, mirrors +0x848 into +0x84C, and notifies every registered listener with the same value.
void sub_821341D0(char* p)
{
    char* pLight = (char*)sub_82134620(p);
    if (pLight != 0)
    {
        void* pSub = pLight + 0x34;
        if (((char (*)(void*, int))(*(void***)pSub)[1])(pSub, (int)g_pClass_cTrafficLight) != 0)
        {
            *(long long*)(pLight + 0x840) = *(long long*)(p + 0x60);
            *(int*)(pLight + 0x84C) = *(int*)(pLight + 0x848);
            void** pEnd = g_ppUnknownEnd_82DF3D80;
            long long nValue = *(long long*)(p + 0x60);
            for (void** pIt = g_ppUnknownBegin_82DF3D7C; pEnd != pIt; pIt++)
                sub_821CE150(*pIt, nValue);
        }
    }
}

// retail 82137270 - PROVISIONAL name: releases a 0x58 x 0x58 table of 8-byte entries (pointer array at +0, count byte at
// +4): every non-null element is deleted through virtual 8 (arg 1), then the array itself is freed; finally the
// trailing fields at +0xF200..+0xF210 are cleared.
void sub_82137270(char* pThis)
{
    for (unsigned int i = 0; i < 0x58; i = (i + 1) & 0xFF)
    {
        for (unsigned int j = 0; j < 0x58; j = (j + 1) & 0xFF)
        {
            char* pEntry = pThis + (i * 0x58 + j) * 8;
            if (*(unsigned char*)(pEntry + 4) != 0)
            {
                void** pIt = *(void***)pEntry;
                void** pEnd = pIt + *(unsigned char*)(pEntry + 4);
                for (; pIt != pEnd; pIt++)
                {
                    void** pObj = (void**)*pIt;
                    if (pObj)
                    {
                        ((void (*)(void*, int))(*(void***)pObj)[8 / 4])(pObj, 1);
                        *pIt = 0;
                    }
                }
                if (*(void**)pEntry)
                {
                    Fun_Runtime::cMemoryBlock block(*(void**)pEntry, Fun_Runtime::eMemCtorType_None);
                    block.Deallocate();
                }
                *(void**)pEntry = 0;
                *(unsigned char*)(pEntry + 4) = 0;
            }
        }
    }
    *(int*)(pThis + 0xF200) = 0;
    *(int*)(pThis + 0xF204) = 0;
    *(int*)(pThis + 0xF208) = 0;
    *(int*)(pThis + 0xF20C) = 0;
    *(short*)(pThis + 0xF210) = 0;
}

// retail 82137B68 - PROVISIONAL name: erase from the +4 list every node whose +0x14 is zero
void sub_82137B68(void* pSlot)
{
    char* p = (char*)pSlot;
    char* pNode = **(char***)(p + 8);
    while (pNode != *(char**)(p + 8))
    {
        if (*(int*)(pNode + 0x14) == 0)
        {
            char* pErase = pNode;
            pNode = *(char**)pNode;
            void* pResult;
            sub_821CFDC0(&pResult, p + 4, pErase);
        }
        else
            pNode = *(char**)pNode;
    }
}
void ClearFlag8C(int p);               // retail 82137C10

// retail 82131198: the factory for the prototype's class builds the object, which then gets streaming priorities.
void Activity::cActivityManager::Unknown82131198(GOM::cSpawner& spawner)
{
    if (spawner.m_pPrototype != 0)
    {
        int nFactory = GOM::g_pGameObjectManager->RetFactoryIndex(*spawner.m_pPrototype->m_pClass);
        GOM::g_pGameObjectManager->m_Factories[nFactory]->Virtual_2C(spawner);
    }

    cNonGameBase* pObject = spawner.m_pObject;
    if (pObject != 0 && m_bUnknown509)
    {
        float fRenderPriority;
        float fPriority;
        Unknown821348D8(pObject, &fRenderPriority, &fPriority);

        spawner.m_pObject->m_fUnknownE4 = fPriority;
        GOM::cObjectPrototype* pPrototype = spawner.m_pObject->m_pPrototype;
        if (pPrototype != 0 && !(pPrototype->m_fStreamingPriority - fPriority >= 0.0f))
            pPrototype->m_fStreamingPriority = fPriority;

        spawner.m_pObject->m_fUnknownE8 = fRenderPriority;
        pPrototype = spawner.m_pObject->m_pPrototype;
        if (pPrototype != 0 && !(pPrototype->m_fRenderStreamingPriority - fRenderPriority >= 0.0f))
            pPrototype->m_fRenderStreamingPriority = fRenderPriority;
    }
}

// retail 821323C0: of the live objects of cls's spawnable base whose m_UnknownE0 is zero, the one with the lowest
// Virtual_D4 value. ORIGINAL BUG: the object list is used without a null check.
cNonGameBase* Activity::cActivityManager::Unknown821323C0(const Fun_Runtime::cClass& cls)
{
    ::cNonGameBase* pVictim = 0;
    const Fun_Runtime::cClass* pBase = GOM::g_pGameObjectManager->SpawnableBaseClassOf(cls);
    cManagerBase::tObjectList* pObjects =
        GOM::g_pGameObjectManager->RetObjectList(pBase != 0 ? *pBase : Fun_Runtime::cClass::ms_NullClass);
    for (cManagerBase::tObjectList::iterator it = pObjects->begin(); it != pObjects->end(); ++it)
    {
        ::cNonGameBase* pObject = *it;
        if (pObject->m_UnknownE0 == 0 && (pVictim == 0 || !(pObject->Virtual_D4() > pVictim->Virtual_D4())))
            pVictim = pObject;
    }
    return pVictim;
}

// retail 82134978: the streaming priority of what the spawner would build. ORIGINAL BUG: m_pLocation is used without
// a null check.
float GOM::cSpawner::Unknown82134978()
{
    float fPriority = 0.0f;
    float fRenderPriority;
    Fun_Runtime::Vec3 vPosition = m_pLocation->GetPos();
    Activity::Unknown821349D8(vPosition, m_nUnknown10, &fRenderPriority, &fPriority);
    return fPriority;
}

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

extern void* sub_821309C0(void* pThis);  // retail 821309C0: cActivityManager constructor (declared only)
extern void Activity_RegisterConsoleCommands_82138FC8(char* p);   // retail 82138FC8, defined below; run on the member at +0x2914

Activity::cActivityManager* Activity::cActivityManager::ms_pActivityManager; // retail 82DE2338

// retail 821324A8: despite the header's name this builds the manager (callers test ms_pActivityManager first).
void Activity::cActivityManager::ActivityManagerMissing()
{
    void* pMem = new((eMemType)3, "z:\\rtw\\depts\\prog\\libraries\\shared\\activitymanager\\cActivityManager.cpp", 0x391) char[0x2CC0];
    cActivityManager* pManager = 0;
    if (pMem)
        pManager = (cActivityManager*)sub_821309C0(pMem);
    ms_pActivityManager = pManager;
    Activity_RegisterConsoleCommands_82138FC8((char*)pManager + 0x2914);
    char aBuffer[16];
    typedef void (*tSlot40)(void*, cActivityManager*);
    ((tSlot40)(*(void***)pManager)[0x40 / 4])(aBuffer, pManager);
}

extern int sub_8213A2F8(void* pList, int nCount);             // retail 8213A2F8: allocates a list sentinel node
extern void sub_82138170(void* pSet, unsigned int nMaximum, int nSlot); // retail 82138170 (cPersistenceSlots::SetMaximum)
extern char Vtbl_82074DB4[];                                  // retail 82074DB4
extern char Vtbl_82074DA8[];                                  // retail 82074DA8
extern char Vtbl_82074DA4[];                                  // retail 82074DA4

extern float g_f820709BC; // retail 820709BC
// retail 821381E8 - PROVISIONAL name: constructs one persistence set (vtable 82074DA8): two list slots of 0x14 bytes each
// (vtable 82074DA4, a sentinel node from 8213A2F8) and a default float at +0x2C. The name the caller passes is ignored.
void cActivityManager_PersistenceSetCtor_821381E8(void* pSetRaw, const wchar_t* pName)
{
    char* pSet = (char*)pSetRaw;
    *(char**)pSet = Vtbl_82074DA8;
    char* pSlot = pSet + 4;
    int* pNodeField = (int*)(pSet + 0x10);
    for (int i = 1; i >= 0; i--)
    {
        *(char**)pSlot = Vtbl_82074DA4;
        int pNode = sub_8213A2F8(pNodeField - 2, 1);
        if (pNode != 0)
            *(int*)pNode = pNode;
        if ((int*)(pNode + 4) != 0)
            *(int*)(pNode + 4) = pNode;
        pNodeField[-1] = pNode;
        pNodeField[0] = 0;
        pSlot += 0x14;
        pNodeField[1] = 0;
        pNodeField += 5;
    }
    *(float*)(pSet + 0x2C) = g_f820709BC;
}

extern void sub_821379C0(void* pSlot);
extern void sub_8253EFC8(void* pList); // retail 8253EFC8 (std::list<...>::clear)
extern char Vtbl_820A1B44[];            // retail 820A1B44
// retail 821380C0 - PROVISIONAL name: persistence set destructor body: runs the slot clean-up over the three slots, then
// clears and frees both list slots (reverse order) and resets the vtable to the base 820A1B44.
void cActivityManager_PersistenceSetDtor_821380C0(char* pThis)
{
    char* pSlot = pThis + 4;
    char* pEnd = pSlot + 0x28;
    *(char**)pThis = Vtbl_82074DA8;
    while (pSlot != pEnd)
    {
        sub_821379C0(pSlot);
        pSlot += 0x14;
    }
    char* pField = pThis + 0x2C + 8;
    char* pObj = pThis + 0x2C - 0x14;
    for (int i = 1; i >= 0; i--)
    {
        pField -= 0x14;
        *(char**)pObj = Vtbl_82074DA4;
        sub_8253EFC8(pField - 4);
        void* pNode = *(void**)pField;
        if (pNode)
        {
            Fun_Runtime::cMemoryBlock block(pNode, Fun_Runtime::eMemCtorType_ArrayNew);
            block.Deallocate();
        }
        *(void**)pField = 0;
        pObj -= 0x14;
    }
    *(char**)pThis = Vtbl_820A1B44;
}

// retail 82137D60 - PROVISIONAL name: constructs the persistence settings block (sPersistenceSettings): the "Vehicle" and
// "SpecialVehicle" sets plus a third set built in place from two list slots, then sets the default maxima
char* cActivityManager_PersistenceSettingsCtor_82137D60(char* pThis)
{
    *(char**)pThis = Vtbl_82074DB4;
    char* pSet0 = pThis + 4;
    cActivityManager_PersistenceSetCtor_821381E8(pSet0, L"Vehicle");
    char* pSet1 = pThis + 0x34;
    cActivityManager_PersistenceSetCtor_821381E8(pSet1, L"SpecialVehicle");
    char* pSet2 = pThis + 0x64;
    *(char**)pSet2 = Vtbl_82074DA8;
    char* pSlot = pThis + 0x68;
    int* pNodeField = (int*)(pThis + 0x74);
    for (int i = 1; i >= 0; i--)
    {
        *(char**)pSlot = Vtbl_82074DA4;
        int pNode = sub_8213A2F8(pNodeField - 2, 1);
        if (pNode != 0)
            *(int*)pNode = pNode;
        if ((int*)(pNode + 4) != 0)
            *(int*)(pNode + 4) = pNode;
        pNodeField[-1] = pNode;
        pNodeField[0] = 0;
        pSlot += 0x14;
        pNodeField[1] = 0;
        pNodeField += 5;
    }
    *(float*)(pThis + 0x90) = 0.2f;
    sub_82138170(pSet0, 2, 0);
    sub_82138170(pSet0, 2, 1);
    sub_82138170(pSet1, 1, 0);
    sub_82138170(pSet1, 0, 1);
    sub_82138170(pSet2, 0xF, 0);
    sub_82138170(pSet2, 0xF, 1);
    return pThis;
}

// ---- debug console command registration (retail 82138FC8; run on the member at cActivityManager+0x2914 by the manager constructor path) ----
extern void sub_82321728(void* pMgr, const void* pName, void* pCallback, int a, const void* pHelp, const void* pArgs, int b, int c); // Cmd::cConsoleCommand::Add
extern void sub_821303E8(void* pMgr, const void* pName, const void* pHelp, const void* pArgs, int a); // retail 821303E8, declared only (registers the enable%s/disable%s command pair)
extern char Glob_82074AA8[], Glob_82074A74[], Glob_82074420[], Glob_82074AF4[], Glob_82074AC4[];
extern char Glob_82074B40[], Glob_82074B0C[], Glob_82074B58[], Glob_82065E90[], Glob_82074B70[];
extern char Glob_82074B94[], Glob_82074BA8[], Glob_82074BBC[], Glob_82074BCC[];
extern void sub_82138728();
extern void sub_821388E8();
extern void sub_82138828();
extern void sub_82138A30();
extern void sub_82138AA0();
extern void sub_82299000();

// PROVISIONAL name: registers the Activity debug console commands (nonphy_target, nonphy_type, nonphy_uid, stresstest, activity_testtype, avoffset, avsetrad, avtest, spawnpoints) on the object p
void Activity_RegisterConsoleCommands_82138FC8(char* p)
{
    sub_82321728(p + 0x04, Glob_82074AA8, (void*)sub_82138728, (int)p, Glob_82074A74, Glob_82074420, 0, 0);
    sub_82321728(p + 0x24, Glob_82074AF4, (void*)sub_821388E8, (int)p, Glob_82074AC4, Glob_82074420, 0, 0);
    sub_82321728(p + 0x44, Glob_82074B40, (void*)sub_82138828, (int)p, Glob_82074B0C, Glob_82074420, 0, 0);
    sub_82321728(p + 0x64, Glob_82074B58, (void*)sub_82299000, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_82321728(p + 0x84, Glob_82074B70, (void*)sub_82299000, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_82321728(p + 0x164, Glob_82074B94, (void*)sub_82138A30, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_82321728(p + 0x144, Glob_82074BA8, (void*)sub_82138AA0, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_82321728(p + 0x184, Glob_82074BBC, (void*)sub_82299000, (int)p, Glob_82065E90, Glob_82074420, 0, 0);
    sub_821303E8(p + 0x204, Glob_82074BCC, Glob_82065E90, Glob_82074420, 0);
}

extern void sub_82130F60(void* pCommandPair); // retail 82130F60 (enable%s/disable%s pair teardown), declared only

// retail 82130D90 PROVISIONAL name: unregisters the Activity console commands registered by
// Activity_RegisterConsoleCommands_82138FC8 (reverse order; the pair at +0x204 goes through 82130F60).
void Activity_UnregisterConsoleCommands_82130D90(char* p)
{
    static const int s_aBefore[] = { 0x388, 0x368, 0x348, 0x328 };
    static const int s_aAfter[] = { 0x1E4, 0x1C4, 0x1A4, 0x184, 0x164, 0x144, 0x124, 0x104, 0xE4, 0xC4, 0xA4, 0x84, 0x64, 0x44, 0x24, 0x04 };
    int i;
    for (i = 0; i < 4 && Cmd::g_pCommandProcessor; ++i)
        Cmd::g_pCommandProcessor->RemoveCommand((Cmd::cConsoleCommand*)(p + s_aBefore[i]));
    sub_82130F60(p + 0x204);
    for (i = 0; i < 16 && Cmd::g_pCommandProcessor; ++i)
        Cmd::g_pCommandProcessor->RemoveCommand((Cmd::cConsoleCommand*)(p + s_aAfter[i]));
}

namespace Activity
{
// retail 82136180 (PROVISIONAL name): as IsPositionInside, but skips the volume pointer equal to pExclude.
bool cPersistenceController::IsPositionInsideExcept(const Fun_Runtime::Vec3& vPosition, const void* pExclude)
{
    typedef bool (*tContains)(void* pVolume, const Fun_Runtime::Vec3* pPosition);
    char* pThis = (char*)this;
    void** pEntry = (void**)(pThis + 0x140);
    void** pEnd = (void**)(pThis + (pThis[0x148] + 0x50) * 4);
    while (pEntry != pEnd)
    {
        void* pVolume = *pEntry;
        if (pVolume != pExclude && (*(tContains*)(*(char**)pVolume + 0xC))(pVolume, &vPosition))
            return true;
        pEntry++;
    }
    return false;
}

// retail 82136200 (PROVISIONAL name): true when any of the volume pointers at +0x140 (count byte at +0x148) answers its vtable slot +0x0C with true.
bool cPersistenceController::IsPositionInside(const Fun_Runtime::Vec3& vPosition)
{
    typedef bool (*tContains)(void* pVolume, const Fun_Runtime::Vec3* pPosition);
    char* pThis = (char*)this;
    void** pEntry = (void**)(pThis + 0x140);
    void** pEnd = (void**)(pThis + (pThis[0x148] + 0x50) * 4);
    while (pEntry != pEnd)
    {
        void* pVolume = *pEntry;
        if ((*(tContains*)(*(char**)pVolume + 0xC))(pVolume, &vPosition))
            return true;
        pEntry++;
    }
    return false;
}


// retail 82137F58 (PROVISIONAL name): runs the slot clean-up 821379C0 over the slot arrays of the three sets (order 0, 2, 1 as retail).
void sPersistenceSettings::DestroySlots()
{
    char* pThis = (char*)this;
    char* pSlot;
    for (pSlot = pThis + 0x08; pSlot != pThis + 0x30; pSlot += 0x14)
        sub_821379C0(pSlot);
    for (pSlot = pThis + 0x68; pSlot != pThis + 0x90; pSlot += 0x14)
        sub_821379C0(pSlot);
    for (pSlot = pThis + 0x38; pSlot != pThis + 0x60; pSlot += 0x14)
        sub_821379C0(pSlot);
}
}

namespace Activity
{
void cActivityManager::Unknown82131A88(::cNonGameBase* pObject, unsigned int nFlags)
{
    const Fun_Runtime::cClass* pClass = pObject->m_pSpawnableClass;
    if (pClass == 0)
        pClass = &Fun_Runtime::cClass::ms_NullClass;
    if (Unknown821319D0(*pClass))
    {
        if ((nFlags & 0x1E) != 0 && (pObject->m_nNGBFlags & 2) != 0)
            pObject->LeaveRenderableState();
        if ((nFlags & 1) != 0 && (pObject->m_nNGBFlags & 1) != 0)
            pObject->Virtual_68();
    }
}
}

extern char g_Vtbl_8207B734[]; // retail 8207B734: vtable of the stack link record built by Unknown82131278
extern void sub_8252D768(void* pList, void* pWhere, void* pRecord); // retail 8252D768 (list insert)

// retail 821378F0 - PROVISIONAL name: adds an object to a persistence slot. Prunes dead nodes, evicts one entry when the slot is
// already at its maximum (+0xC count vs +0x10), marks the object (+0xAC = 1) and inserts a stack link record on the object's ring (+0x20)
// at the front of the slot's list (+4) for the duration of the insert.
void cPersistenceSlot_AddObject_821378F0(char* pSlot, char* pObject)
{
    struct sRecord
    {
        void* m_pVtbl;
        char* m_pNext;
        char* m_pLink;
        char* m_pNode;
    } rec;
    sub_82137B68(pSlot);
    if (*(int*)(pSlot + 0xC) == *(int*)(pSlot + 0x10))
        ClearFlag8C((int)pSlot);
    char* pNode = pObject + 0x20;
    *(char*)(pObject + 0xAC) = 1;
    rec.m_pVtbl = g_Vtbl_8207B734;
    rec.m_pNode = pNode;
    if (pNode != 0)
    {
        char* pLink = pNode + 4;
        rec.m_pLink = pLink;
        rec.m_pNext = *(char**)(pLink + 4);
        *(void**)(pLink + 4) = &rec;
        *(void**)(rec.m_pNext + 8) = &rec;
    }
    sub_8252D768(pSlot + 4, **(void***)(pSlot + 8), &rec);
    if (rec.m_pNode != 0)
    {
        *(char**)(rec.m_pLink + 4) = rec.m_pNext;
        *(char**)(rec.m_pNext + 8) = rec.m_pLink;
    }
}

extern bool sub_824DDD18(char* pObject);                  // retail 824DDD18
// retail 82137A40 - PROVISIONAL name: erases from the slot's list (+4, head sentinel at +8) the first node that refers to the object's
// ring node (object + 0x20, or null for a null object).
void cPersistenceSlot_Remove_82137A40(char* pSlot, char* pObject)
{
    char* pHead = *(char**)(pSlot + 8);
    char* pNode = *(char**)pHead;
    while (pNode != pHead)
    {
        char* pKey = pObject ? pObject + 0x20 : 0;
        if (*(char**)(pNode + 0x14) == pKey)
        {
            void* aResult[1];
            sub_821CFDC0(aResult, pSlot + 4, pNode);
            return;
        }
        pNode = *(char**)pNode;
    }
}

// retail 82137AE8 - PROVISIONAL name: true when the slot's list (head sentinel at +8) holds a node referring to the object's ring node.
bool cPersistenceSlot_Contains_82137AE8(char* pSlot, char* pObject)
{
    char* pHead = *(char**)(pSlot + 8);
    char* pNode = *(char**)pHead;
    while (pNode != pHead)
    {
        char* pKey = pObject ? pObject + 0x20 : 0;
        if (*(char**)(pNode + 0x14) == pKey)
            return true;
        pNode = *(char**)pNode;
    }
    return false;
}

// retail 82138280 - PROVISIONAL name: offers an object to a persistence set (vtable 82074DA8; slots at +4 and +0x18, default float +0x2C).
// Objects whose +0xC40 sub-object has a link at +0xBC are skipped when 824DDD18 is false and virtual 0xC4 is true. Mode 0 stores into slot 0;
// mode 1 stores into slot 1 only when the object's float +0x180 reaches the set's +0x2C and slot 0 does not accept it; others do nothing.
void cPersistenceSet_Offer_82138280(char* pSet, char* pObject, unsigned int nMode)
{
    char* pLink = *(char**)(*(char**)(pObject + 0xC40) + 0xBC);
    if (pLink != 0 && pLink - 0x20 != 0)
    {
        typedef bool (*tVirt)(void*);
        if (!sub_824DDD18(pObject) && (*(tVirt**)pObject)[0xC4 / 4](pObject))
            return;
    }
    char* pSlot1 = pSet + 0x18;
    cPersistenceSlot_Remove_82137A40(pSlot1, pObject);
    if (nMode >= 1)
    {
        if (nMode != 1)
            return;
        if (*(float*)(pObject + 0x180) < *(float*)(pSet + 0x2C))
            return;
        if (cPersistenceSlot_Contains_82137AE8(pSet + 4, pObject))
            return;
        cPersistenceSlot_AddObject_821378F0(pSlot1, pObject);
        return;
    }
    char* pSlot0 = pSet + 4;
    cPersistenceSlot_Remove_82137A40(pSlot0, pObject);
    cPersistenceSlot_AddObject_821378F0(pSlot0, pObject);
}

// retail 82137C80 - PROVISIONAL name: total cost of a persistence slot: its count (+0xC) plus virtual 1 of the sub-object (+0x18) of
// every object (node +0x14 minus 0x20) in its list (head sentinel at +8).
float cPersistenceSlot_GetTotalCost_82137C80(char* pSlot)
{
    float fTotal = (float)*(unsigned int*)(pSlot + 0xC);
    char* pHead = *(char**)(pSlot + 8);
    char* pNode = *(char**)pHead;
    while (pNode != pHead)
    {
        char* pRef = *(char**)(pNode + 0x14);
        if (pRef != 0 && pRef - 0x20 != 0)
        {
            char* pSub = pRef - 0x20 + 0x18;
            typedef int (*tVirt)(void*);
            fTotal += (float)(*(tVirt**)pSub)[1](pSub);
        }
        pNode = *(char**)pNode;
    }
    return fTotal;
}

extern double SumEntries14(int p); // retail 82138360
extern const float g_fOne_820722DC;

// retail 82137FE0 (PROVISIONAL name): total cost of all persistence slots: the three slots at +0x68 (stride 0x14, via
// GetTotalCost) plus the two 0x28-byte entry groups at +0x34 and +0x4.
float cActivityManager_GetTotalPersistenceCost_82137FE0(char* pThis)
{
    char* pSlot = pThis + 0x68;
    char* pEnd = pSlot + 0x28;
    float fTotal = g_fOne_820722DC;
    while (pSlot != pEnd)
    {
        fTotal = cPersistenceSlot_GetTotalCost_82137C80(pSlot) + fTotal;
        pSlot += 0x14;
    }
    float fA = (float)SumEntries14((int)(pThis + 0x34));
    float fB = (float)SumEntries14((int)(pThis + 0x4));
    return (fA + fB) + fTotal;
}

namespace Activity
{
// retail 82131278 (PROVISIONAL name): inserts the object into the list at +0x104. Builds a stack record that links itself
// into the object's ring at +0x24 for the duration of the call, then unlinks. Returns 1.
int cActivityManager::Unknown82131278(char* pObject)
{
    struct sRecord
    {
        void* m_pVtbl;     // +0x00
        char* m_pNext;     // +0x04
        char* m_pLink;     // +0x08
        char* m_pNode;     // +0x0C
    } rec;
    char* pNode = pObject ? pObject + 0x20 : 0;
    rec.m_pVtbl = g_Vtbl_8207B734;
    rec.m_pNode = pNode;
    if (pNode != 0)
    {
        char* pLink = pNode + 4;
        rec.m_pLink = pLink;
        rec.m_pNext = *(char**)(pLink + 4);
        *(void**)(pLink + 4) = &rec;
        *(void**)(rec.m_pNext + 8) = &rec;
    }
    char* pThis = (char*)this;
    sub_8252D768(pThis + 0x104, *(void**)(pThis + 0x108), &rec);
    if (rec.m_pNode != 0)
    {
        *(char**)(rec.m_pLink + 4) = rec.m_pNext;
        *(char**)(rec.m_pNext + 8) = rec.m_pLink;
    }
    return 1;
}
}

extern void sub_821398F8(void* pList); // retail 821398F8 (std::list::clear)

namespace Activity
{
// retail 82131318 (PROVISIONAL name): deletes every game object still held by the list at +0x104, then clears the list.
void cActivityManager::Unknown82131318()
{
    char* pThis = (char*)this;
    char* pEnd = *(char**)(pThis + 0x108);
    for (char** pNode = *(char***)pEnd; pNode != (char**)pEnd; pNode = (char**)*pNode)
    {
        char* pMember = pNode[5];
        if (pMember != 0)
        {
            ::cNonGameBase* pObject = (::cNonGameBase*)(pMember - 0x20);
            if (pObject != 0 && *(int*)((char*)pObject + 0xE0) != 0)
            {
                GOM::g_pGameObjectManager->DeleteGameObject(pObject);
            }
        }
    }
    sub_821398F8(pThis + 0x104);
}
}
