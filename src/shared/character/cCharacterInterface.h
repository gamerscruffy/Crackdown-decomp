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

    // +0x114 PROVISIONAL name (the members past cNonGameBase are not modelled).
    cGangInfo* RetGangInfo() const { return *reinterpret_cast<cGangInfo* const*>(reinterpret_cast<const char*>(this) + 0x114); }
};

#endif // CCHARACTERINTERFACE_H
