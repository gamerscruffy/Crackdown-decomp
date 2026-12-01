// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the registration strings, globals are named
// after the command using them.
#include "graphicaldebug/console.h"
#include "fundamental/cParser.h"

using namespace Fun_Runtime;

// PROVISIONAL: only the slot the command calls is known (vtable +0x0C).
class cHudElement
{
public:
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Unknown08();
    virtual void Refresh();
};

extern const wchar_t* g_apScriptErrorLevelNames[4]; // retail 82CFF5A8 (not decompiled yet)

unsigned int g_nScriptErrorLevel = 3;      // retail 82BA7AE0
bool g_bProbabilityOfSuccess = true;       // retail 82BA73FF
unsigned char* g_pHud = 0;                 // retail 82DE40A8 (PROVISIONAL type)

// retail 82562728: console command "setscripterrorlevel".
void ConsoleCmd_setscripterrorlevel(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    unsigned int nLevel = g_nScriptErrorLevel;
    parser.HaveInt32((int*)&nLevel);
    if (nLevel <= 3)
    {
        g_nScriptErrorLevel = nLevel;
        GDb::ConsoleOutput(L"Script error level set to %s", g_apScriptErrorLevelNames[nLevel]);
    }
    else
    {
        GDb::ConsoleOutput(L"Parameter must be one of:");
        GDb::ConsoleOutput(L"\t0(%s)", g_apScriptErrorLevelNames[0]);
        GDb::ConsoleOutput(L"\t1(%s)", g_apScriptErrorLevelNames[1]);
        GDb::ConsoleOutput(L"\t2(%s)", g_apScriptErrorLevelNames[2]);
        GDb::ConsoleOutput(L"\t3(%s)", g_apScriptErrorLevelNames[3]);
    }
}

// retail 825876F0: console command "SetProbabilityOfSuccess".
void ConsoleCmd_SetProbabilityOfSuccess(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    int nValue = 0;
    parser.InitString(pArgs);
    parser.HaveInt32(&nValue);
    if (nValue != 0)
    {
        unsigned char* pHud = g_pHud;
        g_bProbabilityOfSuccess = true;
        if (pHud != 0)
        {
            cHudElement* pElement = *(cHudElement**)(*(unsigned char**)(pHud + 0x6C) + 0x8);
            pElement->Refresh();
        }
    }
    else
    {
        g_bProbabilityOfSuccess = false;
    }
    GDb::ConsoleOutput(L"Probability of Success HUD element is now %s.", g_bProbabilityOfSuccess ? L"on" : L"off");
}
