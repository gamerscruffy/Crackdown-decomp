// z:\rtw\depts\prog\libraries\shared\commandprocessor\cCommandProcessor.cpp (retail 8231F060..82321..; written so far: RemoveCommand and
// the help category rebuild; the command constructor's AddCommand is inlined in cConsoleCommand.cpp's retail code).
#include <wchar.h>
#include "commandprocessor/cCommandProcessor.h"
#include "graphicaldebug/console.h"
#include "fundamental/cString.h"

namespace Cmd
{

// retail 8231FE10
void cCommandProcessor::RemoveCommand(cConsoleCommand* pCommand)
{
    for (tCommandList::iterator it = m_Commands.begin(); it != m_Commands.end(); ++it)
    {
        if (*it == pCommand)
        {
            m_Commands.erase(it);
            return;
        }
    }
}

// retail 82320408: the category list holds each category name of the registered commands once.
void cCommandProcessor::RebuildHelpCategories()
{
    m_vHelpCategories.erase(m_vHelpCategories.begin(), m_vHelpCategories.end());
    for (tCommandList::iterator it = m_Commands.begin(); it != m_Commands.end(); ++it)
    {
        bool bFound = false;
        for (unsigned char i = 0; i < m_vHelpCategories.size(); ++i)
        {
            if (wcscmp((*it)->m_sCategory, m_vHelpCategories[i]) == 0)
            {
                bFound = true;
                break;
            }
        }
        if (!bFound)
        {
            m_vHelpCategories.push_back((*it)->m_sCategory);
        }
    }
}

// retail 82320740
void cCommandProcessor::DumpAllHelpFunction(void* pObject, wchar_t* /*pArgs*/)
{
    cCommandProcessor* pProcessor = static_cast<cCommandProcessor*>(pObject);
    GDb::ConsoleOutput(L"");
    GDb::ConsoleOutput(L"Full List of Help Commands");
    for (unsigned int i = 0; i < pProcessor->m_vHelpCategories.size(); ++i)
    {
        GDb::ConsoleOutput(L"");
        HelpFunction(pProcessor, const_cast<wchar_t*>(pProcessor->m_vHelpCategories[i]));
    }
    GDb::ConsoleOutput(L"");
}

// retail 823207D0. A first word names a category: its commands are listed by name and help text; without one the categories
// are listed in three columns.
void cCommandProcessor::HelpFunction(void* pObject, wchar_t* pArgs)
{
    cCommandProcessor* pProcessor = static_cast<cCommandProcessor*>(pObject);
    int nLength = (int)wcslen(pArgs);
    int nWord = 0;
    if (0 < nLength)
    {
        while (pArgs[nWord] != 0 && pArgs[nWord] != L' ')
        {
            ++nWord;
            if (nWord >= nLength)
            {
                break;
            }
        }
    }
    if (nWord != 0)
    {
        GDb::ConsoleOutput(L"Help in Category: %s", pArgs);
        int nShown = 0;
        if (pProcessor->m_Commands.begin() != pProcessor->m_Commands.end())
        {
            for (tCommandList::iterator it = pProcessor->m_Commands.begin(); it != pProcessor->m_Commands.end(); ++it)
            {
                if (wcsncmp((*it)->m_sCategory, pArgs, nWord) == 0)
                {
                    GDb::ConsoleOutput(L"%-12s - %s", (*it)->m_sName, (*it)->m_sHelp);
                    ++nShown;
                }
            }
            if (nShown != 0)
            {
                return;
            }
        }
        GDb::ConsoleOutput(L"None");
        return;
    }
    GDb::ConsoleOutput(L"Help Categories:");
    unsigned int nCategories = pProcessor->m_vHelpCategories.size();
    for (unsigned int i = 0; i < nCategories; i += 3)
    {
        if (nCategories - i < 3)
        {
            if (nCategories - i < 2)
            {
                GDb::ConsoleOutput(L"%-20s", pProcessor->m_vHelpCategories[i]);
            }
            else
            {
                GDb::ConsoleOutput(L"%-20s %-20s", pProcessor->m_vHelpCategories[i], pProcessor->m_vHelpCategories[i + 1]);
            }
        }
        else
        {
            GDb::ConsoleOutput(L"%-20s %-20s %-20s", pProcessor->m_vHelpCategories[i], pProcessor->m_vHelpCategories[i + 1],
                               pProcessor->m_vHelpCategories[i + 2]);
        }
    }
}

typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> > tWString;

// PROVISIONAL callee name: 823217F0 runs one registered command with its name and argument text (the last four
// arguments are passed through unchanged).
extern bool sub_823217F0(cConsoleCommand* pCommand, const tWString& sName, const tWString& sArgs, int a3, int a4, int a5, int a6);

static __forceinline bool IsCommandSpace(wchar_t c)
{
    return c == 0x20 || c == 9 || c == 10 || c == 0xD;
}

// retail 8231FEF0 PROVISIONAL name (no evidenced real name; 11 callers): runs a ';'-separated command line. Each command
// is looked up by its first word among the registered commands (the +0x5C fallback command gets the whole text when
// none matches); everything except "con" is echoed to the console. Returns false if any command failed.
bool sub_8231FEF0(cCommandProcessor* pProcessor, const wchar_t* pLine, int a3, int a4, int a5, int a6)
{
    bool bResult = true;
    bool bEnd = false;
    for (;;)
    {
        while (IsCommandSpace(*pLine))
        {
            pLine++;
        }
        const wchar_t* pCommandStart = pLine;
        int nLength = 0;
        while (pCommandStart[nLength] != L';')
        {
            if (pCommandStart[nLength] == 0)
            {
                bEnd = true;
                break;
            }
            nLength++;
        }
        int nWord = 0;
        while (!IsCommandSpace(pLine[nWord]) && nWord < nLength)
        {
            nWord++;
        }
        int nArgs = nWord;
        while (IsCommandSpace(pLine[nArgs]) && nArgs < nLength)
        {
            nArgs++;
        }
        if (0 < nWord)
        {
            tWString sName;
            sName.assign(pLine, nWord);
            tWString sArgs;
            sArgs.assign(pLine + nArgs, nLength - nArgs);
            bool bFound = false;
            for (cCommandProcessor::tCommandList::iterator it = pProcessor->m_Commands.begin(); it != pProcessor->m_Commands.end(); ++it)
            {
                cConsoleCommand* pCommand = *it;
                tWString sCommandName;
                sCommandName.assign(pCommand->m_sName, wcslen(pCommand->m_sName));
                if (sName.compare(sCommandName) == 0)
                {
                    bFound = true;
                    if (wcscmp(pLine, L"con") != 0)
                    {
                        GDb::ConsoleOutput(L"> %s", pLine);
                    }
                    if (!sub_823217F0(pCommand, sName, sArgs, a3, a4, a5, a6))
                    {
                        bResult = false;
                    }
                    break;
                }
            }
            if (!bFound)
            {
                cConsoleCommand* pFallback = *reinterpret_cast<cConsoleCommand**>(reinterpret_cast<char*>(pProcessor) + 0x5C);
                if (pFallback == 0)
                {
                    bResult = false;
                }
                else
                {
                    tWString sWhole = sName + L' ' + sArgs;
                    tWString sCopy;
                    sCopy.assign(sWhole, 0, tWString::npos);
                    if (wcscmp(pLine, L"con") != 0)
                    {
                        GDb::ConsoleOutput(L"> %s", pLine);
                    }
                    if (!sub_823217F0(pFallback, sName, sCopy, a3, a4, a5, a6))
                    {
                        bResult = false;
                    }
                }
            }
        }
        if (bEnd)
        {
            if (!bResult)
            {
                if (pCommandStart[0] == L'/' && pCommandStart[1] == L'/')
                {
                    GDb::ConsoleOutput(L"> %s", pLine);
                }
                else
                {
                    GDb::ConsoleOutput(L"Error - Invalid Command \"%s\"", pLine);
                }
            }
            return bResult;
        }
        pLine += nLength + 1;
    }
}

} // namespace Cmd
