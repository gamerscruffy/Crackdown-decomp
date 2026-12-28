// RenderWare Studio attribute handler stream functions.

#include "fundamental/Memory.h"
#include "rws/attributes.h"

extern int RwStreamRead_8254AAF8(void* pStream, void* pBuffer, int nLength); // retail 8254AAF8
extern RWS::CAttributePacket* sub_8270EB10(void* pData);                     // retail 8270EB10

class cAttributeTarget_8270E560
{
public:
    virtual void Slot0();
    virtual void HandleAttributes(RWS::CAttributePacket* pPacket); // PROVISIONAL
    virtual void Slot2();
};
extern cAttributeTarget_8270E560* sub_8270E560(const RWS::RWSGUID* pId);     // retail 8270E560

// retail 82714EB0 (PROVISIONAL name): reads one attribute packet chunk and hands it to the object it names.
void AttributeHandler_StreamRead_82714EB0(const unsigned* pHeader, void* pStream)
{
    char* pData = (char*)Fun_Runtime::AllocateNormalForced(pHeader[1], 0x10, (eMemType)0x23);
    RwStreamRead_8254AAF8(pStream, pData, pHeader[1]);
    RWS::CAttributePacket* pPacket = sub_8270EB10(pHeader[0] == 0x704 ? pData + 4 : pData);
    RWS::RWSGUID id = pPacket->GetInstanceId();
    cAttributeTarget_8270E560* pTarget = sub_8270E560(&id);
    if (pTarget != 0)
    {
        pTarget->HandleAttributes(pPacket);
        pTarget->Slot2();
    }
    if (pData != 0)
    {
        Fun_Runtime::cMemoryBlock block(pData, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
}
