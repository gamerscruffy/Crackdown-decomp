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
    void Show(int nUnknown); // retail 8220E788, declared only

    cScriptHost* m_pObject;                // +0x00
    cAIEventSubscription* m_pSubscription; // +0x04
    int m_nIndex;                          // +0x08
    cCheckPointMission* m_pOwner;          // +0x0C
    int m_nUnknown10;                      // +0x10
};

class cCheckPointParticipant
{
public:
    cCheckPointParticipant(const Fun_Runtime::cSafeDeletablePointer<cGameBase>& object, cCheckPointMission* pOwner)
        : m_Object(object), m_bUnknown10(false), m_pOwner(pOwner), m_nUnknown18(0)
    {
    }
    bool IsLocalPlayer(); // retail 8220EA20, declared only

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

    __forceinline cCheckPointMission(int nUnknown28, const char* pName, int nUnknownA4, const char* pInfoName)
        : cMission(nUnknown28, pName, nUnknownA4, pInfoName)
    {
        float fDefault = g_MissionDefaults_82BADDC8.m_fFloat10;
        m_bUnknownEC = false;
        m_nUnknownF4 = 0;
        m_fUnknownF0 = fDefault;
    }

    void InitCheckPointMission();     // retail 8220DEB8
    void TermCheckPointMission();     // retail 8220DF60
    void AddCheckPoint(int nId);      // retail 8220E268
    void AddParticipant(cGameBase* pObject); // retail 8220E368

    // Member names PROVISIONAL.
    typedef std::vector<cCheckPointInfo*> CheckPoints;
    typedef std::list<cCheckPointParticipant*, Fun_Runtime::cAllocator<cCheckPointParticipant*, eMem_AI> > Participants;
    CheckPoints m_UnknownD0;  // +0xD0
    Participants m_UnknownE0; // +0xE0
    bool m_bUnknownEC;              // +0xEC
    float m_fUnknownF0;             // +0xF0
    int m_nUnknownF4;               // +0xF4
};

#endif // CCHECKPOINTMISSION_H
