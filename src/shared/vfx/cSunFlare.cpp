// z:\rtw\depts\prog\libraries\shared\vfx\cSunFlare.cpp (part: only the "SunFlare" debug console command callbacks so far)
// The commands are registered by retail 825B4E68 (not yet decompiled; a constructor run from static initialiser
// 82B40030 that embeds the three Cmd::cConsoleCommand objects at +0x40/+0x60/+0x80 of its object).
#include <stdlib.h>
#include <wchar.h>

int g_nSunFlareAlphaTest = 230; // retail 82BA714C
float g_fSunFlareTwilightSize = 4000.0f; // retail 82BA7150
float g_fSunFlareTwilightDuration = 0.03f; // retail 82BA7154
int g_bSunFlareAlphaTestOverride = 0; // retail 82DE4298 (.bss; also read by retail 8259FC00)

// retail 825B4DB0: console command "sunflarealphatest" ("-1 to use RWS value").
void ConsoleCmd_sunflarealphatest(void* /*pObject*/, wchar_t* pArgs)
{
    int nAlphaTest = _wtoi(pArgs);
    if (nAlphaTest >= 0)
    {
        g_nSunFlareAlphaTest = nAlphaTest;
        g_bSunFlareAlphaTestOverride = 1;
    }
    else
    {
        g_bSunFlareAlphaTestOverride = 0;
    }
}

// retail 825B4E08: console command "SunFlareTwilightSize" ("Set sunflare size at twilight").
void ConsoleCmd_SunFlareTwilightSize(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunFlareTwilightSize = (float)_wtof(pArgs);
}

// retail 825B4E38: registered under the name "SunFlareTwilightSize" too, help "Set duration the sunflare size will be
// special-cased". ORIGINAL BUG: retail 825B4E68 passes the same name string (820D4BCC) for both commands, so this one
// can never be reached by name. Named after its help text here to keep the symbol unique.
void ConsoleCmd_SunFlareTwilightDuration(void* /*pObject*/, wchar_t* pArgs)
{
    g_fSunFlareTwilightDuration = (float)_wtof(pArgs);
}
