// z:\rtw\depts\prog\libraries\shared\ai\Team/cMemberInfo.h (part)
// What a cTeam keeps per member (class ID 1023, size 0x48, base cScriptHost). Only the entity pointer is
// modelled (cTeam's accessors read it at +0x1C); the rest is filler until the constructor is decompiled.
#ifndef CMEMBERINFO_H
#define CMEMBERINFO_H

#include "script/cScriptHost.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"
#include "cEnemyInfo.h"

class cMemberInfo : public cScriptHost
{
public:
    // retail 8216B910. Builds the class descriptor on first use: class ID 1023, size 0x48.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8216A868 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8216A878 (non-virtual here)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 8216A8E8
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAB080 PROVISIONAL name. Declared only.

    cMemberInfo(class cTeam* pTeam, cGameBase* pEntity); // retail 8216BB80

    // Script-exposed accessors (names from the registration 8216B9B8; all inlined, no .pdata).
    cGameBase* RetMember() { return m_pEntity; }                                        // retail 82149148 (shared with cEnemyInfo::RetEnemy)
    cEnemyInfo* RetAssignedEnemyInfo() { return m_pAssignedEnemy; }                    // retail 8216A8F8
    void SetAssignedEnemyInfo(cEnemyInfo* pInfo) { m_pAssignedEnemy = pInfo; }          // retail 8216A900
    bool IsRemoved() { return m_bRemoved; }                                             // retail 8216A908
    cEnemyInfo* RetDesiredAssignedEnemyInfo() { return m_pDesiredAssignedEnemy; }      // retail 824708E8 (shared)
    void SetDesiredAssignedEnemyInfo(cEnemyInfo* pInfo) { m_pDesiredAssignedEnemy = pInfo; } // retail 8216A910

    // retail 8216BEA0, PROVISIONAL name (cTeam::AddEnemyWithPosition and OnTeamMemberAdded's 8216BB80 run it): the
    // member starts tracking the enemy at its last known position with visibility checks.
    __declspec(noinline) void OnEnemyAdded(cEnemyInfo* pEnemyInfo); // retail keeps it out of line
    // retail 8216BF20, PROVISIONAL name (cTeam's OnEnemyRemoved 8216EEE0 and the destructor 8216BD30 run it):
    // forgets the enemy as (desired) assignment and drops the visibility check and reference taken by OnEnemyAdded.
    void OnEnemyRemoved(cEnemyInfo* pEnemyInfo);

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x1C PROVISIONAL name
    // cTeam::UnassignAllEnemies 8216F470 clears both.
    cEnemyInfo* m_pAssignedEnemy;        // +0x2C PROVISIONAL name (accessor names above)
    cEnemyInfo* m_pDesiredAssignedEnemy; // +0x30 PROVISIONAL name
    class cTeam* m_pTeam;                // +0x34 PROVISIONAL name
    bool m_bRemoved;                     // +0x38 PROVISIONAL name
    unsigned char m_Unknown39[0x40 - 0x39];
    double m_dAssignmentScore;           // +0x40 PROVISIONAL name: cTeam::AssignMembersToEnemies' member score (8216F968)
};

#endif // CMEMBERINFO_H
