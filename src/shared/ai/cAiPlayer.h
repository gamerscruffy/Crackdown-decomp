// z:/rtw/depts/prog/libraries/shared/ai/cAiPlayer.h (partial). Class ID 5, size 0xC80, derives cCharacterEntityIF (0xAB0).
// Only what the cTeam code reads is modelled; the rest of 0xAB0..0xC80 is filler (the class derives a modelled base,
// so the gaps are plain unknown ranges). CD2 keeps who-hurt-me in a 4-entry AIDamageCache; CD1 keeps linked lists
// (PROVISIONAL names) of damage records keyed by the other character's safe pointer.
#ifndef CAIPLAYER_H
#define CAIPLAYER_H

#include "ai/cCharacterEntityIF.h"
#include "ai/cAIMemory.h"
#include "fundamental/cSafeDeletablePointer.h"

class cGameBase;
class cAIEventSubscription;
class cScriptHost;
extern Fun_Runtime::cClass* g_pClass_cAiPlayer; // retail 82DEC6BC (cAiPlayer.cpp)

class cAiPlayer : public cCharacterEntityIF
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8213F968
    // retail 821491A0. Builds the class descriptor on first use: class ID 5, size 0xC80.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8213FA58 (no .pdata)
    // The AI memory script methods (names from the expose table 82149248).
    bool RecallCharacter(cGameBase* pCharacter) const;         // retail 8214BD00
    void RememberCharacter(cGameBase* pCharacter);             // retail 8214BD48
    bool RecallCorpse(cGameBase* pCorpse) const;               // retail 8214BDA8
    void RememberCorpse(cGameBase* pCorpse);                   // retail 8214BDF0
    float RecallDamageCaused(cGameBase* pAttacker) const;      // retail 8214BE50
    void RememberDamageInstigator(cGameBase* pAttacker, float fDamage); // retail 8214BEB0
    void RememberThreatObject(cGameBase* pObject) const;       // retail 8214BF30
    bool RecallThreatObject(cGameBase* pObject) const;         // retail 8214BFF0 (no .pdata)
    void RememberInoperableVehicle(cGameBase* pVehicle);       // retail 8214C080
    bool RecallInoperableVehicle(cGameBase* pVehicle) const;   // retail 8214C140 (no .pdata)
    void SetCharacterMemoryParams(int nMaxEntries, float fMaxAge);         // retail 8214C238 (no .pdata)
    void SetCorpseMemoryParams(int nMaxEntries, float fMaxAge);            // retail 8214C248 (no .pdata)
    void SetDamageMemoryParams(int nMaxEntries, float fMaxAge);            // retail 8214C258 (no .pdata)
    void SetThreatObjectMemoryParams(int nMaxEntries, float fMaxAge);      // retail 8214C268 (no .pdata)
    void SetInoperableVehicleMemoryParams(int nMaxEntries, float fMaxAge); // retail 8214C278 (no .pdata)
    // The cScriptHost base at +0x20 (cCharacterEntityIF's cGameBase chain is not modelled).
    cScriptHost* RetScriptHost() { return (cScriptHost*)((char*)this + 0x20); }
    void SubscribeToEvents();                      // retail 8214DD68 PROVISIONAL name: 10 event types on itself, once
    void UnsubscribeFromEvents();                  // retail 8214DEB0 PROVISIONAL name: undoes SubscribeToEvents
    void SetOwnedVehicle(cGameBase* pVehicle);     // retail 8214D800 (script name, expose table 82149248)
    void AcquireOwnedVehicle(cGameBase* pVehicle); // retail 8214D880 PROVISIONAL name (as cTeam's)
    void ReleaseOwnedVehicle();                    // retail 8214D9E0 PROVISIONAL name (as cTeam's)

    // retail 8214E338, 8214E458, 8214E560, 8214E668 (names from the script method strings).
    void OnNPCInFriendlyFire(cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    void OnNPCHeardSuspiciousSound(cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    void OnNPCAttacked(cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    void OnNPCDetectedEnemy(cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    // retail 8214DFC0, PROVISIONAL name (as cTeam::CanAddEnemy). Declared only.
    bool CanAddEnemy(cGameBase* pEntity, unsigned int nStatus);

    unsigned char m_UnknownAB0[0xAE8 - 0xAB0];
    class cTeam* m_pTeam;                       // +0xAE8 PROVISIONAL name
    unsigned char m_UnknownAEC[0xBA0 - 0xAEC];
    cAIMemory<cAIEntityRecord> m_Characters;    // +0xBA0 PROVISIONAL member names (after the script methods)
    cAIMemory<cAIEntityRecord> m_Corpses;       // +0xBB4
    cAIMemory<cAIDamageRecord> m_DamageCaused;  // +0xBC8 PROVISIONAL name: damage others did to this one (8216DA28, 8216F278)
    mutable cAIMemory<cAIObjectRecord> m_ThreatObjects; // +0xBDC (RememberThreatObject is const in retail)
    cAIMemory<cAIObjectRecord> m_InoperableVehicles;    // +0xBF0
    unsigned char m_UnknownC04[0xC0C - 0xC04];
    bool m_bSubscribedToEvents; // +0xC0C PROVISIONAL name: set by SubscribeToEvents, cleared by UnsubscribeFromEvents
    cAIEventSubscription* m_pDiedSubscription;              // +0xC10 AIE_DIED on itself
    cAIEventSubscription* m_pDamageTakenSubscription;       // +0xC14 AIE_DAMAGE_TAKEN on itself
    cAIEventSubscription* m_pEnemyAppearedSubscription;     // +0xC18 AIE_ENEMY_APPEARED on itself
    cAIEventSubscription* m_pCorpseAppearedSubscription;    // +0xC1C AIE_CORPSE_APPEARED on itself
    cAIEventSubscription* m_pGrenadeAppearedSubscription;   // +0xC20 AIE_GRENADE_APPEARED on itself
    cAIEventSubscription* m_pSoundSubscription;             // +0xC24 AIE_SOUND on itself
    cAIEventSubscription* m_pTouchedSubscription;           // +0xC28 AIE_TOUCHED on itself
    cAIEventSubscription* m_pTouchedGrenadeSubscription;    // +0xC2C AIE_TOUCHED_GRENADE on itself
    cAIEventSubscription* m_pObjectApproachingSubscription; // +0xC30 AIE_OBJECT_APPROACHING on itself
    cAIEventSubscription* m_pSetOnFireSubscription;         // +0xC34 AIE_SET_ON_FIRE on itself
    cAIEventSubscription* m_pVehicleDamageSubscription;   // +0xC38 PROVISIONAL name: AIE_DAMAGE_TAKEN on the vehicle
    cAIEventSubscription* m_pVehiclePickedUpSubscription; // +0xC3C PROVISIONAL name: AIE_VEHICLE_PICKED_UP on it
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pOwnedVehicle; // +0xC40
    unsigned char m_UnknownC50[0xC60 - 0xC50];
    unsigned int m_nUnknownC60;                 // +0xC60 nonzero: a friendly-fire report with no entity is dropped
    unsigned char m_UnknownC64[0xC80 - 0xC64];
};

#endif // CAIPLAYER_H
