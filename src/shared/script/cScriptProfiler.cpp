// z:\rtw\depts\prog\libraries\shared\script\cscriptprofiler.cpp
#include "script/cScriptProfiler.h"
#include "script/cScriptManager.h"
#include "fundamental/Fundamental.h"
#include "fundamental/cLog.h"
#include "fundamental/cString.h"
#include "fundamental/Timers.h"

using namespace Fun_Runtime;

cScriptProfiler g_ScriptProfiler; // retail 830BEA38

// retail 82562D68. The first (outermost) Start saves the lua_State's hook, installs Hook on calls and
// returns (keeping the old mask and count), clears the table and stamps the start time.
void cScriptProfiler::Start()
{
    if (m_nDepth == 0)
    {
        lua_State* L = cScriptManager::ms_pInstance->RetLuaState();
        m_pSavedHook = lua_gethook(L);
        m_nSavedHookMask = lua_gethookmask(L);
        m_nSavedHookCount = lua_gethookcount(L);
        lua_sethook(L, Hook, m_nSavedHookMask | LUA_MASKCALL | LUA_MASKRET, m_nSavedHookCount);
        m_Functions.clear();
        m_nStartTicks = cTimer::GetTicks();
    }
    ++m_nDepth;
}

// retail 82562E28. Unwinds one Start; the outermost one writes "<pFileName>.txt" through cLog and empties
// the table.
void cScriptProfiler::Stop(const wchar_t* pFileName)
{
    RemoveHook();
    if (m_nDepth == 0)
    {
        cLog& log = cLog::AddNewLog(BuildLogfileName(cString(pFileName), cString(L".txt")).c_str(), 0);
        log.Printf(L"Calls - Filename(line) : Function\n");
        log.Printf(L"---------------------------------\n");
        int nTotalCalls = 0;
        for (cFunctionMap::iterator it = m_Functions.begin(); it != m_Functions.end(); ++it)
        {
            sFunctionInfo& info = it->second;
            log.Printf(L"%d : %0.3f : %S(%d) : %S\n", info.m_nCalls,
                       (float)(cTimer::Ticks2Secs(info.m_nTotalTicks) * 1000.0), info.m_pSource,
                       info.m_nLineDefined, info.m_pName);
            nTotalCalls += info.m_nCalls;
        }
        log.Printf(L"---------------------------------\nTotal num function calls: %d\n", nTotalCalls);
        log.Printf(L"Total Time taken(ms) - %f\n",
                   (float)(cTimer::Ticks2Secs(cTimer::GetTicks() - m_nStartTicks) * 1000.0));
        cLog::Commit();
        cLog::RemoveLog(log);
        m_Functions.clear();
    }
}

// retail 82563078.
void cScriptProfiler::Stop(const char* pFileName)
{
    Stop(cString(pFileName).c_str());
}

// retail 825630D0 (no .pdata). Decrements the depth; at zero puts back the hook Start replaced.
void cScriptProfiler::RemoveHook()
{
    if (--m_nDepth == 0)
    {
        lua_sethook(cScriptManager::ms_pInstance->RetLuaState(), m_pSavedHook, m_nSavedHookMask,
                    m_nSavedHookCount);
        m_pSavedHook = 0;
        m_nSavedHookMask = 0;
        m_nSavedHookCount = 0;
    }
}

// retail 82563150 (no .pdata). The lua_Hook Start installs.
void cScriptProfiler::Hook(lua_State* L, lua_Debug* ar)
{
    g_ScriptProfiler.OnHook(L, ar);
}

// retail 82563168. Note lua_getinfo runs on the script manager's state, not L. The previously installed
// hook is chained after.
void cScriptProfiler::OnHook(lua_State* L, lua_Debug* ar)
{
    lua_getinfo(cScriptManager::ms_pInstance->RetLuaState(), "Sn", ar);
    if (ar->event == LUA_HOOKCALL)
    {
        cFunctionMap::iterator it = m_Functions.find(Hash(ar));
        if (it == m_Functions.end())
        {
            sFunctionInfo info;
            info.m_nCalls = 1;
            info.m_pSource = ar->source;
            info.m_pName = ar->name;
            info.m_nLineDefined = ar->linedefined;
            info.m_nTotalTicks = 0;
            info.m_nStartTicks = cTimer::GetTicks();
            m_Functions.insert(cFunctionMap::value_type(Hash(ar), info));
        }
        else
        {
            if (it->second.m_nStartTicks == 0)
            {
                it->second.m_nStartTicks = cTimer::GetTicks();
            }
            ++it->second.m_nCalls;
        }
    }
    else if (ar->event == LUA_HOOKRET)
    {
        unsigned __int64 nNow = cTimer::GetTicks();
        cFunctionMap::iterator it = m_Functions.find(Hash(ar));
        if (it != m_Functions.end() && it->second.m_nStartTicks > 0)
        {
            it->second.m_nTotalTicks = it->second.m_nTotalTicks - it->second.m_nStartTicks + nNow;
            it->second.m_nStartTicks = 0;
        }
    }
    if (m_pSavedHook != 0)
    {
        m_pSavedHook(L, ar);
    }
}

// retail 82563330 (no .pdata). FNV-1 over the source and function name, xored with linedefined.
unsigned int cScriptProfiler::Hash(const lua_Debug* ar)
{
    unsigned int nHash = 0x811C9DC5;
    const char* p = ar->source ? ar->source : "NoSource";
    for (; *p; ++p)
    {
        nHash = (nHash * 0x01000193) ^ (unsigned char)*p;
    }
    p = ar->name ? ar->name : "Anonymous";
    for (; *p; ++p)
    {
        nHash = (nHash * 0x01000193) ^ (unsigned char)*p;
    }
    return (nHash * 0x01000193) ^ ar->linedefined;
}

extern char Glob_8306F3E0[];                      // retail 8306F3E0: std::wstring (log directory); ptr/inline buffer at +4, capacity at +0x18
extern void cScriptManager_DumpCallStack_8255FF30(cScriptManager* pMgr, const wchar_t* pFileName);

// retail 825604B0 - PROVISIONAL name: dumps the Lua call stack to "<LogDir>LogFiles\LuaCallStack.txt"; stops a still-running profile as "NonTerminatedProfile" first.
void ScriptProfiler_DumpCallStack_825604B0()
{
    if (cScriptManager::ms_pInstance != 0)
    {
        if (*(char*)&g_ScriptProfiler != 0)
            g_ScriptProfiler.Stop("NonTerminatedProfile");
        const wchar_t* pDir = (*(unsigned int*)(Glob_8306F3E0 + 0x18) < 8) ? (const wchar_t*)(Glob_8306F3E0 + 4)
                                                                            : *(const wchar_t**)(Glob_8306F3E0 + 4);
        wchar_t szPath[0x200];
        Fun_snwprintf(szPath, 0x400, L"%s%SLuaCallStack.txt", pDir, "LogFiles\\");
        cScriptManager_DumpCallStack_8255FF30(cScriptManager::ms_pInstance, szPath);
    }
}
