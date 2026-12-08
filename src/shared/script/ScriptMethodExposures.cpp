// PROVISIONAL: per-class script method exposure virtuals (vtable +4 of the script-exposed classes). The target classes
// are not known yet; each is a stand-in declaring only the exposed method.
#include "script/cScriptMethodTable.h"
#include "fundamental/Memory.h"
#include "ai/aieventmanager/cProximityEvent.h"
#include "ai/aieventmanager/cTimerFinishedEvent.h"

template <class C, class R>
static __forceinline sScriptMethod<C, R>* CreateMethod(const char* pName, R (C::*pMethod)())
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x38) sScriptMethod<C, R>(pName, pMethod);
}

template <class C, class R, class A>
static __forceinline sScriptConstMethod<C, R, A>* CreateConstMethod(const char* pName, R (C::*pMethod)(A) const)
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x3E) sScriptConstMethod<C, R, A>(pName, pMethod);
}

// The exposed class is multiply derived: retail copies an 8-byte member function pointer (function, this adjustor).
template <class C, class R>
static __forceinline sScriptConstMethod0<C, R>* CreateConstMethod(const char* pName, R (C::*pMethod)() const)
{
    return new((eMemType)0x37, "cFunctorFactory.h", 0x70) sScriptConstMethod0<C, R>(pName, pMethod);
}

// Stand-in targets: named after the first script name bound to them; their signatures only pick the factory overload
// (cFunctorFactory.h line). sExposedValue stands in for a class returned by value.
struct cExposedBaseA { int m_nA; };
struct cExposedBaseB { int m_nB; };
struct sExposedValue { int m_aValue[3]; };
struct cExposedTarget_821E3780 : cExposedBaseA, cExposedBaseB { void RetEntity(); }; // retail 821E3780
struct cExposedTarget_821407B0 : cExposedBaseA, cExposedBaseB { void RetTarget(); }; // retail 821407B0
struct cExposedTarget_821BFCC0 : cExposedBaseA, cExposedBaseB { void RetNodePosition(int) const; }; // retail 821BFCC0
struct cExposedTarget_821E3728 : cExposedBaseA, cExposedBaseB { void HasArrived(); }; // retail 821E3728
struct cExposedTarget_821E3740 : cExposedBaseA, cExposedBaseB { void RetInoperableContext(); }; // retail 821E3740
struct cExposedTarget_821E3748 : cExposedBaseA, cExposedBaseB { sExposedValue RetTargetPosition() const; }; // retail 821E3748
struct cExposedTarget_821E3770 : cExposedBaseA, cExposedBaseB { void RetObject(); }; // retail 821E3770
struct cExposedTarget_821F6838 : cExposedBaseA, cExposedBaseB { void SetLastKnownPosition(int) const; }; // retail 821F6838
struct cExposedTarget_821FB180 : cExposedBaseA, cExposedBaseB { sExposedValue RetDirection() const; }; // retail 821FB180
struct cExposedTarget_82263AF8 : cExposedBaseA, cExposedBaseB { void SetValue(int) const; }; // retail 82263AF8
struct cExposedTarget_82358288 : cExposedBaseA, cExposedBaseB { void RetAttacker(); }; // retail 82358288
struct cExposedTarget_8236BAC0 : cExposedBaseA, cExposedBaseB { sExposedValue RetDamageRadius() const; }; // retail 8236BAC0
struct cExposedTarget_8252DEA8 : cExposedBaseA, cExposedBaseB { void IsInSpawnDoorState(); }; // retail 8252DEA8

// retail 821655E8 (vtable 8207CA10 +4)
void ExposeMethods_821655E8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetEntity", &cExposedTarget_821E3780::RetEntity));
}

// retail 82173550 (vtable 8207B788 +4, shared by the two proximity events' script type registrations 82BAB308 /
// 82BAB32C): CD2's cScriptTypeRegistrar<T>::RegisterMethods.
void ExposeMethods_82173550(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("HasProximityCheckID", &cProximityEvent::HasProximityCheckID));
}

// retail 82165688 (vtable 8207CA68 +4, registration 82BAAFA4)
void ExposeMethods_82165688(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetCorpse", &cExposedTarget_821E3780::RetEntity));
}

// retail 82170CD0 (vtable 8207B630 +4, cTeamMemberAddedEvent's registration 82BAB130)
void ExposeMethods_82170CD0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetMember", &cExposedTarget_821E3780::RetEntity));
}

// retail 82170D70 (vtable 8207CA3C +4, registration 82BAAF80)
void ExposeMethods_82170D70(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetEnemy", &cExposedTarget_821E3780::RetEntity));
}

// retail 82172AF0 (vtable 8207B738 +4, cTimerFinishedEvent's registration 82BAB2BC)
void ExposeMethods_82172AF0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("RetTimerID", &cTimerFinishedEvent::RetTimerID));
    pTable->m_Methods.push_back(CreateConstMethod("HasTimerID", &cTimerFinishedEvent::HasTimerID));
}

// retail 821BF840 (vtable 8207F798 +4)
void ExposeMethods_821BF840(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("RetNodePosition", &cExposedTarget_821BFCC0::RetNodePosition));
}

// retail 821E4C60 (vtable 82080CD8 +4)
void ExposeMethods_821E4C60(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetCarrier", &cExposedTarget_821E3780::RetEntity));
}

// retail 821E5040 (vtable 82080CFC +4)
void ExposeMethods_821E5040(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("HasArrived", &cExposedTarget_821E3728::HasArrived));
}

// retail 821E50E0 (vtable 82080D04 +4)
void ExposeMethods_821E50E0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetInoperableContext", &cExposedTarget_821E3740::RetInoperableContext));
}

// retail 821E5180 (vtable 82080D0C +4)
void ExposeMethods_821E5180(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetEjector", &cExposedTarget_821E3780::RetEntity));
}

// retail 821E5220 (vtable 82080D14 +4)
void ExposeMethods_821E5220(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetTargeter", &cExposedTarget_821E3780::RetEntity));
}

// retail 821E52C0 (vtable 82080D1C +4)
void ExposeMethods_821E52C0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("RetTargetPosition", &cExposedTarget_821E3748::RetTargetPosition));
}

// retail 821E5360 (vtable 82080D24 +4)
void ExposeMethods_821E5360(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetObject", &cExposedTarget_821E3770::RetObject));
}

// retail 821E5510 (vtable 82080D44 +4)
void ExposeMethods_821E5510(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetAttacker", &cExposedTarget_821E3780::RetEntity));
}

// retail 821E6AA0 (vtable 82080DB4 +4)
void ExposeMethods_821E6AA0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetSuccess", &cExposedTarget_821E3728::HasArrived));
}

// retail 821E6CF8 (vtable 82080D60 +4)
void ExposeMethods_821E6CF8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetTarget", &cExposedTarget_821407B0::RetTarget));
}

// retail 821E6D98 (vtable 82080D68 +4)
void ExposeMethods_821E6D98(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetAttacker", &cExposedTarget_82358288::RetAttacker));
}

// retail 821E6E38 (vtable 82080D70 +4)
void ExposeMethods_821E6E38(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetEnemy", &cExposedTarget_82358288::RetAttacker));
}

// retail 821E6ED8 (vtable 82080D78 +4)
void ExposeMethods_821E6ED8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetGrenade", &cExposedTarget_82358288::RetAttacker));
}

// retail 821E7CB0 (vtable 82080D3C +4)
void ExposeMethods_821E7CB0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetInstigator", &cExposedTarget_821E3780::RetEntity));
}

// retail 821E7E78 (vtable 82080DF8 +4)
void ExposeMethods_821E7E78(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetToucher", &cExposedTarget_821E3780::RetEntity));
}

// retail 821E7F18 (vtable 8207CA70 +4)
void ExposeMethods_821E7F18(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetGrenade", &cExposedTarget_821E3780::RetEntity));
}

// retail 821E7FB8 (vtable 82080E00 +4)
void ExposeMethods_821E7FB8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetObject", &cExposedTarget_821E3780::RetEntity));
}

// retail 821F59A0 (vtable 82082358 +4)
void ExposeMethods_821F59A0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("SetLastKnownPosition", &cExposedTarget_821F6838::SetLastKnownPosition));
}

// retail 821FC9C0 (vtable 82082FB4 +4)
void ExposeMethods_821FC9C0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("RetDirection", &cExposedTarget_821FB180::RetDirection));
}

// retail 82270288 (vtable 8208806C +4)
void ExposeMethods_82270288(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("SetValue", &cExposedTarget_82263AF8::SetValue));
}

// retail 82366728 (vtable 8209C3C4 +4)
void ExposeMethods_82366728(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("RetDamageRadius", &cExposedTarget_8236BAC0::RetDamageRadius));
}

// retail 825296F0 (vtable 820C2540/821020D4 +4)
void ExposeMethods_825296F0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("IsInSpawnDoorState", &cExposedTarget_8252DEA8::IsInSpawnDoorState));
}
