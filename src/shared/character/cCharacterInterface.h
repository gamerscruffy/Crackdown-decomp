// z:\rtw\depts\prog\libraries\shared\character\cCharacterInterface.h (part)
#ifndef CCHARACTERINTERFACE_H
#define CCHARACTERINTERFACE_H

#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "fundamental/Memory.h"
#include "gameobjectmanager/cObjectPrototype.h"
#include "gameobjectmanager/cProtoRegistrar.h"
#include "gameobjectmanager/cNonGameBase.h"

class cGangInfo;

class cGameBase;

// PROVISIONAL names (from the cAiTargetInfo flag each answer is stored in): the object at cCharacterInterface+0x1420.
class cTargetAbilityCheck
{
public:
    virtual void Virtual_00();
    virtual void Virtual_04();
    virtual void Virtual_08();
    virtual void Virtual_0C();
    virtual void Virtual_10();
    virtual void Virtual_14();
    virtual void Virtual_18();
    virtual void Virtual_1C();
    virtual void Virtual_20();
    virtual void Virtual_24();
    virtual void Virtual_28();
    virtual void Virtual_2C();
    virtual void Virtual_30();
    virtual void Virtual_34();
    virtual void Virtual_38();
    virtual void Virtual_3C();
    virtual void Virtual_40();
    virtual void Virtual_44();
    virtual void Virtual_48();
    virtual void Virtual_4C();
    virtual void Virtual_50();
    virtual void Virtual_54();
    virtual void Virtual_58();
    virtual void Virtual_5C();
    virtual void Virtual_60();
    virtual bool CanCloseAttack(cGameBase* pTarget);   // +0x64
    virtual bool CanPickUp(cGameBase* pTarget);        // +0x68
    virtual bool CanEnterVehicle(cGameBase* pTarget);  // +0x6C
};

class cCharacterInterface : public cNonGameBase
{
public:
    // The prototype MakeNew builds (0x80 bytes). Vtable 8208B240: HandleAttributes 822B77F8, Init 822C1680,
    // +0x2C 82263148; secondary table 820BF55C (the streaming client's, shared by every prototype).
    class cCharacterInterfacePrototype : public GOM::cNonGameBasePrototype
    {
    public:
        cCharacterInterfacePrototype(const RWS::CAttributePacket& attr) : GOM::cNonGameBasePrototype(attr), m_Unknown70(0) {}
        virtual void HandleAttributes(const RWS::CAttributePacket& attr); // retail 822B77F8
        // retail 822C1680: returns the word at 82E508B8.
        virtual Fun_Runtime::RetVal Init(const RWS::CAttributePacket& attr);

        unsigned int m_Unknown70;             // +0x70 cleared by the constructor
        unsigned char m_Unknown74[0x80 - 0x74];
    };

    // retail 82298A78 (defined in the header: the allocation names cCharacterInterface.h, line 53)
    static RWS::CAttributeHandler* MakeNew(const RWS::CAttributePacket& attr)
    {
        return new(eMem_Prototype, __FILE__, 53) cCharacterInterfacePrototype(attr);
    }
    // retail 822B5BC0. Builds the class descriptor on first use: class ID 1517, size 0x150.
    static Fun_Runtime::cClass* StaticCreateClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82298B10 (no .pdata)

    // +0x124 PROVISIONAL name: the host of the character behind this one.
    cCharacterInterface* RetCharacterInterface() const
    {
        return static_cast<cCharacterInterface*>(*reinterpret_cast<cScriptHost* const*>(reinterpret_cast<const char*>(this) + 0x124));
    }

    // +0x1420 PROVISIONAL name.
    cTargetAbilityCheck* RetTargetAbilityCheck() const { return *reinterpret_cast<cTargetAbilityCheck* const*>(reinterpret_cast<const char*>(this) + 0x1420); }

    void SetTeamSide(int nTeamSide) const; // retail 822B74A8 (script name), declared only

    // +0x114 PROVISIONAL name (the members past cNonGameBase are not modelled).
    cGangInfo* RetGangInfo() const { return *reinterpret_cast<cGangInfo* const*>(reinterpret_cast<const char*>(this) + 0x114); }
};

#endif // CCHARACTERINTERFACE_H
