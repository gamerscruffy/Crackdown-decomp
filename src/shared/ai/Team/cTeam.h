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

class cTeam : public cScriptHost
{
public:
    enum { kMaxMembers = 8, kMaxEnemies = 8 };

    // retail 8216BFF0. Builds the class descriptor on first use: class ID 1024, size 0xD0.
    static Fun_Runtime::cClass* StaticCreateClass();

    cMemberInfo* AddEntity(cGameBase* pEntity);  // retail 8216D2E8
    void RemoveEntity(cGameBase* pEntity);           // retail 8216D500
    cGameBase* RetMember(int nIndex);                // retail 8216E770
    cMemberInfo* RetMemberInfo(int nIndex);      // retail 8216F410 (no .pdata)
    void ClearMemberList();                          // retail 8216D7A8
    cGameBase* RetLeader();                          // retail 8216E840 (no .pdata)
    void RemoveEnemy(cGameBase* pEntity);            // retail 8216EEE0
    cGameBase* RetEnemy(int nIndex);                 // retail 8216F388 (no .pdata)
    cEnemyInfo* RetEnemyInfo(int nIndex);       // retail 8216F3B0 (no .pdata)
    void ClearEnemyList();                           // retail 8216F1B0
    int RetNumberOfMembers();                        // retail 8216E758 (no .pdata)
    int RetNumberOfEnemies();                        // retail 8216F228
    void Destroy() { m_bDestroy = true; }            // retail 82149078 (no .pdata)
    bool IsSetToBeDestroyed() { return m_bDestroy; } // retail 82149088 (no .pdata)
    void SetDestroyWhenEmpty(bool bDestroyWhenEmpty); // retail 8216F4E8 (no .pdata)
    bool IsSetToBeDestroyedWhenEmpty() { return m_bDestroyWhenEmpty; }             // retail 82149090 (no .pdata)
    cGameBase* RetOwnedVehicle() { return m_pOwnedVehicle; }                      // retail 82149098 (no .pdata)
    bool RetStatusChangedSinceEvaluateEnemies() { return m_bStatusChangedSinceEvaluateEnemies; } // retail 821490B0

    int m_nTeamSide;                                          // +0x1C PROVISIONAL name: AddEntity hands it to the entity
    Fun_Runtime::cStringc m_sName;                            // +0x20
    Fun_Runtime::cVectorip<cMemberInfo*, kMaxMembers> m_Members; // +0x40
    Fun_Runtime::cVectorip<cEnemyInfo*, kMaxEnemies> m_Enemies; // +0x70
    cMemberInfo* m_pLeader;                               // +0xA0
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pOwnedVehicle; // +0xA4
    unsigned int m_nUnknownB4;                                // +0xB4
    unsigned int m_nUnknownB8;                                // +0xB8
    bool m_bDestroy;                                          // +0xBC
    bool m_bDestroyWhenEmpty;                                 // +0xBD constructor argument
    bool m_bUnknownBE;                                        // +0xBE
    void* m_pSideInfo;                                        // +0xC0 PROVISIONAL: a 0x19C-byte record in the array at 82DE23B4+0x20
    unsigned int m_nUnknownC4;                                // +0xC4
    bool m_bStatusChangedSinceEvaluateEnemies;                // +0xC8
};

#endif // CTEAM_H
