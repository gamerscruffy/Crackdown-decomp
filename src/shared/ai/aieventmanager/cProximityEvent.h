// PROVISIONAL class names and file (CD2's stand-in convention c<Name>Event for AIE_<NAME>; CD1 has no string for them).
// AIE_TARGET_IN_PROXIMITY / AIE_TARGET_NOT_IN_PROXIMITY, posted by the proximity check update 82172E28 with the check's
// host as source. Size 0x44. Their vtables 8207B740 / 8207B764 differ only in RetScriptTypeRegistration (+0x04), and
// the script method HasProximityCheckID 82172C38 reads the shared check ID at +0x40, so both derive from one base.
#ifndef CPROXIMITYEVENT_H
#define CPROXIMITYEVENT_H

#include "ai/aieventmanager/cAIEvent.h"

class cProximityEvent : public cAIEvent
{
public:
    __forceinline cProximityEvent(int nType, cScriptHost* pHost, unsigned int nCheckID) : cAIEvent(nType, pHost)
    {
        m_nCheckID = nCheckID;
    }

    // retail 82172C38 (no .pdata), script "HasProximityCheckID".
    bool HasProximityCheckID(unsigned int nID) const { return m_nCheckID == nID; }

    unsigned int m_nCheckID; // +0x40 the cProximityCheck's m_nID
};

class cTargetInProximityEvent : public cProximityEvent
{
public:
    __forceinline cTargetInProximityEvent(cScriptHost* pHost, unsigned int nCheckID)
        : cProximityEvent(AIE_TARGET_IN_PROXIMITY, pHost, nCheckID) {}

    // +0x04 retail 82172C28 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAB308 PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

class cTargetNotInProximityEvent : public cProximityEvent
{
public:
    __forceinline cTargetNotInProximityEvent(cScriptHost* pHost, unsigned int nCheckID)
        : cProximityEvent(AIE_TARGET_NOT_IN_PROXIMITY, pHost, nCheckID) {}

    // +0x04 retail 82172C50 (no .pdata)
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const { return &ms_ScriptTypeRegistration; }

    // retail 82BAB32C PROVISIONAL name. Declared only.
    static cScriptTypeRegistration ms_ScriptTypeRegistration;
};

#endif // CPROXIMITYEVENT_H
