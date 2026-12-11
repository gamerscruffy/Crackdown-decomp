// Shared by the trigger zones' IsInTriggerZone (retail 826A0550, 826A2110). File name PROVISIONAL.
#ifndef CTRIGGERSUBJECT_H
#define CTRIGGERSUBJECT_H

#include "ai/cCharacterEntityIF.h"
#include "gameobjectmanager/cGameBase.h"

// PROVISIONAL class name: the volume a trigger zone asks (only vtable slot +0x28 is evidenced).
class cTriggerVolume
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
    virtual bool Virtual_28(cNonGameBase* pObject);
};

// The object a trigger zone tests: a game object itself, or a character's body (its vehicle when inside one).
static __forceinline cNonGameBase* RetTriggerSubject(cNonGameBase* pObject)
{
    if (pObject->IsA(*g_pClass_cGameBase))
        return pObject;
    if (pObject->IsA(*g_pClass_cCharacterEntityIF))
    {
        cCharacterInterface* pEntity = static_cast<cCharacterInterface*>(pObject); // the entity derives from it
        cNonGameBase* pBody;
        if (pEntity->RetCharacterInterface()->IsInsideVehicle())
            pBody = pEntity->RetCharacterInterface()->RetVehicle();
        else
            pBody = pEntity->RetCharacterInterface();
        return pBody;
    }
    return 0;
}

#endif // CTRIGGERSUBJECT_H
