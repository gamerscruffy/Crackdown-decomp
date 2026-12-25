// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cRegion.h (partial: size from retail's class descriptor)
#ifndef CREGION_H
#define CREGION_H

#include <vector>
#include "script/cScriptHost.h"

class cScriptTypeRegistration;
class cRegion : public cScriptHost
{
public:
    int Unknown821FF140() const; // retail 821FF140 PROVISIONAL name: element count of the data list at +0x58 (m_Data[3]); 0 when it has no storage
    void Unknown821FF130(); // retail 821FF130 PROVISIONAL name: decrements the word at +0x24
    void Unknown821FF120(); // retail 821FF120 PROVISIONAL name: increments the word at +0x24
    // retail 822049E0. Builds the class descriptor on first use: class ID 1033, size 0x68.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821FF090 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FF0A0 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821FF110 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADEBC PROVISIONAL name. Declared only.

    __forceinline cRegion(int nUnknown1C, int nUnknown20) // inlined into cDistributionMission::AddRegion
        : m_nUnknown1C(nUnknown1C), m_nUnknown20(nUnknown20), m_nUnknown24(0) {}

    void AddDataToRegion(int nType, const char* pName);      // retail 82204D20
    const char* Unknown82204EA0(int nType); // retail 82204EA0 PROVISIONAL name: random entry of the nType list
    void RemoveDataFromRegion(int nType, const char* pName); // retail 82204D88
    Fun_Runtime::cStringc* RetRouteId(int nIndex);           // retail 82204F78 (script)

    int m_nUnknown1C;
    int m_nUnknown20;
    int m_nUnknown24;
    typedef std::vector<Fun_Runtime::cStringc, Fun_Runtime::cAllocator<Fun_Runtime::cStringc, (eMemType)38> > tDataList; // retail allocator type 0x26
    tDataList m_Data[4]; // +0x28
};

#endif // CREGION_H
