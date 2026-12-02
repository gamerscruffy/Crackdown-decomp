// z:\rtw\depts\prog\libraries\shared\commandprocessor\cCommandProcessor.cpp (retail 8231F060..82321..; written so far: RemoveCommand and
// the help category rebuild; the command constructor's AddCommand is inlined in cConsoleCommand.cpp's retail code).
#include <wchar.h>
#include "commandprocessor/cCommandProcessor.h"
#include "graphicaldebug/console.h"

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

} // namespace Cmd
