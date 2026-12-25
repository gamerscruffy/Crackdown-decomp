// z:\rtw\depts\prog\libraries\shared\ai\ProximityCheck/cProximityCheckManager.h (part)
// cProximityCheckManager: the script proximity checks (class ID 1015, size 0x90). Same shape as cAiTimerManager:
// cScriptHost at +0x00, Network::cNetRoleObject at +0x20 (destructor 82173138 resets vtables 8207C548, 8207C560
// and 8207C568). Script library function names from the registration 82172FF0. Member names are PROVISIONAL.
#ifndef CPROXIMITYCHECKMANAGER_H
#define CPROXIMITYCHECKMANAGER_H

#include "network/cNetRoleObject.h"
#include "script/cScriptHost.h"
#include "fundamental/Memory.h"
#include "cProximityCheck.h"
#include <vector>

class cScriptTypeRegistration;
class cProximityCheckManager : public cScriptHost, public Network::cNetRoleObject
{
public:
    virtual ~cProximityCheckManager(); // retail 82173138 (deleting)

    // retail 82172F48. Builds the class descriptor on first use: class ID 1015, size 0x90.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 82144E00 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 82144E10 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 82144E80 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAB2E4 PROVISIONAL name. Declared only.

    // Script library functions (retail registration 82172FF0; no this, they use ms_pInstance).
    static sScriptID AddProximityCheck(cScriptHost* pHost, cScriptHost* pTarget, float fRadius); // retail 821731E0
    static sScriptID AddProximityToPositionCheck(cScriptHost* pHost, Fun_Runtime::Vec3 vecPosition,
                                                 float fRadius);                                   // retail 821732B8
    static void DeleteProximityCheck(unsigned int nID);                                            // retail 821733C0
    static bool IsTargetInProximity(unsigned int nID);                                             // retail 82173490

    // cNetRoleObject +0x0C retail 82173508 (no .pdata): bumps the net counter at +0x4A and adds the check count to the double at +0x38.
    virtual void OnEnterNetRoleSimulated(Network::etNetRole ePrevNetRole);

    // Memory type not checked yet.
    typedef std::vector<cProximityCheck, Fun_Runtime::cAllocator<cProximityCheck, eMem_Default_STL> > cCheckVector;

    unsigned int m_Unknown78; // +0x78
    cCheckVector m_Checks;    // +0x7C (end pointer at +0x84)

    static cProximityCheckManager* ms_pInstance; // retail 82DE2394, PROVISIONAL name
};

#endif // CPROXIMITYCHECKMANAGER_H
