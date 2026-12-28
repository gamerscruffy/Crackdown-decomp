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
    const Fun_Runtime::cClass& RetClass() const; // retail 82593560 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82593570 (non-virtual here)
    const char* RetName() const; // retail 82593660 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82593670 (no .pdata)
    void Unknown82593690(float fValue); // retail 82593690 PROVISIONAL name
    float Unknown82593700() const; // retail 82593700 PROVISIONAL name
    void Unknown825937B0(float fValue); // retail 825937B0 PROVISIONAL name
    void Unknown82593698(float fValue); // retail 82593698 PROVISIONAL name
    float Unknown825936A0() const; // retail 825936A0 PROVISIONAL name
    float Unknown825936A8() const; // retail 825936A8 PROVISIONAL name
    float Unknown825936B0() const; // retail 825936B0 PROVISIONAL name
    unsigned char Unknown825936D8() const; // retail 825936D8 PROVISIONAL name
    void Unknown825936E0(float fValue); // retail 825936E0 PROVISIONAL name
    void Unknown825936E8(float fValue); // retail 825936E8 PROVISIONAL name
    float Unknown825936F0() const; // retail 825936F0 PROVISIONAL name
    float Unknown825936F8() const; // retail 825936F8 PROVISIONAL name
    void Unknown825936B8(); // retail 825936B8 PROVISIONAL name: sets the byte at +0x9A0
    Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // retail 825937B8
    void SetVehicle(char* pVehicle); // retail 82593850 PROVISIONAL name
    void Unknown82595738(); // retail 82595738 PROVISIONAL name
    void Unknown825957B8(int nIndex); // retail 825957B8 PROVISIONAL name: clears one history slot
    void Unknown82595800(); // retail 82595800 PROVISIONAL name: clears the history
    void Unknown825944E0(float* pfInput, float* pfA, float* pfB); // retail 825944E0 PROVISIONAL name
    void Unknown825942F0(float fInput, float* pfA, float* pfB); // retail 825942F0 PROVISIONAL name
    void Unknown82594938(float* pfInput); // retail 82594938 PROVISIONAL name
    void Unknown825936C8(); // retail 825936C8 PROVISIONAL name: clears the byte at +0x9A0
};

#endif // CARCONTROLLER_H
