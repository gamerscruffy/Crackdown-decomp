// PROVISIONAL stand-ins for script-exposed methods whose classes are not modelled yet. Each is named after the retail
// address the exposure binds; replace it with the real member when its owner class is written.
#pragma once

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
struct sExposedRet_820BC3C8;
struct sExposedRet_820BC3CC;
struct sExposedRet_82082754;
struct sExposedRet_82082758;
struct sExposedRet_8208275C;
struct sExposedRet_8207F5F0;
struct sExposedRet_8207F5F8;
struct sExposedRet_8207F5FC;
struct sExposedRet_8207B398;
struct sExposedRet_8207B3A0;
struct sExposedRet_8207B3A4;
struct sExposedRet_8207B3A8;
struct sExposedRet_820B0124;
struct sExposedRet_820CA480;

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
struct cExposedTarget_821E3748 : cExposedBaseA, cExposedBaseB { sExposedValue RetTargetPosition() const; void RetLastKnownPosition(); }; // retail 821E3748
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
struct cExposedTarget_821FAFD0 : cExposedBaseA, cExposedBaseB { sExposedValue RetUpdateInterval() const; void RetRadius(); }; // retail 821FAFD0
struct cExposedTarget_821FAFD8 : cExposedBaseA, cExposedBaseB { void SetUpdateInterval(int) const; }; // retail 821FAFD8
struct cExposedTarget_82299000 : cExposedBaseA, cExposedBaseB { void SetCrimeDebugString(int) const; static sExposedRet_820A7AF8* VideoPlay(int, int); static sExposedRet_8208275C* SetCrimeDebugStringStatic(int, int); void ValidateMissionVolumes(); void SetShootingAccuracy(); void SetPersonality(); }; // retail 82299000
struct cExposedTarget_8252DD00 : cExposedBaseA, cExposedBaseB { void SetVelocity(int) const; }; // retail 8252DD00
struct cExposedTarget_8252DE08 : cExposedBaseA, cExposedBaseB { void RetPrice(); sExposedValue RetNumHands() const; }; // retail 8252DE08
struct cExposedTarget_8254CEE0 : cExposedBaseA, cExposedBaseB { void ReadAndRetString(); }; // retail 8254CEE0
struct cExposedTarget_8254CFD8 : cExposedBaseA, cExposedBaseB { void ReadAndRetReal(); }; // retail 8254CFD8
struct cExposedTarget_8254D048 : cExposedBaseA, cExposedBaseB { void ReadAndRetBool(); }; // retail 8254D048
struct cExposedTarget_8254D738 : cExposedBaseA, cExposedBaseB { void WriteBool(int) const; }; // retail 8254D738
struct cExposedTarget_8254D788 : cExposedBaseA, cExposedBaseB { void WriteReal(int) const; }; // retail 8254D788
struct cExposedTarget_8254D898 : cExposedBaseA, cExposedBaseB { void WriteString(int) const; }; // retail 8254D898
struct cExposedTarget_825650A8 : cExposedBaseA, cExposedBaseB { void RetID(); sExposedValue RetNumUsers() const; }; // retail 825650A8
struct cExposedTarget_825650B0 : cExposedBaseA, cExposedBaseB { void RetSource(); sExposedValue RetPriority() const; void RetTeamSide(); }; // retail 825650B0
struct cExposedTarget_825650B8 : cExposedBaseA, cExposedBaseB { void IsRepeated(); }; // retail 825650B8
struct cExposedTarget_825650C0 : cExposedBaseA, cExposedBaseB { void RetTime(); void RetRecruitment(); }; // retail 825650C0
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
struct cExposedTarget_82149148 : cExposedBaseA, cExposedBaseB { void RetMember(); void RetEnemy(); }; // retail 82149148
struct cExposedTarget_8215B6A0 : cExposedBaseA, cExposedBaseB { sExposedValue RetDemand() const; sExposedValue RetType() const; sExposedValue RetID() const; }; // retail 8215B6A0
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
struct cExposedTarget_821F4D38 : cExposedBaseA, cExposedBaseB { void RetSize(); void AddPlayerStartZone(int) const; void RetLastTargetHeading(); }; // retail 821F4D38
struct cExposedTarget_821F4D70 : cExposedBaseA, cExposedBaseB { void Term(); void RetTargetAttackPoint(int) const; }; // retail 821F4D70
struct cExposedTarget_821F4D80 : cExposedBaseA, cExposedBaseB { void AddEndZone(int) const; void RetTarget(); }; // retail 821F4D80
struct cExposedTarget_821F4DC0 : cExposedBaseA, cExposedBaseB { void AddRacers(int) const; void RetCharacterTarget(); }; // retail 821F4DC0
struct cExposedTarget_821F4E08 : cExposedBaseA, cExposedBaseB { void Init(); void RetLastTargetViewPointPosition(); }; // retail 821F4E08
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
struct cExposedTarget_824708E8 : cExposedBaseA, cExposedBaseB { void RetDesiredAssignedEnemyInfo(); void RetStatus(); }; // retail 824708E8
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
struct cExposedTarget_82186DF0 : cExposedBaseA, cExposedBaseB { void RetHealth(); }; // retail 82186DF0
struct cExposedTarget_82186E90 : cExposedBaseA, cExposedBaseB { void RetFullHealth(); }; // retail 82186E90
struct cExposedTarget_82283550 : cExposedBaseA, cExposedBaseB { void RetFullHealthMultiplier(); }; // retail 82283550
struct cExposedTarget_82317D30 : cExposedBaseA, cExposedBaseB { void SetFullHealth(); }; // retail 82317D30
struct cExposedTarget_82317F48 : cExposedBaseA, cExposedBaseB { void RetHealthFraction(); }; // retail 82317F48
struct cExposedTarget_821865E8 : cExposedBaseA, cExposedBaseB { void RetAudioHandle(); }; // retail 821865E8
struct cExposedTarget_8239D6B0 : cExposedBaseA, cExposedBaseB { sExposedValue RetTransform() const; }; // retail 8239D6B0
struct cExposedTarget_8239D708 : cExposedBaseA, cExposedBaseB { void Kill(int) const; }; // retail 8239D708
struct cExposedTarget_8239D748 : cExposedBaseA, cExposedBaseB { void TakeDamage(int, int, int, int, int); }; // retail 8239D748
struct cExposedTarget_8239DBF0 : cExposedBaseA, cExposedBaseB { void SetFullHealthMultiplier(int) const; }; // retail 8239DBF0 (ScriptSetFullHealthMultiplier)
struct cExposedTarget_8239DC30 : cExposedBaseA, cExposedBaseB { void IsInCone(int, int); }; // retail 8239DC30
struct cExposedTarget_8239DB40 : cExposedBaseA, cExposedBaseB { void RetProtoTypeName(); }; // retail 8239DB40
struct cExposedTarget_8239DAE0 : cExposedBaseA, cExposedBaseB { void ForcePosition(int) const; }; // retail 8239DAE0
struct cExposedTarget_8239DAD0 : cExposedBaseA, cExposedBaseB { void ForceTransform(int) const; }; // retail 8239DAD0
struct cExposedTarget_82399E88 : cExposedBaseA, cExposedBaseB { void IsInsideAnyActivityVolume(); }; // retail 82399E88
struct cExposedTarget_8213BD58 : cExposedBaseA, cExposedBaseB { void IsInPhysicalState(); }; // retail 8213BD58
struct cExposedTarget_8239DA90 : cExposedBaseA, cExposedBaseB { void RetCentre(); }; // retail 8239DA90
struct cExposedTarget_8239DA28 : cExposedBaseA, cExposedBaseB { void RetLinearVelocity(); }; // retail 8239DA28
struct cExposedTarget_8255D1F8 : cExposedBaseA, cExposedBaseB { void NotifyCustomEvent(); }; // retail 8255D1F8
struct cExposedTarget_8255D090 : cExposedBaseA, cExposedBaseB { void Subscribe(); void SubscribeWithID(int, int, int); }; // retail 8255D090
struct cExposedTarget_8255D0B0 : cExposedBaseA, cExposedBaseB { void SubscribeImmediate(); }; // retail 8255D0B0
struct cExposedTarget_8255D120 : cExposedBaseA, cExposedBaseB { void Unsubscribe(int) const; }; // retail 8255D120
struct cExposedTarget_82564D58 : cExposedBaseA, cExposedBaseB { void RetName(); }; // retail 82564D58
struct cExposedTarget_82564D70 : cExposedBaseA, cExposedBaseB { sExposedValue RetPosition() const; }; // retail 82564D70
struct cExposedTarget_8255CFE8 : cExposedBaseA, cExposedBaseB { void TerminateScript(); }; // retail 8255CFE8
// RetUniqueID lives in a secondary base at +0x18 (retail's member pointer carries this adjustor 0x18).
struct cExposedBase18 { int m_aUnknown[6]; };
struct cExposedUniqueIDBase { int m_n; void RetUniqueID(); }; // retail 8239D6F8
struct cExposedTarget_8239D6F8 : cExposedBase18, cExposedUniqueIDBase {};
struct cExposedTarget_821FE6D0 : cExposedBaseA, cExposedBaseB { static sExposedRet_82083DB8* RetMissionManager(); }; // retail 821FE6D0
struct cExposedTarget_82292770 : cExposedBaseA, cExposedBaseB { void WarpToLookAt(int, int); }; // retail 82292770
struct cExposedTarget_8247CDC0 : cExposedBaseA, cExposedBaseB { static sExposedRet_820B0124* SpawnAITrigger(int, int); }; // retail 8247CDC0
struct cExposedTarget_8256F5E0 : cExposedBaseA, cExposedBaseB { static sExposedRet_820CA480* subtitle(int, int); }; // retail 8256F5E0
struct cExposedTarget_821443D8 : cExposedBaseA, cExposedBaseB { void HasTraversalID(int) const; }; // retail 821443D8
struct cExposedTarget_821443F0 : cExposedBaseA, cExposedBaseB { void Success(); }; // retail 821443F0
struct cExposedTarget_821681D0 : cExposedBaseA, cExposedBaseB { void RetResultPosition(int) const; }; // retail 821681D0
struct cExposedTarget_823CD490 : cExposedBaseA, cExposedBaseB { void RetResultRooftopPositionInfo(int) const; void RetBossInfoByID(int) const; }; // retail 823CD490
struct cExposedTarget_82168208 : cExposedBaseA, cExposedBaseB { void IsResultPositionCrouching(); }; // retail 82168208
struct cExposedTarget_82168218 : cExposedBaseA, cExposedBaseB { void IsResultPositionLeaningOverWall(); }; // retail 82168218
struct cExposedTarget_82168228 : cExposedBaseA, cExposedBaseB { void RetResultViewPositionIndex(int) const; }; // retail 82168228
struct cExposedTarget_82144408 : cExposedBaseA, cExposedBaseB { void RetNumResultPositions(); }; // retail 82144408
struct cExposedTarget_82172520 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B398* AddTimer(int, int, int); }; // retail 82172520
struct cExposedTarget_821726C0 : cExposedBaseA, cExposedBaseB { static void PauseTimer(int); }; // retail 821726C0
struct cExposedTarget_82172738 : cExposedBaseA, cExposedBaseB { static void ResumeTimer(int); }; // retail 82172738
struct cExposedTarget_82172A88 : cExposedBaseA, cExposedBaseB { static void DeleteTimer(int); }; // retail 82172A88
struct cExposedTarget_821727A8 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B3A0* ResetTimer(int, int); }; // retail 821727A8
struct cExposedTarget_82172828 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B3A4* IsTimerFinished(int); }; // retail 82172828
struct cExposedTarget_821728A8 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B3A4* IsTimerPaused(int); }; // retail 821728A8
struct cExposedTarget_82172928 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B3A4* IsTimerLooping(int); }; // retail 82172928
struct cExposedTarget_82172A30 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B3A4* IsTimerDeleted(int); }; // retail 82172A30
struct cExposedTarget_821729A8 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B3A8* RetTimerPeriod(int); }; // retail 821729A8

struct cExposedTarget_82133F48 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetAiManager(); }; // retail 82133F48
struct cExposedTarget_82147850 : cExposedBaseA, cExposedBaseB { void RetAiPlayerByName(int) const; }; // retail 82147850
struct cExposedTarget_821476D0 : cExposedBaseA, cExposedBaseB { void RetNumLivingNPCs(); }; // retail 821476D0
struct cExposedTarget_82147730 : cExposedBaseA, cExposedBaseB { void RetNumNPCs(); }; // retail 82147730
struct cExposedTarget_82140C00 : cExposedBaseA, cExposedBaseB { void RetCurrentEvent(); }; // retail 82140C00
struct cExposedTarget_82146A80 : cExposedBaseA, cExposedBaseB { void IsCoop(); }; // retail 82146A80
struct cExposedTarget_821485F8 : cExposedBaseA, cExposedBaseB { void SummonAIVehicleAtPos(int) const; }; // retail 821485F8
struct cExposedTarget_82148040 : cExposedBaseA, cExposedBaseB { void SpawnAiVehicleAtPosition(); }; // retail 82148040
struct cExposedTarget_82147EB8 : cExposedBaseA, cExposedBaseB { void SpawnAiVehicleAtPositionAndDirection(); }; // retail 82147EB8
struct cExposedTarget_82147E00 : cExposedBaseA, cExposedBaseB { void SpawnAiVehicleAtPos(int, int, int, int, int); }; // retail 82147E00
struct cExposedTarget_82140C10 : cExposedBaseA, cExposedBaseB { void Rand(int, int); }; // retail 82140C10
struct cExposedTarget_82140C58 : cExposedBaseA, cExposedBaseB { void RandMax(int) const; }; // retail 82140C58
struct cExposedTarget_82140C90 : cExposedBaseA, cExposedBaseB { void FRand(int, int); }; // retail 82140C90
struct cExposedTarget_82140CE0 : cExposedBaseA, cExposedBaseB { void FRandMax(int) const; }; // retail 82140CE0
struct cExposedTarget_8254D8E8 : cExposedBaseA, cExposedBaseB { sExposedValue IsAIGrenadeThrowAllowed() const; }; // retail 8254D8E8
struct cExposedTarget_82148C60 : cExposedBaseA, cExposedBaseB { void SetMaxActiveAIGrenades(int) const; }; // retail 82148C60
struct cExposedTarget_82148C68 : cExposedBaseA, cExposedBaseB { void SetMinTimeBetweenAIGrenadeThrows(int) const; }; // retail 82148C68
struct cExposedTarget_82148C70 : cExposedBaseA, cExposedBaseB { void SetMaxPersistentEnforcerPeacekeeperCars(int) const; }; // retail 82148C70
struct cExposedTarget_82150C08 : cExposedBaseA, cExposedBaseB { static void Rand(int); }; // retail 82150C08
struct cExposedTarget_82150C58 : cExposedBaseA, cExposedBaseB { static void RandMax(int); }; // retail 82150C58
struct cExposedTarget_82150C98 : cExposedBaseA, cExposedBaseB { static void FRand(int); }; // retail 82150C98
struct cExposedTarget_82150CF0 : cExposedBaseA, cExposedBaseB { static void FRandMax(int); }; // retail 82150CF0
struct cExposedTarget_8213FB38 : cExposedBaseA, cExposedBaseB { static void BRand(int); }; // retail 8213FB38
struct cExposedTarget_8214B7A8 : cExposedBaseA, cExposedBaseB { static void SetDefaultViewConeLength(int); }; // retail 8214B7A8
struct cExposedTarget_8214B790 : cExposedBaseA, cExposedBaseB { static void SetDefaultHearingAcuteness(int); }; // retail 8214B790
struct cExposedTarget_82184870 : cExposedBaseA, cExposedBaseB { void SetName(); }; // retail 82184870
struct cExposedTarget_8213FCA8 : cExposedBaseA, cExposedBaseB { void IsBoss(); }; // retail 8213FCA8
struct cExposedTarget_82150D48 : cExposedBaseA, cExposedBaseB { void SetBossInfo(); }; // retail 82150D48
struct cExposedTarget_8213FE28 : cExposedBaseA, cExposedBaseB { void RetBossInfo(); }; // retail 8213FE28
struct cExposedTarget_82150DA0 : cExposedBaseA, cExposedBaseB { void SetGuardBossInfo(); }; // retail 82150DA0
struct cExposedTarget_8213FE30 : cExposedBaseA, cExposedBaseB { void RetGuardBossInfo(); }; // retail 8213FE30
struct cExposedTarget_8213FCC0 : cExposedBaseA, cExposedBaseB { void SetMapStatus(); }; // retail 8213FCC0
struct cExposedTarget_8213FCC8 : cExposedBaseA, cExposedBaseB { void RetMapStatus(); }; // retail 8213FCC8
struct cExposedTarget_8213FB68 : cExposedBaseA, cExposedBaseB { void IsSpeaking(); }; // retail 8213FB68
struct cExposedTarget_8214D310 : cExposedBaseA, cExposedBaseB { void Speak(); }; // retail 8214D310
struct cExposedTarget_8214D330 : cExposedBaseA, cExposedBaseB { void SpeakAudio(int, int); }; // retail 8214D330
struct cExposedTarget_8214D350 : cExposedBaseA, cExposedBaseB { void ShoutPain(); }; // retail 8214D350
struct cExposedTarget_8214D370 : cExposedBaseA, cExposedBaseB { void ShoutPainAudio(); }; // retail 8214D370
struct cExposedTarget_8214D398 : cExposedBaseA, cExposedBaseB { void SpeakHeadshot(); }; // retail 8214D398
struct cExposedTarget_8214D3B8 : cExposedBaseA, cExposedBaseB { void SpeakHeadshotAudio(); }; // retail 8214D3B8
struct cExposedTarget_8214D3E0 : cExposedBaseA, cExposedBaseB { void ShoutEnemyWarning(); }; // retail 8214D3E0
struct cExposedTarget_8214D400 : cExposedBaseA, cExposedBaseB { void ShoutEnemyWarningAudio(); }; // retail 8214D400
struct cExposedTarget_8214D428 : cExposedBaseA, cExposedBaseB { void ShoutGrenadeWarning(); }; // retail 8214D428
struct cExposedTarget_8214D448 : cExposedBaseA, cExposedBaseB { void ShoutGrenadeWarningAudio(); }; // retail 8214D448
struct cExposedTarget_8213FBA8 : cExposedBaseA, cExposedBaseB { void SetGuardRadius(); }; // retail 8213FBA8
struct cExposedTarget_8213FBB0 : cExposedBaseA, cExposedBaseB { void SetGuardObject(int) const; }; // retail 8213FBB0
struct cExposedTarget_8213FC80 : cExposedBaseA, cExposedBaseB { void SetGuardPosition(int) const; }; // retail 8213FC80
struct cExposedTarget_8213FB80 : cExposedBaseA, cExposedBaseB { void RetGuardRadius(); }; // retail 8213FB80
struct cExposedTarget_8213FB88 : cExposedBaseA, cExposedBaseB { void RetGuardObject(); }; // retail 8213FB88
struct cExposedTarget_8213FBA0 : cExposedBaseA, cExposedBaseB { void RetGuardPosition(); }; // retail 8213FBA0
struct cExposedTarget_8213FDD8 : cExposedBaseA, cExposedBaseB { void SetShotsRemaining(); }; // retail 8213FDD8
struct cExposedTarget_8213FDE0 : cExposedBaseA, cExposedBaseB { void RetShotsRemaining(); }; // retail 8213FDE0
struct cExposedTarget_8213FD80 : cExposedBaseA, cExposedBaseB { void SetTimeBetweenOneOffAnims(); }; // retail 8213FD80
struct cExposedTarget_8213FD70 : cExposedBaseA, cExposedBaseB { void SetOneOffAnimsEnabled(); }; // retail 8213FD70
struct cExposedTarget_8213FD78 : cExposedBaseA, cExposedBaseB { sExposedValue RetTimeUntilNextOneOffAnim() const; }; // retail 8213FD78
struct cExposedTarget_8213FD68 : cExposedBaseA, cExposedBaseB { void RetOneOffAnimsEnabled(); }; // retail 8213FD68
struct cExposedTarget_8214D698 : cExposedBaseA, cExposedBaseB { void FindNearbyCharacter(int, int); }; // retail 8214D698
struct cExposedTarget_8213FDB8 : cExposedBaseA, cExposedBaseB { void SetIsAllowedToUsePedCrossings(); }; // retail 8213FDB8
struct cExposedTarget_8213FDB0 : cExposedBaseA, cExposedBaseB { void IsAllowedToUsePedCrossings(); }; // retail 8213FDB0
struct cExposedTarget_8213FDA8 : cExposedBaseA, cExposedBaseB { void SetInterestingObjectPriority(int) const; }; // retail 8213FDA8
struct cExposedTarget_8213FDA0 : cExposedBaseA, cExposedBaseB { sExposedValue RetInterestingObjectPriority() const; }; // retail 8213FDA0
struct cExposedTarget_8213FDC8 : cExposedBaseA, cExposedBaseB { void SetApologiseLookAtEnabled(); }; // retail 8213FDC8
struct cExposedTarget_8213FDC0 : cExposedBaseA, cExposedBaseB { void IsApologiseLookAtEnabled(); }; // retail 8213FDC0
struct cExposedTarget_8213FD98 : cExposedBaseA, cExposedBaseB { void SetInterestingObjectReactionEnabled(); }; // retail 8213FD98
struct cExposedTarget_8213FD90 : cExposedBaseA, cExposedBaseB { void IsInterestingObjectReactionEnabled(); }; // retail 8213FD90
struct cExposedTarget_8214BD00 : cExposedBaseA, cExposedBaseB { void RecallCharacter(); }; // retail 8214BD00
struct cExposedTarget_8214BD48 : cExposedBaseA, cExposedBaseB { void RememberCharacter(); }; // retail 8214BD48
struct cExposedTarget_8214BDA8 : cExposedBaseA, cExposedBaseB { void RecallCorpse(); }; // retail 8214BDA8
struct cExposedTarget_8214BDF0 : cExposedBaseA, cExposedBaseB { void RememberCorpse(); }; // retail 8214BDF0
struct cExposedTarget_8214BE50 : cExposedBaseA, cExposedBaseB { void RecallDamageCaused(int) const; }; // retail 8214BE50
struct cExposedTarget_8214BEB0 : cExposedBaseA, cExposedBaseB { void RememberDamageInstigator(int, int); }; // retail 8214BEB0
struct cExposedTarget_8214BF30 : cExposedBaseA, cExposedBaseB { void RememberThreatObject(int) const; }; // retail 8214BF30
struct cExposedTarget_8214BFF0 : cExposedBaseA, cExposedBaseB { void RecallThreatObject(int) const; }; // retail 8214BFF0
struct cExposedTarget_8214C080 : cExposedBaseA, cExposedBaseB { void RememberInoperableVehicle(); }; // retail 8214C080
struct cExposedTarget_8214C140 : cExposedBaseA, cExposedBaseB { void RecallInoperableVehicle(); }; // retail 8214C140
struct cExposedTarget_8214C238 : cExposedBaseA, cExposedBaseB { void SetCharacterMemoryParams(); }; // retail 8214C238
struct cExposedTarget_8214C248 : cExposedBaseA, cExposedBaseB { void SetCorpseMemoryParams(); }; // retail 8214C248
struct cExposedTarget_8214C258 : cExposedBaseA, cExposedBaseB { void SetDamageMemoryParams(); }; // retail 8214C258
struct cExposedTarget_8214C268 : cExposedBaseA, cExposedBaseB { void SetThreatObjectMemoryParams(); }; // retail 8214C268
struct cExposedTarget_8214C278 : cExposedBaseA, cExposedBaseB { void SetInoperableVehicleMemoryParams(); }; // retail 8214C278
struct cExposedTarget_8214DD38 : cExposedBaseA, cExposedBaseB { void SetTriggerEventFlags(); }; // retail 8214DD38
struct cExposedTarget_8214DD40 : cExposedBaseA, cExposedBaseB { void RetTriggerEventFlag(int) const; }; // retail 8214DD40
struct cExposedTarget_8214DFC0 : cExposedBaseA, cExposedBaseB { void CanSwitchToEnemy(); }; // retail 8214DFC0
struct cExposedTarget_8214DAD0 : cExposedBaseA, cExposedBaseB { void SetEnemy(int, int); }; // retail 8214DAD0
struct cExposedTarget_8214DCA0 : cExposedBaseA, cExposedBaseB { void ClearEnemy(); }; // retail 8214DCA0
struct cExposedTarget_82150480 : cExposedBaseA, cExposedBaseB { void IsFriendlyFire(int) const; }; // retail 82150480
struct cExposedTarget_82150750 : cExposedBaseA, cExposedBaseB { void IsSoundSuspicious(); }; // retail 82150750
struct cExposedTarget_82150688 : cExposedBaseA, cExposedBaseB { void IsCorpseSuspicious(); }; // retail 82150688
struct cExposedTarget_821501A8 : cExposedBaseA, cExposedBaseB { void IsDamageToVehicleAnAttack(); }; // retail 821501A8
struct cExposedTarget_82150198 : cExposedBaseA, cExposedBaseB { void IsAwareOfVehicle(); }; // retail 82150198
struct cExposedTarget_8213FDE8 : cExposedBaseA, cExposedBaseB { void RetOwnedVehicle(); }; // retail 8213FDE8
struct cExposedTarget_8214D800 : cExposedBaseA, cExposedBaseB { void SetOwnedVehicle(); }; // retail 8214D800
struct cExposedTarget_8213FD48 : cExposedBaseA, cExposedBaseB { void SetFriendlyFireTolerance(); }; // retail 8213FD48
struct cExposedTarget_8213FD58 : cExposedBaseA, cExposedBaseB { void RetFriendlyFireTolerance(); }; // retail 8213FD58
struct cExposedTarget_8213FD50 : cExposedBaseA, cExposedBaseB { void SetCombatFriendlyFireTolerance(); }; // retail 8213FD50
struct cExposedTarget_8213FD60 : cExposedBaseA, cExposedBaseB { void RetCombatFriendlyFireTolerance(); }; // retail 8213FD60
struct cExposedTarget_821571D0 : cExposedBaseA, cExposedBaseB { void Idle(); }; // retail 821571D0
struct cExposedTarget_821571F0 : cExposedBaseA, cExposedBaseB { void PatrolTo(); }; // retail 821571F0
struct cExposedTarget_82157278 : cExposedBaseA, cExposedBaseB { void FollowPatrol(); }; // retail 82157278
struct cExposedTarget_821573A0 : cExposedBaseA, cExposedBaseB { void MoveTo(); }; // retail 821573A0
struct cExposedTarget_82157538 : cExposedBaseA, cExposedBaseB { void MoveToAndEnterVehicle(int, int); }; // retail 82157538
struct cExposedTarget_821575A8 : cExposedBaseA, cExposedBaseB { void MoveToAndPickUpItem(int) const; }; // retail 821575A8
struct cExposedTarget_82157428 : cExposedBaseA, cExposedBaseB { void MoveAndFace(); }; // retail 82157428
struct cExposedTarget_821574B0 : cExposedBaseA, cExposedBaseB { void MoveAndReload(); }; // retail 821574B0
struct cExposedTarget_82157648 : cExposedBaseA, cExposedBaseB { void MoveAndPrimaryFire(int, int, int, int, int); }; // retail 82157648
struct cExposedTarget_821576E8 : cExposedBaseA, cExposedBaseB { void Follow(); }; // retail 821576E8
struct cExposedTarget_82157700 : cExposedBaseA, cExposedBaseB { void Flee(); }; // retail 82157700
struct cExposedTarget_82157930 : cExposedBaseA, cExposedBaseB { void WanderFlee(int, int, int); }; // retail 82157930
struct cExposedTarget_82157778 : cExposedBaseA, cExposedBaseB { void IntelliFlee(); }; // retail 82157778
struct cExposedTarget_821577A0 : cExposedBaseA, cExposedBaseB { void ResetIntelliFleeTimeout(); }; // retail 821577A0
struct cExposedTarget_821577C0 : cExposedBaseA, cExposedBaseB { void SetIntelliFleeUpperBodyAnim(); }; // retail 821577C0
struct cExposedTarget_82157808 : cExposedBaseA, cExposedBaseB { void SetIntelliFleeLookBehindAnim(); }; // retail 82157808
struct cExposedTarget_82157880 : cExposedBaseA, cExposedBaseB { void SetIntelliFleeCowerAnim(int, int, int); }; // retail 82157880
struct cExposedTarget_82157900 : cExposedBaseA, cExposedBaseB { void SetIntelliFleePanicAnim(int) const; }; // retail 82157900
struct cExposedTarget_821579C0 : cExposedBaseA, cExposedBaseB { void SetWanderFleeAvoidPosition(int) const; }; // retail 821579C0
struct cExposedTarget_82157A08 : cExposedBaseA, cExposedBaseB { void SetWanderFleeAvoidObject(int) const; }; // retail 82157A08
struct cExposedTarget_82157A18 : cExposedBaseA, cExposedBaseB { void SetWanderFleeUpperBodyAnim(); }; // retail 82157A18
struct cExposedTarget_82157A60 : cExposedBaseA, cExposedBaseB { void SetWanderFleeLookBehindAnim(); }; // retail 82157A60
struct cExposedTarget_82157AD8 : cExposedBaseA, cExposedBaseB { void FaceAndPrimaryFire(); }; // retail 82157AD8
struct cExposedTarget_82157AF0 : cExposedBaseA, cExposedBaseB { void PrimaryFire(); }; // retail 82157AF0
struct cExposedTarget_82157B00 : cExposedBaseA, cExposedBaseB { void SecondaryFire(); }; // retail 82157B00
struct cExposedTarget_82157B10 : cExposedBaseA, cExposedBaseB { void Throw(); }; // retail 82157B10
struct cExposedTarget_821584A0 : cExposedBaseA, cExposedBaseB { void CloseAttack(); }; // retail 821584A0
struct cExposedTarget_821584B0 : cExposedBaseA, cExposedBaseB { void SetCloseAttackStandingAttack1Anim(); }; // retail 821584B0
struct cExposedTarget_821584F8 : cExposedBaseA, cExposedBaseB { void SetCloseAttackStandingAttack2Anim(); }; // retail 821584F8
struct cExposedTarget_82158540 : cExposedBaseA, cExposedBaseB { void SetCloseAttackRunningAnimationIDs(); }; // retail 82158540
struct cExposedTarget_82158588 : cExposedBaseA, cExposedBaseB { void SetCloseAttackStompAnimationIDs(); }; // retail 82158588
struct cExposedTarget_82158698 : cExposedBaseA, cExposedBaseB { void Circle(); }; // retail 82158698
struct cExposedTarget_821586B0 : cExposedBaseA, cExposedBaseB { void BackAway(); }; // retail 821586B0
struct cExposedTarget_821586C8 : cExposedBaseA, cExposedBaseB { void Dodge(int, int); }; // retail 821586C8
struct cExposedTarget_821586E0 : cExposedBaseA, cExposedBaseB { void Panic(); }; // retail 821586E0
struct cExposedTarget_821587F8 : cExposedBaseA, cExposedBaseB { void Face(); }; // retail 821587F8
struct cExposedTarget_821587E0 : cExposedBaseA, cExposedBaseB { void Brake(); }; // retail 821587E0
struct cExposedTarget_821588A0 : cExposedBaseA, cExposedBaseB { void SetSpawnTrafficIDs(); }; // retail 821588A0
struct cExposedTarget_821588B8 : cExposedBaseA, cExposedBaseB { void SetDriveParrams(); }; // retail 821588B8
struct cExposedTarget_82158930 : cExposedBaseA, cExposedBaseB { void SetAdditionalDriveParrams(); }; // retail 82158930
struct cExposedTarget_82158958 : cExposedBaseA, cExposedBaseB { void SetDriveStyles(); }; // retail 82158958
struct cExposedTarget_82158968 : cExposedBaseA, cExposedBaseB { void SetTrafficInternalState(); }; // retail 82158968
struct cExposedTarget_82158978 : cExposedBaseA, cExposedBaseB { void SetNextTrafficInternalState(); }; // retail 82158978
struct cExposedTarget_82158988 : cExposedBaseA, cExposedBaseB { void RetTrafficInternalState(); }; // retail 82158988
struct cExposedTarget_82184848 : cExposedBaseA, cExposedBaseB { void IsTrafficClear(); }; // retail 82184848
struct cExposedTarget_82184890 : cExposedBaseA, cExposedBaseB { void IsInTrafficDrivingState(); }; // retail 82184890
struct cExposedTarget_821589B8 : cExposedBaseA, cExposedBaseB { void Chase(); }; // retail 821589B8
struct cExposedTarget_82158AE0 : cExposedBaseA, cExposedBaseB { void ChaseAndPrimaryFire(); }; // retail 82158AE0
struct cExposedTarget_82158AF8 : cExposedBaseA, cExposedBaseB { void ChaseAndReload(); }; // retail 82158AF8
struct cExposedTarget_82158B08 : cExposedBaseA, cExposedBaseB { void Intercept(); }; // retail 82158B08
struct cExposedTarget_82157B20 : cExposedBaseA, cExposedBaseB { void Wander(); }; // retail 82157B20
struct cExposedTarget_82157B88 : cExposedBaseA, cExposedBaseB { void LocalWander(); }; // retail 82157B88
struct cExposedTarget_82157BF0 : cExposedBaseA, cExposedBaseB { void FullBodyAnimate(); }; // retail 82157BF0
struct cExposedTarget_82157D88 : cExposedBaseA, cExposedBaseB { void UpperBodyAnimateAndFace(); }; // retail 82157D88
struct cExposedTarget_82157D98 : cExposedBaseA, cExposedBaseB { void UpperBodyAnimateAndMove(); }; // retail 82157D98
struct cExposedTarget_82158748 : cExposedBaseA, cExposedBaseB { void DriveTrafficVehicle(); }; // retail 82158748
struct cExposedTarget_82184858 : cExposedBaseA, cExposedBaseB { void IsVehicleOperable(int) const; }; // retail 82184858
struct cExposedTarget_82157EE0 : cExposedBaseA, cExposedBaseB { void SetScaledMovementSpeed(int, int, int); }; // retail 82157EE0
struct cExposedTarget_82158188 : cExposedBaseA, cExposedBaseB { void SetMovementType(int) const; }; // retail 82158188
struct cExposedTarget_8213F750 : cExposedBaseA, cExposedBaseB { void RetMovementType(); }; // retail 8213F750
struct cExposedTarget_821583F8 : cExposedBaseA, cExposedBaseB { void StoreItem(); }; // retail 821583F8
struct cExposedTarget_821583B8 : cExposedBaseA, cExposedBaseB { void EquipItem(int, int); }; // retail 821583B8
struct cExposedTarget_82158408 : cExposedBaseA, cExposedBaseB { void PickUpItem(); }; // retail 82158408
struct cExposedTarget_82158418 : cExposedBaseA, cExposedBaseB { void PickUp(); }; // retail 82158418
struct cExposedTarget_82158428 : cExposedBaseA, cExposedBaseB { void Drop(); }; // retail 82158428
struct cExposedTarget_82158438 : cExposedBaseA, cExposedBaseB { void Crouch(); }; // retail 82158438
struct cExposedTarget_82158448 : cExposedBaseA, cExposedBaseB { void Uncrouch(); }; // retail 82158448
struct cExposedTarget_82158458 : cExposedBaseA, cExposedBaseB { void EnterVehicle(int, int); }; // retail 82158458
struct cExposedTarget_82158490 : cExposedBaseA, cExposedBaseB { void ExitVehicle(); }; // retail 82158490
struct cExposedTarget_821585D0 : cExposedBaseA, cExposedBaseB { void ProtectPosition(int, int, int); }; // retail 821585D0
struct cExposedTarget_82158630 : cExposedBaseA, cExposedBaseB { void ProtectObject(int, int, int); }; // retail 82158630
struct cExposedTarget_821571E0 : cExposedBaseA, cExposedBaseB { void Reload(); }; // retail 821571E0
struct cExposedTarget_82158B68 : cExposedBaseA, cExposedBaseB { void DropImmediately(); }; // retail 82158B68
struct cExposedTarget_82158B78 : cExposedBaseA, cExposedBaseB { void ExitVehicleImmediately(); }; // retail 82158B78
struct cExposedTarget_82158B88 : cExposedBaseA, cExposedBaseB { void CrouchImmediately(); }; // retail 82158B88
struct cExposedTarget_82158B98 : cExposedBaseA, cExposedBaseB { void UncrouchImmediately(); }; // retail 82158B98
struct cExposedTarget_82158BA8 : cExposedBaseA, cExposedBaseB { void SetAiming(); }; // retail 82158BA8
struct cExposedTarget_8213F4F8 : cExposedBaseA, cExposedBaseB { void AddTarget(); }; // retail 8213F4F8
struct cExposedTarget_8213F500 : cExposedBaseA, cExposedBaseB { void AddTargetWithPosition(); }; // retail 8213F500
struct cExposedTarget_8213F550 : cExposedBaseA, cExposedBaseB { void AddTargetPosition(); }; // retail 8213F550
struct cExposedTarget_8213F5A0 : cExposedBaseA, cExposedBaseB { void PushTarget(); }; // retail 8213F5A0
struct cExposedTarget_8213F5F0 : cExposedBaseA, cExposedBaseB { void PushTargetWithPosition(); }; // retail 8213F5F0
struct cExposedTarget_8213F668 : cExposedBaseA, cExposedBaseB { void PushTargetPosition(); }; // retail 8213F668
struct cExposedTarget_8213F6E0 : cExposedBaseA, cExposedBaseB { void PopTarget(); }; // retail 8213F6E0
struct cExposedTarget_8213F6F0 : cExposedBaseA, cExposedBaseB { void RetTargetInfo(); }; // retail 8213F6F0
struct cExposedTarget_8213F728 : cExposedBaseA, cExposedBaseB { void RetTargetStackSize(); }; // retail 8213F728
struct cExposedTarget_82158C38 : cExposedBaseA, cExposedBaseB { void ClearBrainState(); }; // retail 82158C38
struct cExposedTarget_8213F3E8 : cExposedBaseA, cExposedBaseB { void RetHeadDirection(); }; // retail 8213F3E8
struct cExposedTarget_82155720 : cExposedBaseA, cExposedBaseB { void RetHeadingDirection(); }; // retail 82155720
struct cExposedTarget_8213F3F8 : cExposedBaseA, cExposedBaseB { void RetEyePosition(); }; // retail 8213F3F8
struct cExposedTarget_8213F408 : cExposedBaseA, cExposedBaseB { void RetViewingAngle(); }; // retail 8213F408
struct cExposedTarget_8213F448 : cExposedBaseA, cExposedBaseB { void RetViewingDistance(); }; // retail 8213F448
struct cExposedTarget_8213F458 : cExposedBaseA, cExposedBaseB { void RetThreatObjectViewingDistance(); }; // retail 8213F458
struct cExposedTarget_8213F468 : cExposedBaseA, cExposedBaseB { void RetHearingAcuteness(); }; // retail 8213F468
struct cExposedTarget_82155A18 : cExposedBaseA, cExposedBaseB { void SetViewingAngle(); }; // retail 82155A18
struct cExposedTarget_82155A60 : cExposedBaseA, cExposedBaseB { void SetViewingDistance(); }; // retail 82155A60
struct cExposedTarget_82155A70 : cExposedBaseA, cExposedBaseB { void SetPlayerViewingDistance(); }; // retail 82155A70
struct cExposedTarget_82155A80 : cExposedBaseA, cExposedBaseB { void SetThreatObjectViewingDistance(); }; // retail 82155A80
struct cExposedTarget_82155A90 : cExposedBaseA, cExposedBaseB { void SetHearingAcuteness(); }; // retail 82155A90
struct cExposedTarget_8213F478 : cExposedBaseA, cExposedBaseB { void SetBulletSoundLODDeafnessEnabled(); }; // retail 8213F478
struct cExposedTarget_822B74A8 : cExposedBaseA, cExposedBaseB { void SetTeamSide(int) const; }; // retail 822B74A8
struct cExposedTarget_82155F38 : cExposedBaseA, cExposedBaseB { void RetNearestVisibleEnemy(); }; // retail 82155F38
struct cExposedTarget_82156708 : cExposedBaseA, cExposedBaseB { void RetNearestCarriableObject(int) const; }; // retail 82156708
struct cExposedTarget_82156870 : cExposedBaseA, cExposedBaseB { void RetCarriableStationaryProps(); }; // retail 82156870
struct cExposedTarget_82156CE0 : cExposedBaseA, cExposedBaseB { void RetNearestValuableProp(int, int); }; // retail 82156CE0
struct cExposedTarget_82156E58 : cExposedBaseA, cExposedBaseB { void RetNearestObjectOfType(int, int); }; // retail 82156E58
struct cExposedTarget_82155B90 : cExposedBaseA, cExposedBaseB { void IsVisible(); }; // retail 82155B90
struct cExposedTarget_8213F480 : cExposedBaseA, cExposedBaseB { void IsPositionInViewCone(); }; // retail 8213F480
struct cExposedTarget_8213F4D0 : cExposedBaseA, cExposedBaseB { void IsInViewCone(); }; // retail 8213F4D0
struct cExposedTarget_82156FE0 : cExposedBaseA, cExposedBaseB { void RetPosFromYaw(int, int); }; // retail 82156FE0
struct cExposedTarget_82157068 : cExposedBaseA, cExposedBaseB { void RetPosFromDirection(int, int); }; // retail 82157068
struct cExposedTarget_82157130 : cExposedBaseA, cExposedBaseB { void RetPosAwayFromObject(int) const; }; // retail 82157130
struct cExposedTarget_82157E20 : cExposedBaseA, cExposedBaseB { void SetCharacterState(); }; // retail 82157E20
struct cExposedTarget_8213F760 : cExposedBaseA, cExposedBaseB { void RetCharacterState(); }; // retail 8213F760
struct cExposedTarget_82157EB8 : cExposedBaseA, cExposedBaseB { void SetCharacterStateProfileFromID(); }; // retail 82157EB8
struct cExposedTarget_82159148 : cExposedBaseA, cExposedBaseB { void SetGlobalGraphTracking(); }; // retail 82159148
struct cExposedTarget_821557D8 : cExposedBaseA, cExposedBaseB { void SetPerceptionOptions(int) const; }; // retail 821557D8
struct cExposedTarget_8213F788 : cExposedBaseA, cExposedBaseB { void AddEquipment(); }; // retail 8213F788
struct cExposedTarget_8213F7E0 : cExposedBaseA, cExposedBaseB { void AddEquipmentDontEquip(); }; // retail 8213F7E0
struct cExposedTarget_821848D8 : cExposedBaseA, cExposedBaseB { void RetTeam(); }; // retail 821848D8
struct cExposedTarget_8213F890 : cExposedBaseA, cExposedBaseB { void RetKiller(); }; // retail 8213F890
struct cExposedTarget_8213F838 : cExposedBaseA, cExposedBaseB { void RetMaxAiToAiVisibilityLevel(); }; // retail 8213F838
struct cExposedTarget_8213F840 : cExposedBaseA, cExposedBaseB { void SetMaxAiToAiVisibilityLevel(); }; // retail 8213F840
struct cExposedTarget_821593B8 : cExposedBaseA, cExposedBaseB { void SetRooftopPoint(int) const; }; // retail 821593B8
struct cExposedTarget_82159418 : cExposedBaseA, cExposedBaseB { void ClearRooftopPoint(); }; // retail 82159418
struct cExposedTarget_82159438 : cExposedBaseA, cExposedBaseB { void RetRooftopPoint(); }; // retail 82159438
struct cExposedTarget_8213F848 : cExposedBaseA, cExposedBaseB { void CanLeanOverWall(); }; // retail 8213F848
struct cExposedTarget_82159440 : cExposedBaseA, cExposedBaseB { void IsPointLocked(); }; // retail 82159440
struct cExposedTarget_82159510 : cExposedBaseA, cExposedBaseB { void TeleportToNamedLocation(int) const; }; // retail 82159510
struct cExposedTarget_821847F8 : cExposedBaseA, cExposedBaseB { void RetRadius(); }; // retail 821847F8
struct cExposedTarget_821557A8 : cExposedBaseA, cExposedBaseB { void RetHeight(); }; // retail 821557A8
struct cExposedTarget_82157C08 : cExposedBaseA, cExposedBaseB { void PlayUpperBodyAnimation(); }; // retail 82157C08
struct cExposedTarget_82157CC8 : cExposedBaseA, cExposedBaseB { void PlayFullBodyAnimation(); }; // retail 82157CC8
struct cExposedTarget_82157C90 : cExposedBaseA, cExposedBaseB { void StopUpperBodyAnimation(); }; // retail 82157C90
struct cExposedTarget_82157D50 : cExposedBaseA, cExposedBaseB { void StopFullBodyAnimation(); }; // retail 82157D50
struct cExposedTarget_8213F4E8 : cExposedBaseA, cExposedBaseB { void IsPlayingUpperBodyAnimation(); }; // retail 8213F4E8
struct cExposedTarget_8213F4F0 : cExposedBaseA, cExposedBaseB { void IsPlayingFullBodyAnimation(); }; // retail 8213F4F0
struct cExposedTarget_8213F4D8 : cExposedBaseA, cExposedBaseB { void RetUpperbodyAnimationParams(); }; // retail 8213F4D8
struct cExposedTarget_8213F4E0 : cExposedBaseA, cExposedBaseB { void RetFullbodyAnimationParams(); }; // retail 8213F4E0
struct cExposedTarget_82159120 : cExposedBaseA, cExposedBaseB { void InflictHandToHandDamage(int, int, int, int, int); }; // retail 82159120
struct cExposedTarget_8213F6E8 : cExposedBaseA, cExposedBaseB { void FindTargetInfo(int) const; }; // retail 8213F6E8
struct cExposedTarget_82159E08 : cExposedBaseA, cExposedBaseB { void SetBodyVariation(); }; // retail 82159E08
struct cExposedTarget_82159E58 : cExposedBaseA, cExposedBaseB { void SetHeadVariation(); }; // retail 82159E58
struct cExposedTarget_82159EA8 : cExposedBaseA, cExposedBaseB { void SetLegVariation(); }; // retail 82159EA8
struct cExposedTarget_82159EF8 : cExposedBaseA, cExposedBaseB { void SetArmVariation(); }; // retail 82159EF8
struct cExposedTarget_82159D40 : cExposedBaseA, cExposedBaseB { void SetVariation(); }; // retail 82159D40
struct cExposedTarget_82158808 : cExposedBaseA, cExposedBaseB { void SetBreakTrafficLaws(); }; // retail 82158808
struct cExposedTarget_8213F8A8 : cExposedBaseA, cExposedBaseB { sExposedValue IsSpawnedByCrowdSystem() const; }; // retail 8213F8A8
struct cExposedTarget_82156B18 : cExposedBaseA, cExposedBaseB { void RetVehicleForJacking(int, int); }; // retail 82156B18
struct cExposedTarget_8213F8B8 : cExposedBaseA, cExposedBaseB { void SetCheckTargetTooClose(); }; // retail 8213F8B8
struct cExposedTarget_8213F8C8 : cExposedBaseA, cExposedBaseB { void SetCheckTargetPathClear(); }; // retail 8213F8C8
struct cExposedTarget_8213F8C0 : cExposedBaseA, cExposedBaseB { void SetCheckTargetAreaClear(); }; // retail 8213F8C0
struct cExposedTarget_8213F8D0 : cExposedBaseA, cExposedBaseB { void SetCheckTargetBlocked(); }; // retail 8213F8D0
struct cExposedTarget_8213F8D8 : cExposedBaseA, cExposedBaseB { void IsCheckingTargetTooClose(); }; // retail 8213F8D8
struct cExposedTarget_8213F8E8 : cExposedBaseA, cExposedBaseB { void IsCheckingTargetPathClear(); }; // retail 8213F8E8
struct cExposedTarget_8213F8E0 : cExposedBaseA, cExposedBaseB { void IsCheckingTargetAreaClear(); }; // retail 8213F8E0
struct cExposedTarget_8213F8F0 : cExposedBaseA, cExposedBaseB { void IsCheckingTargetBlocked(); }; // retail 8213F8F0
struct cExposedTarget_82159B88 : cExposedBaseA, cExposedBaseB { void CanAttackTarget(); }; // retail 82159B88
struct cExposedTarget_82159830 : cExposedBaseA, cExposedBaseB { void IsTargetInRange(); }; // retail 82159830
struct cExposedTarget_821598C0 : cExposedBaseA, cExposedBaseB { void IsTargetTooClose(); }; // retail 821598C0
struct cExposedTarget_82159970 : cExposedBaseA, cExposedBaseB { void IsTargetAreaClear(); }; // retail 82159970
struct cExposedTarget_82159A20 : cExposedBaseA, cExposedBaseB { void IsTargetPathClear(); }; // retail 82159A20
struct cExposedTarget_82159AD0 : cExposedBaseA, cExposedBaseB { void IsTargetBlocked(); }; // retail 82159AD0
struct cExposedTarget_825936E0 : cExposedBaseA, cExposedBaseB { void SetTargetTrackingTimeout(); }; // retail 825936E0
struct cExposedTarget_825936F0 : cExposedBaseA, cExposedBaseB { void RetTargetTrackingTimeout(); }; // retail 825936F0
struct cExposedTarget_82184810 : cExposedBaseA, cExposedBaseB { void DetachFromSpawnInfo(); }; // retail 82184810
struct cExposedTarget_8213F8B0 : cExposedBaseA, cExposedBaseB { void RetNPCOwner(); }; // retail 8213F8B0
struct cExposedTarget_82165E80 : cExposedBaseA, cExposedBaseB { void RetID(); }; // retail 82165E80
struct cExposedTarget_82165E90 : cExposedBaseA, cExposedBaseB { void SetNumResultPositions(int) const; }; // retail 82165E90
struct cExposedTarget_82168BF8 : cExposedBaseA, cExposedBaseB { void AddThreatPosition(); }; // retail 82168BF8
struct cExposedTarget_82168C68 : cExposedBaseA, cExposedBaseB { void AddViewPosition(); }; // retail 82168C68
struct cExposedTarget_82168D18 : cExposedBaseA, cExposedBaseB { void AddViewRooftopPosition(); }; // retail 82168D18
struct cExposedTarget_82168E50 : cExposedBaseA, cExposedBaseB { void AddTargetPosition(); }; // retail 82168E50
struct cExposedTarget_82168DA8 : cExposedBaseA, cExposedBaseB { void AddInvalidPosition(int, int); }; // retail 82168DA8
struct cExposedTarget_82169010 : cExposedBaseA, cExposedBaseB { void AddIdealPosition(); }; // retail 82169010
struct cExposedTarget_82169080 : cExposedBaseA, cExposedBaseB { void AddDefaultPosition(); }; // retail 82169080
struct cExposedTarget_821690F0 : cExposedBaseA, cExposedBaseB { void AddRooftopPosition(); }; // retail 821690F0
struct cExposedTarget_82165EC0 : cExposedBaseA, cExposedBaseB { void SetCenterPosition(); }; // retail 82165EC0
struct cExposedTarget_82165E98 : cExposedBaseA, cExposedBaseB { void SetStartingPosition(); }; // retail 82165E98
struct cExposedTarget_821691C8 : cExposedBaseA, cExposedBaseB { void SetDirection(); }; // retail 821691C8
struct cExposedTarget_82169168 : cExposedBaseA, cExposedBaseB { void SetAngle(); }; // retail 82169168
struct cExposedTarget_82165EE8 : cExposedBaseA, cExposedBaseB { void SetRadius(); }; // retail 82165EE8
struct cExposedTarget_82165EF0 : cExposedBaseA, cExposedBaseB { void SetResultPositionsRadius(); }; // retail 82165EF0
struct cExposedTarget_82165EF8 : cExposedBaseA, cExposedBaseB { void SetOccupiedPositionsAllowed(); }; // retail 82165EF8
struct cExposedTarget_82165F00 : cExposedBaseA, cExposedBaseB { void SetCrouchAllowed(); }; // retail 82165F00
struct cExposedTarget_82165F08 : cExposedBaseA, cExposedBaseB { void SetTestArms(); }; // retail 82165F08
struct cExposedTarget_82165F10 : cExposedBaseA, cExposedBaseB { void SetTestHead(); }; // retail 82165F10
struct cExposedTarget_82165F18 : cExposedBaseA, cExposedBaseB { void SetLockResultPositions(); }; // retail 82165F18
struct cExposedTarget_82165F20 : cExposedBaseA, cExposedBaseB { void SetWeapon(int) const; }; // retail 82165F20
struct cExposedTarget_8216B380 : cExposedBaseA, cExposedBaseB { void SetStatus(int) const; }; // retail 8216B380
struct cExposedTarget_82149160 : cExposedBaseA, cExposedBaseB { void IsVisible(); }; // retail 82149160
struct cExposedTarget_82149168 : cExposedBaseA, cExposedBaseB { void IsAlive(); }; // retail 82149168
struct cExposedTarget_82149198 : cExposedBaseA, cExposedBaseB { void IsRemoved(); }; // retail 82149198
struct cExposedTarget_82149170 : cExposedBaseA, cExposedBaseB { void RetLastKnownVelocity(); }; // retail 82149170
struct cExposedTarget_8216B830 : cExposedBaseA, cExposedBaseB { void AddDamageToTeam(int) const; }; // retail 8216B830
struct cExposedTarget_8216B840 : cExposedBaseA, cExposedBaseB { void SetTeamMemberLastHit(int) const; }; // retail 8216B840
struct cExposedTarget_8216D2E8 : cExposedBaseA, cExposedBaseB { void AddEntity(); }; // retail 8216D2E8
struct cExposedTarget_8216D500 : cExposedBaseA, cExposedBaseB { void RemoveEntity(); }; // retail 8216D500
struct cExposedTarget_8216E770 : cExposedBaseA, cExposedBaseB { void RetMember(int) const; }; // retail 8216E770
struct cExposedTarget_8216F410 : cExposedBaseA, cExposedBaseB { void RetMemberInfo(int) const; }; // retail 8216F410
struct cExposedTarget_8216F420 : cExposedBaseA, cExposedBaseB { void FindMemberInfo(); }; // retail 8216F420
struct cExposedTarget_8216D7A8 : cExposedBaseA, cExposedBaseB { void ClearMemberList(); }; // retail 8216D7A8
struct cExposedTarget_8216E798 : cExposedBaseA, cExposedBaseB { void RetMemberWithName(int) const; }; // retail 8216E798
struct cExposedTarget_8216E910 : cExposedBaseA, cExposedBaseB { void SetLeader(); }; // retail 8216E910
struct cExposedTarget_8216E840 : cExposedBaseA, cExposedBaseB { void RetLeader(); }; // retail 8216E840
struct cExposedTarget_8216E868 : cExposedBaseA, cExposedBaseB { void RetLeaderOrRandomTeamMember(); }; // retail 8216E868
struct cExposedTarget_8216E890 : cExposedBaseA, cExposedBaseB { void RetRandomTeamMember(); }; // retail 8216E890
struct cExposedTarget_8216E9A0 : cExposedBaseA, cExposedBaseB { void AddEnemy(int, int); }; // retail 8216E9A0
struct cExposedTarget_8216EA30 : cExposedBaseA, cExposedBaseB { void AddEnemyWithPosition(int, int, int); }; // retail 8216EA30
struct cExposedTarget_8216EEE0 : cExposedBaseA, cExposedBaseB { void RemoveEnemy(int) const; }; // retail 8216EEE0
struct cExposedTarget_8216F388 : cExposedBaseA, cExposedBaseB { void RetEnemy(int) const; }; // retail 8216F388
struct cExposedTarget_8216F3B0 : cExposedBaseA, cExposedBaseB { void RetEnemyInfo(); }; // retail 8216F3B0
struct cExposedTarget_8216F3C0 : cExposedBaseA, cExposedBaseB { void FindEnemyInfo(int) const; }; // retail 8216F3C0
struct cExposedTarget_8216F1B0 : cExposedBaseA, cExposedBaseB { void ClearEnemyList(); }; // retail 8216F1B0
struct cExposedTarget_8216F470 : cExposedBaseA, cExposedBaseB { void UnassignAllEnemies(); }; // retail 8216F470
struct cExposedTarget_82170068 : cExposedBaseA, cExposedBaseB { void CanAddEnemy(); }; // retail 82170068
struct cExposedTarget_8216FF58 : cExposedBaseA, cExposedBaseB { void CanReplaceEnemy(); }; // retail 8216FF58
struct cExposedTarget_8216D8B0 : cExposedBaseA, cExposedBaseB { void IsEnemy(); }; // retail 8216D8B0
struct cExposedTarget_8216D910 : cExposedBaseA, cExposedBaseB { void IsFriend(); }; // retail 8216D910
struct cExposedTarget_8216D970 : cExposedBaseA, cExposedBaseB { void RetRelationship(int) const; }; // retail 8216D970
struct cExposedTarget_8216DA28 : cExposedBaseA, cExposedBaseB { void RecallDamageCaused(); }; // retail 8216DA28
struct cExposedTarget_8216D9A8 : cExposedBaseA, cExposedBaseB { void IsVisible(); }; // retail 8216D9A8
struct cExposedTarget_8216DAC8 : cExposedBaseA, cExposedBaseB { void IsAnyoneWithinActivityVolume(); }; // retail 8216DAC8
struct cExposedTarget_8216DB70 : cExposedBaseA, cExposedBaseB { void RetVehicle(); }; // retail 8216DB70
struct cExposedTarget_8216DBE8 : cExposedBaseA, cExposedBaseB { void IsAnyoneInVehicle(); }; // retail 8216DBE8
struct cExposedTarget_8216DC50 : cExposedBaseA, cExposedBaseB { void IsEveryoneInVehicle(); }; // retail 8216DC50
struct cExposedTarget_8216D820 : cExposedBaseA, cExposedBaseB { void IsEntityMemberOfTeam(); }; // retail 8216D820
struct cExposedTarget_8216F338 : cExposedBaseA, cExposedBaseB { void IsInEnemyList(); }; // retail 8216F338
struct cExposedTarget_8216E148 : cExposedBaseA, cExposedBaseB { void RetBestEnemy(); }; // retail 8216E148
struct cExposedTarget_8216E240 : cExposedBaseA, cExposedBaseB { void RetBestEnemyDispersed(int, int, int, int, int); }; // retail 8216E240
struct cExposedTarget_8216E3C8 : cExposedBaseA, cExposedBaseB { void RetBestEnemyRandDispersed(); }; // retail 8216E3C8
struct cExposedTarget_8216E6D0 : cExposedBaseA, cExposedBaseB { void RetClosestEnemyToPosition(int) const; }; // retail 8216E6D0
struct cExposedTarget_8216E638 : cExposedBaseA, cExposedBaseB { void RetClosestEnemyWithStatus(int, int); }; // retail 8216E638
struct cExposedTarget_8216DF90 : cExposedBaseA, cExposedBaseB { void RetClosestMemberToPosition(); }; // retail 8216DF90
struct cExposedTarget_8216E058 : cExposedBaseA, cExposedBaseB { void RetClosestUnassignedMember(); }; // retail 8216E058
struct cExposedTarget_8216DCD8 : cExposedBaseA, cExposedBaseB { void RetDriver(); }; // retail 8216DCD8
struct cExposedTarget_8216E598 : cExposedBaseA, cExposedBaseB { void RetHighestPriorityEnemyInfo(); }; // retail 8216E598
struct cExposedTarget_8216E5F8 : cExposedBaseA, cExposedBaseB { void RetHighestPriorityEnemyStatus(); }; // retail 8216E5F8
struct cExposedTarget_8216F4A8 : cExposedBaseA, cExposedBaseB { void RetEnemyInfoMostRecentlyAdded(); }; // retail 8216F4A8
struct cExposedTarget_8216E758 : cExposedBaseA, cExposedBaseB { void RetNumberOfMembers(); }; // retail 8216E758
struct cExposedTarget_8216DD58 : cExposedBaseA, cExposedBaseB { void RetNumberOfMembersWhoCanSeeEntity(int) const; }; // retail 8216DD58
struct cExposedTarget_8216DDD8 : cExposedBaseA, cExposedBaseB { void RetNumberOfMembersAssignedToEnemy(int) const; }; // retail 8216DDD8
struct cExposedTarget_8216F228 : cExposedBaseA, cExposedBaseB { void RetNumberOfEnemies(); }; // retail 8216F228
struct cExposedTarget_8216F240 : cExposedBaseA, cExposedBaseB { void RetNumberOfEnemiesWithStatus(int) const; }; // retail 8216F240
struct cExposedTarget_8216F278 : cExposedBaseA, cExposedBaseB { void RetTotalDamageToEnemiesInflictedBy(); }; // retail 8216F278
struct cExposedTarget_82149078 : cExposedBaseA, cExposedBaseB { void Destroy(); }; // retail 82149078
struct cExposedTarget_82149088 : cExposedBaseA, cExposedBaseB { void IsSetToBeDestroyed(); }; // retail 82149088
struct cExposedTarget_8216F4E8 : cExposedBaseA, cExposedBaseB { void SetDestroyWhenEmpty(int) const; }; // retail 8216F4E8
struct cExposedTarget_82149090 : cExposedBaseA, cExposedBaseB { void IsSetToBeDestroyedWhenEmpty(); }; // retail 82149090
struct cExposedTarget_8216F520 : cExposedBaseA, cExposedBaseB { void EvaluateEnemies(); }; // retail 8216F520
struct cExposedTarget_82149098 : cExposedBaseA, cExposedBaseB { void RetOwnedVehicle(); }; // retail 82149098
struct cExposedTarget_82170660 : cExposedBaseA, cExposedBaseB { void SetOwnedVehicle(int) const; }; // retail 82170660
struct cExposedTarget_821490B0 : cExposedBaseA, cExposedBaseB { void RetStatusChangedSinceEvaluateEnemies(); }; // retail 821490B0
struct cExposedTarget_821C4038 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207F5F0* LoadLogicalGraph(int, int, int); }; // retail 821C4038
struct cExposedTarget_821C40F8 : cExposedBaseA, cExposedBaseB { static void SetCacheRouteSize(int); }; // retail 821C40F8
struct cExposedTarget_821C4110 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B38C* CacheRoute(int); static sExposedRet_8207B38C* CachePatrolRoute(int); }; // retail 821C4110
struct cExposedTarget_821C4128 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207F5F8* RetRoute(int); static sExposedRet_8207F5F8* RetPatrolRoute(int); }; // retail 821C4128
struct cExposedTarget_821C4058 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207F5FC* SetStreetEnabled(int, int); }; // retail 821C4058
struct cExposedTarget_821C4008 : cExposedBaseA, cExposedBaseB { static void RetRouteIndex(int); }; // retail 821C4008
struct cExposedTarget_821C4020 : cExposedBaseA, cExposedBaseB { static void LoadAllRoutes(int); }; // retail 821C4020
struct cExposedTarget_821C5C28 : cExposedBaseA, cExposedBaseB { void RetNodePosition(); }; // retail 821C5C28
struct cExposedTarget_821C5C50 : cExposedBaseA, cExposedBaseB { void RetNodeScriptName(int) const; }; // retail 821C5C50
struct cExposedTarget_821C5C80 : cExposedBaseA, cExposedBaseB { void RetNodeDuration(); }; // retail 821C5C80
struct cExposedTarget_821C5C98 : cExposedBaseA, cExposedBaseB { void RetNodeDirection(); }; // retail 821C5C98
struct cExposedTarget_821C5CC0 : cExposedBaseA, cExposedBaseB { void RetNodeFOV(); }; // retail 821C5CC0
struct cExposedTarget_821C5CD8 : cExposedBaseA, cExposedBaseB { void RetNodeRadius(); }; // retail 821C5CD8
struct cExposedTarget_821C5CF0 : cExposedBaseA, cExposedBaseB { void RetNumChildren(int) const; }; // retail 821C5CF0
struct cExposedTarget_821C5D38 : cExposedBaseA, cExposedBaseB { void RetChildPosition(); }; // retail 821C5D38
struct cExposedTarget_821C5D70 : cExposedBaseA, cExposedBaseB { void RetChildDirection(); }; // retail 821C5D70
struct cExposedTarget_821C5DA8 : cExposedBaseA, cExposedBaseB { void RetChildScriptName(int, int); }; // retail 821C5DA8
struct cExposedTarget_821C5DE0 : cExposedBaseA, cExposedBaseB { void RetChildDuration(); }; // retail 821C5DE0
struct cExposedTarget_821C5E00 : cExposedBaseA, cExposedBaseB { void RetChildRadius(); }; // retail 821C5E00
struct cExposedTarget_821C5E20 : cExposedBaseA, cExposedBaseB { void RetChildFOV(); }; // retail 821C5E20
struct cExposedTarget_821F4DE0 : cExposedBaseA, cExposedBaseB { void RetTargetFacePoint(); }; // retail 821F4DE0
struct cExposedTarget_821F4DB0 : cExposedBaseA, cExposedBaseB { void RetHeadLookAtPoint(); }; // retail 821F4DB0
struct cExposedTarget_821F4DF8 : cExposedBaseA, cExposedBaseB { void RetLastTargetPosition(); }; // retail 821F4DF8
struct cExposedTarget_821F4D60 : cExposedBaseA, cExposedBaseB { void RetLastTargetVelocity(); }; // retail 821F4D60
struct cExposedTarget_821F4DA0 : cExposedBaseA, cExposedBaseB { void RetLastTargetEyePosition(); }; // retail 821F4DA0
struct cExposedTarget_821F4DD0 : cExposedBaseA, cExposedBaseB { void RetLastTargetCentrePosition(); }; // retail 821F4DD0
struct cExposedTarget_82142710 : cExposedBaseA, cExposedBaseB { void IsTargetVisible(); }; // retail 82142710
struct cExposedTarget_821EBD40 : cExposedBaseA, cExposedBaseB { void IsTargetInsideVehicle(); }; // retail 821EBD40
struct cExposedTarget_821EBCD0 : cExposedBaseA, cExposedBaseB { void IsPrimaryFireInRange(); }; // retail 821EBCD0
struct cExposedTarget_821EBCD8 : cExposedBaseA, cExposedBaseB { void IsPrimaryFireTooClose(); }; // retail 821EBCD8
struct cExposedTarget_821EBCE0 : cExposedBaseA, cExposedBaseB { void IsPrimaryFireAreaClear(); }; // retail 821EBCE0
struct cExposedTarget_821EBCE8 : cExposedBaseA, cExposedBaseB { void IsPrimaryFirePathClear(); }; // retail 821EBCE8
struct cExposedTarget_82142708 : cExposedBaseA, cExposedBaseB { void IsPrimaryFireBlocked(); }; // retail 82142708
struct cExposedTarget_821EBCF0 : cExposedBaseA, cExposedBaseB { void IsSecondaryFireInRange(); }; // retail 821EBCF0
struct cExposedTarget_821EBCF8 : cExposedBaseA, cExposedBaseB { void IsSecondaryFireTooClose(); }; // retail 821EBCF8
struct cExposedTarget_821EBD00 : cExposedBaseA, cExposedBaseB { void IsSecondaryFireAreaClear(); }; // retail 821EBD00
struct cExposedTarget_821EBD08 : cExposedBaseA, cExposedBaseB { void IsSecondaryFirePathClear(); }; // retail 821EBD08
struct cExposedTarget_821EBD10 : cExposedBaseA, cExposedBaseB { void IsSecondaryFireBlocked(); }; // retail 821EBD10
struct cExposedTarget_821EBD18 : cExposedBaseA, cExposedBaseB { void IsThrowInRange(); }; // retail 821EBD18
struct cExposedTarget_821EBD20 : cExposedBaseA, cExposedBaseB { void IsThrowTooClose(); }; // retail 821EBD20
struct cExposedTarget_821EBD28 : cExposedBaseA, cExposedBaseB { void IsThrowAreaClear(); }; // retail 821EBD28
struct cExposedTarget_821EBD30 : cExposedBaseA, cExposedBaseB { void IsThrowPathClear(); }; // retail 821EBD30
struct cExposedTarget_821EBD38 : cExposedBaseA, cExposedBaseB { void IsThrowBlocked(); }; // retail 821EBD38
struct cExposedTarget_82189C18 : cExposedBaseA, cExposedBaseB { void IsFacingTarget(); }; // retail 82189C18
struct cExposedTarget_821EBD48 : cExposedBaseA, cExposedBaseB { void IsTargetFacingMe(); }; // retail 821EBD48
struct cExposedTarget_82189C20 : cExposedBaseA, cExposedBaseB { void IsTargetAlive(); }; // retail 82189C20
struct cExposedTarget_821EBD50 : cExposedBaseA, cExposedBaseB { void IsTargetDeleted(); }; // retail 821EBD50
struct cExposedTarget_821EBD60 : cExposedBaseA, cExposedBaseB { void LeanOverWall(); }; // retail 821EBD60
struct cExposedTarget_821EBD58 : cExposedBaseA, cExposedBaseB { void HasWeapon(); }; // retail 821EBD58
struct cExposedTarget_821EBCB8 : cExposedBaseA, cExposedBaseB { void CanPickUpTarget(); }; // retail 821EBCB8
struct cExposedTarget_821EBCC0 : cExposedBaseA, cExposedBaseB { void CanCloseAttackTarget(); }; // retail 821EBCC0
struct cExposedTarget_821EBCC8 : cExposedBaseA, cExposedBaseB { void CanEnterTargetVehicle(); }; // retail 821EBCC8
struct cExposedTarget_821F1820 : cExposedBaseA, cExposedBaseB { void CanPrimaryAttackTarget(); }; // retail 821F1820
struct cExposedTarget_821F1860 : cExposedBaseA, cExposedBaseB { void CanSecondaryAttackTarget(); }; // retail 821F1860
struct cExposedTarget_821F18B0 : cExposedBaseA, cExposedBaseB { void CanThrowAttackTarget(); }; // retail 821F18B0
struct cExposedTarget_821F17C0 : cExposedBaseA, cExposedBaseB { void CanLeanOverWall(); }; // retail 821F17C0
struct cExposedTarget_821F1260 : cExposedBaseA, cExposedBaseB { void CanUseVehicle(); }; // retail 821F1260
struct cExposedTarget_821F2230 : cExposedBaseA, cExposedBaseB { void RetDistance(); }; // retail 821F2230
struct cExposedTarget_821EBD68 : cExposedBaseA, cExposedBaseB { void RetLastVisibleTime(); sExposedValue RetRespawnInterval() const; }; // retail 821EBD68
struct cExposedTarget_821F24D8 : cExposedBaseA, cExposedBaseB { void RetInventoryWeapon(); }; // retail 821F24D8
struct cExposedTarget_821F24F0 : cExposedBaseA, cExposedBaseB { void RetAreaWeapon(); }; // retail 821F24F0
struct cExposedTarget_821F2508 : cExposedBaseA, cExposedBaseB { void RetAreaVehicle(); }; // retail 821F2508
struct cExposedTarget_821F2520 : cExposedBaseA, cExposedBaseB { void RetDangerousObject(); }; // retail 821F2520
struct cExposedTarget_821F4D48 : cExposedBaseA, cExposedBaseB { void CalcCombatTargetInfo(); }; // retail 821F4D48
struct cExposedTarget_821F0998 : cExposedBaseA, cExposedBaseB { void CalcAreaWeaponInfo(); }; // retail 821F0998
struct cExposedTarget_821F0E70 : cExposedBaseA, cExposedBaseB { void CalcAreaVehicleInfo(); }; // retail 821F0E70
struct cExposedTarget_821EE168 : cExposedBaseA, cExposedBaseB { void Reveal(); }; // retail 821EE168
struct cExposedTarget_821EBC50 : cExposedBaseA, cExposedBaseB { void OnDetectedTargetPosition(int) const; }; // retail 821EBC50
struct cExposedTarget_821F1AF0 : cExposedBaseA, cExposedBaseB { void SetFlags(); }; // retail 821F1AF0
struct cExposedTarget_821F2070 : cExposedBaseA, cExposedBaseB { void ClearFlags(); }; // retail 821F2070
struct cExposedTarget_821F2210 : cExposedBaseA, cExposedBaseB { void AddReference(); }; // retail 821F2210
struct cExposedTarget_821F2220 : cExposedBaseA, cExposedBaseB { void RemoveReference(); }; // retail 821F2220
struct cExposedTarget_821EBCA0 : cExposedBaseA, cExposedBaseB { sExposedValue RetNumReferences() const; }; // retail 821EBCA0
struct cExposedTarget_821F7EC8 : cExposedBaseA, cExposedBaseB { static void SetNumberOfNPCSlots(int); }; // retail 821F7EC8
struct cExposedTarget_821F7ED8 : cExposedBaseA, cExposedBaseB { static void SetNumberOfSpawnChecksPerFrame(int); }; // retail 821F7ED8
struct cExposedTarget_821F7EE8 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B38C* NewType(int); }; // retail 821F7EE8
struct cExposedTarget_821F7FE0 : cExposedBaseA, cExposedBaseB { static sExposedRet_82082750* DeleteType(int); }; // retail 821F7FE0
struct cExposedTarget_821F8290 : cExposedBaseA, cExposedBaseB { static sExposedRet_82082754* RegisterNewInstance(int, int, int, int); }; // retail 821F8290
struct cExposedTarget_821F8318 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207F5F8* NewInstance(int); }; // retail 821F8318
struct cExposedTarget_821F83E8 : cExposedBaseA, cExposedBaseB { static sExposedRet_82082758* SetHasEnded(int); }; // retail 821F83E8
struct cExposedTarget_821F8CF8 : cExposedBaseA, cExposedBaseB { static sExposedRet_82082760* RetInstanceIndex(int); }; // retail 821F8CF8
struct cExposedTarget_821F7030 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B394* RetNumActiveInstances(); }; // retail 821F7030
struct cExposedTarget_821F7040 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B394* RetNumInstances(); }; // retail 821F7040
struct cExposedTarget_821F7070 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B394* RetNumTypes(); }; // retail 821F7070
struct cExposedTarget_821F91A0 : cExposedBaseA, cExposedBaseB { static void SetGangSlotsMax(int); }; // retail 821F91A0
struct cExposedTarget_821F91B8 : cExposedBaseA, cExposedBaseB { static void RetDoBossAndFinaleCrimeChecks(int); }; // retail 821F91B8
struct cExposedTarget_821FADC8 : cExposedBaseA, cExposedBaseB { void RetID(); }; // retail 821FADC8
struct cExposedTarget_821FADD0 : cExposedBaseA, cExposedBaseB { void RetRange(); }; // retail 821FADD0
struct cExposedTarget_823C7E30 : cExposedBaseA, cExposedBaseB { void RetMaxDotProduct(); void RetTraining(); }; // retail 823C7E30
struct cExposedTarget_821FADD8 : cExposedBaseA, cExposedBaseB { void RetMaxReactingChars(); }; // retail 821FADD8
struct cExposedTarget_821FADE0 : cExposedBaseA, cExposedBaseB { void RetBasicReaction(); }; // retail 821FADE0
struct cExposedTarget_823F7CC8 : cExposedBaseA, cExposedBaseB { void RetBasicReactionProbability(); void RetVehicleQuality(); }; // retail 823F7CC8
struct cExposedTarget_823C7E50 : cExposedBaseA, cExposedBaseB { void RetMinimumDuration(); void RetDrugAvailability(); }; // retail 823C7E50
struct cExposedTarget_823C7E40 : cExposedBaseA, cExposedBaseB { void RetMaximumDuration(); void RetEquipmentAvailability(); }; // retail 823C7E40
struct cExposedTarget_821FADE8 : cExposedBaseA, cExposedBaseB { void RetPriority(); }; // retail 821FADE8
struct cExposedTarget_821FADF0 : cExposedBaseA, cExposedBaseB { sExposedValue IsDangerous() const; }; // retail 821FADF0
struct cExposedTarget_821FAE48 : cExposedBaseA, cExposedBaseB { void SetDangerous(int) const; }; // retail 821FAE48
struct cExposedTarget_821FADF8 : cExposedBaseA, cExposedBaseB { void SetRange(); }; // retail 821FADF8
struct cExposedTarget_821FAE00 : cExposedBaseA, cExposedBaseB { void SetType(int) const; }; // retail 821FAE00
struct cExposedTarget_82573EE0 : cExposedBaseA, cExposedBaseB { void SetMaxDotProduct(); void SetBlendInTime(); void SetTraining(); }; // retail 82573EE0
struct cExposedTarget_821FAE08 : cExposedBaseA, cExposedBaseB { void SetMaxReactingChars(int) const; }; // retail 821FAE08
struct cExposedTarget_821FAE10 : cExposedBaseA, cExposedBaseB { void IncrementReactingCharCount(); }; // retail 821FAE10
struct cExposedTarget_821FAE20 : cExposedBaseA, cExposedBaseB { void DecrementReactingCharCount(); }; // retail 821FAE20
struct cExposedTarget_82516A78 : cExposedBaseA, cExposedBaseB { void IsCharacterInRadius(int, int); }; // retail 82516A78
struct cExposedTarget_821FAE38 : cExposedBaseA, cExposedBaseB { void SetBasicReaction(); }; // retail 821FAE38
struct cExposedTarget_82573EE8 : cExposedBaseA, cExposedBaseB { void SetBasicReactionProbability(); void SetBlendOutTime(); void SetVehicleQuality(); }; // retail 82573EE8
struct cExposedTarget_823C7E48 : cExposedBaseA, cExposedBaseB { void SetMinimumDuration(); void SetDrugAvailability(); }; // retail 823C7E48
struct cExposedTarget_823C7E38 : cExposedBaseA, cExposedBaseB { void SetMaximumDuration(); void SetEquipmentAvailability(); }; // retail 823C7E38
struct cExposedTarget_821FAE40 : cExposedBaseA, cExposedBaseB { void SetPriority(); }; // retail 821FAE40
struct cExposedTarget_821FFB68 : cExposedBaseA, cExposedBaseB { void NewMission(int, int, int); }; // retail 821FFB68
struct cExposedTarget_821FFBE0 : cExposedBaseA, cExposedBaseB { void NewRaceMission(); }; // retail 821FFBE0
struct cExposedTarget_821FFC60 : cExposedBaseA, cExposedBaseB { void NewRooftopRaceMission(int, int, int, int, int); }; // retail 821FFC60
struct cExposedTarget_821FFDE8 : cExposedBaseA, cExposedBaseB { void NewDistributionMission(); }; // retail 821FFDE8
struct cExposedTarget_821FFCE8 : cExposedBaseA, cExposedBaseB { void NewCheckPointMission(int, int, int); }; // retail 821FFCE8
struct cExposedTarget_821FFE68 : cExposedBaseA, cExposedBaseB { void DeleteMission(int) const; }; // retail 821FFE68
struct cExposedTarget_82200048 : cExposedBaseA, cExposedBaseB { void SetPosition(int) const; }; // retail 82200048
struct cExposedTarget_82200040 : cExposedBaseA, cExposedBaseB { void SetRadius(); }; // retail 82200040
struct cExposedTarget_821FE4B8 : cExposedBaseA, cExposedBaseB { void SetHeight(); }; // retail 821FE4B8
struct cExposedTarget_821FE490 : cExposedBaseA, cExposedBaseB { sExposedValue RetNumMissions() const; }; // retail 821FE490
struct cExposedTarget_821FE4E8 : cExposedBaseA, cExposedBaseB { void IsInside(); }; // retail 821FE4E8
struct cExposedTarget_821FE4D0 : cExposedBaseA, cExposedBaseB { void RetHeight(); }; // retail 821FE4D0
struct cExposedTarget_821FFAE0 : cExposedBaseA, cExposedBaseB { sExposedValue IsCompressed() const; }; // retail 821FFAE0
struct cExposedTarget_821FE690 : cExposedBaseA, cExposedBaseB { void RetGangInfo(); }; // retail 821FE690
struct cExposedTarget_8213ACE8 : cExposedBaseA, cExposedBaseB { void RetBossInfo(); }; // retail 8213ACE8
struct cExposedTarget_821FE6A0 : cExposedBaseA, cExposedBaseB { void SetIsMainMission(int) const; }; // retail 821FE6A0
struct cExposedTarget_82201510 : cExposedBaseA, cExposedBaseB { void SetGraphName(int) const; }; // retail 82201510
struct cExposedTarget_822015B0 : cExposedBaseA, cExposedBaseB { void SetGraphAABB(int, int); }; // retail 822015B0
struct cExposedTarget_821FE698 : cExposedBaseA, cExposedBaseB { void SetRespawnInterval(int) const; }; // retail 821FE698
struct cExposedTarget_82201E78 : cExposedBaseA, cExposedBaseB { void AddSpawnInfo(int, int, int); }; // retail 82201E78
struct cExposedTarget_82201F28 : cExposedBaseA, cExposedBaseB { void AddSpawnInfoWithEquipment(); }; // retail 82201F28
struct cExposedTarget_822020D0 : cExposedBaseA, cExposedBaseB { void SetPrimaryEquipment1(); }; // retail 822020D0
struct cExposedTarget_822020E8 : cExposedBaseA, cExposedBaseB { void SetPrimaryEquipment2(); }; // retail 822020E8
struct cExposedTarget_82202100 : cExposedBaseA, cExposedBaseB { void SetSecondaryEquipment(); }; // retail 82202100
struct cExposedTarget_82202008 : cExposedBaseA, cExposedBaseB { void SetSpawnInfoFlag(); }; // retail 82202008
struct cExposedTarget_82202038 : cExposedBaseA, cExposedBaseB { void ClearSpawnInfoFlag(); }; // retail 82202038
struct cExposedTarget_82202068 : cExposedBaseA, cExposedBaseB { void RetSpawnInfoFlag(); }; // retail 82202068
struct cExposedTarget_82201FE0 : cExposedBaseA, cExposedBaseB { sExposedValue RetNumSpawnInfos() const; }; // retail 82201FE0
struct cExposedTarget_822020A0 : cExposedBaseA, cExposedBaseB { void RetObject(int) const; }; // retail 822020A0
struct cExposedTarget_822020B8 : cExposedBaseA, cExposedBaseB { void RetInfo(int) const; }; // retail 822020B8
struct cExposedTarget_82202118 : cExposedBaseA, cExposedBaseB { void IsAltered(int) const; }; // retail 82202118
struct cExposedTarget_82209178 : cExposedBaseA, cExposedBaseB { void ReserveCheckPoints(int) const; }; // retail 82209178
struct cExposedTarget_82213348 : cExposedBaseA, cExposedBaseB { void AddCheckPoint(int) const; }; // retail 82213348
struct cExposedTarget_82208908 : cExposedBaseA, cExposedBaseB { void InitRace(); }; // retail 82208908
struct cExposedTarget_82208A50 : cExposedBaseA, cExposedBaseB { void TermRace(); }; // retail 82208A50
struct cExposedTarget_821FEDE0 : cExposedBaseA, cExposedBaseB { void SetWaitForPlayersDelay(); }; // retail 821FEDE0
struct cExposedTarget_821FEDE8 : cExposedBaseA, cExposedBaseB { void SetCountDownTime(); }; // retail 821FEDE8
struct cExposedTarget_821FEDF0 : cExposedBaseA, cExposedBaseB { void SetTimeOut(); }; // retail 821FEDF0
struct cExposedTarget_8220BEF0 : cExposedBaseA, cExposedBaseB { void SetMinimumAgilityLevel(int) const; }; // retail 8220BEF0
struct cExposedTarget_82209488 : cExposedBaseA, cExposedBaseB { void RetStartingLinePosition(); }; // retail 82209488
struct cExposedTarget_821FEDA0 : cExposedBaseA, cExposedBaseB { void RetWaitForPlayersDelay(); }; // retail 821FEDA0
struct cExposedTarget_821FEDA8 : cExposedBaseA, cExposedBaseB { void RetCountDownTime(); }; // retail 821FEDA8
struct cExposedTarget_821FEDB0 : cExposedBaseA, cExposedBaseB { void RetTimeOut(); }; // retail 821FEDB0
struct cExposedTarget_821FEDD8 : cExposedBaseA, cExposedBaseB { sExposedValue RetMinimumAgilityLevel() const; }; // retail 821FEDD8
struct cExposedTarget_821FEDC8 : cExposedBaseA, cExposedBaseB { void IsAgilityRace(); }; // retail 821FEDC8
struct cExposedTarget_821FEDB8 : cExposedBaseA, cExposedBaseB { void IsRoadRace(); }; // retail 821FEDB8
struct cExposedTarget_821899C8 : cExposedBaseA, cExposedBaseB { void SetAnimID(int) const; }; // retail 821899C8
struct cExposedTarget_821899D0 : cExposedBaseA, cExposedBaseB { void SetLoop(); }; // retail 821899D0
struct cExposedTarget_82213358 : cExposedBaseA, cExposedBaseB { void SetPlayAfterInteruption(); }; // retail 82213358
struct cExposedTarget_821899D8 : cExposedBaseA, cExposedBaseB { void SetBlockInterrupts(); }; // retail 821899D8
struct cExposedTarget_821899E0 : cExposedBaseA, cExposedBaseB { void SetHoldAnimEnd(); }; // retail 821899E0
struct cExposedTarget_821899E8 : cExposedBaseA, cExposedBaseB { void SetBlendOut(); }; // retail 821899E8
struct cExposedTarget_82573E98 : cExposedBaseA, cExposedBaseB { void SetPlayBackRate(); void SetRecruitment(); }; // retail 82573E98
struct cExposedTarget_821899F0 : cExposedBaseA, cExposedBaseB { void SetSync(); }; // retail 821899F0
struct cExposedTarget_821899F8 : cExposedBaseA, cExposedBaseB { void SetPermitControl(); }; // retail 821899F8
struct cExposedTarget_82213798 : cExposedBaseA, cExposedBaseB { void ResetData(); }; // retail 82213798
struct cExposedTarget_8213EF28 : cExposedBaseA, cExposedBaseB { sExposedValue RetHeading() const; }; // retail 8213EF28
struct cExposedTarget_8213EF78 : cExposedBaseA, cExposedBaseB { sExposedValue RetTransform() const; }; // retail 8213EF78
struct cExposedTarget_82298BE0 : cExposedBaseA, cExposedBaseB { void RetIsOnFire(); }; // retail 82298BE0
struct cExposedTarget_82298B50 : cExposedBaseA, cExposedBaseB { sExposedValue RetLODLevel() const; }; // retail 82298B50
struct cExposedTarget_82298B70 : cExposedBaseA, cExposedBaseB { void RetHealth(); }; // retail 82298B70
struct cExposedTarget_8213F018 : cExposedBaseA, cExposedBaseB { void RetFullHealth(); }; // retail 8213F018
struct cExposedTarget_82298B90 : cExposedBaseA, cExposedBaseB { void RetHealthFraction(); }; // retail 82298B90
struct cExposedTarget_82130920 : cExposedBaseA, cExposedBaseB { void RetCharacter(); }; // retail 82130920
struct cExposedTarget_82298C28 : cExposedBaseA, cExposedBaseB { void IsInGodMode(); }; // retail 82298C28
struct cExposedTarget_82298C00 : cExposedBaseA, cExposedBaseB { void SetGodMode(int) const; }; // retail 82298C00
struct cExposedTarget_82189A10 : cExposedBaseA, cExposedBaseB { void HasTarget(); }; // retail 82189A10
struct cExposedTarget_821A0C48 : cExposedBaseA, cExposedBaseB { void RetTarget(); }; // retail 821A0C48
struct cExposedTarget_8213F0D0 : cExposedBaseA, cExposedBaseB { void RetCharacterTarget(); }; // retail 8213F0D0
struct cExposedTarget_82189A68 : cExposedBaseA, cExposedBaseB { void RetObjectTarget(); }; // retail 82189A68
struct cExposedTarget_82189A90 : cExposedBaseA, cExposedBaseB { void RetCombatTarget(); }; // retail 82189A90
struct cExposedTarget_82298C48 : cExposedBaseA, cExposedBaseB { void RetVehicleTarget(); }; // retail 82298C48
struct cExposedTarget_8213F048 : cExposedBaseA, cExposedBaseB { void IsCrouching(); }; // retail 8213F048
struct cExposedTarget_82130958 : cExposedBaseA, cExposedBaseB { void RetVehicle(); }; // retail 82130958
struct cExposedTarget_82130938 : cExposedBaseA, cExposedBaseB { void IsInVehicle(); }; // retail 82130938
struct cExposedTarget_8213F138 : cExposedBaseA, cExposedBaseB { void IsVehicleDriver(); }; // retail 8213F138
struct cExposedTarget_821FAC20 : cExposedBaseA, cExposedBaseB { void IsVehiclePassenger(); }; // retail 821FAC20
struct cExposedTarget_821A0C70 : cExposedBaseA, cExposedBaseB { void RetVehicleSeatID(); }; // retail 821A0C70
struct cExposedTarget_822B7570 : cExposedBaseA, cExposedBaseB { void IsEnemy(); }; // retail 822B7570
struct cExposedTarget_822B75C0 : cExposedBaseA, cExposedBaseB { void IsFriend(); }; // retail 822B75C0
struct cExposedTarget_822B7610 : cExposedBaseA, cExposedBaseB { void RetRelationship(int) const; }; // retail 822B7610
struct cExposedTarget_82298C70 : cExposedBaseA, cExposedBaseB { void RetEquipmentOfType(); }; // retail 82298C70
struct cExposedTarget_821EBB20 : cExposedBaseA, cExposedBaseB { void RetEquipmentFromPosition(); }; // retail 821EBB20
struct cExposedTarget_821EBB60 : cExposedBaseA, cExposedBaseB { void RetInventorySize(); }; // retail 821EBB60
struct cExposedTarget_8213F0F8 : cExposedBaseA, cExposedBaseB { void RetCurrentPrimaryEquipment(); }; // retail 8213F0F8
struct cExposedTarget_821EBB40 : cExposedBaseA, cExposedBaseB { void RetCurrentSecondaryEquipment(); }; // retail 821EBB40
struct cExposedTarget_8213F070 : cExposedBaseA, cExposedBaseB { void RetCarriedObject(); }; // retail 8213F070
struct cExposedTarget_8213F090 : cExposedBaseA, cExposedBaseB { void CanCarryThisObject(int) const; }; // retail 8213F090
struct cExposedTarget_822B7408 : cExposedBaseA, cExposedBaseB { void IsCurrentPrimaryEquipmentEquiped(); }; // retail 822B7408
struct cExposedTarget_8213F118 : cExposedBaseA, cExposedBaseB { void IsCurrentSecondaryEquipmentEquiped(); }; // retail 8213F118
struct cExposedTarget_82298CF0 : cExposedBaseA, cExposedBaseB { void IsEquipmentTypeInInventory(int) const; }; // retail 82298CF0
struct cExposedTarget_82189AB8 : cExposedBaseA, cExposedBaseB { void IsEquipmentInInventory(int) const; }; // retail 82189AB8
struct cExposedTarget_82298C90 : cExposedBaseA, cExposedBaseB { void AddDefaultEquipmentByName(int, int); }; // retail 82298C90
struct cExposedTarget_8213F178 : cExposedBaseA, cExposedBaseB { void RetTeamSide(); }; // retail 8213F178
struct cExposedTarget_82358010 : cExposedBaseA, cExposedBaseB { void RetAIAccuracyCone(); }; // retail 82358010
struct cExposedTarget_82358018 : cExposedBaseA, cExposedBaseB { void RetAIInitialAccuracyCone(); }; // retail 82358018
struct cExposedTarget_82358020 : cExposedBaseA, cExposedBaseB { void RetAIPathClearCone(); }; // retail 82358020
struct cExposedTarget_82358028 : cExposedBaseA, cExposedBaseB { void RetAINumberOfShotsToFullAccuracy(); }; // retail 82358028
struct cExposedTarget_82358030 : cExposedBaseA, cExposedBaseB { void RetNumberOfShotsTaken(); }; // retail 82358030
struct cExposedTarget_823615F8 : cExposedBaseA, cExposedBaseB { void SetAIAccuracyCone(); }; // retail 823615F8
struct cExposedTarget_82361600 : cExposedBaseA, cExposedBaseB { void SetAIInitialAccuracyCone(); }; // retail 82361600
struct cExposedTarget_82361608 : cExposedBaseA, cExposedBaseB { void SetAIPathClearCone(); }; // retail 82361608
struct cExposedTarget_82361610 : cExposedBaseA, cExposedBaseB { void SetAINumberOfShotsToFullAccuracy(int) const; }; // retail 82361610
struct cExposedTarget_82361618 : cExposedBaseA, cExposedBaseB { void RevertAIAccuracyCone(); }; // retail 82361618
struct cExposedTarget_82361628 : cExposedBaseA, cExposedBaseB { void RevertAIInitialAccuracyCone(); }; // retail 82361628
struct cExposedTarget_82361638 : cExposedBaseA, cExposedBaseB { void RevertAIPathClearCone(); }; // retail 82361638
struct cExposedTarget_82361648 : cExposedBaseA, cExposedBaseB { void RevertAINumberOfShotsToFullAccuracy(); }; // retail 82361648
struct cExposedTarget_82361658 : cExposedBaseA, cExposedBaseB { void ResetNumberOfShotsTaken(); }; // retail 82361658
struct cExposedTarget_82142870 : cExposedBaseA, cExposedBaseB { void RetID(); }; // retail 82142870
struct cExposedTarget_823C9EB0 : cExposedBaseA, cExposedBaseB { void IsEnemy(); }; // retail 823C9EB0
struct cExposedTarget_823C9EF8 : cExposedBaseA, cExposedBaseB { void IsFriend(); }; // retail 823C9EF8
struct cExposedTarget_823C9F40 : cExposedBaseA, cExposedBaseB { void RetRelationship(int) const; }; // retail 823C9F40
struct cExposedTarget_823C9F68 : cExposedBaseA, cExposedBaseB { void SetGangRelationship(int, int); }; // retail 823C9F68
struct cExposedTarget_823C7E60 : cExposedBaseA, cExposedBaseB { void RetIntelligence(); }; // retail 823C7E60
struct cExposedTarget_823C7E58 : cExposedBaseA, cExposedBaseB { void SetIntelligence(); }; // retail 823C7E58
struct cExposedTarget_823CA158 : cExposedBaseA, cExposedBaseB { void IsInControl(int) const; }; // retail 823CA158
struct cExposedTarget_823C7F38 : cExposedBaseA, cExposedBaseB { sExposedValue IsIntroVideoPlayed() const; }; // retail 823C7F38
struct cExposedTarget_823C7F40 : cExposedBaseA, cExposedBaseB { void IsFinaleMissionCompleted(); }; // retail 823C7F40
struct cExposedTarget_823C7E88 : cExposedBaseA, cExposedBaseB { void SetIntroVideo(); }; // retail 823C7E88
struct cExposedTarget_823C7EE0 : cExposedBaseA, cExposedBaseB { void SetOutroVideo(); }; // retail 823C7EE0
struct cExposedTarget_823C7DD8 : cExposedBaseA, cExposedBaseB { void SetName(); }; // retail 823C7DD8
struct cExposedTarget_82A03D00 : cExposedBaseA, cExposedBaseB { void SetMaxEnforcerRating(); }; // retail 82A03D00
struct cExposedTarget_823C7E68 : cExposedBaseA, cExposedBaseB { void SetEnforcerIdleDecrementTime(); }; // retail 823C7E68
struct cExposedTarget_823C7E70 : cExposedBaseA, cExposedBaseB { void SetEnforcerActiveDecrementTime(); }; // retail 823C7E70
struct cExposedTarget_823C7E78 : cExposedBaseA, cExposedBaseB { void SetEnforcerInvulnerableTime(); }; // retail 823C7E78
struct cExposedTarget_823C7E80 : cExposedBaseA, cExposedBaseB { void SetEnforcerIdleDecrementWaitTime(); }; // retail 823C7E80
struct cExposedTarget_823C7F48 : cExposedBaseA, cExposedBaseB { void RetEnforcerLevel(int) const; }; // retail 823C7F48
struct cExposedTarget_823CA4B0 : cExposedBaseA, cExposedBaseB { void RetEnforcerLevelForGang(int) const; }; // retail 823CA4B0
struct cExposedTarget_823CA7F0 : cExposedBaseA, cExposedBaseB { void SetTargetScalars(int) const; }; // retail 823CA7F0
struct cExposedTarget_823CA3E0 : cExposedBaseA, cExposedBaseB { void GetAllBossesDead(); }; // retail 823CA3E0
struct cExposedTarget_823CA408 : cExposedBaseA, cExposedBaseB { void GetAnyBossesDead(); }; // retail 823CA408
struct cExposedTarget_823C9F80 : cExposedBaseA, cExposedBaseB { void OnFinaleMissionCompleted(); }; // retail 823C9F80
struct cExposedTarget_823CA810 : cExposedBaseA, cExposedBaseB { void AddCivCharacterType(); }; // retail 823CA810
struct cExposedTarget_823CA898 : cExposedBaseA, cExposedBaseB { void AddCivVehicleType(); }; // retail 823CA898
struct cExposedTarget_823CA8F0 : cExposedBaseA, cExposedBaseB { void AddCivVehicleOccupantType(); }; // retail 823CA8F0
struct cExposedTarget_823CAC10 : cExposedBaseA, cExposedBaseB { void SetupEnforcerVehicle(); }; // retail 823CAC10
struct cExposedTarget_823CAAA0 : cExposedBaseA, cExposedBaseB { void SetupEnforcerPedestrian(); }; // retail 823CAAA0
struct cExposedTarget_823CAA10 : cExposedBaseA, cExposedBaseB { void AddEnfVehicleOccupantType(); }; // retail 823CAA10
struct cExposedTarget_823CAA50 : cExposedBaseA, cExposedBaseB { void AddAllEnfCharsAsOccupants(int) const; }; // retail 823CAA50
struct cExposedTarget_823CA9B8 : cExposedBaseA, cExposedBaseB { void AddEnfVehicleType(); }; // retail 823CA9B8
struct cExposedTarget_823CA930 : cExposedBaseA, cExposedBaseB { void AddEnfCharacterType(); }; // retail 823CA930
struct cExposedTarget_823CAD88 : cExposedBaseA, cExposedBaseB { void ClearPopData(); }; // retail 823CAD88
struct cExposedTarget_823CA498 : cExposedBaseA, cExposedBaseB { void SetEnforcerRatingForLevel(int, int); }; // retail 823CA498
struct cExposedTarget_823CA510 : cExposedBaseA, cExposedBaseB { void RetHighestEnforcerLevel(); }; // retail 823CA510
struct cExposedTarget_823C7F58 : cExposedBaseA, cExposedBaseB { void SetUseEnforcerLevelZero(int) const; }; // retail 823C7F58
struct cExposedTarget_823C7D20 : cExposedBaseA, cExposedBaseB { void IsIntroVideoPlayed(); }; // retail 823C7D20
struct cExposedTarget_824F2E38 : cExposedBaseA, cExposedBaseB { void IsDead(); }; // retail 824F2E38
struct cExposedTarget_823C7D18 : cExposedBaseA, cExposedBaseB { void RetIntroVideo(); }; // retail 823C7D18
struct cExposedTarget_823CC0E8 : cExposedBaseA, cExposedBaseB { void RetOutroVideo(); }; // retail 823CC0E8
struct cExposedTarget_823C7C60 : cExposedBaseA, cExposedBaseB { void SetName(); }; // retail 823C7C60
struct cExposedTarget_823C7C40 : cExposedBaseA, cExposedBaseB { void RetNameScript(); }; // retail 823C7C40
struct cExposedTarget_823CC8A0 : cExposedBaseA, cExposedBaseB { void SetGang(int) const; }; // retail 823CC8A0
struct cExposedTarget_823C7CB8 : cExposedBaseA, cExposedBaseB { void SetIntroVideo(); }; // retail 823C7CB8
struct cExposedTarget_823CC090 : cExposedBaseA, cExposedBaseB { void SetOutroVideo(); }; // retail 823CC090
struct cExposedTarget_823C7D10 : cExposedBaseA, cExposedBaseB { void SetMissionDifficulty(int) const; }; // retail 823C7D10
struct cExposedTarget_823CC878 : cExposedBaseA, cExposedBaseB { void SetPosition(int) const; }; // retail 823CC878
struct cExposedTarget_823CB908 : cExposedBaseA, cExposedBaseB { void OnGuardAlerted(); }; // retail 823CB908
struct cExposedTarget_823CB900 : cExposedBaseA, cExposedBaseB { void OnAlerted(); }; // retail 823CB900
struct cExposedTarget_823CBA98 : cExposedBaseA, cExposedBaseB { void OnKilled(); }; // retail 823CBA98
struct cExposedTarget_823CD740 : cExposedBaseA, cExposedBaseB { static sExposedRet_82083DB8* RetGangManager(); }; // retail 823CD740
struct cExposedTarget_823CD4A0 : cExposedBaseA, cExposedBaseB { void RetBossInfoByName(int) const; }; // retail 823CD4A0
struct cExposedTarget_823CD598 : cExposedBaseA, cExposedBaseB { void RetNearestBossInfo(int, int); }; // retail 823CD598
struct cExposedTarget_823C6728 : cExposedBaseA, cExposedBaseB { void RetNumBosses(); }; // retail 823C6728
struct cExposedTarget_823CD3F0 : cExposedBaseA, cExposedBaseB { void RetGangInfoByID(int) const; }; // retail 823CD3F0
struct cExposedTarget_823CD400 : cExposedBaseA, cExposedBaseB { void RetGangInfoByName(int) const; }; // retail 823CD400
struct cExposedTarget_823CD750 : cExposedBaseA, cExposedBaseB { void RetGangInControl(int) const; }; // retail 823CD750
struct cExposedTarget_821ABE40 : cExposedBaseA, cExposedBaseB { void RetNumGangs(); }; // retail 821ABE40
struct cExposedTarget_8247FF18 : cExposedBaseA, cExposedBaseB { sExposedValue RetIsOnFire() const; }; // retail 8247FF18
struct cExposedTarget_8247FF20 : cExposedBaseA, cExposedBaseB { sExposedValue RetMass() const; }; // retail 8247FF20
struct cExposedTarget_824877A0 : cExposedBaseA, cExposedBaseB { void CanAttackTarget(); }; // retail 824877A0
struct cExposedTarget_82487500 : cExposedBaseA, cExposedBaseB { void IsTargetInRange(); }; // retail 82487500
struct cExposedTarget_82487578 : cExposedBaseA, cExposedBaseB { void IsTargetTooClose(); }; // retail 82487578
struct cExposedTarget_824875F0 : cExposedBaseA, cExposedBaseB { void IsTargetAreaClear(); }; // retail 824875F0
struct cExposedTarget_82487668 : cExposedBaseA, cExposedBaseB { void IsTargetPathClear(); }; // retail 82487668
struct cExposedTarget_824876E0 : cExposedBaseA, cExposedBaseB { void IsTargetBlocked(); }; // retail 824876E0
struct cExposedTarget_82130900 : cExposedBaseA, cExposedBaseB { void RetPtrDriver(); }; // retail 82130900
struct cExposedTarget_824D8158 : cExposedBaseA, cExposedBaseB { void RetNumberOfSeats(); }; // retail 824D8158
struct cExposedTarget_824D99B0 : cExposedBaseA, cExposedBaseB { void IsSeatOccupied(int) const; }; // retail 824D99B0
struct cExposedTarget_824F2030 : cExposedBaseA, cExposedBaseB { void IsVehicleOccupied(); }; // retail 824F2030
struct cExposedTarget_824F2188 : cExposedBaseA, cExposedBaseB { void RetNumberOfOccupants(); }; // retail 824F2188
struct cExposedTarget_824F1ED0 : cExposedBaseA, cExposedBaseB { void RetFirstAvailableSeat(); }; // retail 824F1ED0
struct cExposedTarget_824D8118 : cExposedBaseA, cExposedBaseB { void RetPtrPassenger(int) const; }; // retail 824D8118
struct cExposedTarget_824F1FB8 : cExposedBaseA, cExposedBaseB { void RetFwdMPH(); }; // retail 824F1FB8
struct cExposedTarget_824DD920 : cExposedBaseA, cExposedBaseB { void Detonate(int) const; }; // retail 824DD920
struct cExposedTarget_82480188 : cExposedBaseA, cExposedBaseB { void SetIsBeingHiJackedByAI(); }; // retail 82480188
struct cExposedTarget_8213EE38 : cExposedBaseA, cExposedBaseB { void RetIsBeingHiJackedByAI(); }; // retail 8213EE38
struct cExposedTarget_824F2068 : cExposedBaseA, cExposedBaseB { void AllTyresInflated(); }; // retail 824F2068
struct cExposedTarget_824F1F08 : cExposedBaseA, cExposedBaseB { void IsTyreInflated(int) const; }; // retail 824F1F08
struct cExposedTarget_824F20A0 : cExposedBaseA, cExposedBaseB { void IsAPoliceVehicle(); }; // retail 824F20A0
struct cExposedTarget_824F21D0 : cExposedBaseA, cExposedBaseB { void ActivatePoliceLights(); }; // retail 824F21D0
struct cExposedTarget_8236B7E0 : cExposedBaseA, cExposedBaseB { void ActivatePoliceSiren(); }; // retail 8236B7E0
struct cExposedTarget_824D9660 : cExposedBaseA, cExposedBaseB { void RetGetClearPosition(int, int); }; // retail 824D9660
struct cExposedTarget_82504328 : cExposedBaseA, cExposedBaseB { static sExposedRet_8207B394* RetPlayerCount(); }; // retail 82504328
struct cExposedTarget_825042B0 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetFirstPlayer(); }; // retail 825042B0
struct cExposedTarget_82130998 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetSecondPlayer(); }; // retail 82130998
struct cExposedTarget_82130978 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetLocalPlayer(); }; // retail 82130978
struct cExposedTarget_82130988 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetRemotePlayer(); }; // retail 82130988
struct cExposedTarget_825042D8 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C8* RetPlayerByIndex(int); }; // retail 825042D8
struct cExposedTarget_824F2DF0 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3CC* RetPlayerNearestToPosition(int); }; // retail 824F2DF0
struct cExposedTarget_82504348 : cExposedBaseA, cExposedBaseB { void SetAIActive(); }; // retail 82504348
struct cExposedTarget_82504938 : cExposedBaseA, cExposedBaseB { void IsAIActive(); }; // retail 82504938
struct cExposedTarget_82504358 : cExposedBaseA, cExposedBaseB { void SetAITargeting(); }; // retail 82504358
struct cExposedTarget_825043D8 : cExposedBaseA, cExposedBaseB { void IsAITargeting(); }; // retail 825043D8
struct cExposedTarget_825044D8 : cExposedBaseA, cExposedBaseB { void SetAutomaticAIBreakout(int, int); }; // retail 825044D8
struct cExposedTarget_825044E8 : cExposedBaseA, cExposedBaseB { void IsAutomaticAIBreakout(); }; // retail 825044E8
struct cExposedTarget_825044F0 : cExposedBaseA, cExposedBaseB { void RetAutomaticAIBreakoutFlags(); }; // retail 825044F0
struct cExposedTarget_825044F8 : cExposedBaseA, cExposedBaseB { void GatherNearestObjects(int, int); }; // retail 825044F8
struct cExposedTarget_825048B8 : cExposedBaseA, cExposedBaseB { void RetGatheredNearestObject(int) const; }; // retail 825048B8
struct cExposedTarget_82504180 : cExposedBaseA, cExposedBaseB { void RetCameraPtr(); }; // retail 82504180
struct cExposedTarget_822642E8 : cExposedBaseA, cExposedBaseB { static sExposedRet_820BC3C4* RetTimeOfDayManager(); }; // retail 822642E8
struct cExposedTarget_82566D00 : cExposedBaseA, cExposedBaseB { void SetPhase(); }; // retail 82566D00
struct cExposedTarget_822642F8 : cExposedBaseA, cExposedBaseB { void RetPhase(); }; // retail 822642F8
struct cExposedTarget_82566E18 : cExposedBaseA, cExposedBaseB { void StepPhase(); }; // retail 82566E18
struct cExposedTarget_82566CB0 : cExposedBaseA, cExposedBaseB { void SetPeriod(); }; // retail 82566CB0
struct cExposedTarget_82565210 : cExposedBaseA, cExposedBaseB { void RetPeriod(); }; // retail 82565210
struct cExposedTarget_82565218 : cExposedBaseA, cExposedBaseB { void Pause(int) const; }; // retail 82565218
struct cExposedTarget_82565230 : cExposedBaseA, cExposedBaseB { void UnPause(); }; // retail 82565230
struct cExposedTarget_82565240 : cExposedBaseA, cExposedBaseB { void IsPaused(); }; // retail 82565240
struct cExposedTarget_823A4170 : cExposedBaseA, cExposedBaseB { void IsDayTime(); }; // retail 823A4170
struct cExposedTarget_823A41A0 : cExposedBaseA, cExposedBaseB { void IsNightTime(); }; // retail 823A41A0
struct cExposedTarget_82567018 : cExposedBaseA, cExposedBaseB { void AddTimeOfDayEvent(int, int, int); }; // retail 82567018
struct cExposedTarget_825670C8 : cExposedBaseA, cExposedBaseB { void RemoveTimeOfDayEvent(int) const; }; // retail 825670C8
struct cExposedTarget_82567160 : cExposedBaseA, cExposedBaseB { void RetTimeOfDayEvent(int) const; }; // retail 82567160
