// z:\rtw\depts\prog\libraries\shared\ai\Team/cEnemyInfo.h (part)
// What a cTeam keeps per enemy (class ID 1022, size 0x90, base cScriptHost). Only the entity pointer is
// modelled (cTeam's accessors read it at +0x1C); the rest is filler until the constructor is decompiled.
#ifndef CENEMYINFO_H
#define CENEMYINFO_H

#include "script/cScriptHost.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cEnemyInfo : public cScriptHost
{
public:
    // retail 8216A9A8. Builds the class descriptor on first use: class ID 1022, size 0x90.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821490B8 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821490C8 (non-virtual here)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 82149138
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAB05C PROVISIONAL name. Declared only.

    // retail 8216AD88, declared only (688 bytes). cTeam::AddEnemyWithPosition passes the team's running enemy count
    // (cTeam +0xC4, post-incremented) as nOrder.
    cEnemyInfo(class cTeam* pTeam, cGameBase* pEntity, const Fun_Runtime::Vec3& vPosition, int nStatus, unsigned int nOrder);
    virtual ~cEnemyInfo(); // retail 8216B0A0 (deleting 8216B038)

    // Script-exposed accessors (names from the registration 8216AA50; inlined, no .pdata). Not declared yet:
    // RetLastKnownPosition 821E3748 and RetLastKnownVelocity 82149170
    // (vector returns).
    Fun_Runtime::Vec3 RetLastKnownVelocity();                      // retail 82149170 (w is the constant 1.0 at 820722CC)
    cGameBase* RetEnemy() { return m_pEntity; }                     // retail 82149148 (shared with cMemberInfo::RetMember)
    unsigned int RetStatus() { return m_nStatus; }                         // retail 824708E8 (shared)
    bool IsVisible() { return m_bVisible; }                         // retail 82149160
    bool IsAlive() { return m_bAlive; }                             // retail 82149168
    bool IsRemoved() { return m_bRemoved; }                         // retail 82149198
    void AddDamageToTeam(float fDamage) { m_fDamageToTeam += fDamage; } // retail 8216B830
    void SetTeamMemberLastHit(cGameBase* pMember);                  // retail 8216B840 (no .pdata)
    void AddDamageFromMemberMemory(class cMemberInfo* pMemberInfo); // retail 8216B208 PROVISIONAL name
    void SetStatus(int nStatus);                                  // retail 8216B380 (posts an AI event)
    // retail 8216B518, PROVISIONAL name, declared only (788 bytes: re-tests visibility via cTeam::IsVisible and posts
    // AI events); cTeamManager::Update calls it on every enemy of every live team each frame.
    void Update();

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pEntity; // +0x1C PROVISIONAL name
    class cTeam* m_pTeam;          // +0x2C PROVISIONAL name: SetStatus clears its +0xBE flag and sets +0xC8
    unsigned int m_nStatus;        // +0x30 PROVISIONAL name (RetStatus)
    bool m_bVisible;               // +0x34 PROVISIONAL name (IsVisible)
    bool m_bAlive;                 // +0x35 PROVISIONAL name (IsAlive)
    bool m_bRemoved;               // +0x36 PROVISIONAL name (IsRemoved)
    unsigned char m_Unknown37[0x40 - 0x37];
    float m_LastKnownPosition[3];  // +0x40 PROVISIONAL name (RetLastKnownPosition 821E3748 returns it)
    unsigned char m_Unknown4C[0x50 - 0x4C];
    float m_LastKnownVelocity[3];  // +0x50 PROVISIONAL name (RetLastKnownVelocity returns it with a constant w)
    unsigned char m_Unknown5C[0x60 - 0x5C];
    float m_fDamageToTeam;         // +0x60 PROVISIONAL name (AddDamageToTeam)
    float m_fLastHitTime;          // +0x64 PROVISIONAL name: time of the newest member damage record (8216B208)
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pTeamMemberLastHit; // +0x68 PROVISIONAL name (SetTeamMemberLastHit)
    float m_fPriority;             // +0x78 PROVISIONAL name: cTeam::SortEnemiesByPriority 8216F568 stores the score
    unsigned int m_nUnknown7C;     // +0x7C breaks priority ties (lower first) in cTeam's enemy sort
    unsigned int m_nMembersPerEnemy; // +0x80 PROVISIONAL name: cTeam::CalculateMembersPerEnemy 8216F708 shares members out
    float m_fLastSeenTime;         // +0x84 PROVISIONAL name: game time; the lost status fades as it ages
    unsigned char m_Unknown88[0x90 - 0x88];
};

#endif // CENEMYINFO_H
