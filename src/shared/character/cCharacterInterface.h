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

// PROVISIONAL name: the sub-object at cCharacterInterface +0x15F0.
class cEquipmentInventory
{
public:
    // PROVISIONAL name: one link of the item list.
    struct sNode
    {
        sNode* m_pNext;       // +0x00
        sNode* m_pPrev;       // +0x04
        cGameBase* m_pItem;   // +0x08
    };
    cGameBase* Unknown82357DD0(int nEquipmentType); // retail 82357DD0: the item of that type, or null
    void Unknown82356608();                         // retail 82356608: releases every item and resets the inventory
    bool Unknown823568B0(char* pObj);               // retail 823568B0: tries to add the item object to the inventory
    char Unknown82356BB8(char* pObj);               // retail 82356BB8: adds a held item (type 2 into the extra slot, type 1 into the list)
    int Unknown82356E18(char* pObj);                // retail 82356E18: inserts pObj into the sorted item list
    bool Unknown82356F38(char* pItem);              // retail 82356F38: clears the current item when it is pItem, then re-selects a replacement
    char* Unknown82357728();                        // retail 82357728: the owning character (+0x2B8) when it answers the type query, else null
    bool Unknown823577A0(char* pItem);             // retail 823577A0: true when pItem is held in the item list or is the current item (+0x2B4)
    bool Unknown82357890(int nEquipmentType);       // retail 82357890: makes the item of that type current; false when there is none
    char* Unknown823578E8();                        // retail 823578E8: the next usable item after the current one, wrapping, or null
    int Unknown82357D38(char* pItem);               // retail 82357D38: sets the current item (+0x2B0); always returns 1

    unsigned char m_Unknown00[0x1C];
    sNode* m_pItems;                                 // +0x1C
    unsigned char m_Unknown20[0x2B0 - 0x20];
    char* m_pCurrentItem;                            // +0x2B0 PROVISIONAL: set by 82357D38
    cGameBase* m_pUnknown2B4;                        // +0x2B4 PROVISIONAL: one more item, outside the list
    char* m_pOwner;                                  // +0x2B8 PROVISIONAL: owning character
};

class cCharacterInterface : public cNonGameBase
{
public:
    const char* RetName() const; // retail 82298B00 (non-virtual here: the base chain is unmodelled)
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
    const Fun_Runtime::cClass& RetClass() const; // retail 822989F8 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82298A08 (non-virtual here)
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82298B10 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 82298B30 (override: returns &82BAE834, the table behind ExposeMethods_822B5C68)
    cGameBase* RetEquipmentOfType(int nEquipmentType) const; // retail 82298C70 (script name): the item of that type in the inventory behind the +0x124 link

    // +0x124 PROVISIONAL name: the host of the character behind this one.
    cCharacterInterface* RetCharacterInterface() const
    {
        return static_cast<cCharacterInterface*>(*reinterpret_cast<cScriptHost* const*>(reinterpret_cast<const char*>(this) + 0x124));
    }

    // retail 8213EF28 (script name): the +0x2A0 virtual of the character behind this one, in degrees.
    __declspec(noinline) float RetHeading() const;
    bool IsCurrentPrimaryEquipmentEquiped(); // retail 822B7408 (script name, no .pdata), declared only
    void* RetCharacter() const; // retail 82130920 (script name): the object behind the +0x124 weak link, or null
    bool IsInVehicle() const; // retail 82130938 (script name): +0x1551 bit 4 of the object behind the +0x124 weak link
    void RetTransform() const; // retail 8213EF78 (script name): tail-calls vslot 0x150 of the object behind the +0x124 weak link
    // retail 82298CF0 (script name). The inventory at +0x15F0 of the character behind this one.
    bool IsEquipmentTypeInInventory(int nEquipmentType) const;
    // +0x1551 bit 4 and +0x18A0, PROVISIONAL names (past the modelled members).
    bool IsInsideVehicle() const { return (*(reinterpret_cast<const unsigned char*>(this) + 0x1551) >> 4) & 1; }
    cNonGameBase* RetVehicle() const { return *reinterpret_cast<cNonGameBase* const*>(reinterpret_cast<const char*>(this) + 0x15CC); } // PROVISIONAL name
    bool HasPrimaryEquipment() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x18A0) != 0; }

    // +0x1420 PROVISIONAL name.
    cTargetAbilityCheck* RetTargetAbilityCheck() const { return *reinterpret_cast<cTargetAbilityCheck* const*>(reinterpret_cast<const char*>(this) + 0x1420); }

    void SetTeamSide(int nTeamSide) const; // retail 822B74A8 (script name), declared only

    // +0x114 PROVISIONAL name (the members past cNonGameBase are not modelled).
    cGangInfo* RetGangInfo() const { return *reinterpret_cast<cGangInfo* const*>(reinterpret_cast<const char*>(this) + 0x114); }
public:
    Fun_Runtime::RetVal Init(GOM::cObjectPrototype* pPrototype); // retail 822B6A18
    Fun_Runtime::RetVal Term(); // retail 822B6A70
    void Unknown822B6B30();     // retail 822B6B30
    void Unknown822B6CA8(void* pArg); // retail 822B6CA8
    void Unknown822B7070(); // retail 822B7070 (PROVISIONAL name)
    void Unknown822B89A8(); // retail 822B89A8 (PROVISIONAL name)
};

#endif // CCHARACTERINTERFACE_H
