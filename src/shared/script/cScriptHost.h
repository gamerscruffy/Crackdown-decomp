// z:\rtw\depts\prog\libraries\shared\script\cScriptHost.h
// Base of every script-visible object (class ID 1009, size 0x1C; CD2: Fun_Runtime::cScriptHost, same layout).
// Each host owns an entry InstanceTable[this] in the Lua globals, created on first use.
#ifndef CSCRIPTHOST_H
#define CSCRIPTHOST_H

#include "fundamental/cSafeDeletable.h"
#include "fundamental/cRegisteredClass.h"
#include "fundamental/cClass.h"
#include "fundamental/cString.h"
#include "fundamental/Vector.h"
#include <stdarg.h>

struct lua_State;
class cScriptTypeRegistration;
class cAIEventSubscription;

extern Fun_Runtime::cClass* g_pClass_cScriptHost; // retail 830BE920, defined in cScriptHost.cpp

class cScriptHost : public Fun_Runtime::cSafeDeletable, public Fun_Runtime::cRegisteredClass
{
public:
    cScriptHost() : m_bHasInstanceTable(false) {} // inlined (cLoadStream's constructors)
    virtual ~cScriptHost(); // retail 8255CF80 (deleting 8255CF18)

    // retail 8255CBA0. Builds the class descriptor on first use: class ID 1009, size 0x1C.
    static Fun_Runtime::cClass* StaticCreateClass();

    // Primary vtable 820C90B4 slots +0x04..+0x14 (names: CD2's header, and the Lua methods the bodies call).
    virtual const cScriptTypeRegistration* RetScriptTypeRegistration() const; // +0x04 retail 822831F8 (CD2 name)
    virtual bool OnEvent(cScriptHost* pEvent);      // +0x08 retail 8255D010: calls the instance's Lua "OnEvent" ("p:b")
    virtual Fun_Runtime::Vec3 RetScriptPosition() const; // +0x0C retail 82573B80 (CD2 name)
    static cScriptTypeRegistration ms_ScriptTypeRegistration; // retail 82C63744 PROVISIONAL name. Declared only.
    virtual const char* RetName() const;            // +0x10 retail 82184988 (no .pdata): "Unnamed Script Object"
    virtual Fun_Runtime::cString RetDebugString();  // +0x14 retail 8255D280: the instance's Lua "RetDebugString"

    virtual const Fun_Runtime::cClass& RetClass() const { return *g_pClass_cScriptHost; } // retail 82185510 (no .pdata)
    virtual bool IsA(const Fun_Runtime::cClass& TestClass) const // retail 821854A0 (no .pdata)
    {
        return g_pClass_cScriptHost->IsA(TestClass);
    }

    // retail 8255D0B0 (RuffKing: AI::cAIEventHandler::Subscribe; CD1 keeps it on cScriptHost). Allocates a
    // subscription from g_AIEventSubscriptionPool and hands it to g_pAIEventManager.
    __declspec(noinline) cAIEventSubscription* Subscribe(unsigned int eEventType, cScriptHost* pSourceFilter, unsigned int nUserData);
    // retail 8255CFE8 PROVISIONAL name: out-of-line body of the destructor's Lua cleanup (terminates this instance's table).
    void Unknown8255CFE8();
    // retail 8255D090 PROVISIONAL name: static forwarder to g_pAIEventManager->Subscribe (same argument order).
    static cAIEventSubscription* Unknown8255D090(cScriptHost* pSubscriber, unsigned int eEventType, cScriptHost* pSourceFilter, unsigned int nUserData);
    // retail 8255D120 (no .pdata; RuffKing: AI::cAIEventHandler::Unsubscribe): forwards to g_pAIEventManager.
    cAIEventSubscription* Unsubscribe(cAIEventSubscription* pSubscription);
    // retail 8255D1F8 (script "NotifyCustomEvent"): posts an AIE_CUSTOM event from this host carrying nCustomID.
    class cCustomEvent* NotifyCustomEvent(unsigned int nCustomID);
    void RetState(lua_State* L);                // retail 8255D130 PROVISIONAL name: pushes the result of the instance's Lua RetState()
    void PushInstanceTable(lua_State* L);       // retail 8255D2E0 PROVISIONAL name: pushes InstanceTable[this]
    void CreateInstanceTable(lua_State* L);     // retail 8255D3B8 PROVISIONAL name: creates InstanceTable[this] and pushes it
    void TerminateInstanceTable(lua_State* L);  // retail 8255D768 PROVISIONAL name: runs the instance's Terminate() and drops it
    // retail 8255D910 PROVISIONAL name: require()s pScriptName and calls what it returns with this instance as self.
    bool RunScript(const char* pScriptName, const char* pFormat, ...);
    bool CallMethod(const char* pName, const char* pFormat, ...); // retail 8255D9D0 PROVISIONAL name: calls the instance's Lua method pName
    bool CallFunctionV(const char* pFormat, va_list args);        // retail 8255DAD8 PROVISIONAL name (format documented in the .cpp)

    bool m_bHasInstanceTable; // +0x18 (CD2: m_bFlag) set by CreateInstanceTable, cleared by TerminateInstanceTable
};

#endif // CSCRIPTHOST_H
