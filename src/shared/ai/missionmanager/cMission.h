// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cMission.h (layout from retail's constructor 82201230; virtuals not modelled yet)
#ifndef CMISSION_H
#define CMISSION_H

#include "ai/missionmanager/cBaseMission.h"
#include "fundamental/cNumbers.h"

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

    void Spawn(); // retail 82202EB8 PROVISIONAL name (retail class is cSpawnInfo), declared only

    unsigned char m_Unknown00[0x70];
};

class cMission : public cBaseMission
{
public:
    static Fun_Runtime::cClass* StaticCreateClass(); // retail 82200820

    // retail 82201230 (called by cRaceMission/cCheckPointMission/... constructors)
    cMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName);

    Fun_Runtime::cRegisteredClass& Registered() { return *this; } // retail 82159F78 calls IsA through the +0x14 subobject

    virtual void OnUncompress(void* pStream); // retail 82201A78
    virtual void OnLoad(void* pStream); // retail 822018A8
    virtual void OnSave(void* pStream); // retail 82201908
    virtual void IF2Slot4(); // pure in cBaseMission (not decompiled)
    virtual void IF2Slot5(); // pure in cBaseMission (not decompiled)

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
