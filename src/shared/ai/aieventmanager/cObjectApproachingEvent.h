// PROVISIONAL class name and file (AIE_OBJECT_APPROACHING; CD2 stand-in cObjectInstigatorEvent has the same two safe
// pointers, script getters RetObject / RetInstigator). Vtable 8207C13C, size 0x60. Pointee types PROVISIONAL: both are
// reached at +0x20 from the pointed-to object (cNonGameBase per CD2 for the object).
#ifndef COBJECTAPPROACHINGEVENT_H
#define COBJECTAPPROACHINGEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"

class cObjectApproachingEvent : public cAIEvent
{
public:
    cObjectApproachingEvent(cScriptHost* pSource, cGameBase* pInstigator, cNonGameBase* pObject); // retail 8213FFB0

    // Deleting destructor 821400C0 (functional): retail inlines the member destructors, ours calls the implicit one.
    // +0x04 retail 82140098 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x0C retail 82165728 (shared): the object's position.
    virtual Fun_Runtime::Vec3 RetScriptPosition() const { return static_cast<cNonGameBase*>(m_pObject)->RetScriptPosition(); }
    // +0x1C retail 82140458 (shared with the team events)
    virtual bool HasSource() const { return cAIEvent::HasSource() && m_pObject != 0; }

    cGameBase* RetInstigator() { return m_pInstigator; } // retail 821400A8 (script "RetInstigator"; inlined, no .pdata)

    // retail 82BACBA8 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cNonGameBase> m_pObject;   // +0x40
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_pInstigator;  // +0x50
};

#endif // COBJECTAPPROACHINGEVENT_H
