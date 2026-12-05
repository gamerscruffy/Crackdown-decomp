// z:\rtw\depts\prog\libraries\shared\script\cscriptprofiler.h
// Lua function profiler driven by the "scriptprofile_start"/"scriptprofile_stop" console commands and the
// LuaFrameProfile option. Installs a call/return hook on the script manager's lua_State, counts calls and
// accumulates time per function (keyed by an FNV-1 hash of source, name and linedefined), and writes a report
// through Fun_Runtime::cLog. One global instance (retail 830BEA38, constructor 82B380A8, atexit 82B61F70).
// Method and member names are PROVISIONAL (no retail strings); the class name comes from the source path.
#ifndef CSCRIPTPROFILER_H
#define CSCRIPTPROFILER_H

#include "fundamental/Memory.h"
#include <map>

extern "C"
{
#include "../../middleware/lua/lua.h"
}

class cScriptProfiler
{
public:
    struct sFunctionInfo
    {
        unsigned short m_nCalls;          // +0x00
        const char* m_pSource;            // +0x04 lua_Debug::source
        const char* m_pName;              // +0x08 lua_Debug::name
        int m_nLineDefined;               // +0x0C
        unsigned __int64 m_nTotalTicks;   // +0x10
        unsigned __int64 m_nStartTicks;   // +0x18 0 when the function is not running
    };

    cScriptProfiler() : m_nStartTicks(0) {} // retail 82B380A8 (static initializer)
    ~cScriptProfiler()                     // inlined into the atexit thunk 82B61F70
    {
        if (m_nDepth != 0)
        {
            Stop("NonTerminatedProfile");
        }
    }

    void Start();                          // retail 82562D68
    void Stop(const wchar_t* pFileName);   // retail 82562E28
    void Stop(const char* pFileName);      // retail 82563078

private:
    typedef std::map<unsigned int, sFunctionInfo, std::less<unsigned int>,
                     Fun_Runtime::cAllocator<std::pair<const unsigned int, sFunctionInfo>, eMem_Script> >
        cFunctionMap;

    void RemoveHook();                                  // retail 825630D0 (no .pdata)
    static void Hook(lua_State* L, lua_Debug* ar);      // retail 82563150 (no .pdata)
    void OnHook(lua_State* L, lua_Debug* ar);           // retail 82563168
    static unsigned int Hash(const lua_Debug* ar);      // retail 82563330 (no .pdata)

    unsigned char m_nDepth;                // +0x00 nested Start count
    cFunctionMap m_Functions;              // +0x04
    unsigned __int64 m_nStartTicks;        // +0x10
    int m_nSavedHookMask;                  // +0x18 hook state replaced by Start
    int m_nSavedHookCount;                 // +0x1C
    lua_Hook m_pSavedHook;                 // +0x20
};

extern cScriptProfiler g_ScriptProfiler; // retail 830BEA38

#endif // CSCRIPTPROFILER_H
