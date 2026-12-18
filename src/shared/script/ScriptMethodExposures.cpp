// PROVISIONAL: per-class script method exposure virtuals (vtable +4 of the script-exposed classes). The target classes
// are not known yet; each is a stand-in declaring only the exposed method.
#include "ai/missionmanager/cDistributionMission.h"
#include "physics/vehiclepartnames.h"
#include "ai/missionmanager/cRegion.h"
#include "script/exposure/cFunctorFactory.h"
#include "script/ExposedStandIns.h"
#include "fundamental/FunctorFactories.h"
#include "script/cExposeManager.h"
#include "ai/targeting/cAiTargetInfo.h"
#include "vfx/cAmbientVFXManager.h"
#include "phantombody/cAITrigger.h"
#include "ai/cAiManager.h"
#include "explosionmanager/cExplosionManager.h"
#include "ai/aieventmanager/cProximityEvent.h"
#include "ai/aieventmanager/cTimerFinishedEvent.h"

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
    pTable->m_Methods.push_back(CreateMethod("AddRegion", &cDistributionMission::AddRegion));
    pTable->m_Methods.push_back(CreateMethod("DeleteAllRegions", &cDistributionMission::DeleteAllRegions));
}

// retail 82373C78
void ExposeMethods_82373C78(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetExplosionManager", pTable->m_pOwner, &cExposedTarget_82374288::RetExplosionManager));
    pTable->m_Methods.push_back(CreateMethod("InitiateExplosion", &cExplosionManager::InitiateExplosion));
    pTable->m_Methods.push_back(CreateMethod("InitiateExplosionFromInfo", &cExplosionManager::InitiateExplosionFromInfo));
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
    pTable->m_Functions.push_back(CreateFunction("ReleaseAmbientVFX", pTable->m_pOwner, &cAmbientVFXManager::ReleaseAmbientVFX));
    pTable->m_Functions.push_back(CreateFunction("SpawnAmbientVFXAtNamedLocation", pTable->m_pOwner, &cAmbientVFXManager::SpawnAmbientVFXAtNamedLocation));
    pTable->m_Functions.push_back(CreateFunction("SpawnAmbientVFX", pTable->m_pOwner, &cAmbientVFXManager::SpawnAmbientVFX));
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
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211CE8((int)"AddDataToRegion", MethodPayload(&cRegion::AddDataToRegion)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211CE8((int)"RemoveDataFromRegion", MethodPayload(&cRegion::RemoveDataFromRegion)));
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

// retail 82202128
void ExposeMethods_82202128(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetMissionManager", pTable->m_pOwner, &cExposedTarget_821FE6D0::RetMissionManager));
}

// retail 82285228
void ExposeMethods_82285228(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("WarpToLookAt", &cExposedTarget_82292770::WarpToLookAt));
}

// retail 8247CBF8
void ExposeMethods_8247CBF8(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("SpawnAITrigger", pTable->m_pOwner, &cAITrigger::SpawnAITrigger));
}

// retail 8256F088
void ExposeMethods_8256F088(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("subtitle", pTable->m_pOwner, &cExposedTarget_8256F5E0::subtitle));
}

// retail 82167C08 (traversal query results)
void ExposeMethods_82167C08(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("HasTraversalID", &cExposedTarget_821443D8::HasTraversalID));
    pTable->m_Methods.push_back(CreateMethod("Success", &cExposedTarget_821443F0::Success));
    pTable->m_Methods.push_back(CreateConstMethod("RetResultPosition", &cExposedTarget_821681D0::RetResultPosition));
    pTable->m_Methods.push_back(CreateConstMethod("RetResultRooftopPositionInfo", &cExposedTarget_823CD490::RetResultRooftopPositionInfo));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178D20((int)"IsResultPositionCrouching", MethodPayload(&cExposedTarget_82168208::IsResultPositionCrouching)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178D20((int)"IsResultPositionLeaningOverWall", MethodPayload(&cExposedTarget_82168218::IsResultPositionLeaningOverWall)));
    pTable->m_Methods.push_back(CreateConstMethod("RetResultViewPositionIndex", &cExposedTarget_82168228::RetResultViewPositionIndex));
    pTable->m_Methods.push_back(CreateMethod("RetNumResultPositions", &cExposedTarget_82144408::RetNumResultPositions));
}

// retail 82172018 (script timer statics)
void ExposeMethods_82172018(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("AddTimer", pTable->m_pOwner, &cExposedTarget_82172520::AddTimer));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82179488((int)pTable->m_pOwner, (int)"PauseTimer", (int)&cExposedTarget_821726C0::PauseTimer));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82179488((int)pTable->m_pOwner, (int)"ResumeTimer", (int)&cExposedTarget_82172738::ResumeTimer));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82179488((int)pTable->m_pOwner, (int)"DeleteTimer", (int)&cExposedTarget_82172A88::DeleteTimer));
    pTable->m_Functions.push_back(CreateFunction("ResetTimer", pTable->m_pOwner, &cExposedTarget_821727A8::ResetTimer));
    pTable->m_Functions.push_back(CreateFunction("IsTimerFinished", pTable->m_pOwner, &cExposedTarget_82172828::IsTimerFinished));
    pTable->m_Functions.push_back(CreateFunction("IsTimerPaused", pTable->m_pOwner, &cExposedTarget_821728A8::IsTimerPaused));
    pTable->m_Functions.push_back(CreateFunction("IsTimerLooping", pTable->m_pOwner, &cExposedTarget_82172928::IsTimerLooping));
    pTable->m_Functions.push_back(CreateFunction("IsTimerDeleted", pTable->m_pOwner, &cExposedTarget_82172A30::IsTimerDeleted));
    pTable->m_Functions.push_back(CreateFunction("RetTimerPeriod", pTable->m_pOwner, &cExposedTarget_821729A8::RetTimerPeriod));
}

// retail 82144F48
void ExposeMethods_82144F48(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetAiManager", pTable->m_pOwner, &cExposedTarget_82133F48::RetAiManager));
    pTable->m_Methods.push_back(CreateConstMethod("RetAiPlayerByName", &cAiManager::RetAiPlayerByName));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8217AD98((int)"RetNumLivingNPCs", MethodPayload(&cAiManager::RetNumLivingNPCs)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8217AD98((int)"RetNumNPCs", MethodPayload(&cExposedTarget_82147730::RetNumNPCs)));
    pTable->m_Methods.push_back(CreateMethod("RetCurrentEvent", &cExposedTarget_82140C00::RetCurrentEvent));
    pTable->m_Methods.push_back(CreateMethod("IsCoop", &cExposedTarget_82146A80::IsCoop));
    pTable->m_Methods.push_back(CreateConstMethod("SummonAIVehicleAtPos", &cExposedTarget_821485F8::SummonAIVehicleAtPos));
    pTable->m_Methods.push_back(CreateMethodAt<0X5C, cExposedTarget_82148040>("SpawnAiVehicleAtPosition", &cExposedTarget_82148040::SpawnAiVehicleAtPosition));
    pTable->m_Methods.push_back(CreateMethodAt<0X68, cExposedTarget_82147EB8>("SpawnAiVehicleAtPositionAndDirection", &cExposedTarget_82147EB8::SpawnAiVehicleAtPositionAndDirection));
    pTable->m_Methods.push_back(CreateMethod("SpawnAiVehicleAtPos", &cExposedTarget_82147E00::SpawnAiVehicleAtPos));
    pTable->m_Methods.push_back(CreateMethod("ValidateMissionVolumes", &cExposedTarget_82299000::ValidateMissionVolumes));
    pTable->m_Methods.push_back(CreateMethod("Rand", &cExposedTarget_82140C10::Rand));
    pTable->m_Methods.push_back(CreateConstMethod("RandMax", &cExposedTarget_82140C58::RandMax));
    pTable->m_Methods.push_back(CreateMethod("FRand", &cExposedTarget_82140C90::FRand));
    pTable->m_Methods.push_back(CreateConstMethod("FRandMax", &cExposedTarget_82140CE0::FRandMax));
    pTable->m_Methods.push_back(CreateConstMethod("IsAIGrenadeThrowAllowed", &cExposedTarget_8254D8E8::IsAIGrenadeThrowAllowed));
    pTable->m_Methods.push_back(CreateConstMethod("SetMaxActiveAIGrenades", &cExposedTarget_82148C60::SetMaxActiveAIGrenades));
    pTable->m_Methods.push_back(CreateConstMethod("SetMinTimeBetweenAIGrenadeThrows", &cExposedTarget_82148C68::SetMinTimeBetweenAIGrenadeThrows));
    pTable->m_Methods.push_back(CreateConstMethod("SetMaxPersistentEnforcerPeacekeeperCars", &cExposedTarget_82148C70::SetMaxPersistentEnforcerPeacekeeperCars));
}

// retail 82149248
void ExposeMethods_82149248(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82177C78((int)pTable->m_pOwner, (int)"Rand", (int)&cExposedTarget_82150C08::Rand));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82177C78((int)pTable->m_pOwner, (int)"RandMax", (int)&cExposedTarget_82150C58::RandMax));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82177CE0((int)pTable->m_pOwner, (int)"FRand", (int)&cExposedTarget_82150C98::FRand));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82177CE0((int)pTable->m_pOwner, (int)"FRandMax", (int)&cExposedTarget_82150CF0::FRandMax));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82177D48((int)pTable->m_pOwner, (int)"BRand", (int)&cExposedTarget_8213FB38::BRand));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82177DB0((int)pTable->m_pOwner, (int)"SetDefaultViewConeLength", (int)&cExposedTarget_8214B7A8::SetDefaultViewConeLength));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82177DB0((int)pTable->m_pOwner, (int)"SetDefaultHearingAcuteness", (int)&cExposedTarget_8214B790::SetDefaultHearingAcuteness));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177E18((int)"SetName", MethodPayload(&cExposedTarget_82184870::SetName)));
    pTable->m_Methods.push_back(CreateMethod("IsBoss", &cExposedTarget_8213FCA8::IsBoss));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177E88((int)"SetBossInfo", MethodPayload(&cExposedTarget_82150D48::SetBossInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177EF8((int)"RetBossInfo", MethodPayload(&cExposedTarget_8213FE28::RetBossInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177E88((int)"SetGuardBossInfo", MethodPayload(&cExposedTarget_82150DA0::SetGuardBossInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177EF8((int)"RetGuardBossInfo", MethodPayload(&cExposedTarget_8213FE30::RetGuardBossInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177F68((int)"SetMapStatus", MethodPayload(&cExposedTarget_8213FCC0::SetMapStatus)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8217AD98((int)"RetMapStatus", MethodPayload(&cExposedTarget_8213FCC8::RetMapStatus)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsSpeaking", MethodPayload(&cExposedTarget_8213FB68::IsSpeaking)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177E18((int)"Speak", MethodPayload(&cExposedTarget_8214D310::Speak)));
    pTable->m_Methods.push_back(CreateMethod("SpeakAudio", &cExposedTarget_8214D330::SpeakAudio));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177FD8((int)"ShoutPain", MethodPayload(&cExposedTarget_8214D350::ShoutPain)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178048((int)"ShoutPainAudio", MethodPayload(&cExposedTarget_8214D370::ShoutPainAudio)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177FD8((int)"SpeakHeadshot", MethodPayload(&cExposedTarget_8214D398::SpeakHeadshot)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178048((int)"SpeakHeadshotAudio", MethodPayload(&cExposedTarget_8214D3B8::SpeakHeadshotAudio)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177FD8((int)"ShoutEnemyWarning", MethodPayload(&cExposedTarget_8214D3E0::ShoutEnemyWarning)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178048((int)"ShoutEnemyWarningAudio", MethodPayload(&cExposedTarget_8214D400::ShoutEnemyWarningAudio)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177FD8((int)"ShoutGrenadeWarning", MethodPayload(&cExposedTarget_8214D428::ShoutGrenadeWarning)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178048((int)"ShoutGrenadeWarningAudio", MethodPayload(&cExposedTarget_8214D448::ShoutGrenadeWarningAudio)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetGuardRadius", MethodPayload(&cExposedTarget_8213FBA8::SetGuardRadius)));
    pTable->m_Methods.push_back(CreateConstMethod("SetGuardObject", &cExposedTarget_8213FBB0::SetGuardObject));
    pTable->m_Methods.push_back(CreateConstMethod("SetGuardPosition", &cExposedTarget_8213FC80::SetGuardPosition));
    pTable->m_Methods.push_back(CreateMethod("RetGuardRadius", &cExposedTarget_8213FB80::RetGuardRadius));
    pTable->m_Methods.push_back(CreateMethod("RetGuardObject", &cExposedTarget_8213FB88::RetGuardObject));
    pTable->m_Methods.push_back(CreateMethod("RetGuardPosition", &cExposedTarget_8213FBA0::RetGuardPosition));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177F68((int)"SetShotsRemaining", MethodPayload(&cExposedTarget_8213FDD8::SetShotsRemaining)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8217AD98((int)"RetShotsRemaining", MethodPayload(&cExposedTarget_8213FDE0::RetShotsRemaining)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetTimeBetweenOneOffAnims", MethodPayload(&cExposedTarget_8213FD80::SetTimeBetweenOneOffAnims)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetOneOffAnimsEnabled", MethodPayload(&cExposedTarget_8213FD70::SetOneOffAnimsEnabled)));
    pTable->m_Methods.push_back(CreateConstMethod("RetTimeUntilNextOneOffAnim", &cExposedTarget_8213FD78::RetTimeUntilNextOneOffAnim));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"RetOneOffAnimsEnabled", MethodPayload(&cExposedTarget_8213FD68::RetOneOffAnimsEnabled)));
    pTable->m_Methods.push_back(CreateMethod("FindNearbyCharacter", &cExposedTarget_8214D698::FindNearbyCharacter));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetIsAllowedToUsePedCrossings", MethodPayload(&cExposedTarget_8213FDB8::SetIsAllowedToUsePedCrossings)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsAllowedToUsePedCrossings", MethodPayload(&cExposedTarget_8213FDB0::IsAllowedToUsePedCrossings)));
    pTable->m_Methods.push_back(CreateConstMethod("SetInterestingObjectPriority", &cExposedTarget_8213FDA8::SetInterestingObjectPriority));
    pTable->m_Methods.push_back(CreateConstMethod("RetInterestingObjectPriority", &cExposedTarget_8213FDA0::RetInterestingObjectPriority));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetApologiseLookAtEnabled", MethodPayload(&cExposedTarget_8213FDC8::SetApologiseLookAtEnabled)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsApologiseLookAtEnabled", MethodPayload(&cExposedTarget_8213FDC0::IsApologiseLookAtEnabled)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetInterestingObjectReactionEnabled", MethodPayload(&cExposedTarget_8213FD98::SetInterestingObjectReactionEnabled)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsInterestingObjectReactionEnabled", MethodPayload(&cExposedTarget_8213FD90::IsInterestingObjectReactionEnabled)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821780B8((int)"RecallCharacter", MethodPayload(&cExposedTarget_8214BD00::RecallCharacter)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178128((int)"RememberCharacter", MethodPayload(&cExposedTarget_8214BD48::RememberCharacter)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821780B8((int)"RecallCorpse", MethodPayload(&cExposedTarget_8214BDA8::RecallCorpse)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178128((int)"RememberCorpse", MethodPayload(&cExposedTarget_8214BDF0::RememberCorpse)));
    pTable->m_Methods.push_back(CreateConstMethod("RecallDamageCaused", &cExposedTarget_8214BE50::RecallDamageCaused));
    pTable->m_Methods.push_back(CreateMethod("RememberDamageInstigator", &cExposedTarget_8214BEB0::RememberDamageInstigator));
    pTable->m_Methods.push_back(CreateConstMethod("RememberThreatObject", &cExposedTarget_8214BF30::RememberThreatObject));
    pTable->m_Methods.push_back(CreateConstMethod("RecallThreatObject", &cExposedTarget_8214BFF0::RecallThreatObject));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178128((int)"RememberInoperableVehicle", MethodPayload(&cExposedTarget_8214C080::RememberInoperableVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821780B8((int)"RecallInoperableVehicle", MethodPayload(&cExposedTarget_8214C140::RecallInoperableVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178198((int)"SetCharacterMemoryParams", MethodPayload(&cExposedTarget_8214C238::SetCharacterMemoryParams)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178198((int)"SetCorpseMemoryParams", MethodPayload(&cExposedTarget_8214C248::SetCorpseMemoryParams)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178198((int)"SetDamageMemoryParams", MethodPayload(&cExposedTarget_8214C258::SetDamageMemoryParams)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178198((int)"SetThreatObjectMemoryParams", MethodPayload(&cExposedTarget_8214C268::SetThreatObjectMemoryParams)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178198((int)"SetInoperableVehicleMemoryParams", MethodPayload(&cExposedTarget_8214C278::SetInoperableVehicleMemoryParams)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177F68((int)"SetTriggerEventFlags", MethodPayload(&cExposedTarget_8214DD38::SetTriggerEventFlags)));
    pTable->m_Methods.push_back(CreateConstMethod("RetTriggerEventFlag", &cExposedTarget_8214DD40::RetTriggerEventFlag));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178208((int)"CanSwitchToEnemy", MethodPayload(&cExposedTarget_8214DFC0::CanSwitchToEnemy)));
    pTable->m_Methods.push_back(CreateMethod("SetEnemy", &cExposedTarget_8214DAD0::SetEnemy));
    pTable->m_Methods.push_back(CreateMethod("ClearEnemy", &cExposedTarget_8214DCA0::ClearEnemy));
    pTable->m_Methods.push_back(CreateConstMethod("IsFriendlyFire", &cExposedTarget_82150480::IsFriendlyFire));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821780B8((int)"IsSoundSuspicious", MethodPayload(&cExposedTarget_82150750::IsSoundSuspicious)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821780B8((int)"IsCorpseSuspicious", MethodPayload(&cExposedTarget_82150688::IsCorpseSuspicious)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178208((int)"IsDamageToVehicleAnAttack", MethodPayload(&cExposedTarget_821501A8::IsDamageToVehicleAnAttack)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821780B8((int)"IsAwareOfVehicle", MethodPayload(&cExposedTarget_82150198::IsAwareOfVehicle)));
    pTable->m_Methods.push_back(CreateMethod("RetOwnedVehicle", &cExposedTarget_8213FDE8::RetOwnedVehicle));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178128((int)"SetOwnedVehicle", MethodPayload(&cExposedTarget_8214D800::SetOwnedVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177F68((int)"SetShootingAccuracy", MethodPayload(&cExposedTarget_82299000::SetShootingAccuracy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177F68((int)"SetPersonality", MethodPayload(&cExposedTarget_82299000::SetPersonality)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetFriendlyFireTolerance", MethodPayload(&cExposedTarget_8213FD48::SetFriendlyFireTolerance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetFriendlyFireTolerance", MethodPayload(&cExposedTarget_8213FD58::RetFriendlyFireTolerance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetCombatFriendlyFireTolerance", MethodPayload(&cExposedTarget_8213FD50::SetCombatFriendlyFireTolerance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetCombatFriendlyFireTolerance", MethodPayload(&cExposedTarget_8213FD60::RetCombatFriendlyFireTolerance)));
}

// retail 82151130
void ExposeMethods_82151130(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"Idle", MethodPayload(&cExposedTarget_821571D0::Idle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178278((int)"PatrolTo", MethodPayload(&cExposedTarget_821571F0::PatrolTo)));
    pTable->m_Methods.push_back(CreateMethodAt<0X5C, cExposedTarget_82157278>("FollowPatrol", &cExposedTarget_82157278::FollowPatrol));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821782E8((int)"MoveTo", MethodPayload(&cExposedTarget_821573A0::MoveTo)));
    pTable->m_Methods.push_back(CreateMethod("MoveToAndEnterVehicle", &cExposedTarget_82157538::MoveToAndEnterVehicle));
    pTable->m_Methods.push_back(CreateConstMethod("MoveToAndPickUpItem", &cExposedTarget_821575A8::MoveToAndPickUpItem));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821782E8((int)"MoveAndFace", MethodPayload(&cExposedTarget_82157428::MoveAndFace)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821782E8((int)"MoveAndReload", MethodPayload(&cExposedTarget_821574B0::MoveAndReload)));
    pTable->m_Methods.push_back(CreateMethod("MoveAndPrimaryFire", &cExposedTarget_82157648::MoveAndPrimaryFire));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178358((int)"Follow", MethodPayload(&cExposedTarget_821576E8::Follow)));
    pTable->m_Methods.push_back(CreateMethodAt<0X62, cExposedTarget_82157700>("Flee", &cExposedTarget_82157700::Flee));
    pTable->m_Methods.push_back(CreateMethod("WanderFlee", &cExposedTarget_82157930::WanderFlee));
    pTable->m_Methods.push_back(CreateMethodAt<0X50, cExposedTarget_82157778>("IntelliFlee", &cExposedTarget_82157778::IntelliFlee));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"ResetIntelliFleeTimeout", MethodPayload(&cExposedTarget_821577A0::ResetIntelliFleeTimeout)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821783C8((int)"SetIntelliFleeUpperBodyAnim", MethodPayload(&cExposedTarget_821577C0::SetIntelliFleeUpperBodyAnim)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178438((int)"SetIntelliFleeLookBehindAnim", MethodPayload(&cExposedTarget_82157808::SetIntelliFleeLookBehindAnim)));
    pTable->m_Methods.push_back(CreateMethod("SetIntelliFleeCowerAnim", &cExposedTarget_82157880::SetIntelliFleeCowerAnim));
    pTable->m_Methods.push_back(CreateConstMethod("SetIntelliFleePanicAnim", &cExposedTarget_82157900::SetIntelliFleePanicAnim));
    pTable->m_Methods.push_back(CreateConstMethod("SetWanderFleeAvoidPosition", &cExposedTarget_821579C0::SetWanderFleeAvoidPosition));
    pTable->m_Methods.push_back(CreateConstMethod("SetWanderFleeAvoidObject", &cExposedTarget_82157A08::SetWanderFleeAvoidObject));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821783C8((int)"SetWanderFleeUpperBodyAnim", MethodPayload(&cExposedTarget_82157A18::SetWanderFleeUpperBodyAnim)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178438((int)"SetWanderFleeLookBehindAnim", MethodPayload(&cExposedTarget_82157A60::SetWanderFleeLookBehindAnim)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178358((int)"FaceAndPrimaryFire", MethodPayload(&cExposedTarget_82157AD8::FaceAndPrimaryFire)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"PrimaryFire", MethodPayload(&cExposedTarget_82157AF0::PrimaryFire)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SecondaryFire", MethodPayload(&cExposedTarget_82157B00::SecondaryFire)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"Throw", MethodPayload(&cExposedTarget_82157B10::Throw)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"CloseAttack", MethodPayload(&cExposedTarget_821584A0::CloseAttack)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178518((int)"SetCloseAttackStandingAttack1Anim", MethodPayload(&cExposedTarget_821584B0::SetCloseAttackStandingAttack1Anim)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178518((int)"SetCloseAttackStandingAttack2Anim", MethodPayload(&cExposedTarget_821584F8::SetCloseAttackStandingAttack2Anim)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178518((int)"SetCloseAttackRunningAnimationIDs", MethodPayload(&cExposedTarget_82158540::SetCloseAttackRunningAnimationIDs)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178518((int)"SetCloseAttackStompAnimationIDs", MethodPayload(&cExposedTarget_82158588::SetCloseAttackStompAnimationIDs)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178588((int)"Circle", MethodPayload(&cExposedTarget_82158698::Circle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"BackAway", MethodPayload(&cExposedTarget_821586B0::BackAway)));
    pTable->m_Methods.push_back(CreateMethod("Dodge", &cExposedTarget_821586C8::Dodge));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821785F8((int)"Panic", MethodPayload(&cExposedTarget_821586E0::Panic)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"Face", MethodPayload(&cExposedTarget_821587F8::Face)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178668((int)"Brake", MethodPayload(&cExposedTarget_821587E0::Brake)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"SetSpawnTrafficIDs", MethodPayload(&cExposedTarget_821588A0::SetSpawnTrafficIDs)));
    pTable->m_Methods.push_back(CreateMethodAt<0X62, cExposedTarget_821588B8>("SetDriveParrams", &cExposedTarget_821588B8::SetDriveParrams));
    pTable->m_Methods.push_back(CreateMethodAt<0X62, cExposedTarget_82158930>("SetAdditionalDriveParrams", &cExposedTarget_82158930::SetAdditionalDriveParrams));
    pTable->m_Methods.push_back(CreateMethodAt<0X62, cExposedTarget_82158958>("SetDriveStyles", &cExposedTarget_82158958::SetDriveStyles));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetTrafficInternalState", MethodPayload(&cExposedTarget_82158968::SetTrafficInternalState)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetNextTrafficInternalState", MethodPayload(&cExposedTarget_82158978::SetNextTrafficInternalState)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178748((int)"RetTrafficInternalState", MethodPayload(&cExposedTarget_82158988::RetTrafficInternalState)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsTrafficClear", MethodPayload(&cExposedTarget_82184848::IsTrafficClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsInTrafficDrivingState", MethodPayload(&cExposedTarget_82184890::IsInTrafficDrivingState)));
    pTable->m_Methods.push_back(CreateMethodAt<0X50, cExposedTarget_821589B8>("Chase", &cExposedTarget_821589B8::Chase));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178588((int)"ChaseAndPrimaryFire", MethodPayload(&cExposedTarget_82158AE0::ChaseAndPrimaryFire)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"ChaseAndReload", MethodPayload(&cExposedTarget_82158AF8::ChaseAndReload)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"Intercept", MethodPayload(&cExposedTarget_82158B08::Intercept)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"Wander", MethodPayload(&cExposedTarget_82157B20::Wander)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821785F8((int)"LocalWander", MethodPayload(&cExposedTarget_82157B88::LocalWander)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178668((int)"FullBodyAnimate", MethodPayload(&cExposedTarget_82157BF0::FullBodyAnimate)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"UpperBodyAnimateAndFace", MethodPayload(&cExposedTarget_82157D88::UpperBodyAnimateAndFace)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178278((int)"UpperBodyAnimateAndMove", MethodPayload(&cExposedTarget_82157D98::UpperBodyAnimateAndMove)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"DriveTrafficVehicle", MethodPayload(&cExposedTarget_82158748::DriveTrafficVehicle)));
    pTable->m_Methods.push_back(CreateConstMethod("IsVehicleOperable", &cExposedTarget_82184858::IsVehicleOperable));
    pTable->m_Methods.push_back(CreateMethod("SetScaledMovementSpeed", &cExposedTarget_82157EE0::SetScaledMovementSpeed));
    pTable->m_Methods.push_back(CreateConstMethod("SetMovementType", &cExposedTarget_82158188::SetMovementType));
    pTable->m_Methods.push_back(CreateMethod("RetMovementType", &cExposedTarget_8213F750::RetMovementType));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"StoreItem", MethodPayload(&cExposedTarget_821583F8::StoreItem)));
    pTable->m_Methods.push_back(CreateMethod("EquipItem", &cExposedTarget_821583B8::EquipItem));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"PickUpItem", MethodPayload(&cExposedTarget_82158408::PickUpItem)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"PickUp", MethodPayload(&cExposedTarget_82158418::PickUp)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"Drop", MethodPayload(&cExposedTarget_82158428::Drop)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"Crouch", MethodPayload(&cExposedTarget_82158438::Crouch)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"Uncrouch", MethodPayload(&cExposedTarget_82158448::Uncrouch)));
    pTable->m_Methods.push_back(CreateMethod("EnterVehicle", &cExposedTarget_82158458::EnterVehicle));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"ExitVehicle", MethodPayload(&cExposedTarget_82158490::ExitVehicle)));
    pTable->m_Methods.push_back(CreateMethod("ProtectPosition", &cExposedTarget_821585D0::ProtectPosition));
    pTable->m_Methods.push_back(CreateMethod("ProtectObject", &cExposedTarget_82158630::ProtectObject));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"Reload", MethodPayload(&cExposedTarget_821571E0::Reload)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"DropImmediately", MethodPayload(&cExposedTarget_82158B68::DropImmediately)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"ExitVehicleImmediately", MethodPayload(&cExposedTarget_82158B78::ExitVehicleImmediately)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"CrouchImmediately", MethodPayload(&cExposedTarget_82158B88::CrouchImmediately)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"UncrouchImmediately", MethodPayload(&cExposedTarget_82158B98::UncrouchImmediately)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetAiming", MethodPayload(&cExposedTarget_82158BA8::SetAiming)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821787B8((int)"AddTarget", MethodPayload(&cExposedTarget_8213F4F8::AddTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178828((int)"AddTargetWithPosition", MethodPayload(&cExposedTarget_8213F500::AddTargetWithPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178898((int)"AddTargetPosition", MethodPayload(&cExposedTarget_8213F550::AddTargetPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821787B8((int)"PushTarget", MethodPayload(&cExposedTarget_8213F5A0::PushTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178828((int)"PushTargetWithPosition", MethodPayload(&cExposedTarget_8213F5F0::PushTargetWithPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178898((int)"PushTargetPosition", MethodPayload(&cExposedTarget_8213F668::PushTargetPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"PopTarget", MethodPayload(&cExposedTarget_8213F6E0::PopTarget)));
    pTable->m_Methods.push_back(CreateMethod("RetTargetInfo", &cExposedTarget_8213F6F0::RetTargetInfo));
    pTable->m_Methods.push_back(CreateMethod("RetTargetStackSize", &cExposedTarget_8213F728::RetTargetStackSize));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"ClearBrainState", MethodPayload(&cExposedTarget_82158C38::ClearBrainState)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178908((int)"RetHeadDirection", MethodPayload(&cExposedTarget_8213F3E8::RetHeadDirection)));
    pTable->m_Methods.push_back(CreateMethod("RetHeadingDirection", &cExposedTarget_82155720::RetHeadingDirection));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178908((int)"RetEyePosition", MethodPayload(&cExposedTarget_8213F3F8::RetEyePosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetViewingAngle", MethodPayload(&cExposedTarget_8213F408::RetViewingAngle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetViewingDistance", MethodPayload(&cExposedTarget_8213F448::RetViewingDistance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetThreatObjectViewingDistance", MethodPayload(&cExposedTarget_8213F458::RetThreatObjectViewingDistance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetHearingAcuteness", MethodPayload(&cExposedTarget_8213F468::RetHearingAcuteness)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetViewingAngle", MethodPayload(&cExposedTarget_82155A18::SetViewingAngle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetViewingDistance", MethodPayload(&cExposedTarget_82155A60::SetViewingDistance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetPlayerViewingDistance", MethodPayload(&cExposedTarget_82155A70::SetPlayerViewingDistance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetThreatObjectViewingDistance", MethodPayload(&cExposedTarget_82155A80::SetThreatObjectViewingDistance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetHearingAcuteness", MethodPayload(&cExposedTarget_82155A90::SetHearingAcuteness)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetBulletSoundLODDeafnessEnabled", MethodPayload(&cExposedTarget_8213F478::SetBulletSoundLODDeafnessEnabled)));
    pTable->m_Methods.push_back(CreateConstMethod("SetTeamSide", &cExposedTarget_822B74A8::SetTeamSide));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetNearestVisibleEnemy", MethodPayload(&cExposedTarget_82155F38::RetNearestVisibleEnemy)));
    pTable->m_Methods.push_back(CreateConstMethod("RetNearestCarriableObject", &cExposedTarget_82156708::RetNearestCarriableObject));
    pTable->m_Methods.push_back(CreateMethodAt<0X50, cExposedTarget_82156870>("RetCarriableStationaryProps", &cExposedTarget_82156870::RetCarriableStationaryProps));
    pTable->m_Methods.push_back(CreateMethod("RetNearestValuableProp", &cExposedTarget_82156CE0::RetNearestValuableProp));
    pTable->m_Methods.push_back(CreateMethod("RetNearestObjectOfType", &cExposedTarget_82156E58::RetNearestObjectOfType));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821789E8((int)"IsVisible", MethodPayload(&cExposedTarget_82155B90::IsVisible)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178A58((int)"IsPositionInViewCone", MethodPayload(&cExposedTarget_8213F480::IsPositionInViewCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821789E8((int)"IsInViewCone", MethodPayload(&cExposedTarget_8213F4D0::IsInViewCone)));
    pTable->m_Methods.push_back(CreateMethod("RetPosFromYaw", &cExposedTarget_82156FE0::RetPosFromYaw));
    pTable->m_Methods.push_back(CreateMethod("RetPosFromDirection", &cExposedTarget_82157068::RetPosFromDirection));
    pTable->m_Methods.push_back(CreateConstMethod("RetPosAwayFromObject", &cExposedTarget_82157130::RetPosAwayFromObject));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetCharacterState", MethodPayload(&cExposedTarget_82157E20::SetCharacterState)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178748((int)"RetCharacterState", MethodPayload(&cExposedTarget_8213F760::RetCharacterState)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetCharacterStateProfileFromID", MethodPayload(&cExposedTarget_82157EB8::SetCharacterStateProfileFromID)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetGlobalGraphTracking", MethodPayload(&cExposedTarget_82159148::SetGlobalGraphTracking)));
    pTable->m_Methods.push_back(CreateConstMethod("SetPerceptionOptions", &cExposedTarget_821557D8::SetPerceptionOptions));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178AC8((int)"AddEquipment", MethodPayload(&cExposedTarget_8213F788::AddEquipment)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178AC8((int)"AddEquipmentDontEquip", MethodPayload(&cExposedTarget_8213F7E0::AddEquipmentDontEquip)));
    pTable->m_Methods.push_back(CreateMethod("RetTeam", &cExposedTarget_821848D8::RetTeam));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetKiller", MethodPayload(&cExposedTarget_8213F890::RetKiller)));
    pTable->m_Methods.push_back(CreateMethod("RetMaxAiToAiVisibilityLevel", &cExposedTarget_8213F838::RetMaxAiToAiVisibilityLevel));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetMaxAiToAiVisibilityLevel", MethodPayload(&cExposedTarget_8213F840::SetMaxAiToAiVisibilityLevel)));
    pTable->m_Methods.push_back(CreateConstMethod("SetRooftopPoint", &cExposedTarget_821593B8::SetRooftopPoint));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"ClearRooftopPoint", MethodPayload(&cExposedTarget_82159418::ClearRooftopPoint)));
    pTable->m_Methods.push_back(CreateMethod("RetRooftopPoint", &cExposedTarget_82159438::RetRooftopPoint));
    pTable->m_Methods.push_back(CreateMethodAt<0X7C, cExposedTarget_8213F848>("CanLeanOverWall", &cExposedTarget_8213F848::CanLeanOverWall));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178A58((int)"IsPointLocked", MethodPayload(&cExposedTarget_82159440::IsPointLocked)));
    pTable->m_Methods.push_back(CreateConstMethod("TeleportToNamedLocation", &cExposedTarget_82159510::TeleportToNamedLocation));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239CFD8((int)"RetRadius", MethodPayload(&cExposedTarget_821847F8::RetRadius)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239CFD8((int)"RetHeight", MethodPayload(&cExposedTarget_821557A8::RetHeight)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"PlayUpperBodyAnimation", MethodPayload(&cExposedTarget_82157C08::PlayUpperBodyAnimation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"PlayFullBodyAnimation", MethodPayload(&cExposedTarget_82157CC8::PlayFullBodyAnimation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"StopUpperBodyAnimation", MethodPayload(&cExposedTarget_82157C90::StopUpperBodyAnimation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"StopFullBodyAnimation", MethodPayload(&cExposedTarget_82157D50::StopFullBodyAnimation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsPlayingUpperBodyAnimation", MethodPayload(&cExposedTarget_8213F4E8::IsPlayingUpperBodyAnimation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsPlayingFullBodyAnimation", MethodPayload(&cExposedTarget_8213F4F0::IsPlayingFullBodyAnimation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177EF8((int)"RetUpperbodyAnimationParams", MethodPayload(&cExposedTarget_8213F4D8::RetUpperbodyAnimationParams)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82177EF8((int)"RetFullbodyAnimationParams", MethodPayload(&cExposedTarget_8213F4E0::RetFullbodyAnimationParams)));
    pTable->m_Methods.push_back(CreateMethod("InflictHandToHandDamage", &cExposedTarget_82159120::InflictHandToHandDamage));
    pTable->m_Methods.push_back(CreateConstMethod("FindTargetInfo", &cExposedTarget_8213F6E8::FindTargetInfo));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetBodyVariation", MethodPayload(&cExposedTarget_82159E08::SetBodyVariation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetHeadVariation", MethodPayload(&cExposedTarget_82159E58::SetHeadVariation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetLegVariation", MethodPayload(&cExposedTarget_82159EA8::SetLegVariation)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821786D8((int)"SetArmVariation", MethodPayload(&cExposedTarget_82159EF8::SetArmVariation)));
    pTable->m_Methods.push_back(CreateMethodAt<0X50, cExposedTarget_82159D40>("SetVariation", &cExposedTarget_82159D40::SetVariation));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetBreakTrafficLaws", MethodPayload(&cExposedTarget_82158808::SetBreakTrafficLaws)));
    pTable->m_Methods.push_back(CreateConstMethod("IsSpawnedByCrowdSystem", &cExposedTarget_8213F8A8::IsSpawnedByCrowdSystem));
    pTable->m_Methods.push_back(CreateMethod("RetVehicleForJacking", &cExposedTarget_82156B18::RetVehicleForJacking));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetCheckTargetTooClose", MethodPayload(&cExposedTarget_8213F8B8::SetCheckTargetTooClose)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetCheckTargetPathClear", MethodPayload(&cExposedTarget_8213F8C8::SetCheckTargetPathClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetCheckTargetAreaClear", MethodPayload(&cExposedTarget_8213F8C0::SetCheckTargetAreaClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetCheckTargetBlocked", MethodPayload(&cExposedTarget_8213F8D0::SetCheckTargetBlocked)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsCheckingTargetTooClose", MethodPayload(&cExposedTarget_8213F8D8::IsCheckingTargetTooClose)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsCheckingTargetPathClear", MethodPayload(&cExposedTarget_8213F8E8::IsCheckingTargetPathClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsCheckingTargetAreaClear", MethodPayload(&cExposedTarget_8213F8E0::IsCheckingTargetAreaClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsCheckingTargetBlocked", MethodPayload(&cExposedTarget_8213F8F0::IsCheckingTargetBlocked)));
    pTable->m_Methods.push_back(CreateMethodAt<0X5C, cExposedTarget_82159B88>("CanAttackTarget", &cExposedTarget_82159B88::CanAttackTarget));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178B38((int)"IsTargetInRange", MethodPayload(&cExposedTarget_82159830::IsTargetInRange)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178B38((int)"IsTargetTooClose", MethodPayload(&cExposedTarget_821598C0::IsTargetTooClose)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178B38((int)"IsTargetAreaClear", MethodPayload(&cExposedTarget_82159970::IsTargetAreaClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178B38((int)"IsTargetPathClear", MethodPayload(&cExposedTarget_82159A20::IsTargetPathClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178B38((int)"IsTargetBlocked", MethodPayload(&cExposedTarget_82159AD0::IsTargetBlocked)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetTargetTrackingTimeout", MethodPayload(&cExposedTarget_825936E0::SetTargetTrackingTimeout)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetTargetTrackingTimeout", MethodPayload(&cExposedTarget_825936F0::RetTargetTrackingTimeout)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"DetachFromSpawnInfo", MethodPayload(&cExposedTarget_82184810::DetachFromSpawnInfo)));
    pTable->m_Methods.push_back(CreateMethod("RetNPCOwner", &cExposedTarget_8213F8B0::RetNPCOwner));
}

// retail 821682E0
void ExposeMethods_821682E0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetID", &cExposedTarget_82165E80::RetID));
    pTable->m_Methods.push_back(CreateConstMethod("SetNumResultPositions", &cExposedTarget_82165E90::SetNumResultPositions));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178D90((int)"AddThreatPosition", MethodPayload(&cExposedTarget_82168BF8::AddThreatPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178D90((int)"AddViewPosition", MethodPayload(&cExposedTarget_82168C68::AddViewPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178E00((int)"AddViewRooftopPosition", MethodPayload(&cExposedTarget_82168D18::AddViewRooftopPosition)));
    pTable->m_Methods.push_back(CreateMethodAt<0X5C, cExposedTarget_82168E50>("AddTargetPosition", &cExposedTarget_82168E50::AddTargetPosition));
    pTable->m_Methods.push_back(CreateMethod("AddInvalidPosition", &cExposedTarget_82168DA8::AddInvalidPosition));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178D90((int)"AddIdealPosition", MethodPayload(&cExposedTarget_82169010::AddIdealPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178D90((int)"AddDefaultPosition", MethodPayload(&cExposedTarget_82169080::AddDefaultPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178E00((int)"AddRooftopPosition", MethodPayload(&cExposedTarget_821690F0::AddRooftopPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178E70((int)"SetCenterPosition", MethodPayload(&cExposedTarget_82165EC0::SetCenterPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178E70((int)"SetStartingPosition", MethodPayload(&cExposedTarget_82165E98::SetStartingPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178E70((int)"SetDirection", MethodPayload(&cExposedTarget_821691C8::SetDirection)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetAngle", MethodPayload(&cExposedTarget_82169168::SetAngle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetRadius", MethodPayload(&cExposedTarget_82165EE8::SetRadius)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetResultPositionsRadius", MethodPayload(&cExposedTarget_82165EF0::SetResultPositionsRadius)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetOccupiedPositionsAllowed", MethodPayload(&cExposedTarget_82165EF8::SetOccupiedPositionsAllowed)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetCrouchAllowed", MethodPayload(&cExposedTarget_82165F00::SetCrouchAllowed)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetTestArms", MethodPayload(&cExposedTarget_82165F08::SetTestArms)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetTestHead", MethodPayload(&cExposedTarget_82165F10::SetTestHead)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetLockResultPositions", MethodPayload(&cExposedTarget_82165F18::SetLockResultPositions)));
    pTable->m_Methods.push_back(CreateConstMethod("SetWeapon", &cExposedTarget_82165F20::SetWeapon));
}

// retail 8216AA50
void ExposeMethods_8216AA50(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetEnemy", &cExposedTarget_82149148::RetEnemy));
    pTable->m_Methods.push_back(CreateMethod("RetStatus", &cExposedTarget_824708E8::RetStatus));
    pTable->m_Methods.push_back(CreateConstMethod("SetStatus", &cExposedTarget_8216B380::SetStatus));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsVisible", MethodPayload(&cExposedTarget_82149160::IsVisible)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsAlive", MethodPayload(&cExposedTarget_82149168::IsAlive)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsRemoved", MethodPayload(&cExposedTarget_82149198::IsRemoved)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178EE0((int)"RetLastKnownPosition", MethodPayload(&cExposedTarget_821E3748::RetLastKnownPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178EE0((int)"RetLastKnownVelocity", MethodPayload(&cExposedTarget_82149170::RetLastKnownVelocity)));
    pTable->m_Methods.push_back(CreateConstMethod("AddDamageToTeam", &cExposedTarget_8216B830::AddDamageToTeam));
    pTable->m_Methods.push_back(CreateConstMethod("SetTeamMemberLastHit", &cExposedTarget_8216B840::SetTeamMemberLastHit));
}

// retail 8216C098
void ExposeMethods_8216C098(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179030((int)"AddEntity", MethodPayload(&cExposedTarget_8216D2E8::AddEntity)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821790A0((int)"RemoveEntity", MethodPayload(&cExposedTarget_8216D500::RemoveEntity)));
    pTable->m_Methods.push_back(CreateConstMethod("RetMember", &cExposedTarget_8216E770::RetMember));
    pTable->m_Methods.push_back(CreateConstMethod("RetMemberInfo", &cExposedTarget_8216F410::RetMemberInfo));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179030((int)"FindMemberInfo", MethodPayload(&cExposedTarget_8216F420::FindMemberInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"ClearMemberList", MethodPayload(&cExposedTarget_8216D7A8::ClearMemberList)));
    pTable->m_Methods.push_back(CreateConstMethod("RetMemberWithName", &cExposedTarget_8216E798::RetMemberWithName));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821790A0((int)"SetLeader", MethodPayload(&cExposedTarget_8216E910::SetLeader)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821792D0((int)"RetLeader", MethodPayload(&cExposedTarget_8216E840::RetLeader)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821792D0((int)"RetLeaderOrRandomTeamMember", MethodPayload(&cExposedTarget_8216E868::RetLeaderOrRandomTeamMember)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821792D0((int)"RetRandomTeamMember", MethodPayload(&cExposedTarget_8216E890::RetRandomTeamMember)));
    pTable->m_Methods.push_back(CreateMethod("AddEnemy", &cExposedTarget_8216E9A0::AddEnemy));
    pTable->m_Methods.push_back(CreateMethod("AddEnemyWithPosition", &cExposedTarget_8216EA30::AddEnemyWithPosition));
    pTable->m_Methods.push_back(CreateConstMethod("RemoveEnemy", &cExposedTarget_8216EEE0::RemoveEnemy));
    pTable->m_Methods.push_back(CreateConstMethod("RetEnemy", &cExposedTarget_8216F388::RetEnemy));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179110((int)"RetEnemyInfo", MethodPayload(&cExposedTarget_8216F3B0::RetEnemyInfo)));
    pTable->m_Methods.push_back(CreateConstMethod("FindEnemyInfo", &cExposedTarget_8216F3C0::FindEnemyInfo));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"ClearEnemyList", MethodPayload(&cExposedTarget_8216F1B0::ClearEnemyList)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"UnassignAllEnemies", MethodPayload(&cExposedTarget_8216F470::UnassignAllEnemies)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179180((int)"CanAddEnemy", MethodPayload(&cExposedTarget_82170068::CanAddEnemy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179180((int)"CanReplaceEnemy", MethodPayload(&cExposedTarget_8216FF58::CanReplaceEnemy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821791F0((int)"IsEnemy", MethodPayload(&cExposedTarget_8216D8B0::IsEnemy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821791F0((int)"IsFriend", MethodPayload(&cExposedTarget_8216D910::IsFriend)));
    pTable->m_Methods.push_back(CreateConstMethod("RetRelationship", &cExposedTarget_8216D970::RetRelationship));
    pTable->m_Methods.push_back(CreateMethod("RetTeamSide", &cExposedTarget_825650B0::RetTeamSide));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179260((int)"RecallDamageCaused", MethodPayload(&cExposedTarget_8216DA28::RecallDamageCaused)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821791F0((int)"IsVisible", MethodPayload(&cExposedTarget_8216D9A8::IsVisible)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsAnyoneWithinActivityVolume", MethodPayload(&cExposedTarget_8216DAC8::IsAnyoneWithinActivityVolume)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821792D0((int)"RetVehicle", MethodPayload(&cExposedTarget_8216DB70::RetVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsAnyoneInVehicle", MethodPayload(&cExposedTarget_8216DBE8::IsAnyoneInVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsEveryoneInVehicle", MethodPayload(&cExposedTarget_8216DC50::IsEveryoneInVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821791F0((int)"IsEntityMemberOfTeam", MethodPayload(&cExposedTarget_8216D820::IsEntityMemberOfTeam)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821791F0((int)"IsInEnemyList", MethodPayload(&cExposedTarget_8216F338::IsInEnemyList)));
    pTable->m_Methods.push_back(CreateMethodAt<0X50, cExposedTarget_8216E148>("RetBestEnemy", &cExposedTarget_8216E148::RetBestEnemy));
    pTable->m_Methods.push_back(CreateMethod("RetBestEnemyDispersed", &cExposedTarget_8216E240::RetBestEnemyDispersed));
    pTable->m_Methods.push_back(CreateMethodAt<0X5C, cExposedTarget_8216E3C8>("RetBestEnemyRandDispersed", &cExposedTarget_8216E3C8::RetBestEnemyRandDispersed));
    pTable->m_Methods.push_back(CreateConstMethod("RetClosestEnemyToPosition", &cExposedTarget_8216E6D0::RetClosestEnemyToPosition));
    pTable->m_Methods.push_back(CreateMethod("RetClosestEnemyWithStatus", &cExposedTarget_8216E638::RetClosestEnemyWithStatus));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179340((int)"RetClosestMemberToPosition", MethodPayload(&cExposedTarget_8216DF90::RetClosestMemberToPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179340((int)"RetClosestUnassignedMember", MethodPayload(&cExposedTarget_8216E058::RetClosestUnassignedMember)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821792D0((int)"RetDriver", MethodPayload(&cExposedTarget_8216DCD8::RetDriver)));
    pTable->m_Methods.push_back(CreateMethod("RetHighestPriorityEnemyInfo", &cExposedTarget_8216E598::RetHighestPriorityEnemyInfo));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetHighestPriorityEnemyStatus", MethodPayload(&cExposedTarget_8216E5F8::RetHighestPriorityEnemyStatus)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179110((int)"RetEnemyInfoMostRecentlyAdded", MethodPayload(&cExposedTarget_8216F4A8::RetEnemyInfoMostRecentlyAdded)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetNumberOfMembers", MethodPayload(&cExposedTarget_8216E758::RetNumberOfMembers)));
    pTable->m_Methods.push_back(CreateConstMethod("RetNumberOfMembersWhoCanSeeEntity", &cExposedTarget_8216DD58::RetNumberOfMembersWhoCanSeeEntity));
    pTable->m_Methods.push_back(CreateConstMethod("RetNumberOfMembersAssignedToEnemy", &cExposedTarget_8216DDD8::RetNumberOfMembersAssignedToEnemy));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetNumberOfEnemies", MethodPayload(&cExposedTarget_8216F228::RetNumberOfEnemies)));
    pTable->m_Methods.push_back(CreateConstMethod("RetNumberOfEnemiesWithStatus", &cExposedTarget_8216F240::RetNumberOfEnemiesWithStatus));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82179260((int)"RetTotalDamageToEnemiesInflictedBy", MethodPayload(&cExposedTarget_8216F278::RetTotalDamageToEnemiesInflictedBy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"Destroy", MethodPayload(&cExposedTarget_82149078::Destroy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsSetToBeDestroyed", MethodPayload(&cExposedTarget_82149088::IsSetToBeDestroyed)));
    pTable->m_Methods.push_back(CreateConstMethod("SetDestroyWhenEmpty", &cExposedTarget_8216F4E8::SetDestroyWhenEmpty));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsSetToBeDestroyedWhenEmpty", MethodPayload(&cExposedTarget_82149090::IsSetToBeDestroyedWhenEmpty)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"EvaluateEnemies", MethodPayload(&cExposedTarget_8216F520::EvaluateEnemies)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821792D0((int)"RetOwnedVehicle", MethodPayload(&cExposedTarget_82149098::RetOwnedVehicle)));
    pTable->m_Methods.push_back(CreateConstMethod("SetOwnedVehicle", &cExposedTarget_82170660::SetOwnedVehicle));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"RetStatusChangedSinceEvaluateEnemies", MethodPayload(&cExposedTarget_821490B0::RetStatusChangedSinceEvaluateEnemies)));
}

// retail 821C2300
void ExposeMethods_821C2300(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("LoadLogicalGraph", pTable->m_pOwner, &cExposedTarget_821C4038::LoadLogicalGraph));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821DDC98((int)pTable->m_pOwner, (int)"SetCacheRouteSize", (int)&cExposedTarget_821C40F8::SetCacheRouteSize));
    pTable->m_Functions.push_back(CreateFunction("CacheRoute", pTable->m_pOwner, &cExposedTarget_821C4110::CacheRoute));
    pTable->m_Functions.push_back(CreateFunction("CachePatrolRoute", pTable->m_pOwner, &cExposedTarget_821C4110::CachePatrolRoute));
    pTable->m_Functions.push_back(CreateFunction("RetRoute", pTable->m_pOwner, &cExposedTarget_821C4128::RetRoute));
    pTable->m_Functions.push_back(CreateFunction("RetPatrolRoute", pTable->m_pOwner, &cExposedTarget_821C4128::RetPatrolRoute));
    pTable->m_Functions.push_back(CreateFunction("SetStreetEnabled", pTable->m_pOwner, &cExposedTarget_821C4058::SetStreetEnabled));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821DDD00((int)pTable->m_pOwner, (int)"RetRouteIndex", (int)&cExposedTarget_821C4008::RetRouteIndex));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821DDD00((int)pTable->m_pOwner, (int)"LoadAllRoutes", (int)&cExposedTarget_821C4020::LoadAllRoutes));
}

// retail 821C5460
void ExposeMethods_821C5460(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDD68((int)"RetNodePosition", MethodPayload(&cExposedTarget_821C5C28::RetNodePosition)));
    pTable->m_Methods.push_back(CreateConstMethod("RetNodeScriptName", &cExposedTarget_821C5C50::RetNodeScriptName));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDDD8((int)"RetNodeDuration", MethodPayload(&cExposedTarget_821C5C80::RetNodeDuration)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDD68((int)"RetNodeDirection", MethodPayload(&cExposedTarget_821C5C98::RetNodeDirection)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDDD8((int)"RetNodeFOV", MethodPayload(&cExposedTarget_821C5CC0::RetNodeFOV)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDDD8((int)"RetNodeRadius", MethodPayload(&cExposedTarget_821C5CD8::RetNodeRadius)));
    pTable->m_Methods.push_back(CreateConstMethod("RetNumChildren", &cExposedTarget_821C5CF0::RetNumChildren));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDE48((int)"RetChildPosition", MethodPayload(&cExposedTarget_821C5D38::RetChildPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDE48((int)"RetChildDirection", MethodPayload(&cExposedTarget_821C5D70::RetChildDirection)));
    pTable->m_Methods.push_back(CreateMethod("RetChildScriptName", &cExposedTarget_821C5DA8::RetChildScriptName));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDEB8((int)"RetChildDuration", MethodPayload(&cExposedTarget_821C5DE0::RetChildDuration)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDEB8((int)"RetChildRadius", MethodPayload(&cExposedTarget_821C5E00::RetChildRadius)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821DDEB8((int)"RetChildFOV", MethodPayload(&cExposedTarget_821C5E20::RetChildFOV)));
}

// retail 821EC168
void ExposeMethods_821EC168(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetTarget", &cExposedTarget_821F4D80::RetTarget));
    pTable->m_Methods.push_back(CreateMethod("RetCharacterTarget", &cExposedTarget_821F4DC0::RetCharacterTarget));
    pTable->m_Methods.push_back(CreateConstMethod("RetTargetAttackPoint", &cExposedTarget_821F4D70::RetTargetAttackPoint));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178EE0((int)"RetTargetFacePoint", MethodPayload(&cExposedTarget_821F4DE0::RetTargetFacePoint)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178EE0((int)"RetHeadLookAtPoint", MethodPayload(&cExposedTarget_821F4DB0::RetHeadLookAtPoint)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821F46A8((int)"RetLastTargetPosition", MethodPayload(&cExposedTarget_821F4DF8::RetLastTargetPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821F46A8((int)"RetLastTargetVelocity", MethodPayload(&cExposedTarget_821F4D60::RetLastTargetVelocity)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821F46A8((int)"RetLastTargetEyePosition", MethodPayload(&cExposedTarget_821F4DA0::RetLastTargetEyePosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821F46A8((int)"RetLastTargetCentrePosition", MethodPayload(&cExposedTarget_821F4DD0::RetLastTargetCentrePosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821F46A8((int)"RetLastTargetViewPointPosition", MethodPayload(&cExposedTarget_821F4E08::RetLastTargetViewPointPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetLastTargetHeading", MethodPayload(&cExposedTarget_821F4D38::RetLastTargetHeading)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsTargetVisible", MethodPayload(&cExposedTarget_82142710::IsTargetVisible)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsTargetInsideVehicle", MethodPayload(&cExposedTarget_821EBD40::IsTargetInsideVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsPrimaryFireInRange", MethodPayload(&cExposedTarget_821EBCD0::IsPrimaryFireInRange)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsPrimaryFireTooClose", MethodPayload(&cExposedTarget_821EBCD8::IsPrimaryFireTooClose)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsPrimaryFireAreaClear", MethodPayload(&cExposedTarget_821EBCE0::IsPrimaryFireAreaClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsPrimaryFirePathClear", MethodPayload(&cExposedTarget_821EBCE8::IsPrimaryFirePathClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsPrimaryFireBlocked", MethodPayload(&cExposedTarget_82142708::IsPrimaryFireBlocked)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsSecondaryFireInRange", MethodPayload(&cExposedTarget_821EBCF0::IsSecondaryFireInRange)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsSecondaryFireTooClose", MethodPayload(&cExposedTarget_821EBCF8::IsSecondaryFireTooClose)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsSecondaryFireAreaClear", MethodPayload(&cExposedTarget_821EBD00::IsSecondaryFireAreaClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsSecondaryFirePathClear", MethodPayload(&cExposedTarget_821EBD08::IsSecondaryFirePathClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsSecondaryFireBlocked", MethodPayload(&cExposedTarget_821EBD10::IsSecondaryFireBlocked)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsThrowInRange", MethodPayload(&cExposedTarget_821EBD18::IsThrowInRange)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsThrowTooClose", MethodPayload(&cExposedTarget_821EBD20::IsThrowTooClose)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsThrowAreaClear", MethodPayload(&cExposedTarget_821EBD28::IsThrowAreaClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsThrowPathClear", MethodPayload(&cExposedTarget_821EBD30::IsThrowPathClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsThrowBlocked", MethodPayload(&cExposedTarget_821EBD38::IsThrowBlocked)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsFacingTarget", MethodPayload(&cExposedTarget_82189C18::IsFacingTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsTargetFacingMe", MethodPayload(&cExposedTarget_821EBD48::IsTargetFacingMe)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsTargetAlive", MethodPayload(&cExposedTarget_82189C20::IsTargetAlive)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsTargetDeleted", MethodPayload(&cExposedTarget_821EBD50::IsTargetDeleted)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"LeanOverWall", MethodPayload(&cExposedTarget_821EBD60::LeanOverWall)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"HasWeapon", MethodPayload(&cExposedTarget_821EBD58::HasWeapon)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"CanPickUpTarget", MethodPayload(&cExposedTarget_821EBCB8::CanPickUpTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"CanCloseAttackTarget", MethodPayload(&cExposedTarget_821EBCC0::CanCloseAttackTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"CanEnterTargetVehicle", MethodPayload(&cExposedTarget_821EBCC8::CanEnterTargetVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"CanPrimaryAttackTarget", MethodPayload(&cExposedTarget_821F1820::CanPrimaryAttackTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"CanSecondaryAttackTarget", MethodPayload(&cExposedTarget_821F1860::CanSecondaryAttackTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"CanThrowAttackTarget", MethodPayload(&cExposedTarget_821F18B0::CanThrowAttackTarget)));
    pTable->m_Methods.push_back(CreateMethodAt<0X76, cExposedTarget_821F17C0>("CanLeanOverWall", &cExposedTarget_821F17C0::CanLeanOverWall));
    pTable->m_Methods.push_back(CreateMethodAt<0X76, cExposedTarget_821F1260>("CanUseVehicle", &cExposedTarget_821F1260::CanUseVehicle));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetDistance", MethodPayload(&cExposedTarget_821F2230::RetDistance)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetLastVisibleTime", MethodPayload(&cExposedTarget_821EBD68::RetLastVisibleTime)));
    pTable->m_Methods.push_back(CreateMethod("RetInventoryWeapon", &cExposedTarget_821F24D8::RetInventoryWeapon));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821792D0((int)"RetAreaWeapon", MethodPayload(&cExposedTarget_821F24F0::RetAreaWeapon)));
    pTable->m_Methods.push_back(CreateMethod("RetAreaVehicle", &cExposedTarget_821F2508::RetAreaVehicle));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821792D0((int)"RetDangerousObject", MethodPayload(&cExposedTarget_821F2520::RetDangerousObject)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"CalcCombatTargetInfo", MethodPayload(&cExposedTarget_821F4D48::CalcCombatTargetInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"CalcAreaWeaponInfo", MethodPayload(&cExposedTarget_821F0998::CalcAreaWeaponInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"CalcAreaVehicleInfo", MethodPayload(&cExposedTarget_821F0E70::CalcAreaVehicleInfo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"Reveal", MethodPayload(&cExposedTarget_821EE168::Reveal)));
    pTable->m_Methods.push_back(CreateConstMethod("OnDetectedTargetPosition", static_cast<void (cAiTargetInfo::*)(sFloat3) const>(&cAiTargetInfo::OnDetectedTargetPosition)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821F4718((int)"SetFlags", MethodPayload(&cExposedTarget_821F1AF0::SetFlags)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821F4718((int)"ClearFlags", MethodPayload(&cExposedTarget_821F2070::ClearFlags)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"AddReference", MethodPayload(&cExposedTarget_821F2210::AddReference)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"RemoveReference", MethodPayload(&cExposedTarget_821F2220::RemoveReference)));
    pTable->m_Methods.push_back(CreateConstMethod("RetNumReferences", &cExposedTarget_821EBCA0::RetNumReferences));
}

// retail 821F77D0
void ExposeMethods_821F77D0(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821DDC98((int)pTable->m_pOwner, (int)"SetNumberOfNPCSlots", (int)&cExposedTarget_821F7EC8::SetNumberOfNPCSlots));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821DDC98((int)pTable->m_pOwner, (int)"SetNumberOfSpawnChecksPerFrame", (int)&cExposedTarget_821F7ED8::SetNumberOfSpawnChecksPerFrame));
    pTable->m_Functions.push_back(CreateFunction("NewType", pTable->m_pOwner, &cExposedTarget_821F7EE8::NewType));
    pTable->m_Functions.push_back(CreateFunction("DeleteType", pTable->m_pOwner, &cExposedTarget_821F7FE0::DeleteType));
    pTable->m_Functions.push_back(CreateFunction("RegisterNewInstance", pTable->m_pOwner, &cExposedTarget_821F8290::RegisterNewInstance));
    pTable->m_Functions.push_back(CreateFunction("NewInstance", pTable->m_pOwner, &cExposedTarget_821F8318::NewInstance));
    pTable->m_Functions.push_back(CreateFunction("SetHasEnded", pTable->m_pOwner, &cExposedTarget_821F83E8::SetHasEnded));
    pTable->m_Functions.push_back(CreateFunction("SetCrimeDebugString", pTable->m_pOwner, &cExposedTarget_82299000::SetCrimeDebugStringStatic));
    pTable->m_Functions.push_back(CreateFunction("RetInstanceIndex", pTable->m_pOwner, &cExposedTarget_821F8CF8::RetInstanceIndex));
    pTable->m_Functions.push_back(CreateFunction("RetNumActiveInstances", pTable->m_pOwner, &cExposedTarget_821F7030::RetNumActiveInstances));
    pTable->m_Functions.push_back(CreateFunction("RetNumInstances", pTable->m_pOwner, &cExposedTarget_821F7040::RetNumInstances));
    pTable->m_Functions.push_back(CreateFunction("RetNumTypes", pTable->m_pOwner, &cExposedTarget_821F7070::RetNumTypes));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_821FA4D8((int)pTable->m_pOwner, (int)"SetGangSlotsMax", (int)&cExposedTarget_821F91A0::SetGangSlotsMax));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82177D48((int)pTable->m_pOwner, (int)"RetDoBossAndFinaleCrimeChecks", (int)&cExposedTarget_821F91B8::RetDoBossAndFinaleCrimeChecks));
}

// retail 821FC380
void ExposeMethods_821FC380(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FDF38((int)"RetID", MethodPayload(&cExposedTarget_821FADC8::RetID)));
    pTable->m_Methods.push_back(CreateConstMethod("RetType", &cExposedTarget_8215B6A0::RetType));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetRange", MethodPayload(&cExposedTarget_821FADD0::RetRange)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetMaxDotProduct", MethodPayload(&cExposedTarget_823C7E30::RetMaxDotProduct)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FDF38((int)"RetMaxReactingChars", MethodPayload(&cExposedTarget_821FADD8::RetMaxReactingChars)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FDFA8((int)"RetBasicReaction", MethodPayload(&cExposedTarget_821FADE0::RetBasicReaction)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetBasicReactionProbability", MethodPayload(&cExposedTarget_823F7CC8::RetBasicReactionProbability)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetMinimumDuration", MethodPayload(&cExposedTarget_823C7E50::RetMinimumDuration)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetMaximumDuration", MethodPayload(&cExposedTarget_823C7E40::RetMaximumDuration)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FDFA8((int)"RetPriority", MethodPayload(&cExposedTarget_821FADE8::RetPriority)));
    pTable->m_Methods.push_back(CreateConstMethod("IsDangerous", &cExposedTarget_821FADF0::IsDangerous));
    pTable->m_Methods.push_back(CreateConstMethod("SetDangerous", &cExposedTarget_821FAE48::SetDangerous));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetRange", MethodPayload(&cExposedTarget_821FADF8::SetRange)));
    pTable->m_Methods.push_back(CreateConstMethod("SetType", &cExposedTarget_821FAE00::SetType));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetMaxDotProduct", MethodPayload(&cExposedTarget_82573EE0::SetMaxDotProduct)));
    pTable->m_Methods.push_back(CreateConstMethod("SetMaxReactingChars", &cExposedTarget_821FAE08::SetMaxReactingChars));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"IncrementReactingCharCount", MethodPayload(&cExposedTarget_821FAE10::IncrementReactingCharCount)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"DecrementReactingCharCount", MethodPayload(&cExposedTarget_821FAE20::DecrementReactingCharCount)));
    pTable->m_Methods.push_back(CreateMethod("IsCharacterInRadius", &cExposedTarget_82516A78::IsCharacterInRadius));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE088((int)"SetBasicReaction", MethodPayload(&cExposedTarget_821FAE38::SetBasicReaction)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetBasicReactionProbability", MethodPayload(&cExposedTarget_82573EE8::SetBasicReactionProbability)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetMinimumDuration", MethodPayload(&cExposedTarget_823C7E48::SetMinimumDuration)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetMaximumDuration", MethodPayload(&cExposedTarget_823C7E38::SetMaximumDuration)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE088((int)"SetPriority", MethodPayload(&cExposedTarget_821FAE40::SetPriority)));
}

// retail 821FF360
void ExposeMethods_821FF360(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("NewMission", &cExposedTarget_821FFB68::NewMission));
    pTable->m_Methods.push_back(CreateMethodAt<0X50, cExposedTarget_821FFBE0>("NewRaceMission", &cExposedTarget_821FFBE0::NewRaceMission));
    pTable->m_Methods.push_back(CreateMethod("NewRooftopRaceMission", &cExposedTarget_821FFC60::NewRooftopRaceMission));
    pTable->m_Methods.push_back(CreateMethodAt<0X50, cExposedTarget_821FFDE8>("NewDistributionMission", &cExposedTarget_821FFDE8::NewDistributionMission));
    pTable->m_Methods.push_back(CreateMethod("NewCheckPointMission", &cExposedTarget_821FFCE8::NewCheckPointMission));
    pTable->m_Methods.push_back(CreateConstMethod("DeleteMission", &cExposedTarget_821FFE68::DeleteMission));
    pTable->m_Methods.push_back(CreateConstMethod("SetPosition", &cExposedTarget_82200048::SetPosition));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetRadius", MethodPayload(&cExposedTarget_82200040::SetRadius)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetHeight", MethodPayload(&cExposedTarget_821FE4B8::SetHeight)));
    pTable->m_Methods.push_back(CreateConstMethod("RetNumMissions", &cExposedTarget_821FE490::RetNumMissions));
    pTable->m_Methods.push_back(CreateMethodAt<0X76, cExposedTarget_821FE4E8>("IsInside", &cExposedTarget_821FE4E8::IsInside));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetRadius", MethodPayload(&cExposedTarget_821FAFD0::RetRadius)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetHeight", MethodPayload(&cExposedTarget_821FE4D0::RetHeight)));
    pTable->m_Methods.push_back(CreateConstMethod("IsCompressed", &cExposedTarget_821FFAE0::IsCompressed));
}

// retail 822008C8
void ExposeMethods_822008C8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetGangInfo", &cExposedTarget_821FE690::RetGangInfo));
    pTable->m_Methods.push_back(CreateMethod("RetBossInfo", &cExposedTarget_8213ACE8::RetBossInfo));
    pTable->m_Methods.push_back(CreateConstMethod("SetIsMainMission", &cExposedTarget_821FE6A0::SetIsMainMission));
    pTable->m_Methods.push_back(CreateConstMethod("SetGraphName", &cExposedTarget_82201510::SetGraphName));
    pTable->m_Methods.push_back(CreateMethod("SetGraphAABB", &cExposedTarget_822015B0::SetGraphAABB));
    pTable->m_Methods.push_back(CreateConstMethod("SetRespawnInterval", &cExposedTarget_821FE698::SetRespawnInterval));
    pTable->m_Methods.push_back(CreateConstMethod("RetRespawnInterval", &cExposedTarget_821EBD68::RetRespawnInterval));
    pTable->m_Methods.push_back(CreateMethod("AddSpawnInfo", &cExposedTarget_82201E78::AddSpawnInfo));
    pTable->m_Methods.push_back(CreateMethodAt<0X5C, cExposedTarget_82201F28>("AddSpawnInfoWithEquipment", &cExposedTarget_82201F28::AddSpawnInfoWithEquipment));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211CE8((int)"SetPrimaryEquipment1", MethodPayload(&cExposedTarget_822020D0::SetPrimaryEquipment1)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211CE8((int)"SetPrimaryEquipment2", MethodPayload(&cExposedTarget_822020E8::SetPrimaryEquipment2)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211CE8((int)"SetSecondaryEquipment", MethodPayload(&cExposedTarget_82202100::SetSecondaryEquipment)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211D58((int)"SetSpawnInfoFlag", MethodPayload(&cExposedTarget_82202008::SetSpawnInfoFlag)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211D58((int)"ClearSpawnInfoFlag", MethodPayload(&cExposedTarget_82202038::ClearSpawnInfoFlag)));
    pTable->m_Methods.push_back(CreateMethodAt<0X7C, cExposedTarget_82202068>("RetSpawnInfoFlag", &cExposedTarget_82202068::RetSpawnInfoFlag));
    pTable->m_Methods.push_back(CreateConstMethod("RetNumSpawnInfos", &cExposedTarget_82201FE0::RetNumSpawnInfos));
    pTable->m_Methods.push_back(CreateConstMethod("RetObject", &cExposedTarget_822020A0::RetObject));
    pTable->m_Methods.push_back(CreateConstMethod("RetInfo", &cExposedTarget_822020B8::RetInfo));
    pTable->m_Methods.push_back(CreateConstMethod("IsAltered", &cExposedTarget_82202118::IsAltered));
}

// retail 822080A8
void ExposeMethods_822080A8(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("ReserveCheckPoints", &cExposedTarget_82209178::ReserveCheckPoints));
    pTable->m_Methods.push_back(CreateConstMethod("AddCheckPoint", &cExposedTarget_82213348::AddCheckPoint));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"InitRace", MethodPayload(&cExposedTarget_82208908::InitRace)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"TermRace", MethodPayload(&cExposedTarget_82208A50::TermRace)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetWaitForPlayersDelay", MethodPayload(&cExposedTarget_821FEDE0::SetWaitForPlayersDelay)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetCountDownTime", MethodPayload(&cExposedTarget_821FEDE8::SetCountDownTime)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetTimeOut", MethodPayload(&cExposedTarget_821FEDF0::SetTimeOut)));
    pTable->m_Methods.push_back(CreateConstMethod("SetMinimumAgilityLevel", &cExposedTarget_8220BEF0::SetMinimumAgilityLevel));
    pTable->m_Methods.push_back(CreateMethod("RetStartingLinePosition", &cExposedTarget_82209488::RetStartingLinePosition));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetWaitForPlayersDelay", MethodPayload(&cExposedTarget_821FEDA0::RetWaitForPlayersDelay)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetCountDownTime", MethodPayload(&cExposedTarget_821FEDA8::RetCountDownTime)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B00((int)"RetTimeOut", MethodPayload(&cExposedTarget_821FEDB0::RetTimeOut)));
    pTable->m_Methods.push_back(CreateConstMethod("RetMinimumAgilityLevel", &cExposedTarget_821FEDD8::RetMinimumAgilityLevel));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsAgilityRace", MethodPayload(&cExposedTarget_821FEDC8::IsAgilityRace)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsRoadRace", MethodPayload(&cExposedTarget_821FEDB8::IsRoadRace)));
}

// retail 82213408
void ExposeMethods_82213408(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("SetAnimID", &cExposedTarget_821899C8::SetAnimID));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetLoop", MethodPayload(&cExposedTarget_821899D0::SetLoop)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetPlayAfterInteruption", MethodPayload(&cExposedTarget_82213358::SetPlayAfterInteruption)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetBlockInterrupts", MethodPayload(&cExposedTarget_821899D8::SetBlockInterrupts)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetHoldAnimEnd", MethodPayload(&cExposedTarget_821899E0::SetHoldAnimEnd)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetBlendOut", MethodPayload(&cExposedTarget_821899E8::SetBlendOut)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetPlayBackRate", MethodPayload(&cExposedTarget_82573E98::SetPlayBackRate)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetBlendInTime", MethodPayload(&cExposedTarget_82573EE0::SetBlendInTime)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetBlendOutTime", MethodPayload(&cExposedTarget_82573EE8::SetBlendOutTime)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetSync", MethodPayload(&cExposedTarget_821899F0::SetSync)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AA78((int)"SetPermitControl", MethodPayload(&cExposedTarget_821899F8::SetPermitControl)));
    pTable->m_Methods.push_back(CreateMethod("ResetData", &cExposedTarget_82213798::ResetData));
}

// retail 822B5C68
void ExposeMethods_822B5C68(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("RetHeading", &cExposedTarget_8213EF28::RetHeading));
    pTable->m_Methods.push_back(CreateConstMethod("RetTransform", &cExposedTarget_8213EF78::RetTransform));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"RetIsOnFire", MethodPayload(&cExposedTarget_82298BE0::RetIsOnFire)));
    pTable->m_Methods.push_back(CreateConstMethod("RetLODLevel", &cExposedTarget_82298B50::RetLODLevel));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetHealth", MethodPayload(&cExposedTarget_82298B70::RetHealth)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetFullHealth", MethodPayload(&cExposedTarget_8213F018::RetFullHealth)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetHealthFraction", MethodPayload(&cExposedTarget_82298B90::RetHealthFraction)));
    pTable->m_Methods.push_back(CreateMethod("RetCharacter", &cExposedTarget_82130920::RetCharacter));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsInGodMode", MethodPayload(&cExposedTarget_82298C28::IsInGodMode)));
    pTable->m_Methods.push_back(CreateConstMethod("SetGodMode", &cExposedTarget_82298C00::SetGodMode));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"HasTarget", MethodPayload(&cExposedTarget_82189A10::HasTarget)));
    pTable->m_Methods.push_back(CreateMethod("RetTarget", &cExposedTarget_821A0C48::RetTarget));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetCharacterTarget", MethodPayload(&cExposedTarget_8213F0D0::RetCharacterTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetObjectTarget", MethodPayload(&cExposedTarget_82189A68::RetObjectTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetCombatTarget", MethodPayload(&cExposedTarget_82189A90::RetCombatTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetVehicleTarget", MethodPayload(&cExposedTarget_82298C48::RetVehicleTarget)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsCrouching", MethodPayload(&cExposedTarget_8213F048::IsCrouching)));
    pTable->m_Methods.push_back(CreateMethod("RetVehicle", &cExposedTarget_82130958::RetVehicle));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsInVehicle", MethodPayload(&cExposedTarget_82130938::IsInVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsVehicleDriver", MethodPayload(&cExposedTarget_8213F138::IsVehicleDriver)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsVehiclePassenger", MethodPayload(&cExposedTarget_821FAC20::IsVehiclePassenger)));
    pTable->m_Methods.push_back(CreateMethod("RetVehicleSeatID", &cExposedTarget_821A0C70::RetVehicleSeatID));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821780B8((int)"IsEnemy", MethodPayload(&cExposedTarget_822B7570::IsEnemy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821780B8((int)"IsFriend", MethodPayload(&cExposedTarget_822B75C0::IsFriend)));
    pTable->m_Methods.push_back(CreateConstMethod("RetRelationship", &cExposedTarget_822B7610::RetRelationship));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316DB0((int)"RetEquipmentOfType", MethodPayload(&cExposedTarget_82298C70::RetEquipmentOfType)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316DB0((int)"RetEquipmentFromPosition", MethodPayload(&cExposedTarget_821EBB20::RetEquipmentFromPosition)));
    pTable->m_Methods.push_back(CreateMethod("RetInventorySize", &cExposedTarget_821EBB60::RetInventorySize));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetCurrentPrimaryEquipment", MethodPayload(&cExposedTarget_8213F0F8::RetCurrentPrimaryEquipment)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178978((int)"RetCurrentSecondaryEquipment", MethodPayload(&cExposedTarget_821EBB40::RetCurrentSecondaryEquipment)));
    pTable->m_Methods.push_back(CreateMethod("RetCarriedObject", &cExposedTarget_8213F070::RetCarriedObject));
    pTable->m_Methods.push_back(CreateConstMethod("CanCarryThisObject", &cExposedTarget_8213F090::CanCarryThisObject));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsCurrentPrimaryEquipmentEquiped", MethodPayload(&cExposedTarget_822B7408::IsCurrentPrimaryEquipmentEquiped)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsCurrentSecondaryEquipmentEquiped", MethodPayload(&cExposedTarget_8213F118::IsCurrentSecondaryEquipmentEquiped)));
    pTable->m_Methods.push_back(CreateConstMethod("IsEquipmentTypeInInventory", &cExposedTarget_82298CF0::IsEquipmentTypeInInventory));
    pTable->m_Methods.push_back(CreateConstMethod("IsEquipmentInInventory", &cExposedTarget_82189AB8::IsEquipmentInInventory));
    pTable->m_Methods.push_back(CreateMethod("AddDefaultEquipmentByName", &cExposedTarget_82298C90::AddDefaultEquipmentByName));
    pTable->m_Methods.push_back(CreateMethod("RetTeamSide", &cExposedTarget_8213F178::RetTeamSide));
}

// retail 8235FA48
void ExposeMethods_8235FA48(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239CFD8((int)"RetAIAccuracyCone", MethodPayload(&cExposedTarget_82358010::RetAIAccuracyCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239CFD8((int)"RetAIInitialAccuracyCone", MethodPayload(&cExposedTarget_82358018::RetAIInitialAccuracyCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239CFD8((int)"RetAIPathClearCone", MethodPayload(&cExposedTarget_82358020::RetAIPathClearCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B4E8((int)"RetAINumberOfShotsToFullAccuracy", MethodPayload(&cExposedTarget_82358028::RetAINumberOfShotsToFullAccuracy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B4E8((int)"RetNumberOfShotsTaken", MethodPayload(&cExposedTarget_82358030::RetNumberOfShotsTaken)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetAIAccuracyCone", MethodPayload(&cExposedTarget_823615F8::SetAIAccuracyCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetAIInitialAccuracyCone", MethodPayload(&cExposedTarget_82361600::SetAIInitialAccuracyCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetAIPathClearCone", MethodPayload(&cExposedTarget_82361608::SetAIPathClearCone)));
    pTable->m_Methods.push_back(CreateConstMethod("SetAINumberOfShotsToFullAccuracy", &cExposedTarget_82361610::SetAINumberOfShotsToFullAccuracy));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"RevertAIAccuracyCone", MethodPayload(&cExposedTarget_82361618::RevertAIAccuracyCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"RevertAIInitialAccuracyCone", MethodPayload(&cExposedTarget_82361628::RevertAIInitialAccuracyCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"RevertAIPathClearCone", MethodPayload(&cExposedTarget_82361638::RevertAIPathClearCone)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"RevertAINumberOfShotsToFullAccuracy", MethodPayload(&cExposedTarget_82361648::RevertAINumberOfShotsToFullAccuracy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B478((int)"ResetNumberOfShotsTaken", MethodPayload(&cExposedTarget_82361658::ResetNumberOfShotsTaken)));
}

// retail 823C8050
void ExposeMethods_823C8050(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetID", &cExposedTarget_82142870::RetID));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821791F0((int)"IsEnemy", MethodPayload(&cExposedTarget_823C9EB0::IsEnemy)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821791F0((int)"IsFriend", MethodPayload(&cExposedTarget_823C9EF8::IsFriend)));
    pTable->m_Methods.push_back(CreateConstMethod("RetRelationship", &cExposedTarget_823C9F40::RetRelationship));
    pTable->m_Methods.push_back(CreateMethod("SetGangRelationship", &cExposedTarget_823C9F68::SetGangRelationship));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDBD0((int)"RetRecruitment", MethodPayload(&cExposedTarget_825650C0::RetRecruitment)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetRecruitment", MethodPayload(&cExposedTarget_82573E98::SetRecruitment)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDBD0((int)"RetTraining", MethodPayload(&cExposedTarget_823C7E30::RetTraining)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetTraining", MethodPayload(&cExposedTarget_82573EE0::SetTraining)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDBD0((int)"RetVehicleQuality", MethodPayload(&cExposedTarget_823F7CC8::RetVehicleQuality)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetVehicleQuality", MethodPayload(&cExposedTarget_82573EE8::SetVehicleQuality)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDBD0((int)"RetEquipmentAvailability", MethodPayload(&cExposedTarget_823C7E40::RetEquipmentAvailability)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetEquipmentAvailability", MethodPayload(&cExposedTarget_823C7E38::SetEquipmentAvailability)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDBD0((int)"RetDrugAvailability", MethodPayload(&cExposedTarget_823C7E50::RetDrugAvailability)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetDrugAvailability", MethodPayload(&cExposedTarget_823C7E48::SetDrugAvailability)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDBD0((int)"RetIntelligence", MethodPayload(&cExposedTarget_823C7E60::RetIntelligence)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8224AAE8((int)"SetIntelligence", MethodPayload(&cExposedTarget_823C7E58::SetIntelligence)));
    pTable->m_Methods.push_back(CreateConstMethod("IsInControl", &cExposedTarget_823CA158::IsInControl));
    pTable->m_Methods.push_back(CreateConstMethod("IsIntroVideoPlayed", &cExposedTarget_823C7F38::IsIntroVideoPlayed));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"IsFinaleMissionCompleted", MethodPayload(&cExposedTarget_823C7F40::IsFinaleMissionCompleted)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDAF0((int)"SetIntroVideo", MethodPayload(&cExposedTarget_823C7E88::SetIntroVideo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDAF0((int)"SetOutroVideo", MethodPayload(&cExposedTarget_823C7EE0::SetOutroVideo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDAF0((int)"SetName", MethodPayload(&cExposedTarget_823C7DD8::SetName)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDCB0((int)"SetMaxEnforcerRating", MethodPayload(&cExposedTarget_82A03D00::SetMaxEnforcerRating)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDCB0((int)"SetEnforcerIdleDecrementTime", MethodPayload(&cExposedTarget_823C7E68::SetEnforcerIdleDecrementTime)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDCB0((int)"SetEnforcerActiveDecrementTime", MethodPayload(&cExposedTarget_823C7E70::SetEnforcerActiveDecrementTime)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDCB0((int)"SetEnforcerInvulnerableTime", MethodPayload(&cExposedTarget_823C7E78::SetEnforcerInvulnerableTime)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDCB0((int)"SetEnforcerIdleDecrementWaitTime", MethodPayload(&cExposedTarget_823C7E80::SetEnforcerIdleDecrementWaitTime)));
    pTable->m_Methods.push_back(CreateConstMethod("RetEnforcerLevel", &cExposedTarget_823C7F48::RetEnforcerLevel));
    pTable->m_Methods.push_back(CreateConstMethod("RetEnforcerLevelForGang", &cExposedTarget_823CA4B0::RetEnforcerLevelForGang));
    pTable->m_Methods.push_back(CreateConstMethod("SetTargetScalars", &cExposedTarget_823CA7F0::SetTargetScalars));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"GetAllBossesDead", MethodPayload(&cExposedTarget_823CA3E0::GetAllBossesDead)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDC40((int)"GetAnyBossesDead", MethodPayload(&cExposedTarget_823CA408::GetAnyBossesDead)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"OnFinaleMissionCompleted", MethodPayload(&cExposedTarget_823C9F80::OnFinaleMissionCompleted)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDD20((int)"AddCivCharacterType", MethodPayload(&cExposedTarget_823CA810::AddCivCharacterType)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDD90((int)"AddCivVehicleType", MethodPayload(&cExposedTarget_823CA898::AddCivVehicleType)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDE00((int)"AddCivVehicleOccupantType", MethodPayload(&cExposedTarget_823CA8F0::AddCivVehicleOccupantType)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDE70((int)"SetupEnforcerVehicle", MethodPayload(&cExposedTarget_823CAC10::SetupEnforcerVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDE70((int)"SetupEnforcerPedestrian", MethodPayload(&cExposedTarget_823CAAA0::SetupEnforcerPedestrian)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDE00((int)"AddEnfVehicleOccupantType", MethodPayload(&cExposedTarget_823CAA10::AddEnfVehicleOccupantType)));
    pTable->m_Methods.push_back(CreateConstMethod("AddAllEnfCharsAsOccupants", &cExposedTarget_823CAA50::AddAllEnfCharsAsOccupants));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDD90((int)"AddEnfVehicleType", MethodPayload(&cExposedTarget_823CA9B8::AddEnfVehicleType)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDD20((int)"AddEnfCharacterType", MethodPayload(&cExposedTarget_823CA930::AddEnfCharacterType)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FE018((int)"ClearPopData", MethodPayload(&cExposedTarget_823CAD88::ClearPopData)));
    pTable->m_Methods.push_back(CreateMethod("SetEnforcerRatingForLevel", &cExposedTarget_823CA498::SetEnforcerRatingForLevel));
    pTable->m_Methods.push_back(CreateMethod("RetHighestEnforcerLevel", &cExposedTarget_823CA510::RetHighestEnforcerLevel));
    pTable->m_Methods.push_back(CreateConstMethod("SetUseEnforcerLevelZero", &cExposedTarget_823C7F58::SetUseEnforcerLevelZero));
}

// retail 823CAE70
void ExposeMethods_823CAE70(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("RetID", &cExposedTarget_8215B6A0::RetID));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsIntroVideoPlayed", MethodPayload(&cExposedTarget_823C7D20::IsIntroVideoPlayed)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82211B70((int)"IsDead", MethodPayload(&cExposedTarget_824F2E38::IsDead)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDA80((int)"RetIntroVideo", MethodPayload(&cExposedTarget_823C7D18::RetIntroVideo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDA80((int)"RetOutroVideo", MethodPayload(&cExposedTarget_823CC0E8::RetOutroVideo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDAF0((int)"SetName", MethodPayload(&cExposedTarget_823C7C60::SetName)));
    pTable->m_Methods.push_back(CreateMethod("RetNameScript", &cExposedTarget_823C7C40::RetNameScript));
    pTable->m_Methods.push_back(CreateConstMethod("SetGang", &cExposedTarget_823CC8A0::SetGang));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDAF0((int)"SetIntroVideo", MethodPayload(&cExposedTarget_823C7CB8::SetIntroVideo)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDAF0((int)"SetOutroVideo", MethodPayload(&cExposedTarget_823CC090::SetOutroVideo)));
    pTable->m_Methods.push_back(CreateConstMethod("SetMissionDifficulty", &cExposedTarget_823C7D10::SetMissionDifficulty));
    pTable->m_Methods.push_back(CreateConstMethod("SetPosition", &cExposedTarget_823CC878::SetPosition));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDB60((int)"OnGuardAlerted", MethodPayload(&cExposedTarget_823CB908::OnGuardAlerted)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDB60((int)"OnAlerted", MethodPayload(&cExposedTarget_823CB900::OnAlerted)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_823CDB60((int)"OnKilled", MethodPayload(&cExposedTarget_823CBA98::OnKilled)));
}

// retail 823CC988
void ExposeMethods_823CC988(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetGangManager", pTable->m_pOwner, &cExposedTarget_823CD740::RetGangManager));
    pTable->m_Methods.push_back(CreateConstMethod("RetBossInfoByID", &cExposedTarget_823CD490::RetBossInfoByID));
    pTable->m_Methods.push_back(CreateConstMethod("RetBossInfoByName", &cExposedTarget_823CD4A0::RetBossInfoByName));
    pTable->m_Methods.push_back(CreateMethod("RetNearestBossInfo", &cExposedTarget_823CD598::RetNearestBossInfo));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetNumBosses", MethodPayload(&cExposedTarget_823C6728::RetNumBosses)));
    pTable->m_Methods.push_back(CreateConstMethod("RetGangInfoByID", &cExposedTarget_823CD3F0::RetGangInfoByID));
    pTable->m_Methods.push_back(CreateConstMethod("RetGangInfoByName", &cExposedTarget_823CD400::RetGangInfoByName));
    pTable->m_Methods.push_back(CreateConstMethod("RetGangInControl", &cExposedTarget_823CD750::RetGangInControl));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821793B0((int)"RetNumGangs", MethodPayload(&cExposedTarget_821ABE40::RetNumGangs)));
}

// retail 824847E0
void ExposeMethods_824847E0(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateConstMethod("RetIsOnFire", &cExposedTarget_8247FF18::RetIsOnFire));
    pTable->m_Methods.push_back(CreateConstMethod("RetMass", &cExposedTarget_8247FF20::RetMass));
    pTable->m_Methods.push_back(CreateMethodAt<0X94, cExposedTarget_824877A0>("CanAttackTarget", &cExposedTarget_824877A0::CanAttackTarget));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_824F1230((int)"IsTargetInRange", MethodPayload(&cExposedTarget_82487500::IsTargetInRange)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_824F1230((int)"IsTargetTooClose", MethodPayload(&cExposedTarget_82487578::IsTargetTooClose)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_824F1230((int)"IsTargetAreaClear", MethodPayload(&cExposedTarget_824875F0::IsTargetAreaClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_824F1230((int)"IsTargetPathClear", MethodPayload(&cExposedTarget_82487668::IsTargetPathClear)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_824F1230((int)"IsTargetBlocked", MethodPayload(&cExposedTarget_824876E0::IsTargetBlocked)));
}

// retail 824CF840
void ExposeMethods_824CF840(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back(CreateMethod("RetPtrDriver", &cExposedTarget_82130900::RetPtrDriver));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178748((int)"RetNumberOfSeats", MethodPayload(&cExposedTarget_824D8158::RetNumberOfSeats)));
    pTable->m_Methods.push_back(CreateConstMethod("IsSeatOccupied", &cExposedTarget_824D99B0::IsSeatOccupied));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsVehicleOccupied", MethodPayload(&cExposedTarget_824F2030::IsVehicleOccupied)));
    pTable->m_Methods.push_back(CreateMethod("RetNumberOfOccupants", &cExposedTarget_824F2188::RetNumberOfOccupants));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82178748((int)"RetFirstAvailableSeat", MethodPayload(&cExposedTarget_824F1ED0::RetFirstAvailableSeat)));
    pTable->m_Methods.push_back(CreateConstMethod("RetPtrPassenger", &cExposedTarget_824D8118::RetPtrPassenger));
    pTable->m_Methods.push_back(CreateMethod("RetFwdMPH", &cExposedTarget_824F1FB8::RetFwdMPH));
    pTable->m_Methods.push_back(CreateConstMethod("Detonate", &cExposedTarget_824DD920::Detonate));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetIsBeingHiJackedByAI", MethodPayload(&cExposedTarget_82480188::SetIsBeingHiJackedByAI)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"RetIsBeingHiJackedByAI", MethodPayload(&cExposedTarget_8213EE38::RetIsBeingHiJackedByAI)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"AllTyresInflated", MethodPayload(&cExposedTarget_824F2068::AllTyresInflated)));
    pTable->m_Methods.push_back(CreateConstMethod("IsTyreInflated", &cExposedTarget_824F1F08::IsTyreInflated));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsAPoliceVehicle", MethodPayload(&cExposedTarget_824F20A0::IsAPoliceVehicle)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"ActivatePoliceLights", MethodPayload(&cExposedTarget_824F21D0::ActivatePoliceLights)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"ActivatePoliceSiren", MethodPayload(&cExposedTarget_8236B7E0::ActivatePoliceSiren)));
    pTable->m_Methods.push_back(CreateMethod("RetGetClearPosition", &cExposedTarget_824D9660::RetGetClearPosition));
}

// retail 824F2F60
void ExposeMethods_824F2F60(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetPlayerCount", pTable->m_pOwner, &cExposedTarget_82504328::RetPlayerCount));
    pTable->m_Functions.push_back(CreateFunction("RetFirstPlayer", pTable->m_pOwner, &cExposedTarget_825042B0::RetFirstPlayer));
    pTable->m_Functions.push_back(CreateFunction("RetSecondPlayer", pTable->m_pOwner, &cExposedTarget_82130998::RetSecondPlayer));
    pTable->m_Functions.push_back(CreateFunction("RetLocalPlayer", pTable->m_pOwner, &cExposedTarget_82130978::RetLocalPlayer));
    pTable->m_Functions.push_back(CreateFunction("RetRemotePlayer", pTable->m_pOwner, &cExposedTarget_82130988::RetRemotePlayer));
    pTable->m_Functions.push_back(CreateFunction("RetPlayerByIndex", pTable->m_pOwner, &cExposedTarget_825042D8::RetPlayerByIndex));
    pTable->m_Functions.push_back(CreateFunction("RetPlayerNearestToPosition", pTable->m_pOwner, &cExposedTarget_824F2DF0::RetPlayerNearestToPosition));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetAIActive", MethodPayload(&cExposedTarget_82504348::SetAIActive)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsAIActive", MethodPayload(&cExposedTarget_82504938::IsAIActive)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316CD0((int)"SetAITargeting", MethodPayload(&cExposedTarget_82504358::SetAITargeting)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsAITargeting", MethodPayload(&cExposedTarget_825043D8::IsAITargeting)));
    pTable->m_Methods.push_back(CreateMethod("SetAutomaticAIBreakout", &cExposedTarget_825044D8::SetAutomaticAIBreakout));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsAutomaticAIBreakout", MethodPayload(&cExposedTarget_825044E8::IsAutomaticAIBreakout)));
    pTable->m_Methods.push_back(CreateMethod("RetAutomaticAIBreakoutFlags", &cExposedTarget_825044F0::RetAutomaticAIBreakoutFlags));
    pTable->m_Methods.push_back(CreateMethod("GatherNearestObjects", &cExposedTarget_825044F8::GatherNearestObjects));
    pTable->m_Methods.push_back(CreateConstMethod("RetGatheredNearestObject", &cExposedTarget_825048B8::RetGatheredNearestObject));
    pTable->m_Methods.push_back(CreateMethod("RetCameraPtr", &cExposedTarget_82504180::RetCameraPtr));
}

// retail 825656C8
void ExposeMethods_825656C8(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back(CreateFunction("RetTimeOfDayManager", pTable->m_pOwner, &cExposedTarget_822642E8::RetTimeOfDayManager));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetPhase", MethodPayload(&cExposedTarget_82566D00::SetPhase)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetPhase", MethodPayload(&cExposedTarget_822642F8::RetPhase)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"StepPhase", MethodPayload(&cExposedTarget_82566E18::StepPhase)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821784A8((int)"SetPeriod", MethodPayload(&cExposedTarget_82566CB0::SetPeriod)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82567DA0((int)"RetPeriod", MethodPayload(&cExposedTarget_82565210::RetPeriod)));
    pTable->m_Methods.push_back(CreateConstMethod("Pause", &cExposedTarget_82565218::Pause));
    pTable->m_Methods.push_back(CreateMethod("UnPause", &cExposedTarget_82565230::UnPause));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsPaused", MethodPayload(&cExposedTarget_82565240::IsPaused)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsDayTime", MethodPayload(&cExposedTarget_823A4170::IsDayTime)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsNightTime", MethodPayload(&cExposedTarget_823A41A0::IsNightTime)));
    pTable->m_Methods.push_back(CreateMethod("AddTimeOfDayEvent", &cExposedTarget_82567018::AddTimeOfDayEvent));
    pTable->m_Methods.push_back(CreateConstMethod("RemoveTimeOfDayEvent", &cExposedTarget_825670C8::RemoveTimeOfDayEvent));
    pTable->m_Methods.push_back(CreateConstMethod("RetTimeOfDayEvent", &cExposedTarget_82567160::RetTimeOfDayEvent));
}

// retail 821F9300
void ExposeMethods_821F9300(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FA540((int)"NotifyCustomEvent", MethodPayload(&cExposedTarget_8255D1F8::NotifyCustomEvent)));
    pTable->m_Methods.push_back(CreateMethod("RetName", &cExposedTarget_821F74A8::RetName));
}

// retail 8255CC48
void ExposeMethods_8255CC48(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)ExposeNewBoundCall((int)"Subscribe", MethodPayload(&cExposedTarget_8255D090::Subscribe)));
    pTable->m_Methods.push_back(CreateMethod("SubscribeWithID", &cExposedTarget_8255D090::SubscribeWithID));
    pTable->m_Methods.push_back((sScriptMethodBase*)ExposeNewBoundCall((int)"SubscribeImmediate", MethodPayload(&cExposedTarget_8255D0B0::SubscribeImmediate)));
    pTable->m_Methods.push_back(CreateConstMethod("Unsubscribe", &cExposedTarget_8255D120::Unsubscribe));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_821FA540((int)"NotifyCustomEvent", MethodPayload(&cExposedTarget_8255D1F8::NotifyCustomEvent)));
    pTable->m_Methods.push_back(CreateMethod("RetName", &cExposedTarget_82564D58::RetName));
    pTable->m_Methods.push_back(CreateConstMethod("RetPosition", &cExposedTarget_82564D70::RetPosition));
    pTable->m_Methods.push_back(CreateMethod("TerminateScript", &cExposedTarget_8255CFE8::TerminateScript));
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

// retail 82510600
void ExposeMethods_82510600(cScriptMethodTable* pTable)
{
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82179420((int)pTable->m_pOwner, (int)"PopulateImmediately", (int)&cExposedTarget_82510C38::PopulateImmediately));
    pTable->m_Functions.push_back((sScriptMethodBase*)MakeFunctor_82179420((int)pTable->m_pOwner, (int)"DeleteAllPopulation", (int)&cExposedTarget_82510C50::DeleteAllPopulation));
}

// retail 82368910. CanReload/IsEmpty/IsAmmoLow/RetMaxOptimalRange/RetMinOptimalRange share identical-body targets with the vehicle
// methods of the same address, so those stand-ins carry the vehicle names (the table strings are the evidence for these names).
void ExposeMethods_82368910(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B4E8((int)"RetCurrentAmmoCount", MethodPayload(&cExposedTarget_82298E80::RetCurrentAmmoCount)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8236B4E8((int)"RetMaxAmmoCount", MethodPayload(&cExposedTarget_82369338::RetMaxAmmoCount)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"CanReload", MethodPayload(&cExposedTarget_824F2188::RetNumberOfOccupants)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"NeedsReload", MethodPayload(&cExposedTarget_8236B798::NeedsReload)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsEmpty", MethodPayload(&cExposedTarget_824F1ED0::RetFirstAvailableSeat)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239D048((int)"IsAmmoLow", MethodPayload(&cExposedTarget_824F2030::IsVehicleOccupied)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239CFD8((int)"RetLowAmmoThreshold", MethodPayload(&cExposedTarget_8236BAA8::RetLowAmmoThreshold)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239CFD8((int)"RetMaxOptimalRange", MethodPayload(&cExposedTarget_824F21D0::ActivatePoliceLights)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_8239CFD8((int)"RetMinOptimalRange", MethodPayload(&cExposedTarget_8236B7E0::ActivatePoliceSiren)));
}

// retail 82365628
void ExposeMethods_82365628(cScriptMethodTable* pTable)
{
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"IsLive", MethodPayload(&cExposedTarget_8236B910::IsLive)));
    pTable->m_Methods.push_back((sScriptMethodBase*)MakeFunctor_82316D40((int)"HasExploded", MethodPayload(&cExposedTarget_8236B6E0::HasExploded)));
}
