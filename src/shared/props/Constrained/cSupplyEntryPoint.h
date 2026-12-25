// \Rtw\Depts\Prog\Libraries\Shared\Props\Constrained\cSupplyEntryPoint.h
#ifndef CSUPPLYENTRYPOINT_H
#define CSUPPLYENTRYPOINT_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cGameBase.h"

class cNonGameBase;

// PROVISIONAL name: the prototype built by retail 825329E0 (size 0xE0); its base is cGameBasePrototype (members end at 0xC8, sizeof 0xD0).
class cSupplyEntryPointPrototype : public cGameBasePrototype
{
public:
    bool m_bUnknownD0;   // +0xD0 attribute 0 (non-zero test; 0 from MakeNew)
    bool m_bUnknownD1;   // +0xD1 attribute 1 (non-zero test; 0 from MakeNew)
    char m_cUnknownD2;   // +0xD2 attribute 3 (first payload byte - 1; 1 from MakeNew)
    unsigned char m_UnknownD3; // +0xD3
    int m_nEffectId;     // +0xD4 PROVISIONAL name: particle effect id (attribute 2; -1 from MakeNew)
    unsigned char m_UnknownD8[0xE0 - 0xD8]; // +0xD8
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82533540
};

class cSupplyEntryPoint
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 825329E0
    // retail 82532B80. Builds the class descriptor on first use: class ID 4127, size 0x1C0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82532960 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82532970 (non-virtual here)
    const char* RetName() const; // retail 82532A80 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82532A90 (no .pdata)
    unsigned char Unknown82532B70() const; // retail 82532B70 PROVISIONAL name
    void Virtual_1E0(); // retail 82532E58: vtable slot 120 (+0x1E0), PROVISIONAL name (non-virtual here: the base chain is unmodelled)
    void Unknown82532C90(); // retail 82532C90 (dtor body)
    void Unknown82532D48(); // retail 82532D48 PROVISIONAL name: vtable-slot effect spawner (sets +0x1B8)
};

#endif // CSUPPLYENTRYPOINT_H
