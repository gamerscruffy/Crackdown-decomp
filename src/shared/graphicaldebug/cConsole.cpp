// z:\rtw\depts\prog\libraries\shared\graphicaldebug\cconsole.cpp (path from the 2006/2007 Release builds; that
// GDb::ConsoleOutput lives in this file is a guess). Part: ConsoleOutput only.
#include "graphicaldebug/console.h"
#include <stdio.h>
#include <stdarg.h>

extern char* g_pUnknown82DE3EA0; // retail 82DE3EA0 (PROVISIONAL name: the object whose slot +0x34 shows the text)
extern char* g_pUnknown82DE3F3C; // retail 82DE3F3C (PROVISIONAL name)
extern void* g_pUnknown82E5B3E0; // retail 82E5B3E0 (PROVISIONAL name)

namespace GDb
{
    // retail 82321510. Raw-offset translation: the first argument is treated as a pointer (a cGameBase-style host whose
    // owner object sits 0xAB8 before it); the 3rd/4th parameters are never read by retail. Only returns early when the
    // target is null/the other global target/has no +0xC4, or the global's +0x321 flag is clear; otherwise looks the
    // target's type byte (+0x23 of its +0xC4 record) up in the global's list at +0x2BC and calls the global's slot +0x34.
    void CommonConsoleOutput(int nChannel, const wchar_t* pText, bool /*bNewLine*/, bool /*bHighlight*/)
    {
        char* pConsole = g_pUnknown82DE3EA0;
        bool bSkip = true;
        char* pTarget = reinterpret_cast<char*>(nChannel);
        char* pOwner = 0;
        if (pTarget != 0)
        {
            pOwner = pTarget - 0xAB8;
            if (pOwner != 0 && pConsole != 0)
            {
                char* pOther = g_pUnknown82DE3F3C != 0 ? g_pUnknown82DE3F3C + 0xAB8 : 0;
                if (pTarget != pOther && *(int*)(pOwner + 0xC4) != 0 && *(unsigned char*)(pConsole + 0x321) != 0)
                    bSkip = false;
            }
        }
        if (bSkip)
            return;
        unsigned char nType = *(unsigned char*)(*(char**)(pOwner + 0xC4) + 0x23);
        int nFound = 0;
        for (char* pNode = *(char**)(pConsole + 0x2BC); pNode != 0; pNode = *(char**)(pNode + 4))
        {
            char* pEntry = *(char**)(pNode + 0xC);
            if (*(unsigned char*)(pEntry + 0x50) == nType)
            {
                nFound = (int)pEntry;
                break;
            }
        }
        struct sResult { char m_Unknown[0x10]; } tmp;
        typedef sResult* (*tSlot34)(sResult* pOut, void* pThis, const wchar_t* pText, int a, void* pGlobal, int nFound);
        ((tSlot34)(*(void***)pConsole)[0x34 / 4])(&tmp, pConsole, pText, 0, g_pUnknown82E5B3E0, nFound);
    }

    // retail 823216B0
    void ConsoleOutput(const wchar_t* fmt, ...)
    {
        wchar_t buffer[255];
        va_list args;
        va_start(args, fmt);
        _vsnwprintf_s(buffer, 255, _TRUNCATE, fmt, args);
        va_end(args);
        buffer[254] = 0;
        CommonConsoleOutput(0, buffer, true, false);
    }
}
