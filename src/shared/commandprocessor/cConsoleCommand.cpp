// z:\rtw\depts\prog\libraries\shared\commandprocessor\cConsoleCommand.cpp (retail 82321728; the rest of the file is not written yet).
#include "commandprocessor/cConsoleCommand.h"
#include "commandprocessor/cCommandProcessor.h"

namespace Cmd
{

// retail 82321728
void cConsoleCommand::Add(const wchar_t* sName, tConsoleCommandFn pCommand, void* pObject, const wchar_t* sHelp,
                          const wchar_t* sCategory, bool bSync, tConsoleCommandExFn pCommandEx)
{
    m_sName = sName;
    m_pCommand = pCommand;
    m_pObject = pObject;
    m_sHelp = sHelp;
    m_sCategory = sCategory;
    m_pNext = 0;
    m_bSync = bSync;
    m_pCommandEx = pCommandEx;
    if (g_pCommandProcessor != 0)
    {
        g_pCommandProcessor->AddCommand(this);
    }
}

cConsoleCommand::~cConsoleCommand()
{
    if (g_pCommandProcessor != 0)
    {
        g_pCommandProcessor->RemoveCommand(this);
    }
}

} // namespace Cmd
