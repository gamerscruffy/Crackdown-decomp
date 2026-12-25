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
class cBossInfo;

// PROVISIONAL class name: the object at +0x90 of the one the view point (+0x9D4) keeps at +0x18. Only its +0x3C slot
// is known (EnterPhysicalState calls it).
class cAiViewAgent
{
public:
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Unknown08();
    virtual void Unknown0C();
    virtual void Unknown10();
    virtual void Unknown14();
    virtual void Unknown18();
    virtual void Unknown1C();
    virtual void Unknown20();
    virtual void Unknown24();
    virtual void Unknown28();
    virtual void Unknown2C();
    virtual void Unknown30();
    virtual void Unknown34();
    virtual void Unknown38();
    virtual void Unknown3C();
};
extern unsigned char* g_pHud; // retail 82DE40A8 PROVISIONAL type (cDebugConsoleCommands7.cpp)
extern unsigned char* g_pUnknown82DE2368; // retail 82DE2368 PROVISIONAL: its +0x1C0 is the spatial query below
extern char g_CharacterTypeTag_82DECB5C; // retail 82DECB5C PROVISIONAL: type tag of a query hit that holds a character
extern cBossInfo* g_pLastBossInfo; // retail 82DE27EC PROVISIONAL name (cAiPlayer.cpp)
extern Fun_Runtime::cClass* g_pClass_cAiPlayer; // retail 82DEC6BC (cAiPlayer.cpp)
// Class descriptors used by the script methods (defined in cGrenade.cpp, cHWGrenadeProjectile.cpp, cPlayer.cpp).
extern Fun_Runtime::cClass* g_pClass_cGrenade;             // retail 8306BC4C
extern Fun_Runtime::cClass* g_pClass_cHWGrenadeProjectile; // retail 8306BC68
extern Fun_Runtime::cClass* g_pClass_cPlayer;              // retail 830A33AC

class cScriptTypeRegistration;
class cAiPlayer : public cCharacterEntityIF
{
public:
    const char* RetName() const; // retail 8213FA48 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8213F968
    // retail 821491A0. Builds the class descriptor on first use: class ID 5, size 0xC80.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8213FA78 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8213FA88 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 8213FAF8 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAAF14 PROVISIONAL name. Declared only.
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8213FA58 (no .pdata)
    static bool BRand();                                       // retail 8213FB38 (script)
    static int Rand(int nMin, int nMax);                       // retail 82150C08 (script)
    static unsigned int RandMax(unsigned int nMax);            // retail 82150C58 (script)
    static float FRand(float fMin, float fMax);                // retail 82150C98 (script)
    static float FRandMax(float fMax);                         // retail 82150CF0 (script)
    static void SetDefaultHearingAcuteness(float fValue);      // retail 8214B790 (script)
    static void SetDefaultViewConeLength(float fValue);        // retail 8214B7A8 (script)
    bool IsAwareOfVehicle(const void* pVehicle);               // retail 82150198 (script)
    float RetGuardRadius() const;                              // retail 8213FB80
    cGameBase* RetGuardObject() const;                         // retail 8213FB88
    void* RetGuardPosition();                                  // retail 8213FBA0
    float RetTimeUntilNextOneOffAnim() const;                  // retail 8213FD78
    unsigned char RetInterestingObjectPriority() const;        // retail 8213FDA0
    void SetInterestingObjectPriority(unsigned char nPriority); // retail 8213FDA8
    bool IsBoss() const;
    void SetTimeBetweenOneOffAnims(float fTime);               // retail 8213FD80
    void ClearEnemy();                                         // retail 8214DCA0
    void SpeakAudio(int nAudio);                               // retail 8214D330                                       // retail 8213FCA8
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
    bool IsVehicleUsableByTeam(cGameBase* pVehicle);                       // retail 8214C288 PROVISIONAL name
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
    void OnNPCDied(cGameBase* pKiller, void* pData);
    void OnNPCAttacked(cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    void OnNPCDetectedEnemy(cGameBase* pEntity, const Fun_Runtime::Vec3& vecPosition, void* pData);
    // retail 8214DFC0: script "CanSwitchToEnemy".
    bool CanSwitchToEnemy(cCharacterInterface* pEnemy, unsigned int nStatus);

    // Script methods of the expose table 82149248.
    void SetBossInfo(cBossInfo* pBossInfo);                                     // retail 82150D48
    void ShoutGrenadeWarningAudio(int nAudio, float fDelay, cScriptHost* pGrenade); // retail 8214D448
    bool IsDamageToVehicleAnAttack(cCharacterInterface* pAttacker, unsigned int nDamageType); // retail 821501A8
    bool IsCorpseSuspicious(cCharacterInterface* pCorpse);                      // retail 82150688
    bool IsSoundSuspicious(cCharacterInterface* pSource);                       // retail 82150750
    void SetEnemy(cCharacterInterface* pEnemy, unsigned int nStatus);            // retail 8214DAD0
    cCharacterInterface* FindNearbyCharacter(float fRadius, bool bIncludePlayers); // retail 8214D698
    // retail 8214CC20, PROVISIONAL name, declared only: a player not already shouting something more urgent shouts.
    void Shout(cScriptHost* pSubject, int nPriority, int nAudio);
    // retail 821505C0 / 821504C8, PROVISIONAL names, declared only: the damage tolerated from pEntity.
    float RetDamageTolerance(cCharacterInterface* pEntity);
    bool IsDamageTolerated(cCharacterInterface* pEntity, float fTolerance);
    bool Unknown82155980(cCharacterInterface* pEntity); // retail 82155980
    bool Unknown82150248(cCharacterInterface* pEntity, cCharacterInterface* pOther); // retail 82150248, PROVISIONAL name
    bool Unknown82150350(cCharacterInterface* pEntity, cAiPlayer* pOther); // retail 82150350, PROVISIONAL name
    bool Unknown821557E0(cCharacterInterface* pEntity); // retail 821557E0, PROVISIONAL name
    // retail 8214C828: the override of cNonGameBase's +0x1C slot (that base chain is not modelled, so not virtual here).
    bool EnterPhysicalState();
    void ExitPhysicalState(); // retail 8214C8C8: the +0x20 slot's override
    // retail 8214B550 / 8214B7C0 / 8214D610: overrides of cNonGameBase's +0x9C / +0xD4 slots and of vtable slot 99 (+0x18C,
    // PROVISIONAL name); non-virtual here for the same reason as above.
    void Virtual_9C(const Fun_Runtime::Mtx* pLocation);
    float Virtual_D4();
    void Unknown8214BA58(); // retail 8214BA58, PROVISIONAL name (per-tick update)
    void Virtual_18C();
    void OnDied(const sDamageReport* pReport); // retail 8214C940, PROVISIONAL name: override of the death slot (base 821546F8)
    // retail 8214CA58 / 8214CB18, PROVISIONAL names (adjacent cAiPlayer vtable slots): both remember the damage and
    // tell the team; only the first also alerts the boss markers and runs the base.
    void OnDamageReceived(const sDamageReport* pReport);
    void RecordDamage(const sDamageReport* pReport);
    // retail 8214CBA0, PROVISIONAL name: alerts the boss marker with the attacker, then runs the base.
    void OnKilled(const sKillReport* pReport);

    unsigned char m_UnknownAB0[0xAE8 - 0xAB0];
    class cTeam* m_pTeam;                       // +0xAE8 PROVISIONAL name
    unsigned char m_UnknownAEC[0xB30 - 0xAEC];
    float m_fGuardRadius;                       // +0xB30 PROVISIONAL name (script RetGuardRadius)
    unsigned char m_UnknownB34[0xB40 - 0xB34];
    unsigned char m_GuardPosition[0x10];        // +0xB40 PROVISIONAL name: vector (script RetGuardPosition returns its address)
    unsigned char m_UnknownB50[0xB5C - 0xB50];
    cScriptHost* m_pGuardObject;                // +0xB5C PROVISIONAL name: cScriptHost of the guarded object (script RetGuardObject)
    unsigned char m_UnknownB60[0xB84 - 0xB60];
    int m_nShoutPriority;                       // +0xB84 PROVISIONAL name
    unsigned char m_UnknownB88[0xB8C - 0xB88];
    int m_nUnknownB8C;                          // +0xB8C PROVISIONAL (handed to the boss info's marker)
    unsigned char m_UnknownB90[0xB94 - 0xB90];
    float m_fTimeBetweenOneOffAnims;            // +0xB94 PROVISIONAL name (script SetTimeBetweenOneOffAnims also resets +0xB98 to it)
    float m_fTimeUntilNextOneOffAnim;           // +0xB98 PROVISIONAL name (script RetTimeUntilNextOneOffAnim)
    unsigned char m_UnknownB9C[0xBA0 - 0xB9C];
    cAIMemory<cAIEntityRecord> m_Characters;    // +0xBA0 PROVISIONAL member names (after the script methods)
    cAIMemory<cAIEntityRecord> m_Corpses;       // +0xBB4
    cAIMemory<cAIDamageRecord> m_DamageCaused;  // +0xBC8 PROVISIONAL name: damage others did to this one (8216DA28, 8216F278)
    mutable cAIMemory<cAIObjectRecord> m_ThreatObjects; // +0xBDC (RememberThreatObject is const in retail)
    cAIMemory<cAIObjectRecord> m_InoperableVehicles;    // +0xBF0
    unsigned char m_UnknownC04[0xC07 - 0xC04];
    unsigned char m_nInterestingObjectPriority; // +0xC07 PROVISIONAL name (script Ret/SetInterestingObjectPriority)
    unsigned char m_UnknownC08[0xC0C - 0xC08];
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
    Fun_Runtime::cSafeDeletablePointer<cCharacterInterface> m_pEnemy; // +0xC50 PROVISIONAL name
    unsigned int m_nEnemyStatus;                // +0xC60 (SetEnemy's second argument) nonzero: a friendly-fire report with no entity is dropped
    float m_fEnemyStatusTime;                   // +0xC64 PROVISIONAL name: game time status 5 began
    cBossInfo* m_pBossInfo;                     // +0xC68 PROVISIONAL name
    cBossInfo* m_pBossInfoC6C;                  // +0xC6C PROVISIONAL name: alerted as m_pBossInfo is
    float m_fDamageTolerance;                   // +0xC70 PROVISIONAL name (RetDamageTolerance)
    float m_fNonTargetDamageTolerance;          // +0xC74 PROVISIONAL name: others, while fighting an enemy
    unsigned char m_UnknownC78[0xC80 - 0xC78];
public:
    Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // retail 8214B590 (vtable +0x44; non-virtual here)
    Fun_Runtime::RetVal Term(); // retail 8214B868
};

#endif // CAIPLAYER_H
