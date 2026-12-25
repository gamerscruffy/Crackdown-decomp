// z:\rtw\depts\prog\libraries\shared\ai\navigationmanager\cRoute.h (partial). Class ID 1019, size 0x50.
#ifndef CROUTE_H
#define CROUTE_H

#include <vector>
#include <algorithm>
#include "fundamental/cClass.h"
#include "fundamental/cSafeDeletablePointer.h"
#include "gameobjectmanager/cNonGameBase.h"
#include "script/cScriptHost.h"
#include "gameobjectmanager/cGameBase.h"

// Bases by size: the vector sits at +0x40 and the registrar records cScriptHost.
class cScriptTypeRegistration;
class cRoute : public RWS::CAttributeHandler, public RWS::CEventHandler, public cScriptHost
{
public:
    // retail 821C5E40. Builds the class descriptor on first use: class ID 1019, size 0x50.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 821BEE48 (non-virtual here: the base chain is unmodelled)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 821BEE58 (non-virtual here)
    const cScriptTypeRegistration* RetScriptTypeRegistration() const; // retail 821BEEC8 (non-virtual here)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82BAC900 PROVISIONAL name. Declared only.

    const char* Unknown821BEED8() const;       // retail 821BEED8 PROVISIONAL name: c_str() of the std::string at +0x24 (the script host's name)
    unsigned char RetForwardDirection() const; // retail 821BEEF8 (script name)
    int RetNumberOfObjects() const;            // retail 821BEF00 (script name)
    unsigned char RetLooping() const;          // retail 821A1950 (script name; folded getter, byte at +0x20)
    int RetNearestNode(int nArg) const;        // retail 821E03D0 (script name; tail-calls vslot 0x40; folded body)
    int RetSquaredDistanceToNearestNode(int nArg) const; // retail 821E03E8 (script name; tail-calls vslot 0x44; folded body)
    void AddObjectToRoute(cGameBase* pObject);      // retail 821C6808
    void RemoveObjectFromRoute(cGameBase* pObject); // retail 821C68D8
    bool IsObjectUsingRoute(cGameBase* pObject) const; // retail 821C69D8

    unsigned int m_Unknown3C;
    std::vector<Fun_Runtime::cSafeDeletablePointer<cGameBase> > m_Objects; // +0x40 PROVISIONAL name
};



typedef char cRoute_SizeCheck[sizeof(cRoute) == 0x50 ? 1 : -1];

#endif // CROUTE_H
