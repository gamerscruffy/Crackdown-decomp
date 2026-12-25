// PROVISIONAL class name and file (CD2 stand-in cInterestingObjectEvent for AIE_INTERESTING_OBJECT; CD1 has no string).
// Posted with type AIE_INTERESTING_OBJECT by 82154B10 (vtable 8207C1F4); 82154C00 posts the subclass below
// (vtable 8207C218, type AIE_INTERESTING_OBJECT_BASIC_REACTION). Size 0x50. Overrides RetScriptTypeRegistration,
// RetDebugString and HasSource; the object pointer is its own member (the constructor stores the vtable before linking it).
#ifndef CINTERESTINGOBJECTEVENT_H
#define CINTERESTINGOBJECTEVENT_H

#include "ai/aieventmanager/cAIEvent.h"
#include "fundamental/cSafeDeletablePointer.h"

class cNonGameBase;

class cInterestingObjectEvent : public cAIEvent
{
public:
    // retail 82140298. The object pointer comes by value (destroyed here).
    cInterestingObjectEvent(int nType, cScriptHost* pSource, Fun_Runtime::cSafeDeletablePointer<cNonGameBase> pObject);

    // +0x04 retail 82140368 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }
    // +0x14 retail 821E5840 (not decompiled): cAIEvent's string plus the object's.
    virtual Fun_Runtime::cString RetDebugString();
    // +0x1C retail 821E58C0 (not decompiled): needs the object as well.
    virtual bool HasSource() const;

    // retail 82BACDE8 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;

    Fun_Runtime::cSafeDeletablePointer<cNonGameBase> m_pObject; // +0x40 (its pointer is at +0x4C; CD2 getter RetObject)
};

// PROVISIONAL name: the event 82154C00 builds (vtable 8207C218, size 0x50, same members).
class cInterestingObjectBasicReactionEvent : public cInterestingObjectEvent
{
public:
    cInterestingObjectBasicReactionEvent(int nType, cScriptHost* pSource, Fun_Runtime::cSafeDeletablePointer<cNonGameBase> pObject)
        : cInterestingObjectEvent(nType, pSource, pObject) {}

    // retail 82140378 (vtable 8207C218 slot +0x04): its own registration object 82BACE0C (the base's is 82BACDE8).
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_BasicReactionScriptTypeRegistration; }
    static cScriptTypeRegistration ms_BasicReactionScriptTypeRegistration; // retail 82BACE0C PROVISIONAL name. Declared only.
};

#endif // CINTERESTINGOBJECTEVENT_H
