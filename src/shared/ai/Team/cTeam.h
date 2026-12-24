// z:\rtw\depts\prog\libraries\shared\ai\Team/cTeam.h (part)
// cTeam: a script-visible AI team (class ID 1024, size 0xD0, base cScriptHost). Method names are the ones retail's
// script exposure 8216C098 registers; member names are PROVISIONAL unless noted. Layout from the constructor
// 8216D0D0, the destructor 8216D218 and the accessors.
#ifndef CTEAM_H
#define CTEAM_H

#include "script/cScriptHost.h"
#include "fundamental/cString.h"
#include "fundamental/cVectorip.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"
#include "cMemberInfo.h"
#include "cEnemyInfo.h"
#include "ai/targeting/AiTargetingScalars.h"

class cCharacterEntityIF;

class cTeam : public cScriptHost
{
public:
    enum { kMaxMembers = 8, kMaxEnemies = 8 };

    // retail 8216BFF0. Builds the class descriptor on first use: class ID 1024, size 0xD0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82148FC8 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82148FD8 (non-virtual here)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 82149048
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAB0A4 PROVISIONAL name. Declared only.

    // retail 8216D0D0 (called by cTeamManager 82171288); nSideIndex picks the team's targeting scalar set.
    cTeam(const char* pName, int nTeamSide, bool bDestroyWhenEmpty, int nSideIndex);
    virtual ~cTeam(); // retail 8216D218 (deleting 8216D1B0)

    // +0x0C retail 8216DE30: the average of the members' Virtual_B8 (RetCentre) positions, w = 1.
    virtual Fun_Runtime::Vec3 RetScriptPosition() const;
    virtual const char* RetName() const { return m_sName.c_str(); } // +0x10 retail 82149058 (no .pdata)

    // retail 8216D9A8: true when any member can see pEntity (CanSee 82155BB8).
    bool IsEnemy(cCharacterEntityIF* pEntity);        // retail 8216D8B0 (script)
    bool IsFriend(cCharacterEntityIF* pEntity);       // retail 8216D910 (script)
    int RetRelationship(cCharacterEntityIF* pEntity); // retail 8216D970 (script)
    cCharacterEntityIF* RetClosestEnemyWithStatus(int nStatus, Fun_Runtime::Vec3 vPosition); // retail 8216E638 (script)
    cCharacterEntityIF* RetClosestEnemyToPosition(Fun_Runtime::Vec3 vPosition);              // retail 8216E6D0 (script)
    char* RetVehicle();                               // retail 8216DB70 (script)
    bool IsAnyoneInVehicle();                         // retail 8216DBE8 (script)
    bool IsEveryoneInVehicle();                       // retail 8216DC50 (script)
    cCharacterEntityIF* RetDriver();                  // retail 8216DCD8 (script)
    bool IsVisible(cCharacterEntityIF* pEntity);
    // retail 8216DD58: how many members can see pEntity.
    int RetNumberOfMembersWhoCanSeeEntity(cCharacterEntityIF* pEntity);
    float RecallDamageCaused(cGameBase* pAttacker); // retail 8216DA28
    bool IsAnyoneWithinActivityVolume();             // retail 8216DAC8
    cMemberInfo* AddEntity(cGameBase* pEntity);  // retail 8216D2E8
    void RemoveEntity(cGameBase* pEntity);           // retail 8216D500
    cGameBase* RetMember(int nIndex);                // retail 8216E770
    int RetNumberOfMembersAssignedToEnemy(cGameBase* pEnemy); // retail 8216DDD8 (no .pdata)
    // retail 8216DF90 (no .pdata): squared distances to each member's RetScriptPosition.
    cGameBase* RetClosestMemberToPosition(Fun_Runtime::Vec3 vPosition);
    // retail 8216E058 (no .pdata): as above, skipping members assigned to a live enemy.
    cGameBase* RetClosestUnassignedMember(Fun_Runtime::Vec3 vPosition);
    cGameBase* RetMemberWithName(const char* pName); // retail 8216E798 (no .pdata)
    cMemberInfo* RetMemberInfo(int nIndex);      // retail 8216F410 (no .pdata)
    void ClearMemberList();                          // retail 8216D7A8
    bool IsEntityMemberOfTeam(cGameBase* pEntity);   // retail 8216D820
    cGameBase* RetLeader();                          // retail 8216E840 (no .pdata)
    void SetLeader(cGameBase* pEntity);              // retail 8216E910
    cGameBase* RetLeaderOrRandomTeamMember();        // retail 8216E868 (no .pdata)
    cGameBase* RetRandomTeamMember();                // retail 8216E890 (no .pdata)
    void RemoveEnemy(cGameBase* pEntity);            // retail 8216EEE0
    cGameBase* RetEnemy(int nIndex);                 // retail 8216F388 (no .pdata)
    cEnemyInfo* RetEnemyInfo(int nIndex);       // retail 8216F3B0 (no .pdata)
    void ClearEnemyList();                           // retail 8216F1B0
    int RetNumberOfMembers();                        // retail 8216E758 (no .pdata)
    cGameBase* RetBestEnemy(int nStatus, unsigned int nMaxAssigned, float fRadius, Fun_Runtime::Vec3 vPosition); // retail 8216E148
    cGameBase* RetBestEnemyDispersed(int nStatus, unsigned int nMaxAssigned, unsigned int nDispersed, float fRadius, Fun_Runtime::Vec3 vPosition); // retail 8216E240
    cGameBase* RetBestEnemyRandDispersed(int nStatus, unsigned int nMaxAssigned, int nMinDispersed, int nMaxDispersed, float fRadius, Fun_Runtime::Vec3 vPosition); // retail 8216E3C8
    // retail 8216E598 (never inlined in retail; our LTCG would inline it into RetHighestPriorityEnemyStatus).
    __declspec(noinline) cEnemyInfo* RetHighestPriorityEnemyInfo();
    int RetHighestPriorityEnemyStatus();             // retail 8216E5F8
    int RetNumberOfEnemies();                        // retail 8216F228
    int RetNumberOfEnemiesWithStatus(int nStatus);   // retail 8216F240 (no .pdata)
    float RetTotalDamageToEnemiesInflictedBy(cGameBase* pAttacker); // retail 8216F278
    __declspec(noinline) bool IsInEnemyList(cGameBase* pEntity); // retail 8216F338 (no .pdata; never inlined in retail)
    cEnemyInfo* FindEnemyInfo(cGameBase* pEntity);   // retail 8216F3C0 (no .pdata)
    // retail 8216E9A0: re-rates a known enemy, otherwise adds it at its script position.
    cEnemyInfo* AddEnemy(cGameBase* pEntity, int nStatus);
    cEnemyInfo* AddEnemyWithPosition(cGameBase* pEntity, Fun_Runtime::Vec3 vPosition, unsigned int nStatus); // retail 8216EA30
    cMemberInfo* FindMemberInfo(cGameBase* pEntity); // retail 8216F420 (no .pdata)
    cEnemyInfo* Unknown8216F4A8(unsigned int nStatus); // retail 8216F4A8 (no .pdata) PROVISIONAL name: first enemy with this status
    void UnassignAllEnemies();                       // retail 8216F470 (no .pdata)
    // retail 8216F568, PROVISIONAL name: scores each enemy (RetTargetPriority) into cEnemyInfo::m_fPriority and
    // sorts m_Enemies highest first, unless m_bUnknownBE says they are already sorted.
    void SortEnemiesByPriority();
    void EvaluateEnemies();                          // retail 8216F520
    // retail 8216F708, PROVISIONAL name: shares the members out over the enemies by score into
    // cEnemyInfo::m_nMembersPerEnemy.
    void CalculateMembersPerEnemy();
    // retail 8216FA90, PROVISIONAL name: rebalances members over the enemies into m_pDesiredAssignedEnemy.
    void AssignMembersToEnemies();
    // retail 8216F968, PROVISIONAL name: AssignMembersToEnemies' score for giving pMemberInfo pEnemyInfo.
    float RetAssignmentScore(cMemberInfo* pMemberInfo, cEnemyInfo* pEnemyInfo);
    void Destroy() { m_bDestroy = true; }            // retail 82149078 (no .pdata)
    bool IsSetToBeDestroyed() { return m_bDestroy; } // retail 82149088 (no .pdata)
    void SetDestroyWhenEmpty(bool bDestroyWhenEmpty); // retail 8216F4E8 (no .pdata)
    bool IsSetToBeDestroyedWhenEmpty() { return m_bDestroyWhenEmpty; }             // retail 82149090 (no .pdata)
    // retail 8216FF58 (name from retail strings; not decompiled): CanAddEnemy's answer when the enemy list is full.
    bool CanReplaceEnemy(cGameBase* pEntity, int nStatus);
    // retail 82170068 (name from retail strings): whether pEntity may be added (or re-rated) as an enemy with status
    // nStatus, judged by the team's targeting scalars.
    bool CanAddEnemy(cGameBase* pEntity, unsigned int nStatus);
    // retail 82170190, 821702E8, 82170410, 82170538 (names from the script method strings): pNPC reports about
    // pEntity at vecPosition; calls the script method of the same name and posts the matching event.
    void OnNPCInFriendlyFire(cGameBase* pNPC, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    void OnNPCHeardSuspiciousSound(cGameBase* pNPC, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    void OnNPCAttacked(cGameBase* pNPC, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    void OnNPCDetectedEnemy(cGameBase* pNPC, cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    void SetOwnedVehicle(cGameBase* pVehicle);       // retail 82170660 (script name)
    void AcquireOwnedVehicle(cGameBase* pVehicle);   // retail 821706E0 PROVISIONAL name
    void ReleaseOwnedVehicle();                      // retail 82170838 PROVISIONAL name
    cGameBase* RetOwnedVehicle() { return m_pOwnedVehicle; }                      // retail 82149098 (no .pdata)
    bool RetStatusChangedSinceEvaluateEnemies() { return m_bStatusChangedSinceEvaluateEnemies; } // retail 821490B0

    int m_nTeamSide;                                          // +0x1C PROVISIONAL name: AddEntity hands it to the entity
    Fun_Runtime::cStringc m_sName;                            // +0x20
    Fun_Runtime::cVectorip<cMemberInfo*, kMaxMembers> m_Members; // +0x40
    Fun_Runtime::cVectorip<cEnemyInfo*, kMaxEnemies> m_Enemies; // +0x70
    cMemberInfo* m_pLeader;                               // +0xA0
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pOwnedVehicle; // +0xA4
    cAIEventSubscription* m_pVehicleDamageSubscription;       // +0xB4 PROVISIONAL name: AIE_DAMAGE_TAKEN on the vehicle
    cAIEventSubscription* m_pVehiclePickedUpSubscription;     // +0xB8 PROVISIONAL name: AIE_VEHICLE_PICKED_UP on it
    bool m_bDestroy;                                          // +0xBC
    bool m_bDestroyWhenEmpty;                                 // +0xBD constructor argument
    bool m_bUnknownBE;                                        // +0xBE
    sAITargetingScalarSet* m_pSideInfo;                       // +0xC0 PROVISIONAL: a 0x19C-byte record in the array at 82DE23B4+0x20
    unsigned int m_nUnknownC4;                                // +0xC4
    bool m_bStatusChangedSinceEvaluateEnemies;                // +0xC8
};

#endif // CTEAM_H
