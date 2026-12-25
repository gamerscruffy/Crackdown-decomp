// z:\rtw\depts\prog\libraries\shared\ai\Timer/cAiTimerManager.h (part)
// cAiTimerManager: the script timers (class ID 1014, size 0x88). The constructor 82172368 builds cScriptHost at +0x00
// and Network::cNetRoleObject at +0x20 (retail's class registrars also list GDb::cDebugPageHandler, which has no
// sub-object here). The script library functions (names from the registration 82172018) look a timer up by handle
// in m_Timers. Member names are PROVISIONAL unless noted.
#ifndef CAITIMERMANAGER_H
#define CAITIMERMANAGER_H

#include "network/cNetRoleObject.h"
#include "script/cScriptHost.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "fundamental/Memory.h"
#include "ai/ProximityCheck/cProximityCheck.h" // sScriptID
#include <map>

// One timer (the map's value; layout from the node offsets the accessors read).
struct sAiTimer
{
    sAiTimer(cScriptHost* pOwner, float fPeriod, bool bLooping); // retail 82171D80
    sAiTimer(const sAiTimer& other); // retail 82172648 (copy: relinks m_pOwner)
    // retail 82171E78 PROVISIONAL name: counts down; posts AIE_TIMER_FINISHED to the owner when it runs out.
    void Update(float fDeltaTime);

    float m_fTimeLeft;   // +0x00 ResetTimer sets it to the period
    float m_fPeriod;     // +0x04 RetTimerPeriod
    bool m_bLooping;     // +0x08 IsTimerLooping
    bool m_bFinished;    // +0x09 IsTimerFinished
    bool m_bPaused;      // +0x0A IsTimerPaused
    unsigned char m_Unknown0B;
    unsigned int m_nHandle;  // +0x0C the manager's m_nNextTimer when it was made
    unsigned int m_nOwnerUniqueID; // +0x10 PROVISIONAL name: the owner's RetUniqueID when it is a cNonGameBase, else 0
    // +0x14 PROVISIONAL name: the host that gets the timer's AI event (type 0x1D, 82171E78) when it runs out.
    Fun_Runtime::cSafeDeletablePointer<cScriptHost> m_pOwner;
};

class cScriptTypeRegistration;
class cAiTimerManager : public cScriptHost, public Network::cNetRoleObject
{
public:
    cAiTimerManager();          // retail 82172368 (cAiManager 821459B8 creates it)
    virtual ~cAiTimerManager(); // retail 82172478 (deleting)

    // retail 82171F70. Builds the class descriptor on first use: class ID 1014, size 0x88.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82144D70 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82144D80 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 82144DF0 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAB298 PROVISIONAL name. Declared only.

    // Script library functions (retail registration 82172018; no this, they use ms_pInstance).
    // retail 82172520: a new timer for pOwner, filed under its handle.
    static sScriptID AddTimer(cScriptHost* pOwner, float fPeriod, bool bLooping);
    static void PauseTimer(unsigned int nTimer);               // retail 821726C0
    static void ResumeTimer(unsigned int nTimer);              // retail 82172738
    static void ResetTimer(unsigned int nTimer, float fPeriod); // retail 821727A8
    static bool IsTimerFinished(unsigned int nTimer);          // retail 82172828
    static bool IsTimerPaused(unsigned int nTimer);            // retail 821728A8
    static bool IsTimerLooping(unsigned int nTimer);           // retail 82172928
    static float RetTimerPeriod(unsigned int nTimer);          // retail 821729A8
    static bool IsTimerDeleted(unsigned int nTimer);           // retail 82172A30
    static void DeleteTimer(unsigned int nTimer);              // retail 82172A88

    // cNetRoleObject +0x0C retail 82172AC0 (no .pdata): bumps the net counter at +0x4A and adds the timer count to the double at +0x38.
    virtual void OnEnterNetRoleSimulated(Network::etNetRole ePrevNetRole);

    // Memory type not checked yet.
    typedef std::map<unsigned int, sAiTimer, std::less<unsigned int>,
                     Fun_Runtime::cAllocator<std::pair<const unsigned int, sAiTimer>, eMem_Default_STL> > cTimerMap;

    unsigned int m_nNextTimer; // +0x78 the handle the next timer gets (the timer constructor 82171D80 post-increments it)
    cTimerMap m_Timers;        // +0x7C

    static cAiTimerManager* ms_pInstance; // retail 82DE2390, PROVISIONAL name
};

#endif // CAITIMERMANAGER_H
