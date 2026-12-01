// PROVISIONAL file: debug console commands registered by retail 82410A98. Which retail .cpp held them is unknown;
// command names come from the registration strings, globals are named after the first command using them.
// Generated from retail by instruction-shape templates (toggle, enable, float set/show).
#include "graphicaldebug/console.h"
#include <stdio.h>

bool g_bToggledebuginput = false; // retail 82DE2924

// retail 82411CE0: console command "toggledebuginput".
void ConsoleCmd_toggledebuginput(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggledebuginput = nValue != 0;
    }
    else
    {
        g_bToggledebuginput = !g_bToggledebuginput;
    }
    GDb::ConsoleOutput(L"Debug Input is now %s.", g_bToggledebuginput ? L"on" : L"off");
}
