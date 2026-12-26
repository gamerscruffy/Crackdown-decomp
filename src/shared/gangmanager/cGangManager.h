// z:\rtw\depts\prog\libraries\shared\gangmanager\cGangManager.h (part)
#ifndef CGANGMANAGER_H
#define CGANGMANAGER_H

#include "gangmanager/cGangInfo.h"
#include "fundamental/cString.h"
#include "fundamental/cVectorip.h"

namespace SaveGame { class cLoadStream; class cSaveStream; }
class cBossInfo;
struct sBossVec3 { float x, y, z; }; // PROVISIONAL: 12-byte vector passed by value to cBossInfo 823CC878

// PROVISIONAL class name: what cBossInfo +0x9C points at (size 0x4E8, built by retail 823EA658); only the calls below are declared.
class cBossMarker
{
public:
    explicit cBossMarker(cBossInfo* pBossInfo); // retail 823EA658, declared only
    void Apply(int nValue); // retail 823EADA8
    void Unknown823EABD8(unsigned int eGang); // retail 823EABD8, declared only (called by cBossInfo 823CC8A0 with the gang's +0x64)
    unsigned char m_Unknown[0x4E8];
};

class cBossInfo : public cScriptHost
{
public:
    static Fun_Runtime::cClass* StaticCreateClass(); // retail 823CADC8
    const Fun_Runtime::cClass& RetClass() const; // retail 823C7BB0 (non-virtual here)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 823C7BC0 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 823C7C30 (no .pdata; PROVISIONAL slot, returns &82C4323C; non-virtual here)
    void SetUnknown80(sBossVec3 v); // retail 823CC878 PROVISIONAL name: stores v into m_vUnknown80
    void SetGang(cGangInfo* pGang); // retail 823CC8A0 PROVISIONAL name: m_pGang = pGang, appended to pGang's boss list, marker told the gang
    const wchar_t* RetBossName() const; // retail 823C7C40 PROVISIONAL name: m_strName.c_str()
    explicit cBossInfo(int nIndex); // retail 823CB2A8 (PROVISIONAL arg name)
    virtual ~cBossInfo(); // retail deleting dtor 823CB420
    void OnGuardAlerted(class cGameBase* pAttacker, class cAiPlayer* pGuard); // retail 823CB908, declared only
    void OnAlerted(class cGameBase* pAttacker, class cAiPlayer* pGuard); // retail 823CB900 (script "OnAlerted"; tail-calls OnGuardAlerted)
    char IsDead(); // retail 824F2E38 (script "IsDead")
    void StartDeathCeremony(); // retail 823CBDC0 PROVISIONAL name (posts AIE_BOSS_DEATH_CEREMONY events and HUD messages)
    void MarkAlerted(); // retail 823CB840 PROVISIONAL name: first call sets m_bUnknown90, flags this boss in both players' +0x1DC objects and calls 82672DD8(singleton 82691308, 2)
    void LoadFlags(SaveGame::cLoadStream& stream); // retail 823CC0F0 PROVISIONAL name (vtable +0x94; non-virtual here)
    void SaveFlags(SaveGame::cSaveStream& stream); // retail 823CC1A8 PROVISIONAL name (vtable +0x98; non-virtual here)
    unsigned char m_Unknown1C[0x20 - 0x1C];
    int m_nIndex;                   // +0x20 PROVISIONAL name: the constructor argument
    Fun_Runtime::cString m_strName; // +0x24
    cGangInfo* m_pGang;             // +0x40
    Fun_Runtime::cString m_strUnknown44; // +0x44
    Fun_Runtime::cString m_strUnknown60; // +0x60
    int m_nUnknown7C;                    // +0x7C
    float m_vUnknown80[3];               // +0x80 copied from 8306F480 (PROVISIONAL address name g_vUnknown8306F480)
    float m_fUnknown8C;                  // +0x8C
    unsigned char m_bUnknown90;          // +0x90..+0x94 five flag bytes, all cleared
    unsigned char m_bUnknown91;
    unsigned char m_bUnknown92;
    unsigned char m_bUnknown93;
    unsigned char m_bUnknown94;
    unsigned char m_Unknown95[0x98 - 0x95];
    int m_nUnknown98;                    // +0x98
    cBossMarker* m_pMarker;   // +0x9C PROVISIONAL name and class
    class cAiPlayer* m_pBoss;       // +0xA0 PROVISIONAL name
};

// PROVISIONAL address names (retail cBossInfo.cpp constructor 823CB2A8).
extern float g_vUnknown8306F480[3];  // retail 8306F480
extern int g_nUnknown82BA8E90;       // retail 82BA8E90 (set to -1 around the marker allocation)
extern int g_nUnknown82BA8E94;       // retail 82BA8E94
extern int g_nUnknown82DE27E8;       // retail 82DE27E8 (cleared by the constructor; 82DE27EC is g_pLastBossInfo)
extern int g_nUnknown82DE27F0;       // retail 82DE27F0

class cGangManager : public cScriptHost
{
public:
    // retail 823CC8E0. Builds the class descriptor on first use: class ID 1034, size 0x130.
    static Fun_Runtime::cClass* StaticCreateClass();

    const Fun_Runtime::cClass& RetClass() const; // retail 823C7B00 (non-virtual here)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 823C7B10 (non-virtual here)

    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 823C7B80 (override: returns &82C43260)
    void CreateGangs(); // retail 823CD678 PROVISIONAL name: creates the nine cGangInfo objects (cGangManager.cpp:229) and appends a relationship slot to every gang so far

    int RetZoneUnknown54At(sFloat3 vPosition) const; // retail 823CD7B8 PROVISIONAL name (callers: map icon code 823F0568, 82627D08, 8263F938...)
    cGangInfo* RetGangInfoByID(int nID) const;                       // retail 823CD3F0 (script name)
    cGangInfo* RetGangInfoByName(const char* pName) const;           // retail 823CD400 (script name)
    cBossInfo* RetBossInfoByName(const char* pName) const;           // retail 823CD4A0 (script name)
    cBossInfo* RetNearestBossInfo(sFloat3 vPosition, unsigned int eGang);     // retail 823CD598 (script name)
    int RetNumGangs();  // retail 821ABE40 (script name)
    int RetNumBosses(); // retail 823C6728 (script name)
    cBossInfo* RetBossInfoByID(int nID) const; // retail 823CD490 (script name; inline array at +0xD0)
    static cGangManager* RetGangManager(); // retail 823CD740 (script name)
    cGangInfo* RetGangInControl(sFloat3 vPosition) const;            // retail 823CD750 (script name)

    // Capacities are what fits between the two lists and the end of the object.
    unsigned char m_Unknown1C[0x80 - 0x1C];
    Fun_Runtime::cVectorip<cGangInfo*, 12> m_Gangs;     // +0x80
    Fun_Runtime::cVectorip<cBossInfo*, 24> m_BossInfos; // +0xC0
};

#endif // CGANGMANAGER_H
