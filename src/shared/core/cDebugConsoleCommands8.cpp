// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the output strings, so they are PROVISIONAL too.
// Callees that are not decompiled yet keep their retail address as name.
#include "graphicaldebug/console.h"
#include "fundamental/cParser.h"
#include "fundamental/cClass.h"
#include "ai/cCharacterEntityIF.h"
#include "gameobjectmanager/GOMManager.h"
#include "physics/cVehicleController.h"
#include "gamerenderer/cMovableLight.h"
#include "core/cDebugConsoleGlobals.h"
#include <wchar.h>
class cVirtualCamera;

using namespace Fun_Runtime;


// retail 82143DA8: PROVISIONAL console command that enables or disables every cVehicle.
void ConsoleCmd_EnableAllVehicles(void* /*pObject*/, wchar_t* pArgs)
{
    int nEnable = 1;
    cParser parser;
    if (parser.InitString(pArgs))
        parser.HaveInt32(&nEnable);
    cManagerBase::tObjectList* pVehicles = GOM::g_pGameObjectManager->RetObjectList(*g_pClass_cVehicle);
    for (cManagerBase::tObjectList::iterator it = pVehicles->begin(); it != pVehicles->end(); ++it)
    {
        char* pBody = *reinterpret_cast<char**>(reinterpret_cast<char*>(*it) + 0x850);
        if (pBody && pBody - 0x20)
            SetVehicleControllerMode(pBody - 0x20, -(nEnable != 0) & 3);
    }
    GDb::ConsoleOutputA(nEnable ? "All vehicles enabled" : "All vehicles disabled");
}

extern unsigned char Glob_82BA7B2B; // retail 82BA7B2B: the population enabled flag

// retail 8250F370: PROVISIONAL console command "togglepop" (name from the registered string 820BCAE4).
void ConsoleCmd_togglepop(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    Glob_82BA7B2B = (Glob_82BA7B2B == 0);
    GDb::ConsoleOutputA(Glob_82BA7B2B ? "Population is enabled" : "Population is disabled");
}

// retail 8250F3A8: PROVISIONAL console command "disablepop" (name from the registered string 820BCAF8).
void ConsoleCmd_disablepop(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    Glob_82BA7B2B = 0;
    GDb::ConsoleOutputA("Population is disabled.");
}

// retail 8250F3C0: PROVISIONAL console command "enablepop" (name from the registered string 820BCB40).
void ConsoleCmd_enablepop(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    Glob_82BA7B2B = 1;
    GDb::ConsoleOutputA("Population is enabled.");
}

// ---- AI debug-draw / trace toggles (retail registrar 82142878; each is g = !g, no output) ----
bool g_bShowcharactergraphs = false; // retail 82DE233E
bool g_bShowmissiongraphs = false; // retail 82DE233F
bool g_bShowglobalgraph = false; // retail 82DE2344
bool g_bShowaivolumes = false; // retail 82DE2345
bool g_bShowradii = false; // retail 82DE2346
bool g_bShowpatrolroutes = false; // retail 82DE2347
bool g_bShowdestinations = false; // retail 82DE2348
bool g_bShowviewcones = false; // retail 82DE2349
bool g_bShowaccuracycones = false; // retail 82DE234A
bool g_bShowdebuglines = false; // retail 82DE234B
bool g_bShowdebugstrings = false; // retail 82DE234C
bool g_bShowspeechstrings = false; // retail 82DE234D
bool g_bShowanimationstrings = false; // retail 82DE234E
bool g_bShowtargets = false; // retail 82DE234F
bool g_bShowtargetinfo = false; // retail 82DE2350
bool g_bShowpathchecks = false; // retail 82DE2351
bool g_bShowintelliflee = false; // retail 82DE2352
bool g_bShowtraversals = false; // retail 82DE2353
bool g_bShowvisibilitychecks = false; // retail 82DE2354
bool g_bShowistargetblockedchecks = false; // retail 82DE2355
bool g_bShowistargetareaclearchecks = false; // retail 82DE2356
bool g_bShowistargetpathclearchecks = false; // retail 82DE2357
bool g_bShowbullets = false; // retail 82DE2358
bool g_bShowteams = false; // retail 82DE2359
bool g_bShowgangs = false; // retail 82DE235A
bool g_bShowcharacterids = false; // retail 82DE235B
bool g_bShownp = false; // retail 82DE235C
bool g_bShowtransforms = false; // retail 82DE235D
bool g_bShowentities = false; // retail 82DE235E
bool g_bShowagents = false; // retail 82DE235F
bool g_bShowinfoobjects = false; // retail 82DE2360
bool g_bShowmovementtype = false; // retail 82DE2361
bool g_bShowpointlocks = false; // retail 82DE2362
bool g_bEmitevents = false; // retail 82DE2363
bool g_bEmitluacalls = false; // retail 82DE2364
bool g_bDetailedturning = false; // retail 82DE2365

// retail 82143AF0: console command "showcharactergraphs".
void ConsoleCmd_showcharactergraphs(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowcharactergraphs = !g_bShowcharactergraphs;
}

// retail 82143B08: console command "showmissiongraphs".
void ConsoleCmd_showmissiongraphs(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowmissiongraphs = !g_bShowmissiongraphs;
}

// retail 82143B20: console command "showglobalgraph".
void ConsoleCmd_showglobalgraph(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowglobalgraph = !g_bShowglobalgraph;
}

// retail 82143B38: console command "showaivolumes".
void ConsoleCmd_showaivolumes(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowaivolumes = !g_bShowaivolumes;
}

// retail 82143B50: console command "showradii".
void ConsoleCmd_showradii(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowradii = !g_bShowradii;
}

// retail 82143B68: console command "showpatrolroutes".
void ConsoleCmd_showpatrolroutes(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowpatrolroutes = !g_bShowpatrolroutes;
}

// retail 82143B80: console command "showdestinations".
void ConsoleCmd_showdestinations(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowdestinations = !g_bShowdestinations;
}

// retail 82143B98: console command "showviewcones".
void ConsoleCmd_showviewcones(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowviewcones = !g_bShowviewcones;
}

// retail 82143BB0: console command "showaccuracycones".
void ConsoleCmd_showaccuracycones(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowaccuracycones = !g_bShowaccuracycones;
}

// retail 82143BC8: console command "showdebuglines".
void ConsoleCmd_showdebuglines(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowdebuglines = !g_bShowdebuglines;
}

// retail 82143BE0: console command "showdebugstrings".
void ConsoleCmd_showdebugstrings(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowdebugstrings = !g_bShowdebugstrings;
}

// retail 82143BF8: console command "showspeechstrings".
void ConsoleCmd_showspeechstrings(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowspeechstrings = !g_bShowspeechstrings;
}

// retail 82143C10: console command "showanimationstrings".
void ConsoleCmd_showanimationstrings(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowanimationstrings = !g_bShowanimationstrings;
}

// retail 82143C28: console command "showtargets".
void ConsoleCmd_showtargets(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowtargets = !g_bShowtargets;
}

// retail 82143C40: console command "showteams".
void ConsoleCmd_showteams(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowteams = !g_bShowteams;
}

// retail 82143C58: console command "showgangs".
void ConsoleCmd_showgangs(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowgangs = !g_bShowgangs;
}

// retail 82143C70: console command "showcharacterids".
void ConsoleCmd_showcharacterids(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowcharacterids = !g_bShowcharacterids;
}

// retail 82143C88: console command "showtargetinfo".
void ConsoleCmd_showtargetinfo(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowtargetinfo = !g_bShowtargetinfo;
}

// retail 82143CA0: console command "showpathchecks".
void ConsoleCmd_showpathchecks(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowpathchecks = !g_bShowpathchecks;
}

// retail 82143CB8: console command "showintelliflee".
void ConsoleCmd_showintelliflee(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowintelliflee = !g_bShowintelliflee;
}

// retail 82143CD0: console command "showtraversals".
void ConsoleCmd_showtraversals(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowtraversals = !g_bShowtraversals;
}

// retail 82143CE8: console command "showvisibilitychecks".
void ConsoleCmd_showvisibilitychecks(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowvisibilitychecks = !g_bShowvisibilitychecks;
}

// retail 82143D00: console command "showistargetblockedchecks".
void ConsoleCmd_showistargetblockedchecks(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowistargetblockedchecks = !g_bShowistargetblockedchecks;
}

// retail 82143D18: console command "showistargetareaclearchecks".
void ConsoleCmd_showistargetareaclearchecks(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowistargetareaclearchecks = !g_bShowistargetareaclearchecks;
}

// retail 82143D30: console command "showistargetpathclearchecks".
void ConsoleCmd_showistargetpathclearchecks(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowistargetpathclearchecks = !g_bShowistargetpathclearchecks;
}

// retail 82143D48: console command "showbullets".
void ConsoleCmd_showbullets(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowbullets = !g_bShowbullets;
}

// retail 82143D60: console command "showpointlocks".
void ConsoleCmd_showpointlocks(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowpointlocks = !g_bShowpointlocks;
}

// retail 82143D78: console command "emitevents".
void ConsoleCmd_emitevents(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bEmitevents = !g_bEmitevents;
}

// retail 82143D90: console command "emitluacalls".
void ConsoleCmd_emitluacalls(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bEmitluacalls = !g_bEmitluacalls;
}

// retail 821440D8: console command "shownp".
void ConsoleCmd_shownp(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShownp = !g_bShownp;
}

// retail 821440F0: console command "showtransforms".
void ConsoleCmd_showtransforms(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowtransforms = !g_bShowtransforms;
}

// retail 82144108: console command "showentities".
void ConsoleCmd_showentities(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowentities = !g_bShowentities;
}

// retail 82144120: console command "showagents".
void ConsoleCmd_showagents(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowagents = !g_bShowagents;
}

// retail 82144138: console command "showinfoobjects".
void ConsoleCmd_showinfoobjects(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowinfoobjects = !g_bShowinfoobjects;
}

// retail 82144150: console command "showmovementtype".
void ConsoleCmd_showmovementtype(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowmovementtype = !g_bShowmovementtype;
}

// retail 82144300: console command "detailedturning".
void ConsoleCmd_detailedturning(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bDetailedturning = !g_bDetailedturning;
}

// ---- Console commands found by scanning every Cmd::cConsoleCommand::Add (82321728) call site ----
// Globals below are provisional copies of the retail flags (address in comment); owners are not modelled yet.
bool g_bCcc = false; // retail 82DE2366
bool g_bToggleskillpickuptest = false; // retail 82BA7B29
bool g_bUsesecondcontrollerforhelicam = false; // retail 82DE25B4
bool g_bPause = false; // retail 82DE25E7
int g_nFps = 0; // retail 82DE4F14
bool g_bTogglehud = false; // retail 82BAA3A3
bool g_bToggleshowhudachievements = false; // retail 82BAA3A4
bool g_bTogglepatrolroutechecking = false; // retail 82DE236F
bool g_bTogglehdcache = false; // retail 82DE25F6
bool g_bA_Anim = false; // retail 82DE248E
bool g_bToggleEnforcerManager = false; // retail 82BA8D47
bool g_bEnableMassiveCoop = true; // retail 82BA9C67
bool g_bTwoPlayerMode = false; // retail 82DE279E
bool g_bScriptDebuggerOn = false; // retail 82DE4006
bool g_bDisableMissions = true; // retail 82BA740E
bool g_bDont_load_particles = true; // retail 82BA72A0
bool g_bIgnorecmdbuf = false; // retail 82DE279C
bool g_bStepframe = false; // retail 82DE25B1
bool g_bQuitRequested = false; // retail 82DE4F3C
bool g_bQuitFlag2 = true; // retail 82BA888E (cleared by quit/exit)
bool g_bTogglesun = false; // retail 82BAA3AF
bool g_bTogglesunMirror = false; // retail 83194DF0
void sub_8228B440(cVirtualCamera* pThis, int nValue); // selects camera mode nMode
extern void sub_82743800(int a, int b); // retail quit-now/reboot helper
extern void sub_824A8EE0(void* pObject, wchar_t* pArgs); // retail reset-metrics worker

// retail 82144318: console command "ccc".
void ConsoleCmd_ccc(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bCcc = !g_bCcc;
}

// retail 8226F2D8: console command "A_Anim".
void ConsoleCmd_A_Anim(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bA_Anim = !g_bA_Anim;
}

// retail 82293FD8: console command "crcam".
void ConsoleCmd_crcam(void* pObject, wchar_t* /*pArgs*/)
{
    *(reinterpret_cast<bool*>(pObject) + 0x17A5) = !*(reinterpret_cast<bool*>(pObject) + 0x17A5);
}

// retail 82293FF0: console command "autocam".
void ConsoleCmd_autocam(void* pObject, wchar_t* /*pArgs*/)
{
    sub_8228B440((cVirtualCamera*)pObject, 6);
}

// retail 82293FF8: console command "fixcamera".
void ConsoleCmd_fixcamera(void* pObject, wchar_t* /*pArgs*/)
{
    sub_8228B440((cVirtualCamera*)pObject, 14);
}

// retail 82294000: console command "fixtrcam".
void ConsoleCmd_fixtrcam(void* pObject, wchar_t* /*pArgs*/)
{
    sub_8228B440((cVirtualCamera*)pObject, 15);
}

// retail 82294008: console command "satcam".
void ConsoleCmd_satcam(void* pObject, wchar_t* /*pArgs*/)
{
    sub_8228B440((cVirtualCamera*)pObject, 17);
}

// retail 82294038: console command "flycam".
void ConsoleCmd_flycam(void* pObject, wchar_t* /*pArgs*/)
{
    sub_8228B440((cVirtualCamera*)pObject, 20);
}

// retail 82328720: console command "quit".
void ConsoleCmd_quit(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bQuitFlag2 = false;
    g_bQuitRequested = true;
}

// retail 82328740: console command "quitnow".
void ConsoleCmd_quitnow(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    sub_82743800(0, 0);
}

// retail 82328750: console command "togglehud".
void ConsoleCmd_togglehud(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bTogglehud = !g_bTogglehud;
}

// retail 82328768: console command "toggleshowhudachievements".
void ConsoleCmd_toggleshowhudachievements(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bToggleshowhudachievements = !g_bToggleshowhudachievements;
}

// retail 823294A8: console command "togglesun".
void ConsoleCmd_togglesun(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bTogglesun = !g_bTogglesun;
    g_bTogglesunMirror = g_bTogglesun;
}

// retail 82329D88: console command "fps".
void ConsoleCmd_fps(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_nFps = !g_nFps;
}

// retail 82329DA0: console command "TwoPlayerMode".
void ConsoleCmd_TwoPlayerMode(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bTwoPlayerMode = true;
}

// retail 82329DB0: console command "EnableMassiveCoop".
void ConsoleCmd_EnableMassiveCoop(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bEnableMassiveCoop = false;
}

// retail 82329DC0: console command "ScriptDebuggerOn".
void ConsoleCmd_ScriptDebuggerOn(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bScriptDebuggerOn = true;
}

// retail 82329DD0: console command "DisableMissions".
void ConsoleCmd_DisableMissions(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bDisableMissions = false;
}

// retail 8232AE60: console command "usesecondcontrollerforhelicam".
void ConsoleCmd_usesecondcontrollerforhelicam(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bUsesecondcontrollerforhelicam = !g_bUsesecondcontrollerforhelicam;
}

// retail 8232BA60: console command "togglepatrolroutechecking".
void ConsoleCmd_togglepatrolroutechecking(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bTogglepatrolroutechecking = !g_bTogglepatrolroutechecking;
}

// retail 8232BD00: console command "pause".
void ConsoleCmd_pause(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bPause = !g_bPause;
}

// retail 8232BD18: console command "stepframe".
void ConsoleCmd_stepframe(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bPause = true;
    g_bStepframe = true;
}

// retail 8232C4E0: console command "togglehdcache".
void ConsoleCmd_togglehdcache(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bTogglehdcache = !g_bTogglehdcache;
}

// retail 823BD5C8: console command "ignorecmdbuf".
void ConsoleCmd_ignorecmdbuf(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bIgnorecmdbuf = true;
}

// retail 823C6740: console command "toggleEnforcerManager".
void ConsoleCmd_toggleEnforcerManager(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bToggleEnforcerManager = !g_bToggleEnforcerManager;
}

// retail 824A8FB0: console command "resetmetrics".
void ConsoleCmd_resetmetrics(void* pObject, wchar_t* pArgs)
{
    sub_824A8EE0(pObject, pArgs);
}

// retail 82547488: console command "toggleskillpickuptest".
void ConsoleCmd_toggleskillpickuptest(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bToggleskillpickuptest = !g_bToggleskillpickuptest;
}

// retail 825E6FA8: console command "dont_load_particles".
void ConsoleCmd_dont_load_particles(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bDont_load_particles = false;
}

// ---- batch 2: small integer-only handlers (callee/global addresses are retail; unmodelled ones are provisional) ----
extern char* g_pUnknown82DE27E4;   // retail 82DE27E4 (game session manager)
extern char* g_pUnknown82DE2674;   // retail 82DE2674 (cGameManager instance)
extern char* g_pUnknown82DE26EC;   // retail 82DE26EC (cMovableLight first instance)
extern char* g_pUnknown82DE3EA0;   // retail 82DE3EA0 (game manager)
extern void* g_pHelicamBlocker;    // retail 82DE3EA8
extern char* g_pReplay_82DE3F94;   // retail 82DE3F94 (replay recorder)

char* g_pConsoleCmd_82DE2704 = 0;  // retail 82DE2704 (renderer object; +0xFB70 is a "reload shaders" flag byte)
char* g_pConsoleCmd_82DE403C = 0;  // retail 82DE403C (script system; +0x4AC is the lua_State)
char* g_pConsoleCmd_82DE428C = 0;  // retail 82DE428C (sky renderer)
char* g_pConsoleCmd_82DE4160 = 0;  // retail 82DE4160 (post-process manager)
char* g_pConsoleCmd_835AA6C4 = 0;  // retail 835AA6C4 (frontend mission options)
bool g_bReloadcrowdshaders1 = false; // retail 82BA9140
bool g_bReloadcrowdshaders2 = false; // retail 82BA9142
int g_nShaderReloadCount = 0;        // retail 82DE4228
bool g_bRevertshaders = false;       // retail 82DE4004
bool g_bReloadstreetglowmap = false; // retail 82BA7B28
bool g_bReloadreflectiongeo = false; // retail 82DE4096
bool g_bCltreload1 = false;          // retail 82DE4092
bool g_bCltreload2 = false;          // retail 82DE4093
bool g_bCltreload3 = false;          // retail 82BA6727
bool g_bClttogglebackfacecull = false; // retail 82BA6DF7
bool g_bToggledmorphdebug = false;   // retail 82DE2623
bool g_bNoreplayGate = false;        // retail 82DE25D8
bool g_bNoreplayFlag1 = false;       // retail 82DE25C7
bool g_bNoreplayFlag2 = false;       // retail 82C631F0
bool g_bXuifrontendSkip = false;     // retail 82BAA3CB

extern "C" void luaC_collectgarbage(void* L);
extern void sub_82414BC8(void* pObj);                                     // retail 82414BC8 (tactile effects loader)
extern char g_TactileEffects_82C434C0;                                    // retail 82C434C0
extern void sub_825B0218(char* pSky, const char* pFile, const char* pVs, const char* pPs, char* pA, char* pB);
extern void sub_825D6048();                  // retail 825D6048 (removeambientvfx worker)
extern void HUD_ConsoleCmd_hud_823FF690(void* pObject, wchar_t* pArgs);
extern int SpeedTreeShader_CompilePS_8271E150();
extern bool RTWUberShader_LoadStreetGlow();
extern void cGameSessionManager_SwapActivePlayer();

// retail 821436F8: console command "luagc". Zeroes the GC threshold then runs the collector (luaC_checkGC).
void ConsoleCmd_luagc(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* L = *(char**)(g_pConsoleCmd_82DE403C + 0x4ac);
    char* G = *(char**)(L + 0x10);
    *(unsigned*)(G + 0x20) = 0;
    if (*(unsigned*)(G + 0x24) >= *(unsigned*)(G + 0x20))
        luaC_collectgarbage(L);
}

// retail 821442F0: console command "ReLoadTactileEffects".
void ConsoleCmd_ReLoadTactileEffects(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    sub_82414BC8(&g_TactileEffects_82C434C0);
}

// retail 8232AD48: console command "ILS" (increase level of something on the helicam blocker object, max 5).
void ConsoleCmd_ILS(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    unsigned char* p = (unsigned char*)g_pHelicamBlocker;
    if (!p)
        return;
    if (!*(unsigned char*)(g_pUnknown82DE3EA0 + 8))
        return;
    if (!p[0x8f])
        return;
    if (p[0x8a] >= 5)
        return;
    p[0x8a] = p[0x8a] + 1;
    p[0x8f] = 0;
}

// retail 8232AD98: console command "DLS" (decrease; mirror of ILS, min 1).
void ConsoleCmd_DLS(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    unsigned char* p = (unsigned char*)g_pHelicamBlocker;
    if (!p)
        return;
    if (!*(unsigned char*)(g_pUnknown82DE3EA0 + 8))
        return;
    if (!p[0x8f])
        return;
    if (p[0x8a] <= 1)
        return;
    p[0x8a] = p[0x8a] + 0xff;
    p[0x8f] = 0;
}

// retail 8232AD28: console command "swap". Retail also loads r3 = 82DE27E4 for the callee (the session manager).
void ConsoleCmd_swap(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pHelicamBlocker)
        return;
    cGameSessionManager_SwapActivePlayer();
}

// retail 82329770: console command "todwriteparams".
void ConsoleCmd_todwriteparams(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    GameRenderer::cMovableLight* pLight = (GameRenderer::cMovableLight*)g_pUnknown82DE26EC;
    if (!pLight)
        return;
    pLight->SaveParams();
}

// retail 8232C410: console command "flushcmdbuf".
void ConsoleCmd_flushcmdbuf(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* p = g_pConsoleCmd_82DE2704;
    if (!p)
        return;
    p[0xFB70] = 1;
}

// retail 825B4B80: console command "rebuildskyshader".
void ConsoleCmd_rebuildskyshader(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* pSky = g_pConsoleCmd_82DE428C;
    sub_825B0218(pSky, "d:\\VFX\\shader_skybox.fx", "vsSkybox", "psSkybox", pSky + 0x3c, pSky + 0x40);
}

// retail 8232C4F8: console command "reloadcrowdshaders".
void ConsoleCmd_reloadcrowdshaders(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bReloadcrowdshaders1 = true;
    g_bReloadcrowdshaders2 = true;
}

// retail 823FF688: console command "hud" (forwarder to the HUD manager's handler).
void ConsoleCmd_hud(void* pObject, wchar_t* pArgs)
{
    HUD_ConsoleCmd_hud_823FF690(pObject, pArgs);
}

// retail 8250AC90: console command "reloadshaders".
void ConsoleCmd_reloadshaders(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pConsoleCmd_82DE2704)
        g_pConsoleCmd_82DE2704[0xFB70] = 1;
    g_nShaderReloadCount = g_nShaderReloadCount + 1;
}

// retail 8250ACC8: console command "revertshaders".
void ConsoleCmd_revertshaders(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* p = g_pConsoleCmd_82DE2704;
    g_bRevertshaders = true;
    g_nShaderReloadCount = g_nShaderReloadCount + 1;
    if (p)
        p[0xFB70] = 1;
}

// retail 8250AD28: console command "reloadspeedtreeshaders".
void ConsoleCmd_reloadspeedtreeshaders(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pConsoleCmd_82DE2704)
        g_pConsoleCmd_82DE2704[0xFB70] = 1;
    SpeedTreeShader_CompilePS_8271E150();
}

// retail 8250ADE0: console command "reloadpostprocessshaders": invalidates seven cached shader ids (+0x44 = -1).
void ConsoleCmd_reloadpostprocessshaders(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* p = g_pConsoleCmd_82DE4160;
    *(int*)(*(char**)(p + 0x10c) + 0x44) = -1;
    *(int*)(*(char**)(p + 0x110) + 0x44) = -1;
    *(int*)(*(char**)(p + 0x114) + 0x44) = -1;
    *(int*)(*(char**)(p + 0x118) + 0x44) = -1;
    *(int*)(*(char**)(p + 0x11c) + 0x44) = -1;
    *(int*)(*(char**)(p + 0x120) + 0x44) = -1;
    *(int*)(*(char**)(p + 0x100) + 0x44) = -1;
}

// retail 8250AE28: console command "reloadstreetglowmap".
void ConsoleCmd_reloadstreetglowmap(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bReloadstreetglowmap = true;
    RTWUberShader_LoadStreetGlow();
}

// retail 8250AE38: console command "reloadreflectiongeo".
void ConsoleCmd_reloadreflectiongeo(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bReloadreflectiongeo = true;
}

// retail 8250AE70: console command "cltreload".
void ConsoleCmd_cltreload(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bCltreload2 = true;
    g_bCltreload3 = true;
    g_bCltreload1 = true;
}

// retail 8250AEE0: console command "clttogglebackfacecull".
void ConsoleCmd_clttogglebackfacecull(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bClttogglebackfacecull = !g_bClttogglebackfacecull;
}

// retail 82528808: console command "toggledmorphdebug".
void ConsoleCmd_toggledmorphdebug(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bToggledmorphdebug = !g_bToggledmorphdebug;
}

// retail 82535420: console command "noreplay".
void ConsoleCmd_noreplay(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (!g_bNoreplayGate)
        g_bNoreplayFlag1 = false;
    char* pReplay = g_pReplay_82DE3F94;
    if (pReplay[0x580])
        return;
    *(int*)(pReplay + 0x24c) = 0;
    g_bNoreplayFlag2 = false;
}

// retail 825D65C0: console command "removeambientvfx".
void ConsoleCmd_removeambientvfx(void* pObject, wchar_t* pArgs)
{
    sub_825D6048(); // def takes no args
}

// retail 8260D418: console command "xuifrontend_skip" (pObject = the frontend scene; +0x28 = skip flag).
void ConsoleCmd_xuifrontend_skip(void* pObject, wchar_t* /*pArgs*/)
{
    *(int*)((char*)pObject + 0x28) = 1;
    g_bXuifrontendSkip = false;
}

// retail 8260E390: console command "access_all_missions".
void ConsoleCmd_access_all_missions(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_pConsoleCmd_835AA6C4[0x29c] = 1;
}

// retail 8260E3A8: console command "start_all_missions".
void ConsoleCmd_start_all_missions(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_pConsoleCmd_835AA6C4[0x2c0] = 1;
}

// retail 8260E3C0: console command "disable_main_intro".
void ConsoleCmd_disable_main_intro(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_pConsoleCmd_835AA6C4[0x304] = 1;
}

// retail 8260E3D8: console command "disable_main_outro".
void ConsoleCmd_disable_main_outro(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_pConsoleCmd_835AA6C4[0x305] = 1;
}

// retail 8260E638: console command "xuifrontend_disable_loading".
void ConsoleCmd_xuifrontend_disable_loading(void* pObject, wchar_t* /*pArgs*/)
{
    *((char*)pObject + 0x188) = 1;
}

// retail 8260E940: console command "end_time_trial": only in game states 3/4, calls vtable slot 0x124 (index 73) with 0.
void ConsoleCmd_end_time_trial(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if ((unsigned)(*(int*)(g_pUnknown82DE27E4 + 0x304) - 3) > 1)
        return;
    char* pMgr = g_pUnknown82DE2674;
    typedef void (*tSlot)(char*, int);
    ((tSlot)(*(void***)pMgr)[0x124 / 4])(pMgr, 0);
}
bool g_bCapForceFx = false;              // retail 82BA8ECA
void* g_apLightShaderObjects[8] = { 0 }; // retail 82DE40E4

// retail 82327CE8: console command "assert". Tail-calls the wide string compare against L"rws"; the result is unused.
void ConsoleCmd_assert(void* /*pObject*/, wchar_t* pArgs)
{
    _wcsicmp(pArgs, L"rws");
}

// retail 823B1F08: console command "screencapture": flags the capture object to grab a frame.
void ConsoleCmd_screencapture(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pCaptureObject)
        *(reinterpret_cast<unsigned char*>(g_pCaptureObject) + 0x3C) = 1;
}

// retail 823B2018: console command "stopmc".
void ConsoleCmd_stopmc(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pCaptureObject)
        *(reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(g_pCaptureObject) + 0x30)) = 0.0f; // retail constant 82C43080
}

// retail 823B2040: console command "startmc".
void ConsoleCmd_startmc(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pCaptureObject)
    {
        unsigned char* p = reinterpret_cast<unsigned char*>(g_pCaptureObject);
        *reinterpret_cast<float*>(p + 0x30) = 25000.0f; // retail constant 820ED790
        p[0x3C] = 1;
        p[0x3D] = 1;
    }
}

// retail 823B2070: console command "resetfc".
void ConsoleCmd_resetfc(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pCaptureObject)
        *reinterpret_cast<int*>(reinterpret_cast<unsigned char*>(g_pCaptureObject) + 0x40) = 0;
}

// retail 823B2140: console command "capdefaultfx".
void ConsoleCmd_capdefaultfx(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bCapForceFx = false;
}

// retail 823B2150: console command "capforcefx".
void ConsoleCmd_capforcefx(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bCapForceFx = true;
}

// retail 8250AC58: console command "widescreen": toggles the aspect ratio between 4:3 and 16:9.
void ConsoleCmd_widescreen(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_f82BAA498 < 1.4f)
        g_f82BAA498 = 16.0f / 9.0f;
    else
        g_f82BAA498 = 4.0f / 3.0f;
}

// retail 8250AD50: console command "reloadafterlightshaders": clears the field at +0x44 of each of the 8 objects.
void ConsoleCmd_reloadafterlightshaders(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    for (int i = 0; i < 8; ++i)
    {
        if (g_apLightShaderObjects[i])
            *reinterpret_cast<int*>(reinterpret_cast<unsigned char*>(g_apLightShaderObjects[i]) + 0x44) = -1;
    }
}
