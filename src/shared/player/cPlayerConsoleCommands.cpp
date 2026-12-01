// PROVISIONAL file: debug console commands registered by retail 8250B518. Which retail .cpp held them is unknown;
// command names come from the registration strings, globals are named after the first command using them.
// Generated from retail by instruction-shape templates (toggle, enable, float set/show).
#include "graphicaldebug/console.h"
#include <stdio.h>

bool g_bDamagehealth = true; // retail 82BA84E3
bool g_bPosinfo = false; // retail 82DE3F44
bool g_bIntextinfo = false; // retail 82DE3F45
bool g_bControlgraph = false; // retail 82DE3F4B

// retail 8250B208: console command "damagehealth".
void ConsoleCmd_damagehealth(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bDamagehealth = nValue != 0;
    }
    else
    {
        g_bDamagehealth = !g_bDamagehealth;
    }
    GDb::ConsoleOutput(L"Dame effect on health is %s.", g_bDamagehealth ? L"on" : L"off");
}

// retail 8250B010: console command "posinfo".
void ConsoleCmd_posinfo(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bPosinfo = nValue != 0;
    }
    else
    {
        g_bPosinfo = !g_bPosinfo;
    }
    GDb::ConsoleOutput(L"Position info is %s.", g_bPosinfo ? L"on" : L"off");
}

// retail 8250B0B8: console command "intextinfo".
void ConsoleCmd_intextinfo(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bIntextinfo = nValue != 0;
    }
    else
    {
        g_bIntextinfo = !g_bIntextinfo;
    }
    GDb::ConsoleOutput(L"Int/ext info is %s.", g_bIntextinfo ? L"on" : L"off");
}

// retail 8250B160: console command "controlgraph".
void ConsoleCmd_controlgraph(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bControlgraph = nValue != 0;
    }
    else
    {
        g_bControlgraph = !g_bControlgraph;
    }
    GDb::ConsoleOutput(L"Drawing Control Graph is %s.", g_bControlgraph ? L"on" : L"off");
}
