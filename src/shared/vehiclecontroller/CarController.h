// z:\rtw\depts\prog\libraries\shared\vehiclecontroller\CarController.h (part)
#ifndef CARCONTROLLER_H
#define CARCONTROLLER_H

#include "vehiclecontroller/cVehicleController.h"

class CCarController
{
public:
    // The prototype MakeNew builds; its vtable is folded with cVehicleControllerPrototype's (820D3DE0).
    class CCarControllerPrototype : public GOM::cNonGameBasePrototype
    {
    public:
        CCarControllerPrototype(const RWS::CAttributePacket& attr) : GOM::cNonGameBasePrototype(attr) {}
        // retail 82598038 (identical body folded with cVehicleControllerPrototype's)
        virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr);
    };

    // retail 825935E0 (defined in the header: the allocation names CarController.h, line 44)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new(eMem_Prototype, __FILE__, 44) CCarControllerPrototype(attr);
    }
    // retail 82593708. Builds the class descriptor on first use: class ID 2345, size 0xAD0.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82593670 (no .pdata)
};

#endif // CARCONTROLLER_H
