// z:\rtw\depts\prog\libraries\shared\commandprocessor\cCommandProcessor.h (Burn: Cmd::cCommandProcessor, size 0x11d20 there).
// PROVISIONAL partial layout: only what retail 8231FE10, 82320408 and the console command constructor 82321728 touch.
// CD1 keeps the commands in a std::list at +0x50 where Burn has a cMap at +0x4C; the help category vector is at +0x60 in both.
#ifndef CCOMMANDPROCESSOR_H
#define CCOMMANDPROCESSOR_H

#include <list>
#include <wchar.h>
#include "fundamental/Memory.h"
#include "fundamental/cVector.h"
#include "commandprocessor/cConsoleCommand.h"

// retail 82384160: list<cConsoleCommand*>::_Insert stays out of line (the console command constructor's push_back calls it),
// like cLog.cpp's list<cLog*> copy. Stock VS2005 <list> body, only noinline added.
template<> inline __declspec(noinline) void
std::list<Cmd::cConsoleCommand*, Fun_Runtime::cAllocator<Cmd::cConsoleCommand*, eMem_Debugger> >::_Insert(iterator _Where,
                                                                                                 Cmd::cConsoleCommand* const& _Val)
{
    _Nodeptr _Pnode = _Where._Mynode();
    _Nodeptr _Newnode = _Buynode(_Pnode, _Prevnode(_Pnode), _Val);
    _Incsize(1);
    _Prevnode(_Pnode) = _Newnode;
    _Nextnode(_Prevnode(_Newnode)) = _Newnode;
}

namespace Cmd
{

class cCommandProcessor
{
public:
    typedef std::list<cConsoleCommand*, Fun_Runtime::cAllocator<cConsoleCommand*, eMem_Debugger> > tCommandList;
    typedef Fun_Runtime::cVector<const wchar_t*, Fun_Runtime::cAllocator<const wchar_t*, eMem_Debugger> > tHelpCatVec;

    static void DumpAllHelpFunction(void* pObject, wchar_t* pArgs); // retail 82320740 (the "dumpallhelp" command; pObject is the processor); Burn's name
    static void HelpFunction(void* pObject, wchar_t* pArgs);       // retail 823207D0 (the "help" command; pObject is the processor); Burn's name

    // retail inlined into the console command constructor 82321728; Burn's name. A command whose name is already
    // registered is not added again.
    __forceinline bool AddCommand(cConsoleCommand* pCommand)
    {
        for (tCommandList::iterator it = m_Commands.begin(); it != m_Commands.end(); ++it)
        {
            if (wcscmp(pCommand->m_sName, (*it)->m_sName) == 0)
            {
                return false;
            }
        }
        m_Commands.push_back(pCommand);
        RebuildHelpCategories();
        return true;
    }
    void RemoveCommand(cConsoleCommand* pCommand); // retail 8231FE10 (18 callers); Burn's name
    __declspec(noinline) void RebuildHelpCategories();               // retail 82320408 PROVISIONAL name (Burn has AddHelpCategory(const wchar_t*))

    unsigned char m_Unknown00[0x50];
    tCommandList m_Commands;                       // +0x50 (allocator, head, size)
    unsigned char m_Unknown5C[0x60 - 0x5C];
    tHelpCatVec m_vHelpCategories;                 // +0x60 (begin +0x64, end +0x68)
};

extern cCommandProcessor* g_pCommandProcessor;     // retail 82DE25A4 PROVISIONAL name

} // namespace Cmd

#endif // CCOMMANDPROCESSOR_H
