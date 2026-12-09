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

class cBaseMission;

// PROVISIONAL name. Interface at cBaseMission+0x24; its vtable (retail 82083E20 for cBaseMission) holds the default
// OnLoad 82200720 and OnSave 822007A0, each of which forwards to every child mission's own interface.
class cMissionSaveIF
{
public:
    cMissionSaveIF() {}
    virtual void OnLoad(void* pStream); // retail 82200720
    virtual void OnSave(void* pStream); // retail 822007A0

    int m_nUnknown04;                    // +0x04 (cBaseMission+0x28: the constructor's first argument)
    std::vector<cBaseMission*> m_Children; // +0x08 (cBaseMission+0x2C)
};

// PROVISIONAL name. Interface at cBaseMission+0x1C (retail vtables 82083E04 base / 82083E74 cMission): six slots, the
// last two pure in cBaseMission, slots 2..3 are the base OnCompress/OnUncompress (82200588 / 82200680).
class cMissionIF2
{
public:
    cMissionIF2() {}
    virtual void IF2Slot0();
    virtual void IF2Slot1();
    virtual void OnCompress(void* pStream);
    virtual void OnUncompress(void* pStream);
    virtual void IF2Slot4() = 0;
    virtual void IF2Slot5() = 0;
    int m_nUnknown20; // +0x20 (cBaseMission +0x20)
};

class cBaseMission : public cScriptHost, public cMissionIF2, public cMissionSaveIF
{
public:
    static Fun_Runtime::cClass* StaticCreateClass(); // retail 821FF2B8

    cBaseMission(int nUnknown28, const char* pInfoName); // retail 821FF868 (not decompiled yet)

    // Members written by retail's constructor 821FF868 (names PROVISIONAL, no evidence beyond the stores).
    float m_vUnknown40[4];  // +0x40 (one vector store; xyz from a global default / cInfo::RetInfoByName, w = 1.0)
    float m_fUnknown50;     // +0x50
    float m_fUnknown54;     // +0x54
    float m_fUnknown58;     // +0x58
    int m_nUnknown5C;       // +0x5C
    int m_nUnknown60;       // +0x60
    float m_fUnknown64;     // +0x64
    long long m_n64Unknown68; // +0x68
    long long m_n64Unknown70; // +0x70
    int m_nUnknown78;       // +0x78
    int m_nUnknown7C;       // +0x7C (padding, never written)
};

#endif // CBASEMISSION_H
