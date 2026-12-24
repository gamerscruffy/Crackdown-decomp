// z:\rtw\depts\prog\libraries\shared\equipment\cEquipment.h (part)
#ifndef EQUIPMENT_CEQUIPMENT_H
#define EQUIPMENT_CEQUIPMENT_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "rws/attributes.h"

class cEquipment
{
public:
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 82352C58
    // retail 82353590. Builds the class descriptor on first use: class ID 6, size 0x4E0.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82352CD0 (no .pdata)
    void HandleAttributes(const RWS::CAttributePacket& attr); // retail 82355850 (non-virtual here: this class is modelled without its members)
public:
    void* Unknown82354768(void* pArg); // retail 82354768 PROVISIONAL name: forwards pArg to the owner's virtual +0x148
    bool EnterPhysicalState(); // retail 82354810
    Fun_Runtime::RetVal Term(); // retail 82353B60
};

extern Fun_Runtime::cClass* g_pClass_cEquipment; // retail 8306BBFC (cEquipment.cpp) PROVISIONAL name

#endif // EQUIPMENT_CEQUIPMENT_H
