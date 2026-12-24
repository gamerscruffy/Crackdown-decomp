// z:\rtw\depts\prog\libraries\shared\phantombody\cPhantomBody.h
#ifndef CPHANTOMBODY_H
#define CPHANTOMBODY_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cGameBase.h"

class cNonGameBase;

// Class ID 7, size 0x1C0 (cGameBase is 0x1A0). Its prototype (retail 8247C8C0, size 0xE0) is cGameBasePrototype plus the
// "rwID_COLLISION" block pointer at +0xD0 (handler 8247DE28).
class cPhantomBody : public cGameBase
{
public:
    unsigned char m_Unknown1A0[0x1C0 - 0x1A0]; // +0x1A0
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8247C8C0
    // retail 8247D3F8. Builds the class descriptor on first use: class ID 7, size 0x1C0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8247C840 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8247C850 (non-virtual here)
    const char* RetName() const; // retail 8247C948 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8247C958 (no .pdata)
public:
    Fun_Runtime::RetVal Term(); // retail 8247D618
};

#endif // CPHANTOMBODY_H
