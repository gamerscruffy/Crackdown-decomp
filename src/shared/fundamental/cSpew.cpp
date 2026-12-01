// z:\rtw\depts\prog\libraries\shared\fundamental\cSpew.cpp
// Retail 823776F0..82378048 (linked right after Fundamental.cpp) plus G_Spew's static init 82B1F400 and
// atexit 82B5B1B8. Final keeps only the log-file path of the spew system: Default_SpewHandler formats
// "file(line) : type::category: message" into G_Spew's cLog, and asserts/exceptions run the crash handlers.
//
// Every member here reads G_Spew through its absolute address (8306F450) instead of `this`: LTCG knew
// G_Spew is the only instance. The source still uses members.
#include "cSpew.h"
#include "Fundamental.h"
#include "cFile.h"
#include "cParser.h"
#include "cString.h"
#include <algorithm>
#include <wchar.h>
#include <wctype.h>
#include <stdarg.h>
#include <stdio.h>

// retail 82385D78: std::transform(wstring, towlower) stays out of line (AddInclusion, RemoveInclusion) while
// our partial program inlines it. Stock VS2005 <algorithm> body, only noinline added.
namespace std
{
template<> inline __declspec(noinline) wstring::iterator
transform(wstring::iterator _First, wstring::iterator _Last, wstring::iterator _Dest, wint_t (__cdecl* _Func)(wint_t))
{
    return _Transform(_CHECKED_BASE(_First), _CHECKED_BASE(_Last), _Dest, _Func,
        _Iter_random(_First, _Dest), _CHECKED_CAT(_Dest));
}

// retail 82386368: erase() is inlined into RemoveInclusion but its _Destroy stays out of line. Stock VS2005
// <vector> body, only noinline added.
template<> inline __declspec(noinline) void vector<wstring>::_Destroy(pointer _First, pointer _Last)
{
    _Destroy_range(_First, _Last, this->_Alval);
}

// retail 82387180: m_Inclusions' destructor stays out of line, so the implicit ~cSpew is inlined into the
// atexit 82B5B1B8. Stock VS2005 <vector> body, only noinline added.
template<> inline __declspec(noinline) vector<wstring>::~vector()
{
    _Tidy();
}
} // namespace std

namespace Fun_Runtime
{

cSpew G_Spew; // retail 8306F450

// retail 82B1F400. Retail's initializer does not zero the two vectors' pointers (only reserve(100), which
// tests them, and the four scalar stores below); .bss already holds zeros.
cSpew::cSpew()
{
    m_Inclusions.reserve(100); // retail 823830A8
    m_pLog = 0;
    m_bUnknown25 = false;
    m_bEchoToStandardOutPut = false;
    m_nIndent = 0;
}

// retail 823776F0 (pHandler folded to 825604B0, see cSpew.h). Cannot match until its only caller, the game
// shutdown 823238A8, is decompiled: LTCG folds G_Spew and the handler from that call site.
void cSpew::RemoveCrashHandler(CrashHandler pHandler)
{
    std::vector<CrashHandler>::iterator it =
        std::find(m_CrashHandlerVec.begin(), m_CrashHandlerVec.end(), pHandler);
    if (it != m_CrashHandlerVec.end())
        m_CrashHandlerVec.erase(it); // memmove 82AB62C8
}

// retail 823777B8. towlower is retail 82ABA9D8, std::transform 82385D78, compare 82385E58, push_back 823831A8.
bool cSpew::AddInclusion(std::wstring& sCategory)
{
    std::transform(sCategory.begin(), sCategory.end(), sCategory.begin(), towlower);

    std::vector<std::wstring>::iterator it = m_Inclusions.begin();
    std::vector<std::wstring>::iterator itEnd = m_Inclusions.end();
    for (; it != itEnd; ++it)
    {
        if (*it == sCategory)
            break;
    }
    if (m_Inclusions.end() == it)
    {
        m_Inclusions.push_back(sCategory);
        return true;
    }
    return false;
}

// retail 82377910. The loop compares iterators with <, not !=.
bool cSpew::RemoveInclusion(std::wstring& sCategory)
{
    std::transform(sCategory.begin(), sCategory.end(), sCategory.begin(), towlower);

    for (std::vector<std::wstring>::iterator it = m_Inclusions.begin(); it < m_Inclusions.end(); ++it)
    {
        if (*it == sCategory)
        {
            m_Inclusions.erase(it); // element assign 8231D758, _Destroy 82386368
            return true;
        }
    }
    return false;
}

// retail 82377A90 (caller FundamentalInit, with <working dir>SpewInclusions.txt). cParser::HaveString is
// inlined here (wcsncpy is retail 82AB9DE0). Non-string tokens are skipped.
void cSpew::LoadInclusions(const std::wstring& sFileName)
{
    cParser parser;
    if (cFile::DoesFileExist(sFileName.c_str()))
    {
        parser.Init(sFileName.c_str());
        while (!parser.HaveEOF())
        {
            wchar_t buffer[100];
            if (parser.HaveString_Inlined(buffer, 100))
            {
                std::wstring sCategory(buffer);
                AddInclusion(sCategory);
            }
            else
            {
                parser.NextToken();
            }
        }
    }
}

// retail 82377C48. Flushes first if the string would not fit, then appends what fits (wcsncat is retail
// 82ABA9F0). m_StringLength counts the full length even when the text was cut.
void cSpewString::SpewString(const wchar_t* pString)
{
    unsigned int nLength = (unsigned int)wcslen(pString);
    if (nLength + m_StringLength + 1 >= MAX_BUFFER_SIZE)
        Flush();
    wcsncat(m_aSpewStringBuffer, pString, (MAX_BUFFER_SIZE - 1) - wcslen(m_aSpewStringBuffer));
    wchar_t* pEnd = &m_aSpewStringBuffer[MAX_BUFFER_SIZE - 1];
    *pEnd = 0;
    m_StringLength += nLength;
}

// retail 82377CD0. `this` is folded to G_Spew: its only caller chain is GameSpewHandler (82320CE8) ->
// Default_SpewHandler, both opted out of the /INCLUDE anchors (tools/anchors.txt).
// Final has no dialog: for an assert or exception it flushes the logs (once the library is
// initialised) and calls every crash handler.
bool cSpew::ShowSpewDialog(const char* pFile, int nLine, etSpewType eType, const wchar_t* pMessage)
{
    if (eType != ev_ASSERT && eType != ev_EXCEPTION)
        return false;

    if (IsFundamentalInitialised())
    {
        cLog::Commit(); // sets cLog::s_bCommitRequested (82DE262E) first
    }

    for (std::vector<CrashHandler>::iterator it = m_CrashHandlerVec.begin(); it != m_CrashHandlerVec.end(); ++it)
        (*it)(pFile, nLine, eType, pMessage);
    return true;
}

// retail 82377DC0. Only caller is GameSpewHandler (82320CE8, passes &G_Spew), so `this` folds to G_Spew.
// Still differs: register allocation throughout and a 16-byte smaller frame (0x1920 vs 0x1930).
// The Release ASSERT macro passes pCategory = L"Fundamental" (the library) and
// pTypeName = L"ASSERT", so a line reads "file(line) : ASSERT::Fundamental: message".
// The inclusion list only decides m_bEchoToDebugger, which Final never reads. The column is padded to
// m_nIndent, which grows (with 4 spare) whenever "file(line) : " is longer.
bool cSpew::Default_SpewHandler(const wchar_t* pFileW, const char* pFile, int nLine, const wchar_t* pCategory,
                                const wchar_t* pTypeName, etSpewType eType, const wchar_t* pMessage)
{
    std::vector<std::wstring>::iterator it;
    for (it = m_Inclusions.begin(); it != m_Inclusions.end(); ++it)
    {
        if (it->compare(pCategory) == 0)
            break;
    }
    bool bEchoToDebugger = (eType == ev_ASSERT);
    if (it != m_Inclusions.end())
        bEchoToDebugger = false;

    cSpewString spewString(m_pLog, bEchoToDebugger, m_bEchoToStandardOutPut);
    if (eType != ev_RAW)
    {
        wchar_t lineBuffer[16];
        wsprintfW(lineBuffer, L"%d", nLine); // retail 82742568
        spewString.SpewString(pFileW);
        spewString.SpewString(L"(");
        spewString.SpewString(lineBuffer);
        spewString.SpewString(L") : ");

        int nColumn = (int)wcslen(pFileW) + (int)wcslen(lineBuffer) + 5;
        if (nColumn > m_nIndent)
            m_nIndent = nColumn + 4;
        for (int i = nColumn; i < m_nIndent; i++)
            spewString.SpewString(L" ");

        spewString.SpewString(pTypeName);
        spewString.SpewString(L"::");
        spewString.SpewString(pCategory);
        spewString.SpewString(L": ");
    }
    spewString.SpewString(pMessage);
    if (eType != ev_RAW)
        spewString.SpewString(L"\n");
    spewString.Flush();

    wchar_t message[0x400];
    Fun_snwprintf(message, 0x400, L"%s::%s:  %s", pTypeName, pCategory, pMessage);
    return ShowSpewDialog(pFile, nLine, eType, message);
}

// retail 82378048, the function right after Default_SpewHandler. The 2007 Release build's copy (82CFD2B8) uses
// _vsnwprintf (823BD100) and then passes the buffer to 838EF658; Final keeps only the formatting, so the
// result is thrown away.
void _OutputDebugPrintf(const wchar_t* pFormat, ...)
{
    wchar_t buffer[0x400];
    va_list args;
    va_start(args, pFormat);
    _vsnwprintf_s(buffer, 0x400, _TRUNCATE, pFormat, args); // retail 82ABBAF0
}

} // namespace Fun_Runtime
