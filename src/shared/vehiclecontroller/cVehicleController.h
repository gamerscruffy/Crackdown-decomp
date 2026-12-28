// z:\rtw\depts\prog\libraries\shared\vehiclecontroller\cVehicleController.h (part)
#ifndef CVEHICLECONTROLLER_H
#define CVEHICLECONTROLLER_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "fundamental/Memory.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cVehicleController
{
public:
    // The prototype MakeNew builds (0x70 bytes: no members of its own; CD2 nests each class's prototype like this).
    // Vtable 820D3DE0 (CCarController's prototype shares it: identical tables folded): deleting dtor 8252C7F0,
    // HandleAttributes 82595840 (tail-calls GOM::cObjectPrototype::CollectResources), Init 82598038; secondary
    // table 820BF55C (the streaming client's, shared by every prototype).
    class cVehicleControllerPrototype : public GOM::cNonGameBasePrototype
    {
    public:
        cVehicleControllerPrototype(const RWS::CAttributePacket& attr) : GOM::cNonGameBasePrototype(attr) {}
        // retail 82598038: returns the word at 830D218C (cNonGameBasePrototype's 82398298 returns 83072C3C's).
        virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr);
    };

    // retail 82593488 (defined in the header: the allocation names cVehicleController.h, line 51)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new(eMem_Prototype, __FILE__, 51) cVehicleControllerPrototype(attr);
    }
    // retail 82597548. Builds the class descriptor on first use: class ID 14, size 0x900.
    static Fun_Runtime::cClass* StaticCreateClass();
    void* Unknown825933F8(); // retail 825933F8 PROVISIONAL name (vtable 820D39B0 slot 14): tail-calls sub_8259C378 with the object at +0x2E0
    void* Unknown82593400(); // retail 82593400 PROVISIONAL name: tail-calls sub_8259C570 with the object at +0x2E0
    const Fun_Runtime::cClass& RetClass() const; // retail 82593408 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82593418 (non-virtual here)
    const char* RetName() const; // retail 82593508 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82593518 (no .pdata)
    void Unknown82593538(unsigned char nValue); // retail 82593538 PROVISIONAL name
    float Unknown82593548() const; // retail 82593548 PROVISIONAL name: float at +0x8C8
    unsigned char Unknown82593540() const; // retail 82593540 PROVISIONAL name: byte at +0x8EA
    float Unknown82593550() const; // retail 82593550 PROVISIONAL name: returns the float at 82C63D4C+0x10 (does not use this)
    void Unknown82597BA0(int nValue); // retail 82597BA0 PROVISIONAL name: word store at +0x114 (vtable 820D3A20 slot 66)
public:
    Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // retail 82597790
};

#endif // CVEHICLECONTROLLER_H
