#ifndef CBODY_H
#define CBODY_H

// PROVISIONAL model: only the members declared by decompiled code.
#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cGameBase.h"

class cBody
{
public:
    const char* RetName() const; // retail 8247F778 (non-virtual here: the base chain is unmodelled)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8247F710
    // retail 82481360. Builds the class descriptor on first use: class ID 1596, size 0x2D0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8247F690 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8247F6A0 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8247F788 (no .pdata)
    bool IsUpsideDown(); // retail 82483C88 (script "IsUpsideDown")
public:
    Fun_Runtime::RetVal Init(struct cObjectPrototypeUnknown* pPrototype); // retail 824817B8
    bool EnterPhysicalState(); // retail 82481D80
    void ExitPhysicalState(); // retail 82481E28 (vtable +0x68)
};

#endif // CBODY_H
