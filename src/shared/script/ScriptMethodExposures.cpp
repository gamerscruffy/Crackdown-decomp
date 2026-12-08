// PROVISIONAL: per-class script method exposure virtuals (vtable +4 of the script-exposed classes). The target classes
// are not known yet; each is a stand-in declaring only the exposed method.
#include "script/cScriptMethodTable.h"
#include "fundamental/Memory.h"
#include "fundamental/FunctorFactories.h"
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

#define EXPOSE_NEW(LINE) new((eMemType)0x37, "cFunctorFactory.h", LINE)

template <class C, class R, class A1, class A2>
static __forceinline sScriptMethodBase* CreateMethod(const char* pName, R (C::*pMethod)(A1, A2))
{
    return EXPOSE_NEW(0x44) sScriptMethodN<C, R (C::*)(A1, A2)>(pName, pMethod);
}

template <class C, class R, class A1, class A2, class A3>
static __forceinline sScriptMethodBase* CreateMethod(const char* pName, R (C::*pMethod)(A1, A2, A3))
{
    return EXPOSE_NEW(0x4A) sScriptMethodN<C, R (C::*)(A1, A2, A3)>(pName, pMethod);
}

template <class C, class R, class A1, class A2, class A3, class A4, class A5>
static __forceinline sScriptMethodBase* CreateMethod(const char* pName, R (C::*pMethod)(A1, A2, A3, A4, A5))
{
    return EXPOSE_NEW(0x56) sScriptMethodN<C, R (C::*)(A1, A2, A3, A4, A5)>(pName, pMethod);
}

template <class R>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)())
{
    return EXPOSE_NEW(0xA2) sScriptFunction<R (*)()>(pName, pOwner, pFunction);
}

template <class R, class A1>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)(A1))
{
    return EXPOSE_NEW(0xA8) sScriptFunction<R (*)(A1)>(pName, pOwner, pFunction);
}

template <class R, class A1, class A2>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)(A1, A2))
{
    return EXPOSE_NEW(0xAE) sScriptFunction<R (*)(A1, A2)>(pName, pOwner, pFunction);
}

template <class R, class A1, class A2, class A3>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)(A1, A2, A3))
{
    return EXPOSE_NEW(0xB4) sScriptFunction<R (*)(A1, A2, A3)>(pName, pOwner, pFunction);
}

template <class R, class A1, class A2, class A3, class A4>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner, R (*pFunction)(A1, A2, A3, A4))
{
    return EXPOSE_NEW(0xBA) sScriptFunction<R (*)(A1, A2, A3, A4)>(pName, pOwner, pFunction);
}

template <class R, class A1, class A2, class A3, class A4, class A5>
static __forceinline sScriptMethodBase* CreateFunction(const char* pName, void* pOwner,
                                                       R (*pFunction)(A1, A2, A3, A4, A5))
{
    return EXPOSE_NEW(0xC0) sScriptFunction<R (*)(A1, A2, A3, A4, A5)>(pName, pOwner, pFunction);
}

// The out-of-line member factories (FunctorFactories.cpp) take the 8-byte member function pointer as one 64-bit value.
template <class M>
static __forceinline __int64 MethodPayload(M pMethod)
{
    union { M m_pMethod; __int64 m_nPayload; } u;
    u.m_pMethod = pMethod;
    return u.m_nPayload;
}

// Static function stand-ins return a type keyed by the retail exposure vtable, one template instantiation each.
struct sExposedRet_8207B344;
struct sExposedRet_8207B348;
struct sExposedRet_8207B34C;
struct sExposedRet_8207B7CC;
struct sExposedRet_8207B80C;
struct sExposedRet_82083DB8;
struct sExposedRet_820BC3C4;
struct sExposedRet_820DB228;
struct sExposedRet_820DB22C;
struct sExposedRet_820E8100;
struct sExposedRet_8207B388;
struct sExposedRet_8207B38C;
struct sExposedRet_8207B390;
struct sExposedRet_8207B394;
struct sExposedRet_8207B3AC;
struct sExposedRet_8207B3B0;
struct sExposedRet_82082750;
struct sExposedRet_82082760;
struct sExposedRet_82087C54;
struct sExposedRet_82087C58;
struct sExposedRet_82087C5C;
struct sExposedRet_82087C60;
struct sExposedRet_820A7AF8;
struct sExposedRet_820E69BC;
struct sExposedRet_820E69C0;

// Stand-in targets: named after the first script name bound to them; their signatures only pick the factory overload
// (cFunctorFactory.h line). sExposedValue stands in for a class returned by value.
struct cExposedBaseA { int m_nA; };
struct cExposedBaseB { int m_nB; };
struct sExposedValue { int m_aValue[3]; };
struct cExposedTarget_821E3780 : cExposedBaseA, cExposedBaseB { void RetEntity(); }; // retail 821E3780
struct cExposedTarget_821407B0 : cExposedBaseA, cExposedBaseB { void RetTarget(); void RetDamageLocationEnum(); void RetDamageType(); }; // retail 821407B0
struct cExposedTarget_821BFCC0 : cExposedBaseA, cExposedBaseB { void RetNodePosition(int) const; }; // retail 821BFCC0
struct cExposedTarget_821E3728 : cExposedBaseA, cExposedBaseB { void HasArrived(); }; // retail 821E3728
struct cExposedTarget_821E3740 : cExposedBaseA, cExposedBaseB { void RetInoperableContext(); sExposedValue RetOldLevel() const; }; // retail 821E3740
struct cExposedTarget_821E3748 : cExposedBaseA, cExposedBaseB { sExposedValue RetTargetPosition() const; }; // retail 821E3748
struct cExposedTarget_821E3770 : cExposedBaseA, cExposedBaseB { void RetObject(); }; // retail 821E3770
struct cExposedTarget_821F6838 : cExposedBaseA, cExposedBaseB { void SetLastKnownPosition(int) const; }; // retail 821F6838
struct cExposedTarget_821FB180 : cExposedBaseA, cExposedBaseB { sExposedValue RetDirection() const; }; // retail 821FB180
struct cExposedTarget_82263AF8 : cExposedBaseA, cExposedBaseB { void SetValue(int) const; }; // retail 82263AF8
struct cExposedTarget_82358288 : cExposedBaseA, cExposedBaseB { void RetAttacker(); }; // retail 82358288
struct cExposedTarget_8236BAC0 : cExposedBaseA, cExposedBaseB { sExposedValue RetDamageRadius() const; }; // retail 8236BAC0
struct cExposedTarget_8252DEA8 : cExposedBaseA, cExposedBaseB { void IsInSpawnDoorState(); }; // retail 8252DEA8
struct cExposedTarget_8213FF68 : cExposedBaseA, cExposedBaseB { void RetType(); }; // retail 8213FF68
struct cExposedTarget_8213FF88 : cExposedBaseA, cExposedBaseB { void RetSource(); }; // retail 8213FF88
struct cExposedTarget_821400A8 : cExposedBaseA, cExposedBaseB { void RetInstigator(); }; // retail 821400A8
struct cExposedTarget_82172C38 : cExposedBaseA, cExposedBaseB { void HasCustomEventID(int) const; }; // retail 82172C38
struct cExposedTarget_821E36F8 : cExposedBaseA, cExposedBaseB { void HasID(int) const; }; // retail 821E36F8
struct cExposedTarget_821E3718 : cExposedBaseA, cExposedBaseB { void RetID(); }; // retail 821E3718
struct cExposedTarget_821E37A8 : cExposedBaseA, cExposedBaseB { void RetVolume(); }; // retail 821E37A8
struct cExposedTarget_821E38B8 : cExposedBaseA, cExposedBaseB { sExposedValue IsDeleted() const; }; // retail 821E38B8
struct cExposedTarget_821E75D8 : cExposedBaseA, cExposedBaseB { void IsEntering(); void IsLeftLeg(); }; // retail 821E75D8
struct cExposedTarget_821E8A58 : cExposedBaseA, cExposedBaseB { void RetInstigator(); }; // retail 821E8A58
struct cExposedTarget_821E8A78 : cExposedBaseA, cExposedBaseB { void RetDebugString(); }; // retail 821E8A78
struct cExposedTarget_821E8A88 : cExposedBaseA, cExposedBaseB { void CanHearThisSound(int) const; }; // retail 821E8A88
struct cExposedTarget_821F74A8 : cExposedBaseA, cExposedBaseB { void RetName(); }; // retail 821F74A8
struct cExposedTarget_821F74B0 : cExposedBaseA, cExposedBaseB { void SetHasEnded(); }; // retail 821F74B0
struct cExposedTarget_821F74D0 : cExposedBaseA, cExposedBaseB { void SetNextPossibleSpawnDelay(int) const; }; // retail 821F74D0
struct cExposedTarget_821FAFD0 : cExposedBaseA, cExposedBaseB { sExposedValue RetUpdateInterval() const; }; // retail 821FAFD0
struct cExposedTarget_821FAFD8 : cExposedBaseA, cExposedBaseB { void SetUpdateInterval(int) const; }; // retail 821FAFD8
struct cExposedTarget_82299000 : cExposedBaseA, cExposedBaseB { void SetCrimeDebugString(int) const; static sExposedRet_820A7AF8* VideoPlay(int, int); }; // retail 82299000
struct cExposedTarget_8252DD00 : cExposedBaseA, cExposedBaseB { void SetVelocity(int) const; }; // retail 8252DD00
struct cExposedTarget_8252DE08 : cExposedBaseA, cExposedBaseB { void RetPrice(); sExposedValue RetNumHands() const; }; // retail 8252DE08
struct cExposedTarget_8254CEE0 : cExposedBaseA, cExposedBaseB { void ReadAndRetString(); }; // retail 8254CEE0
struct cExposedTarget_8254CFD8 : cExposedBaseA, cExposedBaseB { void ReadAndRetReal(); }; // retail 8254CFD8
struct cExposedTarget_8254D048 : cExposedBaseA, cExposedBaseB { void ReadAndRetBool(); }; // retail 8254D048
struct cExposedTarget_8254D738 : cExposedBaseA, cExposedBaseB { void WriteBool(int) const; }; // retail 8254D738
struct cExposedTarget_8254D788 : cExposedBaseA, cExposedBaseB { void WriteReal(int) const; }; // retail 8254D788
struct cExposedTarget_8254D898 : cExposedBaseA, cExposedBaseB { void WriteString(int) const; }; // retail 8254D898
struct cExposedTarget_825650A8 : cExposedBaseA, cExposedBaseB { void RetID(); sExposedValue RetNumUsers() const; }; // retail 825650A8
struct cExposedTarget_825650B0 : cExposedBaseA, cExposedBaseB { void RetSource(); sExposedValue RetPriority() const; }; // retail 825650B0
struct cExposedTarget_825650B8 : cExposedBaseA, cExposedBaseB { void IsRepeated(); }; // retail 825650B8
struct cExposedTarget_825650C0 : cExposedBaseA, cExposedBaseB { void RetTime(); }; // retail 825650C0
struct cExposedTarget_82565288 : cExposedBaseA, cExposedBaseB { void HasTodID(int) const; }; // retail 82565288
struct cExposedTarget_825652A0 : cExposedBaseA, cExposedBaseB { void RetCustomEventID(); void RetGang(); }; // retail 825652A0

struct cExposedTarget_82140D58 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* GetScriptManager(); }; // retail 82140D58
struct cExposedTarget_82144E90 : cExposedBaseA, cExposedBaseB { static sExposedRet_82083DB8* RetInterestingObjectManager(); }; // retail 82144E90
struct cExposedTarget_821698C8 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B344* Traverse(int, int); }; // retail 821698C8
struct cExposedTarget_821699F0 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B348* Cancel(int, int); }; // retail 821699F0
struct cExposedTarget_82169D28 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B34C* EvaluatePosition(int, int, int); }; // retail 82169D28
struct cExposedTarget_821F37D8 : cExposedBaseA, cExposedBaseB { static sExposedRet_82083DB8* RetInstance(); }; // retail 821F37D8
struct cExposedTarget_821F3890 : cExposedBaseA, cExposedBaseB { void SetTargetScalarsSize(int) const; }; // retail 821F3890
struct cExposedTarget_821F3960 : cExposedBaseA, cExposedBaseB { void SetTargetScalars(int, int, int); }; // retail 821F3960
struct cExposedTarget_821F39B0 : cExposedBaseA, cExposedBaseB { void SetConstraints(int, int, int, int, int); }; // retail 821F39B0
struct cExposedTarget_821FB870 : cExposedBaseA, cExposedBaseB { void SetMaxDynamicObjectsOfType(int, int); }; // retail 821FB870
struct cExposedTarget_821FB9A8 : cExposedBaseA, cExposedBaseB { void RetMaxDynamicObjectsOfType(int) const; }; // retail 821FB9A8
struct cExposedTarget_822040F0 : cExposedBaseA, cExposedBaseB { void AddRegion(int, int); }; // retail 822040F0
struct cExposedTarget_822041D8 : cExposedBaseA, cExposedBaseB { void DeleteAllRegions(); }; // retail 822041D8
struct cExposedTarget_82374288 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetExplosionManager(); }; // retail 82374288
struct cExposedTarget_82374528 : cExposedBaseA, cExposedBaseB { void InitiateExplosion(int, int, int); }; // retail 82374528
struct cExposedTarget_823745C0 : cExposedBaseA, cExposedBaseB { void InitiateExplosionFromInfo(int, int, int); }; // retail 823745C0
struct cExposedTarget_8255FF20 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B80C* RetMissionsEnabled(); }; // retail 8255FF20
struct cExposedTarget_825B90F8 : cExposedBaseA, cExposedBaseB { void SetMode(int) const; }; // retail 825B90F8
struct cExposedTarget_825B9238 : cExposedBaseA, cExposedBaseB { void SetColour(int, int, int); }; // retail 825B9238
struct cExposedTarget_825B9B30 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetGlobalLightManager(); }; // retail 825B9B30
struct cExposedTarget_825BA5E0 : cExposedBaseA, cExposedBaseB { void SpawnGlobalLightAtNamedLocation(int, int); }; // retail 825BA5E0
struct cExposedTarget_825BA6B0 : cExposedBaseA, cExposedBaseB { void SpawnGlobalLight(int, int); }; // retail 825BA6B0
struct cExposedTarget_825BA7A0 : cExposedBaseA, cExposedBaseB { void ReleaseGlobalLight(int) const; }; // retail 825BA7A0
struct cExposedTarget_825D6130 : cExposedBaseA, cExposedBaseB { static sExposedRet_820DB228* SpawnAmbientVFXAtNamedLocation(int, int, int, int, int); }; // retail 825D6130
struct cExposedTarget_825D6290 : cExposedBaseA, cExposedBaseB { static sExposedRet_820DB22C* SpawnAmbientVFX(int, int, int, int, int); }; // retail 825D6290
struct cExposedTarget_825D6428 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B7CC* ReleaseAmbientVFX(int); }; // retail 825D6428
struct cExposedTarget_82603348 : cExposedBaseA, cExposedBaseB { void IsCollisionLoadedAt(int, int); }; // retail 82603348
struct cExposedTarget_82603390 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetWorldManager(); }; // retail 82603390
struct cExposedTarget_826A3C60 : cExposedBaseA, cExposedBaseB { void RetNamedPopulationZone(int) const; }; // retail 826A3C60
struct cExposedTarget_826A3D00 : cExposedBaseA, cExposedBaseB { void RetNamedAITriggerZone(int) const; }; // retail 826A3D00
struct cExposedTarget_826A3D80 : cExposedBaseA, cExposedBaseB { void RetNamedVOATriggerZone(int) const; }; // retail 826A3D80
struct cExposedTarget_826A3DF8 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetZoneManager(); }; // retail 826A3DF8
struct cExposedTarget_826A4290 : cExposedBaseA, cExposedBaseB { static sExposedRet_820E8100* SetPopZoneControl(int, int); }; // retail 826A4290

struct cExposedTarget_8213EE08 : cExposedBaseA, cExposedBaseB { void SetGodMode(int) const; }; // retail 8213EE08
struct cExposedTarget_8213EE20 : cExposedBaseA, cExposedBaseB { void SetInfiniteAmmo(int) const; }; // retail 8213EE20
struct cExposedTarget_821426F8 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B394* RetNumTeams(); }; // retail 821426F8
struct cExposedTarget_82149148 : cExposedBaseA, cExposedBaseB { void RetMember(); }; // retail 82149148
struct cExposedTarget_8215B6A0 : cExposedBaseA, cExposedBaseB { sExposedValue RetDemand() const; }; // retail 8215B6A0
struct cExposedTarget_8216A8F8 : cExposedBaseA, cExposedBaseB { void RetAssignedEnemyInfo(); }; // retail 8216A8F8
struct cExposedTarget_8216A900 : cExposedBaseA, cExposedBaseB { void SetAssignedEnemyInfo(int) const; }; // retail 8216A900
struct cExposedTarget_8216A908 : cExposedBaseA, cExposedBaseB { void IsRemoved(); }; // retail 8216A908
struct cExposedTarget_8216A910 : cExposedBaseA, cExposedBaseB { void SetDesiredAssignedEnemyInfo(int) const; }; // retail 8216A910
struct cExposedTarget_821711F0 : cExposedBaseA, cExposedBaseB { static void DeleteTeams(); }; // retail 821711F0
struct cExposedTarget_82171288 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B388* CreateTeam(int, int, int, int); }; // retail 82171288
struct cExposedTarget_82171310 : cExposedBaseA, cExposedBaseB { static sExposedRet_82082750* DestroyTeam(int); }; // retail 82171310
struct cExposedTarget_82171410 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B38C* RetTeamWithName(int); }; // retail 82171410
struct cExposedTarget_821714D0 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B390* IsEntityMemberOfAnyTeam(int); }; // retail 821714D0
struct cExposedTarget_821731E0 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B3AC* AddProximityCheck(int, int, int); }; // retail 821731E0
struct cExposedTarget_821732B8 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B3B0* AddProximityToPositionCheck(int, int, int); }; // retail 821732B8
struct cExposedTarget_821733C0 : cExposedBaseA, cExposedBaseB { static void DeleteProximityCheck(int); }; // retail 821733C0
struct cExposedTarget_82173490 : cExposedBaseA, cExposedBaseB { static void IsTargetInProximity(int); }; // retail 82173490
struct cExposedTarget_821A1950 : cExposedBaseA, cExposedBaseB { void RetLooping(); }; // retail 821A1950
struct cExposedTarget_821BEEF8 : cExposedBaseA, cExposedBaseB { void RetForwardDirection(); }; // retail 821BEEF8
struct cExposedTarget_821BEF00 : cExposedBaseA, cExposedBaseB { void RetNumberOfObjects(); }; // retail 821BEF00
struct cExposedTarget_821C6808 : cExposedBaseA, cExposedBaseB { void AddObjectToRoute(int) const; }; // retail 821C6808
struct cExposedTarget_821C68D8 : cExposedBaseA, cExposedBaseB { void RemoveObjectFromRoute(int) const; }; // retail 821C68D8
struct cExposedTarget_821C69D8 : cExposedBaseA, cExposedBaseB { void IsObjectUsingRoute(int) const; }; // retail 821C69D8
struct cExposedTarget_821E03D0 : cExposedBaseA, cExposedBaseB { void RetNearestNode(int) const; }; // retail 821E03D0
struct cExposedTarget_821E03E8 : cExposedBaseA, cExposedBaseB { void RetSquaredDistanceToNearestNode(int) const; }; // retail 821E03E8
struct cExposedTarget_821E3778 : cExposedBaseA, cExposedBaseB { sExposedValue RetNewLevel() const; }; // retail 821E3778
struct cExposedTarget_821E75A8 : cExposedBaseA, cExposedBaseB { void RetAmount(); }; // retail 821E75A8
struct cExposedTarget_821E75B0 : cExposedBaseA, cExposedBaseB { void RetHitDirection(); }; // retail 821E75B0
struct cExposedTarget_821E75E0 : cExposedBaseA, cExposedBaseB { void IsRightLeg(); }; // retail 821E75E0
struct cExposedTarget_821F4D38 : cExposedBaseA, cExposedBaseB { void RetSize(); void AddPlayerStartZone(int) const; }; // retail 821F4D38
struct cExposedTarget_821F4D70 : cExposedBaseA, cExposedBaseB { void Term(); }; // retail 821F4D70
struct cExposedTarget_821F4D80 : cExposedBaseA, cExposedBaseB { void AddEndZone(int) const; }; // retail 821F4D80
struct cExposedTarget_821F4DC0 : cExposedBaseA, cExposedBaseB { void AddRacers(int) const; }; // retail 821F4DC0
struct cExposedTarget_821F4E08 : cExposedBaseA, cExposedBaseB { void Init(); }; // retail 821F4E08
struct cExposedTarget_821FF120 : cExposedBaseA, cExposedBaseB { void AddUser(); }; // retail 821FF120
struct cExposedTarget_821FF130 : cExposedBaseA, cExposedBaseB { void RemoveUser(); }; // retail 821FF130
struct cExposedTarget_821FF140 : cExposedBaseA, cExposedBaseB { sExposedValue RetRouteNameCount() const; }; // retail 821FF140
struct cExposedTarget_82204D20 : cExposedBaseA, cExposedBaseB { void AddDataToRegion(int, int); }; // retail 82204D20
struct cExposedTarget_82204D88 : cExposedBaseA, cExposedBaseB { void RemoveDataFromRegion(int, int); }; // retail 82204D88
struct cExposedTarget_82204F48 : cExposedBaseA, cExposedBaseB { void AddRouteName(int) const; }; // retail 82204F48
struct cExposedTarget_82204F78 : cExposedBaseA, cExposedBaseB { void RetRouteId(int) const; }; // retail 82204F78
struct cExposedTarget_82205BD8 : cExposedBaseA, cExposedBaseB { void InitRace(); }; // retail 82205BD8
struct cExposedTarget_82205CA8 : cExposedBaseA, cExposedBaseB { void TerminateRace(); }; // retail 82205CA8
struct cExposedTarget_82207A68 : cExposedBaseA, cExposedBaseB { void GetNextCheckpointPosition(int) const; }; // retail 82207A68
struct cExposedTarget_82207C98 : cExposedBaseA, cExposedBaseB { void SetBoost(int) const; }; // retail 82207C98
struct cExposedTarget_82207CA0 : cExposedBaseA, cExposedBaseB { void SkipWait(); }; // retail 82207CA0
struct cExposedTarget_8220DEB8 : cExposedBaseA, cExposedBaseB { void InitCheckPointMission(); }; // retail 8220DEB8
struct cExposedTarget_8220DF60 : cExposedBaseA, cExposedBaseB { void TermCheckPointMission(); }; // retail 8220DF60
struct cExposedTarget_8220E268 : cExposedBaseA, cExposedBaseB { void AddCheckPoint(int) const; }; // retail 8220E268
struct cExposedTarget_8220E368 : cExposedBaseA, cExposedBaseB { void AddParticipant(int) const; }; // retail 8220E368
struct cExposedTarget_82264300 : cExposedBaseA, cExposedBaseB { static sExposedRet_82087C60* GetControlValueProfile(int); }; // retail 82264300
struct cExposedTarget_82264328 : cExposedBaseA, cExposedBaseB { static sExposedRet_82087C54* PlaySound(int, int, int); }; // retail 82264328
struct cExposedTarget_82264340 : cExposedBaseA, cExposedBaseB { static sExposedRet_82087C5C* PlayVocal(int, int, int, int, int); }; // retail 82264340
struct cExposedTarget_822643B0 : cExposedBaseA, cExposedBaseB { static void TestSound(int, int); }; // retail 822643B0
struct cExposedTarget_82264478 : cExposedBaseA, cExposedBaseB { static void TestSoundByName(int, int); }; // retail 82264478
struct cExposedTarget_82264568 : cExposedBaseA, cExposedBaseB { static sExposedRet_82087C58* PlaySoundFromPosition(int, int, int); }; // retail 82264568
struct cExposedTarget_82284328 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetCameraManager(); }; // retail 82284328
struct cExposedTarget_82284B00 : cExposedBaseA, cExposedBaseB { void GetDebugCamera(); }; // retail 82284B00
struct cExposedTarget_82284BE0 : cExposedBaseA, cExposedBaseB { void Ret1stPlayerCamera(); }; // retail 82284BE0
struct cExposedTarget_822989C0 : cExposedBaseA, cExposedBaseB { void RetController(); }; // retail 822989C0
struct cExposedTarget_822989D8 : cExposedBaseA, cExposedBaseB { void IsInGodMode(); }; // retail 822989D8
struct cExposedTarget_822989E8 : cExposedBaseA, cExposedBaseB { void IsInfiniteAmmo(); }; // retail 822989E8
struct cExposedTarget_82353BF0 : cExposedBaseA, cExposedBaseB { void RetOwner(); }; // retail 82353BF0
struct cExposedTarget_823540E0 : cExposedBaseA, cExposedBaseB { sExposedValue GetID() const; }; // retail 823540E0
struct cExposedTarget_823540E8 : cExposedBaseA, cExposedBaseB { sExposedValue RetEquipmentType() const; }; // retail 823540E8
struct cExposedTarget_823540F8 : cExposedBaseA, cExposedBaseB { sExposedValue GetCategory() const; }; // retail 823540F8
struct cExposedTarget_82358190 : cExposedBaseA, cExposedBaseB { void RetHitLocation(); }; // retail 82358190
struct cExposedTarget_8236B6F8 : cExposedBaseA, cExposedBaseB { sExposedValue RetDamageRadius() const; }; // retail 8236B6F8
struct cExposedTarget_8236B8C8 : cExposedBaseA, cExposedBaseB { void HasExploded(); }; // retail 8236B8C8
struct cExposedTarget_8236B8D8 : cExposedBaseA, cExposedBaseB { sExposedValue RetWeaponPriority() const; }; // retail 8236B8D8
struct cExposedTarget_8236B910 : cExposedBaseA, cExposedBaseB { void IsLive(); }; // retail 8236B910
struct cExposedTarget_823C7F60 : cExposedBaseA, cExposedBaseB { void RetDamageLocationEnum(); }; // retail 823C7F60
struct cExposedTarget_824708E8 : cExposedBaseA, cExposedBaseB { void RetDesiredAssignedEnemyInfo(); }; // retail 824708E8
struct cExposedTarget_82483C88 : cExposedBaseA, cExposedBaseB { void IsUpsideDown(); }; // retail 82483C88
struct cExposedTarget_824F1DE0 : cExposedBaseA, cExposedBaseB { void RetActivator(); }; // retail 824F1DE0
struct cExposedTarget_824F1F50 : cExposedBaseA, cExposedBaseB { void RetSelfActivator(); }; // retail 824F1F50
struct cExposedTarget_824F1F90 : cExposedBaseA, cExposedBaseB { void IsSelfActivated(); }; // retail 824F1F90
struct cExposedTarget_824F2040 : cExposedBaseA, cExposedBaseB { void IsCarriedByCharacter(); }; // retail 824F2040
struct cExposedTarget_824F21B0 : cExposedBaseA, cExposedBaseB { void RetCarriedByCharacter(); }; // retail 824F21B0
struct cExposedTarget_8260BD78 : cExposedBaseA, cExposedBaseB { static sExposedRet_820E69C0* Instance(); }; // retail 8260BD78
struct cExposedTarget_8260F1B8 : cExposedBaseA, cExposedBaseB { static void StartCeremonyCutScene(int); }; // retail 8260F1B8
struct cExposedTarget_8260F1E0 : cExposedBaseA, cExposedBaseB { static void StopCeremonyCutScene(int); }; // retail 8260F1E0
struct cExposedTarget_8260F208 : cExposedBaseA, cExposedBaseB { static void StopCeremony(int); }; // retail 8260F208
struct cExposedTarget_8269ED38 : cExposedBaseA, cExposedBaseB { void SetHighUpdatePriority(int) const; }; // retail 8269ED38
struct cExposedTarget_826A04D8 : cExposedBaseA, cExposedBaseB { void RetNumObjectsInTriggerZone(); }; // retail 826A04D8
struct cExposedTarget_826A0500 : cExposedBaseA, cExposedBaseB { void RetObjectInTriggerZone(int) const; }; // retail 826A0500
struct cExposedTarget_826A0528 : cExposedBaseA, cExposedBaseB { sExposedValue IsInited() const; }; // retail 826A0528
struct cExposedTarget_826A0550 : cExposedBaseA, cExposedBaseB { void IsInTriggerZone(int) const; }; // retail 826A0550
struct cExposedTarget_826A0DE8 : cExposedBaseA, cExposedBaseB { void RetNumObjectsInTriggerZone(); }; // retail 826A0DE8
struct cExposedTarget_826A0E00 : cExposedBaseA, cExposedBaseB { void RetObjectInTriggerZone(int) const; }; // retail 826A0E00
struct cExposedTarget_826A0E78 : cExposedBaseA, cExposedBaseB { sExposedValue IsInited() const; }; // retail 826A0E78
struct cExposedTarget_826A2110 : cExposedBaseA, cExposedBaseB { void IsInTriggerZone(int) const; }; // retail 826A2110
struct cExposedTarget_826A3410 : cExposedBaseA, cExposedBaseB { void SetGangInControl(int) const; }; // retail 826A3410
struct cExposedTarget_826A3428 : cExposedBaseA, cExposedBaseB { void SetInitialGangInControl(int) const; }; // retail 826A3428
struct cExposedTarget_826A3440 : cExposedBaseA, cExposedBaseB { void SetCivilianGang(int) const; }; // retail 826A3440
struct cExposedTarget_826A3450 : cExposedBaseA, cExposedBaseB { void SetupCivPedestrian(int, int, int, int); }; // retail 826A3450
struct cExposedTarget_826A35C0 : cExposedBaseA, cExposedBaseB { void SetupCivVehicle(int, int, int, int); }; // retail 826A35C0
struct cExposedTarget_826A3740 : cExposedBaseA, cExposedBaseB { void ClearPopData(); }; // retail 826A3740
struct cExposedTarget_826A59E8 : cExposedBaseA, cExposedBaseB { void Term(); }; // retail 826A59E8
struct cExposedTarget_827B76E8 : cExposedBaseA, cExposedBaseB { static sExposedRet_82082760* StartCeremony(int); static sExposedRet_820E69BC* StartDeathCeremony(int, int); }; // retail 827B76E8
struct cExposedTarget_82A3EA08 : cExposedBaseA, cExposedBaseB { void RetDamageImpactType(); }; // retail 82A3EA08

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

// retail 821E4A30 (vtable 82080CD0 +4)
void ExposeMethods_821E4A30(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetType", &cExposedTarget_8213FF68::RetType));
    pTable->m_Methods.push_back(CreateMethod("RetSource", &cExposedTarget_8213FF88::RetSource));
    pTable->m_Methods.push_back(CreateMethod("RetDebugString", &cExposedTarget_821E8A78::RetDebugString));
    pTable->m_Methods.push_back(CreateConstMethod("HasID", &cExposedTarget_821E36F8::HasID));
    pTable->m_Methods.push_back(CreateMethod("RetID", &cExposedTarget_821E3718::RetID));
}

// retail 821E4D00 (vtable 82080CE0 +4)
void ExposeMethods_821E4D00(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetObject", &cExposedTarget_821E3780::RetEntity));
    pTable->m_Methods.push_back(CreateMethod("RetInstigator", &cExposedTarget_821400A8::RetInstigator));
}

// retail 821E4F48 (vtable 82080CE8 +4)
void ExposeMethods_821E4F48(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("HasCustomEventID", &cExposedTarget_82172C38::HasCustomEventID));
    pTable->m_Methods.push_back(CreateMethod("RetCustomEventID", &cExposedTarget_825652A0::RetCustomEventID));
}

// retail 821E6B98 (vtable 82080D4C +4)
void ExposeMethods_821E6B98(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetVolume", &cExposedTarget_821E37A8::RetVolume));
    pTable->m_Methods.push_back(CreateMethod("RetInstigator", &cExposedTarget_821E8A58::RetInstigator));
    pTable->m_Methods.push_back(CreateConstMethod("CanHearThisSound", &cExposedTarget_821E8A88::CanHearThisSound));
}

// retail 821E7AA8 (vtable 82080DE8 +4)
void ExposeMethods_821E7AA8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetKiller", &cExposedTarget_821E3780::RetEntity));
    pTable->m_Methods.push_back(CreateMethod("RetDamageLocationEnum", &cExposedTarget_821407B0::RetDamageLocationEnum));
}

// retail 821F7128 (vtable 820827AC +4)
void ExposeMethods_821F7128(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetName", &cExposedTarget_821F74A8::RetName));
    pTable->m_Methods.push_back(CreateMethod("SetHasEnded", &cExposedTarget_821F74B0::SetHasEnded));
    pTable->m_Methods.push_back(CreateConstMethod("SetCrimeDebugString", &cExposedTarget_82299000::SetCrimeDebugString));
    pTable->m_Methods.push_back(CreateConstMethod("SetNextPossibleSpawnDelay", &cExposedTarget_821F74D0::SetNextPossibleSpawnDelay));
}

// retail 821FD308 (vtable 82082F30 +4)
void ExposeMethods_821FD308(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetObject", &cExposedTarget_821E3780::RetEntity));
    pTable->m_Methods.push_back(CreateConstMethod("SetUpdateInterval", &cExposedTarget_821FAFD8::SetUpdateInterval));
    pTable->m_Methods.push_back(CreateConstMethod("RetUpdateInterval", &cExposedTarget_821FAFD0::RetUpdateInterval));
    pTable->m_Methods.push_back(CreateConstMethod("IsDeleted", &cExposedTarget_821E38B8::IsDeleted));
}

// retail 82516DB8 (vtable 820BEA24/82101864 +4)
void ExposeMethods_82516DB8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetPrice", &cExposedTarget_8252DE08::RetPrice));
    pTable->m_Methods.push_back(CreateConstMethod("SetVelocity", &cExposedTarget_8252DD00::SetVelocity));
}

// retail 8254C600 (vtable 820C7CE8/82102E04 +4)
void ExposeMethods_8254C600(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("ReadAndRetString", &cExposedTarget_8254CEE0::ReadAndRetString));
    pTable->m_Methods.push_back(CreateMethod("ReadAndRetReal", &cExposedTarget_8254CFD8::ReadAndRetReal));
    pTable->m_Methods.push_back(CreateMethod("ReadAndRetBool", &cExposedTarget_8254D048::ReadAndRetBool));
}

// retail 8254D0C0 (vtable 820C7D18/82102E6C +4)
void ExposeMethods_8254D0C0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("WriteReal", &cExposedTarget_8254D788::WriteReal));
    pTable->m_Methods.push_back(CreateConstMethod("WriteBool", &cExposedTarget_8254D738::WriteBool));
    pTable->m_Methods.push_back(CreateConstMethod("WriteString", &cExposedTarget_8254D898::WriteString));
}

// retail 825652B8 (vtable 820C9928/821037AC +4)
void ExposeMethods_825652B8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("HasTodID", &cExposedTarget_82565288::HasTodID));
    pTable->m_Methods.push_back(CreateMethod("RetTodID", &cExposedTarget_825652A0::RetCustomEventID));
}

// retail 82565500 (vtable 820C9824/821037C4 +4)
void ExposeMethods_82565500(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetID", &cExposedTarget_825650A8::RetID));
    pTable->m_Methods.push_back(CreateMethod("RetSource", &cExposedTarget_825650B0::RetSource));
    pTable->m_Methods.push_back(CreateMethod("IsRepeated", &cExposedTarget_825650B8::IsRepeated));
    pTable->m_Methods.push_back(CreateMethod("RetTime", &cExposedTarget_825650C0::RetTime));
}

// retail 826A44F8 (vtable 820E7FB4/8210A214 +4)
void ExposeMethods_826A44F8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetInstigator", &cExposedTarget_821E3780::RetEntity));
    pTable->m_Methods.push_back(CreateMethod("IsEntering", &cExposedTarget_821E75D8::IsEntering));
}

// retail 82169438
void ExposeMethods_82169438(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("Traverse", pTable->m_pOwner, &cExposedTarget_821698C8::Traverse));
    pTable->m_Functions.push_back(CreateFunction("Cancel", pTable->m_pOwner, &cExposedTarget_821699F0::Cancel));
    pTable->m_Functions.push_back(CreateFunction("EvaluatePosition", pTable->m_pOwner, &cExposedTarget_82169D28::EvaluatePosition));
}

// retail 821F3610
void ExposeMethods_821F3610(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetInstance", pTable->m_pOwner, &cExposedTarget_821F37D8::RetInstance));
    pTable->m_Methods.push_back(CreateConstMethod("SetTargetScalarsSize", &cExposedTarget_821F3890::SetTargetScalarsSize));
    pTable->m_Methods.push_back(CreateMethod("SetTargetScalars", &cExposedTarget_821F3960::SetTargetScalars));
    pTable->m_Methods.push_back(CreateMethod("SetConstraints", &cExposedTarget_821F39B0::SetConstraints));
}

// retail 821FB1A8
void ExposeMethods_821FB1A8(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetInterestingObjectManager", pTable->m_pOwner, &cExposedTarget_82144E90::RetInterestingObjectManager));
    pTable->m_Methods.push_back(CreateMethod("SetMaxDynamicObjectsOfType", &cExposedTarget_821FB870::SetMaxDynamicObjectsOfType));
    pTable->m_Methods.push_back(CreateConstMethod("RetMaxDynamicObjectsOfType", &cExposedTarget_821FB9A8::RetMaxDynamicObjectsOfType));
}

// retail 82203DA8
void ExposeMethods_82203DA8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("AddRegion", &cExposedTarget_822040F0::AddRegion));
    pTable->m_Methods.push_back(CreateMethod("DeleteAllRegions", &cExposedTarget_822041D8::DeleteAllRegions));
}

// retail 82373C78
void ExposeMethods_82373C78(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetExplosionManager", pTable->m_pOwner, &cExposedTarget_82374288::RetExplosionManager));
    pTable->m_Methods.push_back(CreateMethod("InitiateExplosion", &cExposedTarget_82374528::InitiateExplosion));
    pTable->m_Methods.push_back(CreateMethod("InitiateExplosionFromInfo", &cExposedTarget_823745C0::InitiateExplosionFromInfo));
}

// retail 8255E258
void ExposeMethods_8255E258(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("GetScriptManager", pTable->m_pOwner, &cExposedTarget_82140D58::GetScriptManager));
    pTable->m_Functions.push_back(CreateFunction("RetMissionsEnabled", pTable->m_pOwner, &cExposedTarget_8255FF20::RetMissionsEnabled));
}

// retail 825B89E0
void ExposeMethods_825B89E0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("SetMode", &cExposedTarget_825B90F8::SetMode));
    pTable->m_Methods.push_back(CreateMethod("SetColour", &cExposedTarget_825B9238::SetColour));
}

// retail 825B93C8
void ExposeMethods_825B93C8(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetGlobalLightManager", pTable->m_pOwner, &cExposedTarget_825B9B30::RetGlobalLightManager));
    pTable->m_Methods.push_back(CreateConstMethod("ReleaseGlobalLight", &cExposedTarget_825BA7A0::ReleaseGlobalLight));
    pTable->m_Methods.push_back(CreateMethod("SpawnGlobalLightAtNamedLocation", &cExposedTarget_825BA5E0::SpawnGlobalLightAtNamedLocation));
    pTable->m_Methods.push_back(CreateMethod("SpawnGlobalLight", &cExposedTarget_825BA6B0::SpawnGlobalLight));
}

// retail 825D59E0
void ExposeMethods_825D59E0(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("ReleaseAmbientVFX", pTable->m_pOwner, &cExposedTarget_825D6428::ReleaseAmbientVFX));
    pTable->m_Functions.push_back(CreateFunction("SpawnAmbientVFXAtNamedLocation", pTable->m_pOwner, &cExposedTarget_825D6130::SpawnAmbientVFXAtNamedLocation));
    pTable->m_Functions.push_back(CreateFunction("SpawnAmbientVFX", pTable->m_pOwner, &cExposedTarget_825D6290::SpawnAmbientVFX));
}

// retail 82603A78
void ExposeMethods_82603A78(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("IsCollisionLoadedAt", &cExposedTarget_82603348::IsCollisionLoadedAt));
    pTable->m_Functions.push_back(CreateFunction("RetWorldManager", pTable->m_pOwner, &cExposedTarget_82603390::RetWorldManager));
}

// retail 826A3A30
void ExposeMethods_826A3A30(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetZoneManager", pTable->m_pOwner, &cExposedTarget_826A3DF8::RetZoneManager));
    pTable->m_Functions.push_back(CreateFunction("SetPopZoneControl", pTable->m_pOwner, &cExposedTarget_826A4290::SetPopZoneControl));
    pTable->m_Methods.push_back(CreateConstMethod("RetNamedPopulationZone", &cExposedTarget_826A3C60::RetNamedPopulationZone));
    pTable->m_Methods.push_back(CreateConstMethod("RetNamedAITriggerZone", &cExposedTarget_826A3D00::RetNamedAITriggerZone));
    pTable->m_Methods.push_back(CreateConstMethod("RetNamedVOATriggerZone", &cExposedTarget_826A3D80::RetNamedVOATriggerZone));
}

// retail 8216B9B8
void ExposeMethods_8216B9B8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetMember", &cExposedTarget_82149148::RetMember));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178F50((int)"RetAssignedEnemyInfo", MethodPayload(&cExposedTarget_8216A8F8::RetAssignedEnemyInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178FC0((int)"SetAssignedEnemyInfo", MethodPayload(&cExposedTarget_8216A900::SetAssignedEnemyInfo)));
    pTable->m_Methods.push_back(CreateMethod("IsRemoved", &cExposedTarget_8216A908::IsRemoved));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178F50((int)"RetDesiredAssignedEnemyInfo", MethodPayload(&cExposedTarget_824708E8::RetDesiredAssignedEnemyInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178FC0((int)"SetDesiredAssignedEnemyInfo", MethodPayload(&cExposedTarget_8216A910::SetDesiredAssignedEnemyInfo)));
}

// retail 82170E10
void ExposeMethods_82170E10(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("CreateTeam", pTable->m_pOwner, &cExposedTarget_82171288::CreateTeam));
    pTable->m_Functions.push_back(CreateFunction("DestroyTeam", pTable->m_pOwner, &cExposedTarget_82171310::DestroyTeam));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82179420((int)pTable->m_pOwner, (int)"DeleteTeams", (int)&cExposedTarget_821711F0::DeleteTeams));
    pTable->m_Functions.push_back(CreateFunction("RetTeamWithName", pTable->m_pOwner, &cExposedTarget_82171410::RetTeamWithName));
    pTable->m_Functions.push_back(CreateFunction("IsEntityMemberOfAnyTeam", pTable->m_pOwner, &cExposedTarget_821714D0::IsEntityMemberOfAnyTeam));
    pTable->m_Functions.push_back(CreateFunction("RetNumTeams", pTable->m_pOwner, &cExposedTarget_821426F8::RetNumTeams));
}

// retail 82172FF0
void ExposeMethods_82172FF0(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("AddProximityCheck", pTable->m_pOwner, &cExposedTarget_821731E0::AddProximityCheck));
    pTable->m_Functions.push_back(CreateFunction("AddProximityToPositionCheck", pTable->m_pOwner, &cExposedTarget_821732B8::AddProximityToPositionCheck));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82179488((int)pTable->m_pOwner, (int)"DeleteProximityCheck", (int)&cExposedTarget_821733C0::DeleteProximityCheck));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821794F0((int)pTable->m_pOwner, (int)"IsTargetInProximity", (int)&cExposedTarget_82173490::IsTargetInProximity));
}

// retail 821C5EE8
void ExposeMethods_821C5EE8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"RetLooping", MethodPayload(&cExposedTarget_821A1950::RetLooping)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"RetForwardDirection", MethodPayload(&cExposedTarget_821BEEF8::RetForwardDirection)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821790A0((int)"AddObjectToRoute", MethodPayload(&cExposedTarget_821C6808::AddObjectToRoute)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821790A0((int)"RemoveObjectFromRoute", MethodPayload(&cExposedTarget_821C68D8::RemoveObjectFromRoute)));
    pTable->m_Methods.push_back(CreateConstMethod("IsObjectUsingRoute", &cExposedTarget_821C69D8::IsObjectUsingRoute));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetNumberOfObjects", MethodPayload(&cExposedTarget_821BEF00::RetNumberOfObjects)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetSize", MethodPayload(&cExposedTarget_821F4D38::RetSize)));
    pTable->m_Methods.push_back(CreateConstMethod("RetNearestNode", &cExposedTarget_821E03D0::RetNearestNode));
    pTable->m_Methods.push_back(CreateConstMethod("RetSquaredDistanceToNearestNode", &cExposedTarget_821E03E8::RetSquaredDistanceToNearestNode));
}

// retail 821E5400
void ExposeMethods_821E5400(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211DC8((int)"RetOldLevel", MethodPayload(&cExposedTarget_821E3740::RetOldLevel)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211DC8((int)"RetNewLevel", MethodPayload(&cExposedTarget_821E3778::RetNewLevel)));
    pTable->m_Methods.push_back(CreateMethod("RetGang", &cExposedTarget_825652A0::RetGang));
}

// retail 821E7878
void ExposeMethods_821E7878(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetInstigator", &cExposedTarget_821E3780::RetEntity));
    pTable->m_Methods.push_back(CreateMethod("RetAmount", &cExposedTarget_821E75A8::RetAmount));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178EE0((int)"RetHitDirection", MethodPayload(&cExposedTarget_821E75B0::RetHitDirection)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178EE0((int)"RetHitLocation", MethodPayload(&cExposedTarget_82358190::RetHitLocation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetDamageType", MethodPayload(&cExposedTarget_821407B0::RetDamageType)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetDamageImpactType", MethodPayload(&cExposedTarget_82A3EA08::RetDamageImpactType)));
    pTable->m_Methods.push_back(CreateMethod("RetDamageLocationEnum", &cExposedTarget_823C7F60::RetDamageLocationEnum));
}

// retail 821E7BA0
void ExposeMethods_821E7BA0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetAttacker", &cExposedTarget_821E3780::RetEntity));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsLeftLeg", MethodPayload(&cExposedTarget_821E75D8::IsLeftLeg)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsRightLeg", MethodPayload(&cExposedTarget_821E75E0::IsRightLeg)));
}

// retail 82204A88
void ExposeMethods_82204A88(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211DC8((int)"RetDemand", MethodPayload(&cExposedTarget_8215B6A0::RetDemand)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211DC8((int)"RetPriority", MethodPayload(&cExposedTarget_825650B0::RetPriority)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211DC8((int)"RetNumUsers", MethodPayload(&cExposedTarget_825650A8::RetNumUsers)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"AddUser", MethodPayload(&cExposedTarget_821FF120::AddUser)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"RemoveUser", MethodPayload(&cExposedTarget_821FF130::RemoveUser)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211CE8((int)"AddDataToRegion", MethodPayload(&cExposedTarget_82204D20::AddDataToRegion)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211CE8((int)"RemoveDataFromRegion", MethodPayload(&cExposedTarget_82204D88::RemoveDataFromRegion)));
    pTable->m_Methods.push_back(CreateConstMethod("AddRouteName", &cExposedTarget_82204F48::AddRouteName));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211DC8((int)"RetRouteNameCount", MethodPayload(&cExposedTarget_821FF140::RetRouteNameCount)));
    pTable->m_Methods.push_back(CreateConstMethod("RetRouteId", &cExposedTarget_82204F78::RetRouteId));
}

// retail 82205420
void ExposeMethods_82205420(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211ED8((int)"AddCheckPoint", MethodPayload(&cExposedTarget_821E03E8::RetSquaredDistanceToNearestNode)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"InitRace", MethodPayload(&cExposedTarget_82205BD8::InitRace)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"TerminateRace", MethodPayload(&cExposedTarget_82205CA8::TerminateRace)));
    pTable->m_Methods.push_back(CreateConstMethod("AddRacers", &cExposedTarget_821F4DC0::AddRacers));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211ED8((int)"AddPlayerStartZone", MethodPayload(&cExposedTarget_821F4D38::AddPlayerStartZone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211ED8((int)"AddEndZone", MethodPayload(&cExposedTarget_821F4D80::AddEndZone)));
    pTable->m_Methods.push_back(CreateConstMethod("GetNextCheckpointPosition", &cExposedTarget_82207A68::GetNextCheckpointPosition));
    pTable->m_Methods.push_back(CreateConstMethod("SetBoost", &cExposedTarget_82207C98::SetBoost));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"SkipWait", MethodPayload(&cExposedTarget_82207CA0::SkipWait)));
}

// retail 8220DC70
void ExposeMethods_8220DC70(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"InitCheckPointMission", MethodPayload(&cExposedTarget_8220DEB8::InitCheckPointMission)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"TermCheckPointMission", MethodPayload(&cExposedTarget_8220DF60::TermCheckPointMission)));
    pTable->m_Methods.push_back(CreateConstMethod("AddParticipant", &cExposedTarget_8220E368::AddParticipant));
    pTable->m_Methods.push_back(CreateConstMethod("AddCheckPoint", &cExposedTarget_8220E268::AddCheckPoint));
}

// retail 82264620
void ExposeMethods_82264620(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821FA4D8((int)pTable->m_pOwner, (int)"TestSound", (int)&cExposedTarget_822643B0::TestSound));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821FA470((int)pTable->m_pOwner, (int)"TestSoundByName", (int)&cExposedTarget_82264478::TestSoundByName));
    pTable->m_Functions.push_back(CreateFunction("PlaySound", pTable->m_pOwner, &cExposedTarget_82264328::PlaySound));
    pTable->m_Functions.push_back(CreateFunction("PlaySoundFromPosition", pTable->m_pOwner, &cExposedTarget_82264568::PlaySoundFromPosition));
    pTable->m_Functions.push_back(CreateFunction("PlayVocal", pTable->m_pOwner, &cExposedTarget_82264340::PlayVocal));
    pTable->m_Functions.push_back(CreateFunction("GetControlValueProfile", pTable->m_pOwner, &cExposedTarget_82264300::GetControlValueProfile));
}

// retail 822843E0
void ExposeMethods_822843E0(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetCameraManager", pTable->m_pOwner, &cExposedTarget_82284328::RetCameraManager));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"Ret1stPlayerCamera", MethodPayload(&cExposedTarget_82284BE0::Ret1stPlayerCamera)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"GetDebugCamera", MethodPayload(&cExposedTarget_82284B00::GetDebugCamera)));
}

// retail 8229E618
void ExposeMethods_8229E618(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetController", &cExposedTarget_822989C0::RetController));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetGodMode", MethodPayload(&cExposedTarget_8213EE08::SetGodMode)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsInGodMode", MethodPayload(&cExposedTarget_822989D8::IsInGodMode)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetInfiniteAmmo", MethodPayload(&cExposedTarget_8213EE20::SetInfiniteAmmo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsInfiniteAmmo", MethodPayload(&cExposedTarget_822989E8::IsInfiniteAmmo)));
}

// retail 82353778
void ExposeMethods_82353778(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B4E8((int)"GetID", MethodPayload(&cExposedTarget_823540E0::GetID)));
    pTable->m_Methods.push_back(CreateConstMethod("GetCategory", &cExposedTarget_823540F8::GetCategory));
    pTable->m_Methods.push_back(CreateConstMethod("RetNumHands", &cExposedTarget_8252DE08::RetNumHands));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B4E8((int)"RetEquipmentType", MethodPayload(&cExposedTarget_823540E8::RetEquipmentType)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B4E8((int)"RetWeaponPriority", MethodPayload(&cExposedTarget_8236B8D8::RetWeaponPriority)));
    pTable->m_Methods.push_back(CreateMethod("RetOwner", &cExposedTarget_82353BF0::RetOwner));
}

// retail 82361F00
void ExposeMethods_82361F00(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsLive", MethodPayload(&cExposedTarget_8236B910::IsLive)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"HasExploded", MethodPayload(&cExposedTarget_8236B8C8::HasExploded)));
    pTable->m_Methods.push_back(CreateConstMethod("RetDamageRadius", &cExposedTarget_8236B6F8::RetDamageRadius));
}

// retail 82481408
void ExposeMethods_82481408(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetActivator", MethodPayload(&cExposedTarget_824F1DE0::RetActivator)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetSelfActivator", MethodPayload(&cExposedTarget_824F1F50::RetSelfActivator)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsSelfActivated", MethodPayload(&cExposedTarget_824F1F90::IsSelfActivated)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsUpsideDown", MethodPayload(&cExposedTarget_82483C88::IsUpsideDown)));
    pTable->m_Methods.push_back(CreateMethod("RetCarriedByCharacter", &cExposedTarget_824F21B0::RetCarriedByCharacter));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsCarriedByCharacter", MethodPayload(&cExposedTarget_824F2040::IsCarriedByCharacter)));
}

// retail 8260EEB0
void ExposeMethods_8260EEB0(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("StartCeremony", pTable->m_pOwner, &cExposedTarget_827B76E8::StartCeremony));
    pTable->m_Functions.push_back(CreateFunction("StartDeathCeremony", pTable->m_pOwner, &cExposedTarget_827B76E8::StartDeathCeremony));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821DDC98((int)pTable->m_pOwner, (int)"StartCeremonyCutScene", (int)&cExposedTarget_8260F1B8::StartCeremonyCutScene));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821DDC98((int)pTable->m_pOwner, (int)"StopCeremonyCutScene", (int)&cExposedTarget_8260F1E0::StopCeremonyCutScene));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821DDC98((int)pTable->m_pOwner, (int)"StopCeremony", (int)&cExposedTarget_8260F208::StopCeremony));
    pTable->m_Functions.push_back(CreateFunction("VideoPlay", pTable->m_pOwner, &cExposedTarget_82299000::VideoPlay));
    pTable->m_Functions.push_back(CreateFunction("Instance", pTable->m_pOwner, &cExposedTarget_8260BD78::Instance));
}

// retail 8269F578
void ExposeMethods_8269F578(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("IsInTriggerZone", &cExposedTarget_826A0550::IsInTriggerZone));
    pTable->m_Methods.push_back(CreateMethod("RetNumObjectsInTriggerZone", &cExposedTarget_826A04D8::RetNumObjectsInTriggerZone));
    pTable->m_Methods.push_back(CreateConstMethod("RetObjectInTriggerZone", &cExposedTarget_826A0500::RetObjectInTriggerZone));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A5348((int)"Init", MethodPayload(&cExposedTarget_821F4E08::Init)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A5348((int)"Term", MethodPayload(&cExposedTarget_821F4D70::Term)));
    pTable->m_Methods.push_back(CreateConstMethod("SetHighUpdatePriority", &cExposedTarget_8269ED38::SetHighUpdatePriority));
    pTable->m_Methods.push_back(CreateConstMethod("IsInited", &cExposedTarget_826A0528::IsInited));
}

// retail 826A1170
void ExposeMethods_826A1170(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("IsInTriggerZone", &cExposedTarget_826A2110::IsInTriggerZone));
    pTable->m_Methods.push_back(CreateMethod("RetNumObjectsInTriggerZone", &cExposedTarget_826A0DE8::RetNumObjectsInTriggerZone));
    pTable->m_Methods.push_back(CreateConstMethod("RetObjectInTriggerZone", &cExposedTarget_826A0E00::RetObjectInTriggerZone));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A5348((int)"Init", MethodPayload(&cExposedTarget_821F4E08::Init)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A5348((int)"Term", MethodPayload(&cExposedTarget_826A59E8::Term)));
    pTable->m_Methods.push_back(CreateConstMethod("IsInited", &cExposedTarget_826A0E78::IsInited));
}

// retail 826A2BB0
void ExposeMethods_826A2BB0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetGangInControl", &cExposedTarget_823C7F60::RetDamageLocationEnum));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A53B8((int)"SetGangInControl", MethodPayload(&cExposedTarget_826A3410::SetGangInControl)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A53B8((int)"SetInitialGangInControl", MethodPayload(&cExposedTarget_826A3428::SetInitialGangInControl)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A5428((int)"SetupCivVehicle", MethodPayload(&cExposedTarget_826A35C0::SetupCivVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A5428((int)"SetupCivPedestrian", MethodPayload(&cExposedTarget_826A3450::SetupCivPedestrian)));
    pTable->m_Methods.push_back(CreateMethod("ClearPopData", &cExposedTarget_826A3740::ClearPopData));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_826A53B8((int)"SetCivilianGang", MethodPayload(&cExposedTarget_826A3440::SetCivilianGang)));
}
