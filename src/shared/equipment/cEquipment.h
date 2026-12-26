// z:\rtw\depts\prog\libraries\shared\equipment\cEquipment.h (part)
#ifndef EQUIPMENT_CEQUIPMENT_H
#define EQUIPMENT_CEQUIPMENT_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "rws/attributes.h"

class cScriptTypeRegistration;
class cEquipment
{
public:
    const char* RetName() const; // retail 82352CC0 (non-virtual here: the base chain is unmodelled)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 82352CF0 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C3E184 PROVISIONAL name. Declared only.
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82352C58
    // retail 82353590. Builds the class descriptor on first use: class ID 6, size 0x4E0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82352BD8 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82352BE8 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82352CD0 (no .pdata)
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82355850 (non-virtual here: this class is modelled without its members)
public:
    void* Unknown82354768(void* pArg); // retail 82354768 PROVISIONAL name: forwards pArg to the owner's virtual +0x148
    void Unknown82354AF8(float fArg); // retail 82354AF8 PROVISIONAL name: tail-calls 824894C8 when the int at +0x4B0 is 1
    void Unknown82354B10(int nUnused, int nArg); // retail 82354B10 PROVISIONAL name: tail-calls cDynamicBody_Report_82489718 when the int at +0x4B0 is 1
    bool EnterPhysicalState(); // retail 82354810
    int Unknown82352BC8() const; // retail 82352BC8 PROVISIONAL name: field +0x14 of the object at +0x2A4
    float Unknown82352D08() const; // retail 82352D08 PROVISIONAL name: float at +0x1F4
    bool Unknown82352D10() const; // retail 82352D10 PROVISIONAL name: byte +0x204 set and float +0x1FC > 0
    float Unknown82352D00() const; // retail 82352D00 PROVISIONAL name: float at +0x1F0
    const char* Unknown82354108() const; // retail 82354108 PROVISIONAL name: c_str() of the std::string at +0x20C of the object at +0x98
    void Unknown823547C8(unsigned char nValue); // retail 823547C8 PROVISIONAL name: stores nValue in the per-slot record at +0x170, sets bit 1 of its flags
    unsigned char Unknown823547F0() const; // retail 823547F0 PROVISIONAL name: reads that per-slot byte
    const void* Unknown823540E0() const; // retail 823540E0 PROVISIONAL name: the prototype pointer at +0x98
    float Unknown82352D40() const;
    int Unknown823540E8() const; // retail 823540E8 PROVISIONAL name: field +0x234 of the object at +0x98 (cf. GetCategory)
    int GetCategory() const; // retail 823540F8: script "GetCategory"; field +0x208 of the object at +0x98 (unmodelled)
    void* RetOwner() const; // retail 82353BF0: script "RetOwner"; the pointer at +0xA0 (members unmodelled)
    Fun_Runtime::RetVal Term(); // retail 82353B60
    float Unknown82352B50() const; // retail 82352B50 PROVISIONAL name
    float Unknown82352D48() const; // retail 82352D48 PROVISIONAL name
    int Unknown82352D50() const; // retail 82352D50 PROVISIONAL name
    int Unknown82352D58() const; // retail 82352D58 PROVISIONAL name
    void Unknown82353FF0(); // retail 82353FF0 PROVISIONAL name: branch thunk to 82485990 (cDynamicBody region)
    void Unknown82353FF8(); // retail 82353FF8 PROVISIONAL name
    void* Unknown82354060(); // retail 82354060 PROVISIONAL name
    float Unknown82352B60(); // retail 82352B60 PROVISIONAL name: height of the box from virtual +0x268
    void Unknown82354068(); // retail 82354068 PROVISIONAL name: stores the prototype box centre at +0x490
};

extern Fun_Runtime::cClass* g_pClass_cEquipment; // retail 8306BBFC (cEquipment.cpp) PROVISIONAL name

#endif // EQUIPMENT_CEQUIPMENT_H
