// PROVISIONAL file: debug console commands registered by retail 82322F28. Which retail .cpp held them is unknown;
// command names come from the registration strings, globals are named after the first command using them.
// Generated from retail by instruction-shape templates (toggle, enable, float set/show).
#include "graphicaldebug/console.h"
#include <stdio.h>

bool g_bTogglelod4env = true; // retail 82BA66F2

// retail 82605F68: console command "togglelod4env".
void ConsoleCmd_togglelod4env(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglelod4env = nValue != 0;
    }
    else
    {
        g_bTogglelod4env = !g_bTogglelod4env;
    }
    GDb::ConsoleOutput(L"LOD4 Environment is now %s.", g_bTogglelod4env ? L"on" : L"off");
}
