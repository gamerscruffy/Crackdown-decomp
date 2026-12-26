// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRaceMission.h (partial: size from retail's class descriptor)
#ifndef CRACEMISSION_H
#define CRACEMISSION_H

#include "ai/missionmanager/cMission.h"
#include <list>
#include "ai/cAIMemory.h"
#include "fundamental/Vector.h"
#include "ai/aieventmanager/cAIEventManager.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

namespace VFX { class cParticleEffectInstance; }

// PROVISIONAL names: the list element TerminateRace 82205CA8 walks.
struct sRaceCheckPoint
{
    cScriptHost* m_pObject;
    cAIEventSubscription* m_pSubscriptionA;
    cAIEventSubscription* m_pSubscriptionB;
    int m_nUnknownC; // PROVISIONAL: initialised to -1 by 82207398
};

// What FindRacer 822076D8 returns: one racer's progress (only these fields are known).
struct sRaceRacerProgress // PROVISIONAL name
{
    unsigned char m_Unknown00[0x18];
    cScriptHost* m_pCheckPoint; // +0x18
    int m_nCheckPointNumber;    // +0x1C
};

class cScriptTypeRegistration;
class cRaceMission : public cMission
{
public:
    // retail 82205378. Builds the class descriptor on first use: class ID 1030, size 0x1630.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821FEC30 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FEC40 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821FECB0 (non-virtual here)
    float RetWaitForPlayersDelay();   // retail 821FEDA0 (script)
    float RetCountDownTime();         // retail 821FEDA8 (script)
    float RetTimeOut();               // retail 821FEDB0 (script)
    bool IsRoadRace();                // retail 821FEDB8 (script)
    bool IsAgilityRace();             // retail 821FEDC8 (script)
    int RetMinimumAgilityLevel();     // retail 821FEDD8 (script)
    void SetWaitForPlayersDelay(float fDelay); // retail 821FEDE0 (script)
    void SetCountDownTime(float fTime);        // retail 821FEDE8 (script)
    void SetTimeOut(float fTime);              // retail 821FEDF0 (script)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADEE0 PROVISIONAL name. Declared only.

    cRaceMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName, int n5); // retail 82205850

    void ReleaseRaceEffect(); // retail 822057E8, PROVISIONAL name
    void InitRace();      // retail 82205BD8
    void TerminateRace(); // retail 82205CA8
    void Unknown82207CA0(); // retail 82207CA0 PROVISIONAL name: state word at +0x108 (1/2 -> 3)
    int* Unknown822079A0(int* pKey); // retail 822079A0 PROVISIONAL name: keyed list lookup (list sentinel at +0xD4)
    void PulseMarkers(); // retail 82207768, PROVISIONAL name
    void UpdateRacerCheckPoints(); // retail 82206588, PROVISIONAL name
    sRaceCheckPoint* FindCheckPointNear(const Fun_Runtime::Vec3& vPosition); // retail 822066D0, PROVISIONAL name
    int* Unknown822076D8(char* pOwner); // retail 822076D8 PROVISIONAL name: list lookup by owner pointer (list sentinel at +0xE0)
    void SetBoost(float fBoost); // retail 82207C98: script "SetBoost" (stores +0x118, PROVISIONAL field meaning)
    Fun_Runtime::Vec3 GetNextCheckpointPosition(cGameBase* pRacer) const; // retail 82207A68
    // retail 822056B8, PROVISIONAL name, declared only.
    void SpawnMarkerEffect(cScriptHost** ppObject, int nEffectId);
    bool AddCheckPoint(); // retail 82207398, PROVISIONAL name: appends a check point for the zone object

    // Member names PROVISIONAL.
    typedef std::list<sRaceCheckPoint, Fun_Runtime::cAllocator<sRaceCheckPoint, eMem_AI> > CheckPoints;
    typedef std::list<Fun_Runtime::cSafeDeletablePointer<cGameBase>,
                      Fun_Runtime::cAllocator<Fun_Runtime::cSafeDeletablePointer<cGameBase>, eMem_AI> > Racers;
    CheckPoints m_CheckPoints;                   // +0xD0
    Racers m_Racers;                             // +0xDC
    cScriptHost* m_pStart;                       // +0xE8
    unsigned int m_UnknownEC;
    cAIEventSubscription* m_pStartSubscription;  // +0xF0
    unsigned int m_UnknownF4;
    cScriptHost* m_pFinish;                      // +0xF8
    cAIEventSubscription* m_pSubscriptionFC;     // +0xFC
    cAIEventSubscription* m_pSubscription100;    // +0x100
    unsigned int m_Unknown104;
    VFX::cParticleEffectInstance* m_pStartEffect; // +0x108
    bool m_bActive;                              // +0x10C
    unsigned char m_Unknown10D[0x118 - 0x10D];
    float m_fUnknown118;                         // +0x118
    int m_nUnknown11C;                           // +0x11C
    unsigned char m_Unknown120[0xB2C - 0x120];
    int m_nUnknownB2C;                           // +0xB2C
    int m_nUnknownB30;                           // +0xB30
    unsigned char m_UnknownB34[0x1544 - 0xB34];
    int m_nUnknown1544;                          // +0x1544
    int m_nUnknown1548;                          // +0x1548
    unsigned char m_Unknown154C[0x1624 - 0x154C];
    VFX::cParticleEffectInstance* m_pRaceEffect; // +0x1624
    unsigned char m_Unknown1628[0x1630 - 0x1628];
};

typedef char cRaceMission_SizeCheck[sizeof(cRaceMission) == 0x1630 ? 1 : -1];

#endif // CRACEMISSION_H
