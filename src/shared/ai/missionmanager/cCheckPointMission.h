// z:\rtw\depts\prog\libraries\shared\ai\missionmanager\cCheckPointMission.h (layout from the constructor retail inlines
// into cBaseMission::NewCheckPointMission 821FFCE8)
#ifndef CCHECKPOINTMISSION_H
#define CCHECKPOINTMISSION_H

#include "ai/missionmanager/cMission.h"
#include <list>
#include "ai/cAIMemory.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cGameBase.h"
#include "ai/aieventmanager/cAIEventManager.h"
#include "ai/aieventmanager/cAIEvent.h"
#include "ai/aieventmanager/cAIEventSubscription.h"

class cScriptTypeRegistration;
class cCheckPointMission;

// PROVISIONAL names (both types): sizes and offsets from AddCheckPoint 8220E268 / AddParticipant 8220E368.
class cCheckPointInfo
{
public:
    cCheckPointInfo(cScriptHost* pObject, int nIndex, cCheckPointMission* pOwner)
        : m_pObject(pObject), m_nIndex(nIndex), m_pOwner(pOwner), m_nUnknown10(0)
    {
    }
    ~cCheckPointInfo(); // retail 8220E8C0, declared only
    void Show(int nUnknown); // retail 8220E788

    cScriptHost* m_pObject;                // +0x00
    cAIEventSubscription* m_pSubscription; // +0x04
    int m_nIndex;                          // +0x08
    cCheckPointMission* m_pOwner;          // +0x0C
    int m_nUnknown10;                      // +0x10
};

// PROVISIONAL name: the event a participant reaching a check point sends.
class cAIObjectEvent : public cAIEvent
{
public:
    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_Object; // +0x40
    bool m_bUnknown50;                                      // +0x50
};

class cCheckPointParticipant
{
public:
    cCheckPointParticipant(const Fun_Runtime::cSafeDeletablePointer<cGameBase>& object, cCheckPointMission* pOwner)
        : m_Object(object), m_bUnknown10(false), m_pOwner(pOwner), m_nUnknown18(0)
    {
    }
    bool IsLocalPlayer(); // retail 8220EA20, declared only
    bool OnEvent(cScriptHost* pEvent); // retail 8220E928 PROVISIONAL name

    Fun_Runtime::cSafeDeletablePointer<cGameBase> m_Object; // +0x00
    bool m_bUnknown10;                     // +0x10
    cCheckPointMission* m_pOwner;          // +0x14
    int m_nUnknown18;                      // +0x18
    cAIEventSubscription* m_pFirstSubscription; // +0x1C
};

class cCheckPointMission : public cMission
{
public:
    // retail 8220DBC8. Builds the class descriptor on first use: class ID 1032, size 0x100.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821FEF60 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821FEF70 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821FEFE0 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BADF28 PROVISIONAL name. Declared only.

    __forceinline cCheckPointMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName)
        : cMission(nUnknown28, pName, nUnknownA4, pInfoName)
    {
        float fDefault = Fun_Runtime::g_Numbers.m_f0;
        m_bUnknownEC = false;
        m_nUnknownF4 = 0;
        m_fUnknownF0 = fDefault;
    }

    virtual bool OnEvent(cScriptHost* pEvent); // retail 8220E1B8: offers the event to each participant first
    void InitCheckPointMission();     // retail 8220DEB8
    void TermCheckPointMission();     // retail 8220DF60
    void AddCheckPoint(int nId);      // retail 8220E268
    void AddParticipant(cGameBase* pObject); // retail 8220E368
    void Update();                    // retail 8220E150 PROVISIONAL name: per-tick time step (no callers, so virtual in retail)
    void UpdateParticipants(float fDeltaTime); // retail 8220E668 PROVISIONAL name
    void ParticipantReachedCheckPoint(cCheckPointParticipant* pParticipant); // retail 8220E4E8 PROVISIONAL name

    // Member names PROVISIONAL.
    typedef std::vector<cCheckPointInfo*> CheckPoints;
    typedef std::list<cCheckPointParticipant*, Fun_Runtime::cAllocator<cCheckPointParticipant*, eMem_AI> > Participants;
    CheckPoints m_UnknownD0;  // +0xD0
    Participants m_UnknownE0; // +0xE0
    // PROVISIONAL: inlined into OnEvent.
    __forceinline bool HandleParticipantEvent(cScriptHost* pEvent)
    {
        for (Participants::iterator it = m_UnknownE0.begin(); it != m_UnknownE0.end(); ++it)
        {
            if ((*it)->OnEvent(pEvent))
            {
                return true;
            }
        }
        return false;
    }
    bool m_bUnknownEC;              // +0xEC
    float m_fUnknownF0;             // +0xF0
    int m_nUnknownF4;               // +0xF4
};

#endif // CCHECKPOINTMISSION_H
