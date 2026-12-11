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
class cRoute : public RWS::CAttributeHandler, public RWS::CEventHandler, public cScriptHost
{
public:
    // retail 821C5E40. Builds the class descriptor on first use: class ID 1019, size 0x50.
    static Fun_Runtime::cClass* StaticCreateClass();

    void AddObjectToRoute(cGameBase* pObject);      // retail 821C6808
    void RemoveObjectFromRoute(cGameBase* pObject); // retail 821C68D8
    bool IsObjectUsingRoute(cGameBase* pObject) const; // retail 821C69D8

    unsigned int m_Unknown3C;
    std::vector<Fun_Runtime::cSafeDeletablePointer<cGameBase> > m_Objects; // +0x40 PROVISIONAL name
};



typedef char cRoute_SizeCheck[sizeof(cRoute) == 0x50 ? 1 : -1];

#endif // CROUTE_H
