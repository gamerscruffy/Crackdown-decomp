// z:\rtw\depts\prog\libraries\shared\graphicaldebug\cconsole.cpp (path from the 2006/2007 Release builds; that
// GDb::ConsoleOutput lives in this file is a guess). Part: ConsoleOutput only.
#include "graphicaldebug/console.h"
#include <stdio.h>
#include <stdarg.h>

namespace GDb
{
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
