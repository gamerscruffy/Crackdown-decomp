// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cNonGameBase.cpp
// Retail 82398350..8239A070 (cManagerBase.cpp starts at 8239A198). Functions not written yet are listed in
// HANDOFF.md with the reason (missing names/types); nothing here is a placeholder for them.
#include "ai/cSquad.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "activitymanager/cActivityManager.h"
#include "networkcore/cNetBaseManager.h"
#include "script/cExposeObject.h"
#include "script/exposure/cFunctorFactory.h"
#include "script/ExposedStandIns.h"
#include "fundamental/FunctorFactories.h"

// retail 82398350: cNonGameBase's script method registration (CD2: cScriptTypeRegistrar<T>::RegisterMethods, vtable +4).
// Virtual targets bind MSVC vcall thunks (retail 8239D6A0/D6D8/D728/D738); the rest use script/ExposedStandIns.h.
void ExposeMethods_82398350(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetProtoTypeName", &cExposedTarget_8239DB40::RetProtoTypeName));
    pTable->m_Methods.push_back(CreateMethodAt<0x3E, cNonGameBase>("Teleport", &cNonGameBase::Teleport));
    pTable->m_Methods.push_back(CreateConstMethod("ForcePosition", &cExposedTarget_8239DAE0::ForcePosition));
    pTable->m_Methods.push_back(CreateConstMethod("ForceTransform", &cExposedTarget_8239DAD0::ForceTransform));
    pTable->m_Methods.push_back(CreateMethodAt<0x3E, cNonGameBase>("SetGameImportance", &cNonGameBase::SetGameImportance));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178748((int)"RetGameImportance", MethodPayload(&cNonGameBase::RetGameImportance)));
    pTable->m_Methods.push_back(CreateMethod("IsInsideAnyActivityVolume", &cExposedTarget_82399E88::IsInsideAnyActivityVolume));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178748((int)"RetUniqueID", MethodPayload(static_cast<void (cExposedTarget_8239D6F8::*)()>(&cExposedTarget_8239D6F8::RetUniqueID))));
    pTable->m_Methods.push_back(CreateMethod("RetOwner", &cExposedTarget_82353BF0::RetOwner));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsAlive", MethodPayload(&cNonGameBase::IsAlive)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsInPhysicalState", MethodPayload(&cExposedTarget_8213BD58::IsInPhysicalState)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D0B8((int)"RetCentre", MethodPayload(&cExposedTarget_8239DA90::RetCentre)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D0B8((int)"RetLinearVelocity", MethodPayload(&cExposedTarget_8239DA28::RetLinearVelocity)));
    pTable->m_Methods.push_back(CreateConstMethod("RetSpeedSquared", &cNonGameBase::RetSpeedSquared));
}

// retail 823988F0
cNonGameBase::cNonGameBase(const RWS::CAttributePacket& attr) : m_pMemoryBlock(0), m_UnknownAC(0), m_UnknownEC(0)
{
    ConstructCommon();
}

// retail 823989F8
cNonGameBase::cNonGameBase() : m_pMemoryBlock(0), m_UnknownEC(0)
{
    ConstructCommon();
}

// retail 82398D50 (no .pdata). Burn: cNonGameBase::ConstructCommon.
void cNonGameBase::ConstructCommon()
{
    m_pPrototype = 0;
    m_pMemoryBlock = 0;
    m_pOwner = 0;
    m_pSpawner = 0;
    m_pSquad = 0;
    m_nNGBFlags = 0;
    m_pSpawnableClass = 0;
    m_nUniqueID = 0;
    m_pNetInfo = 0;
    m_UnknownC8 = 0;
    m_SafeDeletablePointerCC = Fun_Runtime::cSafeDeletablePointer<cNonGameBase>(0);
    m_UnknownDC = -1;
    m_Unknown38 = 0.0f;
    m_UnknownE0 = 2;
    m_fUnknownE4 = 0.0f;
    m_pFirstChild = 0;
    m_fUnknownE8 = 0.0f;
    m_pNextSibling = 0;
}

// retail 82398E60 (deleting destructor 82398888). Everything is destroyed implicitly: the safe-pointer member
// unlinks itself, then the bases (cSafeDeletable's body is the out-of-line call 8255CF80).
cNonGameBase::~cNonGameBase()
{
}

Fun_Runtime::cClass* cNonGameBase::StaticCreateClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 62) Fun_Runtime::cClass(1006, "cNonGameBase", 0x100);
    return s_pClass;
}

// PROVISIONAL names: the network session object (retail 82DE3EA0, +0x328 is non-zero while a session is up) and the flag
// at 82DE3EA8 that suppresses net registration.
struct sNetSessionPlaceholder
{
    unsigned char m_Unknown00[0x328];
    int m_Unknown328;
};
extern sNetSessionPlaceholder* g_pNetSession; // retail 82DE3EA0
extern int g_nNetRegistrationBlocked;         // retail 82DE3EA8
extern float g_fVec4Default;                  // retail 820722CC PROVISIONAL name: the w written by ScriptRetLinearVelocity
extern unsigned int g_nNextLocalUniqueID; // retail 82BA9AA0 PROVISIONAL name: counts down for locally assigned IDs

// retail 82398B10 - cNonGameBase's vtable slot +0x144 (PROVISIONAL role: adds this object's state to the network-sync checksum; the
// derived classes' overrides call it first). The running sum is the double at +0x38 and +0x4A counts the terms added.
// +0x60 and +0x98 point at related objects (the latter 0x20 past an interface base); an absent one contributes (short)(+0x48 - 1),
// which is also stored back to +0x48.
// (+0x98 == 0x20 is the interface-adjusted null: the pointer minus 0x20 would be 0.)
static inline void NGB_AddTerm(char* p, double dTerm)
{
    *reinterpret_cast<short*>(p + 0x4A) = *reinterpret_cast<short*>(p + 0x4A) + 1;
    *reinterpret_cast<double*>(p + 0x38) = dTerm + *reinterpret_cast<double*>(p + 0x38);
}

static inline int NGB_RetRelatedID(char* pRelated) // vtable slot 1 of the sub-object at +0x18
{
    typedef int (*tIDFn)(void*);
    return reinterpret_cast<tIDFn*>(*reinterpret_cast<int*>(pRelated + 0x18))[1](pRelated + 0x18);
}

void sub_82398B10(char* p)
{
    int nRelated60 = *reinterpret_cast<int*>(p + 0x60);
    if (nRelated60 == 0)
    {
        short nMissing = static_cast<short>(*reinterpret_cast<short*>(p + 0x48) - 1);
        NGB_AddTerm(p, static_cast<double>(nMissing));
        *reinterpret_cast<short*>(p + 0x48) = nMissing;
    }
    else
    {
        int nID = NGB_RetRelatedID(reinterpret_cast<char*>(nRelated60));
        NGB_AddTerm(p, static_cast<double>(nID));
    }
    int nRelated98 = *reinterpret_cast<int*>(p + 0x98);
    if (nRelated98 == 0 || nRelated98 == 0x20)
    {
        short nMissing = static_cast<short>(*reinterpret_cast<short*>(p + 0x48) - 1);
        NGB_AddTerm(p, static_cast<double>(nMissing));
        *reinterpret_cast<short*>(p + 0x48) = nMissing;
    }
    else
    {
        int nID = NGB_RetRelatedID(reinterpret_cast<char*>(nRelated98 - 0x20));
        NGB_AddTerm(p, static_cast<double>(nID));
    }
    NGB_AddTerm(p, static_cast<double>(*reinterpret_cast<unsigned char*>(p + 0x7B) & 1));
    NGB_AddTerm(p, static_cast<double>(*reinterpret_cast<int*>(p + 0x80)));
    NGB_AddTerm(p, static_cast<double>(*reinterpret_cast<int*>(p + 0x88)));
    NGB_AddTerm(p, static_cast<double>(*reinterpret_cast<int*>(p + 0xA0)));
    NGB_AddTerm(p, static_cast<double>(*reinterpret_cast<float*>(p + 0xA4)));
    NGB_AddTerm(p, static_cast<double>(*reinterpret_cast<unsigned char*>(p + 0xAC)));
    NGB_AddTerm(p, static_cast<double>(*reinterpret_cast<unsigned char*>(p + 0x6C)));
}

// retail 82398F38 (vtable slot +0x44). Registers the object with the game object manager when it has a prototype.
Fun_Runtime::RetVal cNonGameBase::Init(GOM::cObjectPrototype* pPrototype)
{
    m_pNetInfo = 0;
    m_SafeDeletablePointerCC = Fun_Runtime::cSafeDeletablePointer<cNonGameBase>(0);
    m_UnknownC8 = 0;
    m_pPrototype = pPrototype;
    if (pPrototype != 0)
    {
        GOM::g_pGameObjectManager->RegisterGameObject(this);
    }
    Virtual_D8(m_nUniqueID);
    AutoAssignUniqueID();
    if (m_bNetStateInitialised == 0)
    {
        InitNetState();
    }
    m_Unknown4C = 0;
    // The result of this virtual call (cRegisteredClass slot 0 on the subobject at +0x34) is unused in retail.
    static_cast<Fun_Runtime::cRegisteredClass*>(this)->RetClass();
    return Fun_Runtime::Ret_OK;
}

// retail 82399128 (vtable slot +0x14)
Fun_Runtime::RetVal cNonGameBase::Init(const RWS::CAttributePacket& attr)
{
    m_pNetInfo = 0;
    m_SafeDeletablePointerCC = Fun_Runtime::cSafeDeletablePointer<cNonGameBase>(0);
    m_UnknownC8 = 0;
    m_pPrototype = 0;
    Virtual_D8(m_nUniqueID);
    AutoAssignUniqueID();
    m_Unknown4C = 0;
    // The result of this virtual call (cRegisteredClass slot 0 on the subobject at +0x34) is unused in retail.
    static_cast<Fun_Runtime::cRegisteredClass*>(this)->RetClass();
    return Fun_Runtime::Ret_OK;
}

// retail 82399280 (vtable slot +0x40): Init without a prototype. Only continues when the virtual at +0xD8 succeeds.
Fun_Runtime::RetVal cNonGameBase::Init()
{
    m_pNetInfo = 0;
    m_SafeDeletablePointerCC = Fun_Runtime::cSafeDeletablePointer<cNonGameBase>(0);
    m_UnknownC8 = 0;
    m_pPrototype = 0;
    Fun_Runtime::RetVal result = Virtual_D8(0);
    if (result.IsOK())
    {
        AutoAssignUniqueID();
        m_Unknown4C = 0;
        // The result of this virtual call (cRegisteredClass slot 0 on the subobject at +0x34) is unused in retail.
        static_cast<Fun_Runtime::cRegisteredClass*>(this)->RetClass();
    }
    return result;
}

// PROVISIONAL, owner module not decompiled yet (the script system, next to cScriptHost 8255CBA0): the script
// manager global (+0x4AC holds the Lua state) and the instance-table teardown run on the object's +0x20 base.
struct sScriptManagerPlaceholder
{
    unsigned char m_Unknown00[0x4AC];
    void* m_pLuaState; // +0x4AC
};
extern sScriptManagerPlaceholder* g_pScriptManager; // retail 82DE403C
void TermInstanceTable(Fun_Runtime::cSafeDeletable* pHost, void* pLuaState); // retail 8255D768 (strings "InstanceTable", "Terminate")

// retail 823993C8 (vtable slot +0x18)
Fun_Runtime::RetVal cNonGameBase::Term()
{
    if (g_pScriptManager != 0 && g_pScriptManager->m_pLuaState != 0)
    {
        TermInstanceTable(this, g_pScriptManager->m_pLuaState);
    }
    if (!(static_cast<Fun_Runtime::cRegisteredClass*>(this)->RetClass() == Fun_Runtime::cClass::ms_NullClass) &&
        GOM::g_pGameObjectManager != 0)
    {
        GOM::g_pGameObjectManager->UnRegisterGameObject(this);
    }
    NullifySafeDeletablePointers();
    if (m_pNetInfo != 0)
    {
        m_pNetInfo->m_Unknown40 = 0;
        m_pNetInfo->m_Unknown1E = 1;
        m_pNetInfo = 0;
    }
    Activity::cActivityManager& activityManager = Activity::cActivityManager::RetActivityManager();
    for (unsigned char nType = 0; nType < 2; ++nType)
    {
        if ((m_nPersistenceFlags & (1 << nType)) != 0)
        {
            activityManager.m_aPersistenceControllers[nType].RemovePersistingObject(this);
        }
    }
    m_nPersistenceFlags = 0;
    m_UnknownF0 = 0;
    m_UnknownF8 = 0;
    SetOwner(0);
    while (m_pFirstChild != 0)
    {
        RemoveChild(m_pFirstChild);
    }
    if (m_pSpawner != 0)
    {
        m_pSpawner->m_pObject = 0;
        SetSpawner(0);
    }
    if (m_pSquad != 0)
    {
        m_pSquad->ReleaseFromObject();
        m_pSquad = 0;
    }
    return Fun_Runtime::Ret_OK;
}

// retail 82399580 (vtable slot +0x98)
Fun_Runtime::RetVal cNonGameBase::TermForReuse()
{
    cNonGameBase::Term();
    return Fun_Runtime::Ret_OK;
}

// retail 823995C0 (vtable slot +0x94) PROVISIONAL name
Fun_Runtime::RetVal cNonGameBase::Virtual_94(const Fun_Runtime::Mtx* pLocation)
{
    m_pNetInfo = 0;
    m_SafeDeletablePointerCC = Fun_Runtime::cSafeDeletablePointer<cNonGameBase>(0);
    m_UnknownC8 = 0;
    GOM::g_pGameObjectManager->RegisterGameObject(this);
    Virtual_AC(pLocation);
    return Fun_Runtime::Ret_OK;
}

// retail 823996D0 (no .pdata; out of line here, inlined into the Init variants above). Burn: cNonGameBase::AutoAssignUniqueID.
void cNonGameBase::AutoAssignUniqueID()
{
    if (g_pNetSession != 0 && m_pNetInfo != 0)
    {
        m_nUniqueID = m_pNetInfo->m_Unknown30 & 0xFFFF;
    }
    else
    {
        m_nUniqueID = g_nNextLocalUniqueID--;
    }
}

// retail 82399728 (vtable slot +0xD8) PROVISIONAL name: registers the object with the net base manager while a net session is up.
Fun_Runtime::RetVal cNonGameBase::Virtual_D8(int nUniqueID)
{
    sNetSessionPlaceholder* pSession = g_pNetSession;
    bool bSessionUp = pSession != 0;
    Fun_Runtime::RetVal result = Fun_Runtime::Ret_OK;
    m_pNetInfo = 0;
    if (bSessionUp && g_nNetRegistrationBlocked == 0 && pSession->m_Unknown328 != 0)
    {
        result = g_pNetBaseManager->RegisterNetBase(this, nUniqueID);
    }
    return result;
}

// retail 82399948
bool cNonGameBase::EnterPhysicalState()
{
    if ((m_nNGBFlags & 1) == 0)
    {
        if (m_pPrototype != 0)
        {
            HandlePhysicalResources(m_pPrototype);
        }
        if (m_pPrototype != 0 && (m_pPrototype->m_nResourceFlags & 1) == 0)
        {
            return false;
        }
        m_nNGBFlags |= 1;
    }
    return true;
}

// retail 82399A10
bool cNonGameBase::EnterRenderableState()
{
    if (m_pPrototype != 0)
    {
        HandleRenderableResources(m_pPrototype);
    }
    if (m_pPrototype == 0 || (m_pPrototype->m_nResourceFlags & 2) != 0 || (m_pPrototype->m_nResourceFlags & 4) != 0 ||
        (m_pPrototype->m_nResourceFlags & 8) != 0)
    {
        m_nNGBFlags |= 2;
        return true;
    }
    return false;
}

// retail 82399AE0 (no .pdata row)
void cNonGameBase::Virtual_80(cNonGameBase* pObject)
{
    if (m_pOwner != 0)
    {
        m_pOwner->Virtual_80(pObject);
    }
}

// retail 82399B00 PROVISIONAL name
bool cNonGameBase::RetResourceState()
{
    return (m_nNGBFlags & 2) == 0 && !Virtual_F0();
}

// Appends pChildToAdd to this object's child list (inlined into SetOwner in retail). The walk gives up after
// 1000 siblings.
__forceinline void cNonGameBase::AddChild(cNonGameBase* pChildToAdd)
{
    cNonGameBase* pChild = m_pFirstChild;
    if (pChild != 0)
    {
        for (int i = 0; i < 1000; ++i)
        {
            if (pChild == pChildToAdd)
            {
                return;
            }
            if (pChild->m_pNextSibling == 0)
            {
                pChildToAdd->m_pOwner = this;
                pChild->m_pNextSibling = pChildToAdd;
                return;
            }
            pChild = pChild->m_pNextSibling;
        }
    }
    else
    {
        pChildToAdd->m_pOwner = this;
        m_pFirstChild = pChildToAdd;
    }
}

// retail 82399B58. Retail walks all descendants of this (fixed 32-entry stack) and the owner's children before
// and after the re-parenting; those walks only read links and their results are unused.
void cNonGameBase::SetOwner(cNonGameBase* pOwner)
{
    if (m_pOwner == pOwner)
    {
        return;
    }
    if (m_pOwner != 0)
    {
        m_pOwner->RemoveChild(this);
    }
    m_pOwner = pOwner;
    cNonGameBase* apStack[32] = { this };
    unsigned char nCount = 1;
    // ORIGINAL BUG: pushes into the fixed 32-entry stack without a bounds check
    while (nCount != 0)
    {
        cNonGameBase* pNode = apStack[--nCount];
        if (pNode->m_pFirstChild != 0)
        {
            apStack[nCount++] = pNode->m_pFirstChild;
        }
        if (pNode->m_pNextSibling != 0)
        {
            apStack[nCount++] = pNode->m_pNextSibling;
        }
    }
    if (pOwner != 0)
    {
        for (cNonGameBase* pChild = pOwner->m_pFirstChild; pChild != 0; pChild = pChild->m_pNextSibling)
        {
        }
        pOwner->AddChild(this);
        for (cNonGameBase* pChild = pOwner->m_pFirstChild; pChild != 0; pChild = pChild->m_pNextSibling)
        {
        }
    }
    bool bHasNetInfo = m_pNetInfo != 0;
    if (bHasNetInfo && m_pOwner != 0 && pOwner->m_pNetInfo != 0)
    {
        m_pNetInfo->m_Unknown24 = pOwner->m_pNetInfo->m_Unknown24;
    }
}

// retail 82399CE8 (no .pdata)
void cNonGameBase::RemoveChild(cNonGameBase* pChildToRemove)
{
    cNonGameBase* pChild = m_pFirstChild;
    if (pChild == 0)
    {
        return;
    }
    if (pChild == pChildToRemove)
    {
        m_pFirstChild = pChild->m_pNextSibling;
    }
    else
    {
        int i = 0;
        for (;;)
        {
            cNonGameBase* pNext = pChild->m_pNextSibling;
            if (pNext == 0)
            {
                return;
            }
            if (pNext == pChildToRemove)
            {
                pChild->m_pNextSibling = pNext->m_pNextSibling;
                break;
            }
            ++i;
            pChild = pNext;
            if (i >= 1000)
            {
                return;
            }
        }
    }
    pChildToRemove->m_pNextSibling = 0;
    pChildToRemove->m_pOwner = 0;
}

// retail 82399E88, script name
bool cNonGameBase::IsInsideAnyActivityVolume()
{
    return Activity::cActivityManager::RetActivityManager().m_aPersistenceControllers[0].IsPositionInside(RetScriptPosition());
}

// retail 82399FC8
extern unsigned int g_Unknown82DE4FA4; // retail 82DE4FA4: passed to cObjectPrototype as its bool argument
GOM::cNonGameBasePrototype::cNonGameBasePrototype(const RWS::CAttributePacket& attr)
    : cObjectPrototype(attr, g_Unknown82DE4FA4 != 0)
{
    m_InstanceId = attr.GetInstanceId();
    g_pGameObjectManager->RegisterPrototype(this);
}

// retail 82392140, PROVISIONAL name: deletes this object through the object manager.
void cNonGameBase::Unknown82392140()
{
    const Fun_Runtime::cClass& rClass = m_pSpawnableClass ? *m_pSpawnableClass : Fun_Runtime::cClass::ms_NullClass;
    if (Activity::cActivityManager::RetActivityManager().Unknown821319D0(rClass))
    {
        Activity::cActivityManager::RetActivityManager();
    }
    GOM::g_pGameObjectManager->DeleteGameObject(this);
}

// retail 8239DA28, script name "RetLinearVelocity" PROVISIONAL helper name (w is set to a constant)
Fun_Runtime::Vec3 ScriptRetLinearVelocity(cNonGameBase* pObject)
{
    const Fun_Runtime::Vec3& v = pObject->Virtual_BC();
    Fun_Runtime::Vec3 result(v.X(), v.Y(), v.Z());
    result.m_Vector.w = g_fVec4Default; // retail 820722CC
    return result;
}

// retail 8239DA90, script name "RetCentre" PROVISIONAL helper name
Fun_Runtime::Vec3 ScriptRetCentre(cNonGameBase* pObject)
{
    return pObject->Virtual_B8();
}

// retail 8239DAF0
void cNonGameBase::Teleport(sFloat3 vPosition)
{
    Virtual_A8(vPosition);
}

// retail 8239DB40. Burn: RetPrototypeName.
const char* cNonGameBase::RetProtoTypeName()
{
    if (m_pPrototype != 0)
    {
        return m_pPrototype->m_pName;
    }
    return RetName();
}

// retail 8239DB88: the class factory entry, builds the object prototype (0x70 bytes, eMem_Prototype).
// The "MakeNew" string is the function-name argument of the allocation, as in every class factory entry.
RWS::CAttributeHandler* cNonGameBase::MakeNew(const RWS::CAttributePacket& attr)
{
    return new(eMem_Prototype, "MakeNew", 138) GOM::cNonGameBasePrototype(attr);
}

// retail 82B21770: static initialiser caching the class descriptor in 830747C8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cNonGameBase = cNonGameBase::StaticCreateClass();

// retail 82B21800: static initialiser registering the class with the RWS class factory (object 830747CC).
RWS_REGISTERCLASS(cNonGameBase, 0x100);

// retail 82B21850: static initialiser registering the class's spawn function with the GOM (object 830747CD).
GOM_REGISTER_SPAWNABLE(cNonGameBase);

// retail 82B21798: cNonGameBase inherits cScriptHost (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cNonGameBase_cScriptHost(*cNonGameBase::StaticCreateClass(), *cScriptHost::StaticCreateClass());

// PROVISIONAL class name: the exposed enum "eGameImportance" (one cExposeObject subclass per enum; static object built by the legacy
// StaticInit_DerivedObject_* initialisers). Owner file chosen by address range only.
class cExposedEnum_eGameImportance : public cExposeObject
{
public:
    virtual const char* RetName() const; // retail 8239DA18 (no .pdata)
    virtual void Expose(lua_State* L);   // retail 823987F8
};

const char* cExposedEnum_eGameImportance::RetName() const { return "eGameImportance"; }

void cExposedEnum_eGameImportance::Expose(lua_State* L)
{
    ExposeSetTableNumber(this, L, "nCritical", 9, 0.0f);
    ExposeSetTableNumber(this, L, "nHigh", 5, 1.0f);
    ExposeSetTableNumber(this, L, "nDefault", 8, 2.0f);
    ExposeSetTableNumber(this, L, "nLow", 4, 3.0f);
}
