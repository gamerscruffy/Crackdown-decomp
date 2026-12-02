// z:\rtw\depts\prog\libraries\shared\gameobjectmanager\cNonGameBase.cpp
// Retail 82398350..8239A070 (cManagerBase.cpp starts at 8239A198). Functions not written yet are listed in
// HANDOFF.md with the reason (missing names/types); nothing here is a placeholder for them.
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/GOMManager.h"
#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cProtoRegistrar.h"

// retail 823988F0
cNonGameBase::cNonGameBase(const RWS::CAttributePacket& attr) : m_Unknown9C(0), m_UnknownAC(0), m_UnknownEC(0)
{
    ConstructCommon();
}

// retail 823989F8
cNonGameBase::cNonGameBase() : m_Unknown9C(0), m_UnknownEC(0)
{
    ConstructCommon();
}

// retail 82398D50 (no .pdata). Burn: cNonGameBase::ConstructCommon.
void cNonGameBase::ConstructCommon()
{
    m_pPrototype = 0;
    m_Unknown9C = 0;
    m_pOwner = 0;
    m_pSpawner = 0;
    m_pSquad = 0;
    m_nNGBFlags = 0;
    m_UnknownBC = 0;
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

Fun_Runtime::cClass* cNonGameBase::RetClass()
{
    static Fun_Runtime::cClass* s_pClass =
        new((eMemType)35, __FILE__, 62) Fun_Runtime::cClass(1006, "cNonGameBase", 0x100);
    return s_pClass;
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

// retail 82399B58. Retail also walks all descendants of this and the owner's children before and after the
// re-parenting with a fixed 31-entry stack; those walks only read links and their results are unused.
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
    if (pOwner != 0)
    {
        pOwner->AddChild(this);
    }
    if (m_pNetInfo != 0 && m_pOwner != 0 && pOwner->m_pNetInfo != 0)
    {
        m_pNetInfo->m_Unknown24 = pOwner->m_pNetInfo->m_Unknown24;
    }
}

// Appends pChildToAdd to this object's child list (inlined into SetOwner in retail). The walk gives up after
// 1000 siblings.
void cNonGameBase::AddChild(cNonGameBase* pChildToAdd)
{
    cNonGameBase* pChild = m_pFirstChild;
    if (pChild == 0)
    {
        pChildToAdd->m_pOwner = this;
        m_pFirstChild = pChildToAdd;
        return;
    }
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

// retail 82399FC8
extern unsigned int g_Unknown82DE4FA4; // retail 82DE4FA4: passed to cObjectPrototype as its bool argument
GOM::cNonGameBasePrototype::cNonGameBasePrototype(const RWS::CAttributePacket& attr)
    : cObjectPrototype(attr, g_Unknown82DE4FA4 != 0)
{
    m_InstanceId = attr.GetInstanceId();
    g_pGameObjectManager->RegisterPrototype(this);
}

// retail 8239DB88 (cNonGameBase::MakeNew, the class factory entry) builds a GOM::cNonGameBasePrototype
// (0x70 bytes, eMem_Prototype, cNonGameBase.h line 138). It stays in core/ClassFactoryMakers.cpp for now:
// written here, LTCG inlines the prototype constructor into it (80 instead of 104 bytes) and it stops matching.

// retail 82B21770: static initialiser caching the class descriptor in 830747C8 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cNonGameBase = cNonGameBase::RetClass();

// retail 82B21800: static initialiser registering the class with the RWS class factory (object 830747CC).
RWS_REGISTERCLASS(cNonGameBase, 0x100);

// retail 82B21850: static initialiser registering the class's spawn function with the GOM (object 830747CD).
GOM_REGISTER_SPAWNABLE(cNonGameBase);

class cScriptHost
{
public:
    static Fun_Runtime::cClass* RetClass(); // retail 8255CBA0
};

// retail 82B21798: cNonGameBase inherits cScriptHost (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cNonGameBase_cScriptHost(*cNonGameBase::RetClass(), *cScriptHost::RetClass());
