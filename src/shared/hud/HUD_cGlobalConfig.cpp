// z:\rtw\depts\prog\libraries\shared\hud\hud_cglobalconfig.h
// Lazy accessor for the empty (1-byte) global HUD config singleton (PROVISIONAL name).
#include "fundamental/Memory.h"

static const char kGlobalConfigHeader[] = "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/HUD_cGlobalConfig.h";

// retail 823D3868
void* HUD_cGlobalConfig_GetInstance()
{
    static void* s_pInstance = new((eMemType)0x33, kGlobalConfigHeader, 0x1b) char[1];
    return s_pInstance;
}
