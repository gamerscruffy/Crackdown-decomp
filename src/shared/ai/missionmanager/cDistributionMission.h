// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cDistributionMission.h (partial: size from retail's class descriptor)
#ifndef CDISTRIBUTIONMISSION_H
#define CDISTRIBUTIONMISSION_H

#include <set>
#include <vector>
#include "ai/missionmanager/cMission.h"

class cRegion;

// PROVISIONAL name: element of cDistributionMission's +0xE0 vector (its owner is this mission; real name unknown).
class cDistributionEntry
{
public:
    ~cDistributionEntry(); // retail 82203C08 (not decompiled yet)
};

class cDistributionMission : public cMission
{
public:
    // retail 82203D00. Builds the class descriptor on first use: class ID 1029, size 0x100.
    static Fun_Runtime::cClass* StaticCreateClass();

    cDistributionMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName, int n5); // retail 82203EA0 (not decompiled yet)

    void AddRegion(int nUnknown1C, int nUnknown20); // retail 822040F0
    void DeleteAllRegions();                        // retail 822041D8

    int m_nUnknown0D0;
    std::set<cRegion*> m_Regions;                // +0xD4
    std::vector<cDistributionEntry*> m_Entries;  // +0xE0
    unsigned char m_Unknown0F0[0x100 - 0xF0];
};

#endif // CDISTRIBUTIONMISSION_H
