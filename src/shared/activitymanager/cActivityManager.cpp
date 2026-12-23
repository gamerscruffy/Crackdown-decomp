// z:\rtw\depts\prog\libraries\shared\activitymanager\cactivitymanager.cpp (part)
#include "activitymanager/cActivityManager.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cSpawner.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "fundamental/Matrix.h"
#include "commandprocessor/cCommandProcessor.h"
#include "commandprocessor/cConsoleCommand.h"

extern void sub_821CFDC0(void* pResult, void* pList, void* pNode); // retail 821CFDC0 (std::list erase), declared only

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

extern void sub_821381E8(void* pSet, const wchar_t* pName);   // retail 821381E8: persistence set constructor (named)
extern int sub_8213A2F8(void* pList, int nCount);             // retail 8213A2F8: allocates a list sentinel node
extern void sub_82138170(void* pSet, unsigned int nMaximum, int nSlot); // retail 82138170 (cPersistenceSlots::SetMaximum)
extern char Vtbl_82074DB4[];                                  // retail 82074DB4
extern char Vtbl_82074DA8[];                                  // retail 82074DA8
extern char Vtbl_82074DA4[];                                  // retail 82074DA4

// retail 82137D60 - PROVISIONAL name: constructs the persistence settings block (sPersistenceSettings): the "Vehicle" and
// "SpecialVehicle" sets plus a third set built in place from two list slots, then sets the default maxima
char* cActivityManager_PersistenceSettingsCtor_82137D60(char* pThis)
{
    *(char**)pThis = Vtbl_82074DB4;
    char* pSet0 = pThis + 4;
    sub_821381E8(pSet0, L"Vehicle");
    char* pSet1 = pThis + 0x34;
    sub_821381E8(pSet1, L"SpecialVehicle");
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

extern void sub_821379C0(void* pSlot);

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
