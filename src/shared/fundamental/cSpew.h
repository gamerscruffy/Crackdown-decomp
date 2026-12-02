// z:\rtw\depts\prog\libraries\shared\fundamental\cSpew.h (cSpew.cpp is a real source file in the 2006/2007
// Release builds and the 2007 spew logs). Debug output ("spew") and crash handlers. Names are Burn's
// (Fun_Runtime::cSpew / G_Spew / cSpewString / etSpewType); retail's cSpew is 0x30 bytes, not Burn's 0x1c:
// it starts with the category inclusion list, which Burn does not have.
#ifndef CSPEW_H
#define CSPEW_H

#include <string>
#include <vector>
#include "cLog.h"

// The console commands that clear and list the inclusion list (cDebugConsoleCommands3.cpp) read it directly.
void ConsoleCmd_spewincclear(void* pObject, wchar_t* pArgs);
void ConsoleCmd_spewinclist(void* pObject, wchar_t* pArgs);

namespace Fun_Runtime
{

enum etSpewType
{
    ev_EMIT = 0,
    ev_WARN = 1,
    ev_RAW = 2,       // message only: no "file(line) : type::category: " prefix and no newline
    ev_ASSERT = 3,
    ev_EXCEPTION = 4
};

typedef void (*CrashHandler)(const char* pFile, int nLine, etSpewType eType, const wchar_t* pMessage);
typedef bool (*SpewHandler)(const wchar_t* pFileW, const char* pFile, int nLine, const wchar_t* pCategory,
                            const wchar_t* pTypeName, etSpewType eType, const wchar_t* pMessage);

// Line assembler (Burn: Fun_Runtime::cSpewString, 0x100c). Everything but SpewString is inlined in retail.
class cSpewString
{
public:
    cSpewString(cLog* pLog, bool bEchoToDebugger, bool bEchoToStandardOutPut)
    {
        m_aSpewStringBuffer[0] = 0;
        m_bEchoToDebugger = bEchoToDebugger;
        m_StringLength = 0;
        m_bEchoToStandardOutPut = bEchoToStandardOutPut;
        m_pLog = pLog;
    }
    ~cSpewString() { Flush(); }

    __declspec(noinline) void SpewString(const wchar_t* pString); // pinned; retail 82377C48

    void Flush()
    {
        if (m_pLog)
            m_pLog->OutputString(m_aSpewStringBuffer);
        m_aSpewStringBuffer[0] = 0;
        m_StringLength = 0;
    }

private:
    enum { MAX_BUFFER_SIZE = 2048 };
    wchar_t m_aSpewStringBuffer[MAX_BUFFER_SIZE]; // +0x0000
    bool m_bEchoToDebugger;                       // +0x1000 (never read in Final)
    bool m_bEchoToStandardOutPut;                 // +0x1001 (never read in Final)
    cLog* m_pLog;                                 // +0x1004
    unsigned int m_StringLength;                  // +0x1008
};

class cSpew
{
public:
    cSpew();                                     // retail static init 82B1F400
    // implicit destructor: inlined into retail's atexit 82B5B1B8 (m_Inclusions' destructor 82387180 stays out of line)

    // Burn takes const wchar_t*; retail's callers build a std::wstring temporary. Inlined into
    // FundamentalInit (retail 82377278).
    void SetupLogFile(const std::wstring& sFileName) { m_pLog = &cLog::AddNewLog(sFileName.c_str(), 0x7fff); }

    // Retail's only caller passes Default crash handler 825604B0, and LTCG folded that constant into the
    // body (the parameter is never read). retail 823776F0
    void RemoveCrashHandler(CrashHandler pHandler);

    // Category inclusion list, lower-cased (provisional names; the console command's messages are
    // "Excluding Category '%s'" and "'%s' is not in the Inclusion List", caller 82320DB0). Both lower-case
    // sCategory in place. True if the list changed.
    bool AddInclusion(std::wstring& sCategory);    // retail 823777B8
    bool RemoveInclusion(std::wstring& sCategory); // retail 82377910
    // Adds every quoted string in the file (one per category). retail 82377A90
    void LoadInclusions(const std::wstring& sFileName);

    // Burn's names and signatures.
    __declspec(noinline) bool ShowSpewDialog(const char* pFile, int nLine, etSpewType eType, const wchar_t* pMessage); // retail 82377CD0
    bool Default_SpewHandler(const wchar_t* pFileW, const char* pFile, int nLine, const wchar_t* pCategory,
                             const wchar_t* pTypeName, etSpewType eType, const wchar_t* pMessage); // retail 82377DC0

private:
    friend void ::ConsoleCmd_spewincclear(void* pObject, wchar_t* pArgs);
    friend void ::ConsoleCmd_spewinclist(void* pObject, wchar_t* pArgs);
    std::vector<std::wstring> m_Inclusions;      // +0x00
    std::vector<CrashHandler> m_CrashHandlerVec; // +0x10
    SpewHandler m_SpewHandler;                   // +0x20 (Burn's member; not set by retail's constructor)
    bool m_bEchoToStandardOutPut;                // +0x24 passed on to cSpewString
    bool m_bUnknown25;                           // +0x25
    int m_nIndent;                               // +0x28 column the type::category text is padded to
    cLog* m_pLog;                                // +0x2c
};

extern cSpew G_Spew;                             // retail 8306F450 (right after G_Fundamental)

// Formats a debug message into a local buffer (Burn's name; file provisional). Final keeps the
// formatting but drops the output. retail 82378048 (14 callers: resource manager, HUD). Called directly, not
// through G_Spew, by the Final form of a spew macro whose Release form is a full G_Spew emit.
void _OutputDebugPrintf(const wchar_t* pFormat, ...);

} // namespace Fun_Runtime

#endif // CSPEW_H
