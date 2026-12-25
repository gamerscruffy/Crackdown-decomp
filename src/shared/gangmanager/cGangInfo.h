// z:\rtw\depts\prog\libraries\shared\gangmanager\cGangInfo.h (part)
#ifndef CGANGINFO_H
#define CGANGINFO_H

#include "script/cScriptHost.h"
#include "gameobjectmanager/cNonGameBase.h" // sFloat3
#include "fundamental/cString.h"

// One character type a gang can spawn: the model index and its name. PROVISIONAL names.
struct sGangCharacterType
{
    int m_nModel;   // +0x00
    Fun_Runtime::cStringc m_Name; // +0x04
};

// One vehicle type; only the model index is modelled.
struct sGangVehicleType
{
    int m_nModel; // +0x00
    sGangCharacterType* m_apOccupants[24]; // +0x04 PROVISIONAL name: the character types that may ride in it
    unsigned char m_nOccupants;            // +0x64 PROVISIONAL name
};

// One entry of an enforcer setup: which type, its cumulative share of the picks and its AI name.
// PROVISIONAL names.
struct sGangEnforcerSlot
{
    void* m_pType;                  // +0x00 sGangCharacterType or sGangVehicleType
    unsigned char m_nCumulative;    // +0x04
    float m_fChance;                // +0x08
    Fun_Runtime::cStringc m_Name;   // +0x0C
};

struct sGangEnforcerSetup
{
    sGangEnforcerSlot m_aPedestrians[8]; // +0x000
    unsigned char m_nPedestrians;        // +0x140
    sGangEnforcerSlot m_aVehicles[16];   // +0x144
    unsigned char m_nVehicles;           // +0x3C4
};

// The civilian types a gang offers to the population zones. PROVISIONAL name.
struct sGangCivilianTypes
{
    sGangCharacterType m_aCharacters[8]; // +0x000
    unsigned char m_nCharacters;         // +0x100
    sGangVehicleType m_aVehicles[32];    // +0x104
    unsigned char m_nVehicles;           // +0xE04
};

// Limits a value to a range.
template <class T> inline const T& Clamp(const T& value, const T& low, const T& high)
{
    return value > high ? high : (value < low ? low : value);
}

class cGangInfo : public cScriptHost
{
public:
    void Unknown823C7D10(int nValue); // retail 823C7D10 PROVISIONAL name: stores the word at +0x7C
    void* Unknown823C7D18(); // retail 823C7D18 PROVISIONAL name: address of the member at +0x44
    // retail 823C7FA8. Builds the class descriptor on first use: class ID 1035, size 0x2FB0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 823C7D28 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 823C7D38 (non-virtual here)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 823C7DA8
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C43218 PROVISIONAL name. Declared only.

    void OnFinaleMissionCompleted();                        // retail 823C9F80 PROVISIONAL name: one-shot flag at +0xC5
    bool IsInControl(sFloat3 vPosition) const; // retail 823CA158 (script name)
    bool IsIntroVideoPlayed() const; // retail 823C7D20 (script name; byte at +0x91)
    // Script accessors (raw offsets; the members past cScriptHost are not modelled).
    void SetIntelligence(float fIntelligence); // retail 823C7E58: float at +0x34
    float RetIntelligence() const;             // retail 823C7E60
    // Script float accessors (raw offsets). Retail bodies are folded with same-shaped getters/setters of other classes.
    float RetRecruitment() const;                      // retail 825650C0: float at +0x20 (script name)
    void SetRecruitment(float fValue);                 // retail 82573E98 (script name)
    float RetTraining() const;                         // retail 823C7E30: float at +0x24 (script name)
    void SetTraining(float fValue);                    // retail 82573EE0 (script name)
    float RetVehicleQuality() const;                   // retail 823F7CC8: float at +0x28 (script name)
    void SetVehicleQuality(float fValue);              // retail 82573EE8 (script name)
    float RetEquipmentAvailability() const;            // retail 823C7E40: float at +0x2C (script name)
    void SetEquipmentAvailability(float fValue);       // retail 823C7E38 (script name)
    float RetDrugAvailability() const;                 // retail 823C7E50: float at +0x30 (script name)
    void SetDrugAvailability(float fValue);            // retail 823C7E48 (script name)
    void SetEnforcerIdleDecrementTime(int n);        // retail 823C7E68: word at +0x40
    void SetEnforcerActiveDecrementTime(int n);      // retail 823C7E70: word at +0x48
    void SetEnforcerInvulnerableTime(int n);         // retail 823C7E78: word at +0x4C
    void SetEnforcerIdleDecrementWaitTime(int n);    // retail 823C7E80: word at +0x44
    unsigned char IsFinaleMissionCompleted() const;  // retail 823C7F40: byte at +0xC5
    bool IsEnemy(const void* pObject) const;         // retail 823C9EB0 (script name): relationship to the gang at +0x114 of pObject is -1
    unsigned char GetAllBossesDead() const;          // retail 823CA3E0: byte at +0xC7 once the game state at 82DE27E4+0x304 is 3 or 4
    void Unknown823CA378(float fRating, int nLevel); // retail 823CA378 PROVISIONAL name: clamped store into the float at +0x50+nLevel*4
    unsigned char RetHighestEnforcerLevel() const;   // retail 823CA510: larger of the floats at +0x50 and +0x54
    void SetUseEnforcerLevelZero(unsigned char b);   // retail 823C7F58: byte at +0x2FA0
    unsigned char Unknown823C7F38() const;          // retail 823C7F38 PROVISIONAL name: byte at +0xC4
    unsigned char Unknown823C7F48(int n) const;      // retail 823C7F48 PROVISIONAL name: byte at +0x144+n
    int Unknown823C7F60() const;                     // retail 823C7F60 PROVISIONAL name: word at +0x58
    const char* Unknown823C7DB8() const; // retail 823C7DB8 PROVISIONAL name: c_str of the std::string at +0x68
    bool Unknown823C9EF8(const void* pObject) const; // retail 823C9EF8 PROVISIONAL name
    unsigned char Unknown823CA4B0(const cGangInfo* pOther) const; // retail 823CA4B0 PROVISIONAL name
    bool Unknown823CA408() const;                   // retail 823CA408 PROVISIONAL name
    void SetGangRelationship(const cGangInfo* pOther, int nRelationship); // retail 823C9F68 (script name)
    void SetEnforcerLevel(int nPlayer, unsigned char bValue); // retail 823CA1B8 PROVISIONAL name: byte at +0x58+nPlayer, posts event 0x82

    unsigned char AddCivCharacterType(const char* pModelName, const char* pName); // retail 823CA810 (script name)
    unsigned char AddCivVehicleType(const char* pModelName);                      // retail 823CA898 (script name)
    unsigned char AddEnfCharacterType(const char* pModelName, const char* pName); // retail 823CA930 (script name)
    unsigned char AddEnfVehicleType(const char* pModelName);                      // retail 823CA9B8
    void AddCivVehicleOccupantType(unsigned char nVehicle, unsigned char nCharacter); // retail 823CA8F0 (script name)
    void AddEnfVehicleOccupantType(unsigned char nVehicle, unsigned char nCharacter); // retail 823CAA10 (script name)
    void AddAllEnfCharsAsOccupants(unsigned char nVehicle);                        // retail 823CAA50 (script name)
    void Unknown823CA7F0(int nSet); // retail 823CA7F0 PROVISIONAL name: m_pTargetingSet = scalar set nSet of the targeting manager
    void SetEnforcerRatingForLevel(unsigned char nLevel, int nRating);              // retail 823CA498 (script name)
    void ClearPopData();                                                           // retail 823CAD88 (script name)
    void SetupEnforcerPedestrian(unsigned char nSetup, unsigned char nType, float fChance, const char* pName); // retail 823CAAA0 (script name)
    void SetupEnforcerVehicle(unsigned char nSetup, unsigned char nType, float fChance, const char* pName);    // retail 823CAC10 (script name)

    explicit cGangInfo(int nIndex); // retail 823C8C78, declared only (nIndex = m_Gangs.size() at creation; PROVISIONAL arg name)

    unsigned char m_Unknown1C[0x64 - 0x1C];
    unsigned int m_eGang; // +0x64 PROVISIONAL name: compared with the eGangs argument of RetNearestBossInfo
    unsigned char m_Unknown68[0xC8 - 0x68];
    int m_nBossInfos; // +0xC8 PROVISIONAL name: count of registered cBossInfo (see cBossInfo 823CC8A0)
    class cBossInfo* m_apBossInfos[(0x100 - 0xCC) / 4]; // +0xCC PROVISIONAL name
    int* m_pRelationshipEnd; // +0x100 PROVISIONAL name: end pointer of the in-place list at +0x110 (a cVectorip<int, 12>, 0x140 - 0x110 bytes)
    unsigned char m_Unknown104[0x110 - 0x104];
    int m_nRelationship[1]; // +0x110 PROVISIONAL name: indexed by the other gang's m_eGang; -1 is hostile
    unsigned char m_Unknown114[0x140 - 0x114];
    struct sAITargetingScalarSet* m_pTargetingSet; // +0x140 PROVISIONAL name
    unsigned char m_Unknown144[0x148 - 0x144];
    sGangCivilianTypes m_Civilians;              // +0x148 PROVISIONAL names from here
    sGangCharacterType m_aEnfCharacterTypes[24]; // +0xF50
    unsigned char m_nEnfCharacterTypes;          // +0x1250
    sGangVehicleType m_aEnfVehicleTypes[16];     // +0x1254
    unsigned char m_nEnfVehicleTypes;            // +0x18D4
    sGangEnforcerSetup m_aEnforcerSetups[6];     // +0x18D8
    int m_aEnforcerRatingForLevel[10];            // +0x2F88 PROVISIONAL name (SetEnforcerRatingForLevel 823CA498); object size is 0x2FB0 (class descriptor 823C7FA8, operator new in 823CD678)

    int RetRelationshipWith(const cGangInfo* pGang) const { return pGang ? m_nRelationship[pGang->m_eGang] : 0; }
    bool IsHostileTo(const cGangInfo* pGang) const { return RetRelationshipWith(pGang) == -1; }
};

// The object at +0x104 of the global at 82DE44F4: a leaf lookup (826A4E70) finds the zone at (x, z).
struct sGangZone
{
    unsigned char m_Unknown00[0x54];
    int m_nUnknown54;   // +0x54 PROVISIONAL name: returned by cGangManager::RetZoneUnknown54At
    cGangInfo* m_pGang; // +0x58
};

struct sGangZoneMap
{
    sGangZone* RetZoneAt(float fX, float fZ); // retail 826A4E70 PROVISIONAL name
};

struct sGangZoneOwner
{
    unsigned char m_Unknown00[0x104];
    sGangZoneMap* m_pZoneMap; // +0x104

    class cScriptHost* RetScriptObject(int nId); // retail 826A3D00 PROVISIONAL name, declared only
};

extern sGangZoneOwner* g_pGangZoneOwner; // retail 82DE44F4 PROVISIONAL name

#endif // CGANGINFO_H
