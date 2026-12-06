// z:\rtw\depts\prog\libraries\shared\speedtree\cSpeedTree.h (part)
// cSpeedTreeForest: the RWS entity that loads the SpeedTree bundle and ticks every loaded tree. Retail size 0x20;
// bases RWS::CAttributeHandler (+0x00, vtable 820C9AA4, 14 slots) and RWS::CEventHandler (+0x18, vtable 820C9ADC).
// Member names are PROVISIONAL unless noted.
#ifndef CSPEEDTREE_H
#define CSPEEDTREE_H

#include "rws/classfactory.h"
#include "rws/attributes.h"
#include "rws/eventhandler.h"
#include "rws/message.h"
#include "fundamental/Memory.h"
#include "fundamental/cVectorip.h"

// PROVISIONAL name: one loaded tree (retail allocates 0x246A0-odd bytes per tree in 825684C8). Not modelled yet.
class cSpeedTree;

// retail 82C63AD0: the loaded trees. PROVISIONAL name; capacity 16 is a guess (retail has no range checks).
extern Fun_Runtime::cVectorip<cSpeedTree*, 16> g_SpeedTrees;

class cSpeedTreeForest : public RWS::CAttributeHandler, public RWS::CEventHandler
{
public:
    // Inlined into MakeNew in retail.
    cSpeedTreeForest(const RWS::CAttributePacket& attr)
    {
        LinkMsg(RWS::iMsgRunningTick, 0x8000);
        ms_pInstance = this;
    }
    // retail 82568420 (deleting). Not decompiled: it inlines CAttributeHandler's destructor (8270E458 on
    // m_InstanceId), like cPlayerStart's.
    virtual ~cSpeedTreeForest();

    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // +0x04, retail 82568698
    virtual void HandleEvents(RWS::CMsg& msg);                        // CEventHandler +0x14, retail 82568750

    // Slots +0x28..+0x34. CAttributeHandler's base table 82075144 has 14 slots but attributes.h models 10, so they are
    // declared here, as cNonGameBase does.
    virtual unsigned int Virtual_28() { return 0; } // +0x28 PROVISIONAL name (retail 827B76E8, shared)
    virtual const char* RetName();                  // +0x2C retail 825680D0 (no .pdata), same slot as cNonGameBase's
    // +0x30 PROVISIONAL name: destroys the object in place (retail 82480958, shared: calls slot 0 with flag 0).
    virtual void Destroy() { this->~cSpeedTreeForest(); }
    virtual void TickUpdate(float fTime);           // +0x34 PROVISIONAL name, retail 82568798

    // retail 82567FF8 (line 109).
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new(eMem_RWS_Entity, __FILE__, 109) cSpeedTreeForest(attr);
    }

    static cSpeedTreeForest* ms_pInstance; // retail 82DE404C, PROVISIONAL name
};

#endif // CSPEEDTREE_H
