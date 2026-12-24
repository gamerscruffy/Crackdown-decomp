// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cMission.h (layout from retail's constructor 82201230; virtuals not modelled yet)
#ifndef CMISSION_H
#define CMISSION_H

#include "ai/missionmanager/cBaseMission.h"
#include "fundamental/cNumbers.h"

class cScriptTypeRegistration;
class cMission;

// PROVISIONAL name: the 0x70-byte object built by retail 82202B30 (cInfo +0x14, matrix +0x20, flags +0x64).
class cMissionSpawnInfo
{
public:
    cMissionSpawnInfo(cMission* pMission, const char* p1, const char* p2, int n3, const char* p4, const char* p5,
                      const char* p6); // retail 82202B30

    // PROVISIONAL names: equipment prototype lookups by name (cEquipment class), empty name clears; called by 82202B30.
    void SetEquipment1(const char* pName); // retail 822036B8 (+0x8)
    void SetEquipment2(const char* pName); // retail 82203720 (+0xC)
    void SetEquipment3(const char* pName); // retail 82203788 (+0x10)

    void Unknown82203428(); // retail 82203428 PROVISIONAL name: clears dependent flags and re-evaluates
    void Unknown822037F0(); // retail 822037F0 PROVISIONAL name: flag 0x100 re-evaluation + owner notify
    void Spawn(); // retail 82202EB8 PROVISIONAL name (retail class is cSpawnInfo), declared only

    unsigned char m_Unknown00[0x70];
};

class cMission : public cBaseMission
{
public:
    static Fun_Runtime::cClass* StaticCreateClass(); // retail 82200820
    const Fun_Runtime::cClass& RetClass() const; // retail 821FE5D0 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FE5E0 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821FE650 (non-virtual here)
    int RetGangInfo();                          // retail 821FE690 (script)
    void SetRespawnInterval(float fInterval);   // retail 821FE698 (script)
    void SetIsMainMission(int nValue);          // retail 821FE6A0 (script)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADE50 PROVISIONAL name. Declared only.

    // retail 82201230 (called by cRaceMission/cCheckPointMission/... constructors)
    cMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName);

    Fun_Runtime::cRegisteredClass& Registered() { return *this; } // retail 82159F78 calls IsA through the +0x14 subobject

    virtual void OnUncompress(void* pStream); // retail 82201A78
    virtual void OnLoad(void* pStream); // retail 822018A8
    virtual void OnSave(void* pStream); // retail 82201908
    virtual void IF2Slot4(); // pure in cBaseMission (not decompiled)
    virtual void IF2Slot5(); // pure in cBaseMission (not decompiled)

    static void Unknown82201698(cMissionIF2* pIF2); // retail 82201698 PROVISIONAL name: IF2 slot 3 thunk body
    void Unknown822015B0(Fun_Runtime::Vec3 a, Fun_Runtime::Vec3 b); // retail 822015B0 PROVISIONAL name: min/max box into the graph object
    void Unknown822016E0(cBaseMission* pChild, int nState); // retail 822016E0 PROVISIONAL name
    void Unknown822017A8(int nState); // retail 822017A8 PROVISIONAL name
    void Unknown82201828(int nState); // retail 82201828 PROVISIONAL name
    void Unknown82201D70(int nArg); // retail 82201D70 PROVISIONAL name
    void Unknown82201D50(); // retail 82201D50 PROVISIONAL name
    void Unknown82201D60(); // retail 82201D60 PROVISIONAL name
    int Unknown82201FE0(); // retail 82201FE0 PROVISIONAL name: spawn-info count
    void Unknown82202008(int nIndex, unsigned int nFlags); // retail 82202008 PROVISIONAL name
    void ClearSpawnInfoFlag(int nIndex, unsigned int nFlags);   // retail 82202038 (script)
    bool RetSpawnInfoFlag(int nIndex, unsigned int nMask);      // retail 82202068 (script)
    int RetObject(int nIndex);                                  // retail 822020A0 (script)
    int RetInfo(int nIndex);                                    // retail 822020B8 (script)
    bool Unknown82202118(int nIndex);                           // retail 82202118 PROVISIONAL name: sub_822038F0 on the spawn entry at nIndex
    void SetPrimaryEquipment1(int nIndex, const char* pName);   // retail 822020D0 (script)
    void SetPrimaryEquipment2(int nIndex, const char* pName);   // retail 822020E8 (script)
    void SetSecondaryEquipment(int nIndex, const char* pName);  // retail 82202100 (script)
    void Unknown82201348(); // retail 82201348 PROVISIONAL name (destructor body, called by derived mission dtors)
    void Unknown82201760(int nA, int nB); // retail 82201760 PROVISIONAL name (vtable slot 63; non-virtual here)
    void UpdateSpawning(); // retail 82201CC0 PROVISIONAL name: spawns one entry per call, then sets compress state 2
    void SetGraphName(const char* pName); // retail 82201510 (script name)
    // Script "AddSpawnInfo" / "AddSpawnInfoWithEquipment": both return the new entry's index.
    int AddSpawnInfo(const char* p1, const char* p2, int n3); // retail 82201E78
    int AddSpawnInfoWithEquipment(const char* p1, const char* p2, int n3, const char* p4, const char* p5,
                                  const char* p6); // retail 82201F28

    Fun_Runtime::cStringc m_Name;        // +0x80 (PROVISIONAL name: built from the constructor's 2nd argument)
    bool m_bUnknown9C;      // +0x9C
    int m_nGraph;           // +0xA0 PROVISIONAL name: looked up from SetGraphName
    int m_nUnknownA4;       // +0xA4 (constructor argument)
    int m_nUnknownA8;       // +0xA8
    float m_fUnknownAC;     // +0xAC
    float m_fUnknownB0;     // +0xB0
    int m_nUnknownB4;       // +0xB4
    std::vector<cMissionSpawnInfo*> m_SpawnInfos; // +0xB8 (AddSpawnInfo 82201E78 pushes here)
    int m_nUnknownC8;       // +0xC8
    int m_nUnknownCC;       // +0xCC (padding)
};


extern Fun_Runtime::cClass* g_pClass_cMission; // retail 82E07328 PROVISIONAL name

#endif // CMISSION_H
