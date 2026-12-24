// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cBaseMission.h (partial: layout from retail's constructors 821FF868 / 82201230)
// Retail layout (cBaseMission, size 0x80): cScriptHost at +0x00 (cSafeDeletable +0, cRegisteredClass +0x14, flag +0x18),
// a second interface at +0x1C (vptr + one int), the load/save interface at +0x24 (vptr, int, std::vector of children).
// Class and interface names are PROVISIONAL (retail has no RTTI): the prototype build names only the OnLoad/OnSave/
// OnCompress/OnUncompress slots.
#ifndef CBASEMISSION_H
#define CBASEMISSION_H

#include "script/cScriptHost.h"
#include "fundamental/cString.h"
#include <vector>

class cScriptTypeRegistration;
class cBaseMission;
class cMission;
class cRaceMission;
class cRooftopRaceMission;
class cDistributionMission;
class cCheckPointMission;

// PROVISIONAL name. Interface at cBaseMission+0x24; its vtable (retail 82083E20 for cBaseMission) holds the default
// OnLoad 82200720 and OnSave 822007A0, each of which forwards to every child mission's own interface.
class cMissionSaveIF
{
public:
    cMissionSaveIF() {}
    virtual void OnLoad(void* pStream); // retail 82200720
    virtual void OnSave(void* pStream); // retail 822007A0

    cBaseMission* m_pParent;             // +0x04 (cBaseMission+0x28: the constructor's first argument; UpdateBounds walks it)
    std::vector<cBaseMission*> m_Children; // +0x08 (cBaseMission+0x2C)
};

// PROVISIONAL name. Interface at cBaseMission+0x1C (retail vtables 82083E04 base / 82083E74 cMission): six slots, the
// last two pure in cBaseMission, slots 2..3 are the base OnCompress/OnUncompress (82200588 / 82200680).
class cMissionIF2
{
public:
    cMissionIF2() {}
    virtual void IF2Slot0();
    virtual void IF2Slot1(int n);
    virtual void OnCompress(void* pStream);
    virtual void OnUncompress(void* pStream);
    virtual void IF2Slot4() = 0;
    virtual void IF2Slot5() = 0;
    void Unknown82200588(); // retail 82200588 PROVISIONAL name (slot 2 default OnCompress body, called by the cMission thunk 82201650): enters the current state
    void Unknown82200680(); // retail 82200680 PROVISIONAL name (slot 3 default, called by the cMission thunk 82201698): leaves the current state
    int m_nCompressState; // +0x20 (cBaseMission +0x20) PROVISIONAL name: IsCompressed tests it against 2
};

class cBaseMission : public cScriptHost, public cMissionIF2, public cMissionSaveIF
{
public:
    static Fun_Runtime::cClass* StaticCreateClass(); // retail 821FF2B8
    const Fun_Runtime::cClass& RetClass() const; // retail 821FE400 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FE410 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821FE480 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADE2C PROVISIONAL name. Declared only.
    bool Unknown82200458(float fMargin); // retail 82200458 PROVISIONAL name: tests the player-side object returned by 82200370 against this mission's radius (+0x50) and height band (+0x44/+0x54)
    int Unknown82200370(); // retail 82200370 PROVISIONAL name: nearest-object cache, see .cpp
    void Unknown822004E8(cBaseMission* pChild, int nState); // retail 822004E8 PROVISIONAL name: child-state counter bump + parent notify
    void Unknown82200198(); // retail 82200198 PROVISIONAL name (non-virtual here: the vtable slot is not modelled)
    void Unknown82200278(int nArg); // retail 82200278 PROVISIONAL name (primary vtable slot 34, +0x88; the slot is not modelled, so this is non-virtual here)

    cBaseMission(int nUnknown28, const char* pInfoName); // retail 821FF868

    // Script methods; each creates a child mission of this one and adds it.
    cMission* NewMission(const char* pName, int nUnknownA4, const char* pInfoName); // retail 821FFB68
    cRaceMission* NewRaceMission(const char* pName, int nUnknownA4, const char* pInfoName, int n4); // retail 821FFBE0
    cRooftopRaceMission* NewRooftopRaceMission(const char* pName, int nUnknownA4, const char* pInfoName, int n4,
                                               int n5); // retail 821FFC60
    cCheckPointMission* NewCheckPointMission(const char* pName, int nUnknownA4, const char* pInfoName); // retail 821FFCE8
    cDistributionMission* NewDistributionMission(const char* pName, int nUnknownA4, const char* pInfoName,
                                                 int n4); // retail 821FFDE8
    void SetPosition(Fun_Runtime::Vec3 position); // retail 82200048
    void SetRadius(float fRadius);                // retail 82200040
    void SetHeight(float fHeight);                // retail 821FE4B8
    float RetRadius();                            // retail 821FAFD0
    float RetHeight();                            // retail 821FE4D0
    int RetNumMissions() const;                   // retail 821FE490
    void Unknown821FFA38();                       // retail 821FFA38 (dtor body)
    bool IsCompressed() const;                    // retail 821FFAE0
    bool IsInside(cScriptHost* pHost);            // retail 821FE4E8
    void DeleteAllMissions();                     // retail 821FFF58 (PROVISIONAL name)
    void DeleteMission(cBaseMission* pMission);   // retail 821FFE68
    // PROVISIONAL name: appends to m_Children, calls the child's IF2Slot1, then UpdateBounds.
    __declspec(noinline) void AddMission(cBaseMission* pMission); // retail 821FFB00
    void UpdateBounds(); // retail 82200088 (PROVISIONAL name)

    // Members written by retail's constructor 821FF868 (names PROVISIONAL, no evidence beyond the stores).
    Fun_Runtime::Vec3 m_Position; // +0x40 (SetPosition)
    float m_fRadius;          // +0x50 (SetRadius)
    float m_fHalfHeight;      // +0x54 (SetHeight)
    float m_fBoundingRadius;  // +0x58 PROVISIONAL name: UpdateBounds
    int m_nUnknown5C;       // +0x5C
    int m_nUnknown60;       // +0x60
    float m_fUnknown64;     // +0x64
    long long m_n64Unknown68; // +0x68
    long long m_n64Unknown70; // +0x70
    int m_nUnknown78;       // +0x78
    int m_nUnknown7C;       // +0x7C (padding, never written)
};

#endif // CBASEMISSION_H
