// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cDistributionMission.h (partial: size from retail's class descriptor)
#ifndef CDISTRIBUTIONMISSION_H
#define CDISTRIBUTIONMISSION_H

#include <set>
#include <vector>
#include "ai/missionmanager/cMission.h"
#include "fundamental/Memory.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cNonGameBase.h"

class cRegion;

// PROVISIONAL name and layout: what a distribution entry counts its live objects in.
struct sDistributionCount
{
    unsigned char m_Unknown00[0x24];
    int m_nLive;                                                // +0x24
};

// PROVISIONAL name: element of cDistributionMission's +0xE0 vector (its owner is this mission; real name unknown).
class cDistributionEntry
{
public:
    ~cDistributionEntry(); // retail 82203C08

    Fun_Runtime::cSafeDeletablePointer<cNonGameBase> m_pObject; // +0x00
    sDistributionCount* m_pCount;                               // +0x10
};

// PROVISIONAL name: the member at +0xD0 is just a table pointer, written by two inline constructors (82074DC4).
class cUnknownInterface82074DC4
{
public:
    virtual void Virtual_00() {}
};

class cUnknownMember82074DC4 : public cUnknownInterface82074DC4
{
};

class cScriptTypeRegistration;
class cDistributionMission : public cMission
{
public:
    // retail 82203D00. Builds the class descriptor on first use: class ID 1029, size 0x100.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821FF228 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FF238 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821FF2A8 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADE98 PROVISIONAL name. Declared only.

    cDistributionMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName, int n5); // retail 82203EA0

    void AddRegion(int nUnknown1C, int nUnknown20); // retail 822040F0
    void DeleteAllRegions();                        // retail 822041D8
    cRegion* PickRegion();                          // retail 82204638 (PROVISIONAL name; caller TryAddEntry 82204550)

    cUnknownMember82074DC4 m_Unknown0D0;          // +0xD0
    typedef std::set<cRegion*, std::less<cRegion*>, Fun_Runtime::cAllocator<cRegion*, eMem_Game> > tRegionSet;
    typedef std::vector<cDistributionEntry*, Fun_Runtime::cAllocator<cDistributionEntry*, eMem_Game> > tEntryList;

    tRegionSet m_Regions;                // +0xD4
    tEntryList m_Entries;  // +0xE0
    int m_nUnknown0F0;                           // +0xF0 (constructor argument)
    int m_nUnknown0F4;                           // +0xF4 (same argument)
    bool m_bUnknown0F8;                          // +0xF8
    bool m_bUnknown0F9;                          // +0xF9
    int m_nUnknown0FC;                           // +0xFC
};

#endif // CDISTRIBUTIONMISSION_H
