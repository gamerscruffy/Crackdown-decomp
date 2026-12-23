// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRegion.h (partial: size from retail's class descriptor)
#ifndef CREGION_H
#define CREGION_H

#include <vector>
#include "script/cScriptHost.h"

class cRegion : public cScriptHost
{
public:
    // retail 822049E0. Builds the class descriptor on first use: class ID 1033, size 0x68.
    static Fun_Runtime::cClass* StaticCreateClass();

    __forceinline cRegion(int nUnknown1C, int nUnknown20) // inlined into cDistributionMission::AddRegion
        : m_nUnknown1C(nUnknown1C), m_nUnknown20(nUnknown20), m_nUnknown24(0) {}

    void AddDataToRegion(int nType, const char* pName);      // retail 82204D20
    void RemoveDataFromRegion(int nType, const char* pName); // retail 82204D88

    int m_nUnknown1C;
    int m_nUnknown20;
    int m_nUnknown24;
    typedef std::vector<Fun_Runtime::cStringc, Fun_Runtime::cAllocator<Fun_Runtime::cStringc, (eMemType)38> > tDataList; // retail allocator type 0x26
    tDataList m_Data[4]; // +0x28
};

#endif // CREGION_H
