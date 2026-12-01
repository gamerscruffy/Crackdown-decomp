// PROVISIONAL file: debug console commands registered by retail 823B2350. Which retail .cpp held them is unknown;
// command names come from the registration strings, globals are named after the first command using them.
// Generated from retail by instruction-shape templates (toggle, enable, float set/show).
#include "graphicaldebug/console.h"
#include <stdio.h>

bool g_bDrawaabb = false; // retail 82DE26C2
bool g_bTrackdirty = false; // retail 82DE26FF

// retail 823B2200: console command "drawaabb".
void ConsoleCmd_drawaabb(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bDrawaabb = nValue != 0;
    }
    else
    {
        g_bDrawaabb = !g_bDrawaabb;
    }
    GDb::ConsoleOutput(L"Render AABBs %s.", g_bDrawaabb ? L"on" : L"off");
}

// retail 823B22A8: console command "trackdirty".
void ConsoleCmd_trackdirty(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTrackdirty = nValue != 0;
    }
    else
    {
        g_bTrackdirty = !g_bTrackdirty;
    }
    GDb::ConsoleOutput(L"cLODClump SetDirty() tracking %s.", g_bTrackdirty ? L"on" : L"off");
}
