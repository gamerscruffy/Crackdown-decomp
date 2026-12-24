// z:\rtw\depts\prog\libraries\shared\phantombody\cCharacterPickup.h
#ifndef CCHARACTERPICKUP_H
#define CCHARACTERPICKUP_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cGameBase.h"
#include "cPhantomBody.h"

class cNonGameBase;

// PROVISIONAL name: the prototype built by retail 8247CED8 (size 0xF0); its base is cGameBasePrototype (members end at 0xC8, sizeof 0xD0).
class cCharacterPickupPrototype : public cGameBasePrototype
{
public:
    const void* m_pCollision; // +0xD0 PROVISIONAL name: "rwID_COLLISION" attribute block (0 from MakeNew)
    unsigned char m_UnknownD4[0xE0 - 0xD4]; // +0xD4
    bool m_bUnknownE0;        // +0xE0 attribute 0 (non-zero test; 1 from MakeNew)
    bool m_bUnknownE1;        // +0xE1 attribute 1 (non-zero test; 1 from MakeNew)
    unsigned char m_UnknownE2[0xF0 - 0xE2]; // +0xE2
    virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 8247D2C0
};

class cCharacterPickup : public cPhantomBody
{
public:
    unsigned char m_Unknown1C0;  // +0x1C0
    bool m_bUnknown1C1;          // +0x1C1 copied from prototype +0xE0
    bool m_bUnknown1C2;          // +0x1C2 copied from prototype +0xE1
    unsigned char m_Unknown1C3[0x1D0 - 0x1C3]; // +0x1C3
    void InitFromPrototype(const cCharacterPickupPrototype* pPrototype); // retail 8247D290 PROVISIONAL name
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr); // retail 8247CED8
    // retail 8247CFA0. Builds the class descriptor on first use: class ID 267, size 0x1D0.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8247CE58 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8247CE68 (non-virtual here)
    const char* RetName() const; // retail 8247CF70 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 8247CF80 (no .pdata)
};

#endif // CCHARACTERPICKUP_H
