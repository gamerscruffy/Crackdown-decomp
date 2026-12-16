// PROVISIONAL file: debug console commands registered by retail 8232C668. Which retail .cpp held them is unknown;
// command names come from the registration strings, globals are named after the first command using them.
// Generated from retail by instruction-shape templates (toggle, enable, float set/show).
#include "graphicaldebug/console.h"
#include "physics/vehiclepartnames.h"
#include <stdio.h>
#include <string>

bool g_bNewDesignBuild = true; // retail 82BA50F9
bool g_bGputiming = true; // retail 82BA6425
bool g_bToggleTFX = true; // retail 82BA72A1
bool g_bVehicleLearningEnabled = true; // retail 82BA73FD
bool g_bUsehdcache = true; // retail 82BA7B2A
bool g_bToggleControllerSetup = true; // retail 82BA84E0
bool g_bToggleDebugCamFixY = true; // retail 82BA84E2
bool g_bTogglemassive = true; // retail 82BA888C
bool g_bToggleclip = true; // retail 82BA8ECB
bool g_bPausecam = true; // retail 82BA9C66
float g_fCrowdCarsNearCull = 200.0f; // retail 82BAA138
float g_fCrowdCarsNearFade = 20.0f; // retail 82BAA13C
float g_fCrowdCarsFarCull = 3000.0f; // retail 82BAA140
float g_fCrowdCarsShadowDist = 2500.0f; // retail 82BAA144
float g_fCrowdFleeSpeed = 2.5f; // retail 82BAA19C
bool g_bRecordallchecksums = true; // retail 82BAA3A2
bool g_bToggleopaquepass = true; // retail 82BAA3A5
bool g_bTogglealphapass = true; // retail 82BAA3A6
bool g_bToggleoutlines = true; // retail 82BAA3A7
bool g_bToggleafterlights = true; // retail 82BAA3A8
bool g_bToggleclutter = true; // retail 82BAA3A9
bool g_bTogglebloom = true; // retail 82BAA3AA
bool g_bTogglespeedtree = true; // retail 82BAA3AB
bool g_bToggleparticleafterlights = true; // retail 82BAA3AC
bool g_bTogglegloballights = true; // retail 82BAA3AD
bool g_bToggleepilogdepthresolve = true; // retail 82BAA3AE
bool g_bToggledebugtools = true; // retail 82BAA3B0
bool g_bTogglewaterpass = true; // retail 82BAA3B1
bool g_bToggleVehicleSortOptimization = true; // retail 82BAA3B2
bool g_bToggleCameraRayCastOptimization = true; // retail 82BAA3B3
bool g_bToggleVehicleLod1DistOveride = true; // retail 82BAA3B4
bool g_bToggleshadows = true; // retail 82BAA3B5
bool g_bAllowrender = true; // retail 82BAA3B6
bool g_bDefaultnr = true; // retail 82BAA3B7
bool g_bTexdamarea = true; // retail 82BAA3C8
bool g_bTogglecrowdcol = true; // retail 82BAA3C9
bool g_bNewStartPoints = true; // retail 82BAA3CB
bool g_bTogglezwfademethod = true; // retail 82BAA3CC
float g_fCrowdFleeTime = 6.0f; // retail 82BAAB3C
bool g_bGpufence = false; // retail 82DE25B6
bool g_bFastrender = false; // retail 82DE25B7
bool g_bSyncdebugger = false; // retail 82DE25D8
bool g_bExtranetworklogging = false; // retail 82DE25D9
bool g_bResourcethrash = false; // retail 82DE25DA
bool g_bTogglespeedgrass = false; // retail 82DE25E5
bool g_bTogglecolE3 = false; // retail 82DE25E6
bool g_bTogglewatere3hack = false; // retail 82DE25E8
bool g_bToggleAndrewKePerfTest = false; // retail 82DE25E9
bool g_bClearmem = false; // retail 82DE25EB
bool g_bDrawnr = false; // retail 82DE25F0
bool g_bEnvcol = false; // retail 82DE25F1
bool g_bBbdebug = false; // retail 82DE25F2
bool g_bBbdummy = false; // retail 82DE25F3
bool g_bTogglezcullcvp = false; // retail 82DE25F4
bool g_bToggleocc = false; // retail 82DE25F5
bool g_bToggleCrowdLodDisplay = false; // retail 82DE25F7
bool g_bShadvolume = false; // retail 82DE26E2
bool g_bAicharpixelcount = false; // retail 82DE271C
bool g_bHavokVisualDebugger = false; // retail 82DE3EB8
bool g_bHavokTimers = false; // retail 82DE3EB9
bool g_bToggleOriginalHelicam = false; // retail 82DE3F48
bool g_bSpawntiming = false; // retail 82DE3F4A
bool g_bInflatefail = false; // retail 82DE3F98
bool g_bEditscripts = false; // retail 82DE4007
bool g_bSoftlock = false; // retail 82DE406C
bool g_bSafearea = false; // retail 82DE44A2
bool g_bPerfgraph = false; // retail 82DE4D1A

// retail 82327990: console command "spawntiming".
void ConsoleCmd_spawntiming(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bSpawntiming = nValue != 0;
    }
    else
    {
        g_bSpawntiming = !g_bSpawntiming;
    }
    GDb::ConsoleOutput(L"Spawn Timing is %s.", g_bSpawntiming ? L"on" : L"off");
}

// retail 82327B88: console command "safearea".
void ConsoleCmd_safearea(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bSafearea = nValue != 0;
    }
    else
    {
        g_bSafearea = !g_bSafearea;
    }
    GDb::ConsoleOutput(L"Drawing Safe Area is %s.", g_bSafearea ? L"on" : L"off");
}

// retail 82327AE0: console command "resourcethrash".
void ConsoleCmd_resourcethrash(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bResourcethrash = nValue != 0;
    }
    else
    {
        g_bResourcethrash = !g_bResourcethrash;
    }
    GDb::ConsoleOutput(L"Resource Thrash is %s.", g_bResourcethrash ? L"on" : L"off");
}

// retail 823278E8: console command "inflatefail".
void ConsoleCmd_inflatefail(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bInflatefail = nValue != 0;
    }
    else
    {
        g_bInflatefail = !g_bInflatefail;
    }
    GDb::ConsoleOutput(L"Testing of Inflation failures is %s.", g_bInflatefail ? L"on" : L"off");
}

// retail 82327A38: console command "usehdcache".
void ConsoleCmd_usehdcache(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bUsehdcache = nValue != 0;
    }
    else
    {
        g_bUsehdcache = !g_bUsehdcache;
    }
    GDb::ConsoleOutput(L"Mounting Utility Drive is %s.", g_bUsehdcache ? L"on" : L"off");
}

// retail 8232BFD8: console command "gpufence".
void ConsoleCmd_gpufence(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bGpufence = nValue != 0;
    }
    else
    {
        g_bGpufence = !g_bGpufence;
    }
    GDb::ConsoleOutput(L"GPU Fence is now %s", g_bGpufence ? L"ON" : L"OFF");
}

// retail 8232AFD0: console command "fastrender".
void ConsoleCmd_fastrender(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bFastrender = nValue != 0;
    }
    else
    {
        g_bFastrender = !g_bFastrender;
    }
    GDb::ConsoleOutput(L"Fast Rendering is now %s.", g_bFastrender ? L"on" : L"off");
}

// retail 8232B078: console command "envcol".
void ConsoleCmd_envcol(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bEnvcol = nValue != 0;
    }
    else
    {
        g_bEnvcol = !g_bEnvcol;
    }
    GDb::ConsoleOutput(L"StaticEnvironment Collisions are now %s.", g_bEnvcol ? L"on" : L"off");
}

// retail 8232B120: console command "texdamarea".
void ConsoleCmd_texdamarea(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTexdamarea = nValue != 0;
    }
    else
    {
        g_bTexdamarea = !g_bTexdamarea;
    }
    GDb::ConsoleOutput(L"Texture Damage Areas are now %s.", g_bTexdamarea ? L"on" : L"off");
}

// retail 8232B1C8: console command "bbdebug".
void ConsoleCmd_bbdebug(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bBbdebug = nValue != 0;
    }
    else
    {
        g_bBbdebug = !g_bBbdebug;
    }
    GDb::ConsoleOutput(L"Billboard debug is %s.", g_bBbdebug ? L"on" : L"off");
}

// retail 8232B270: console command "bbdummy".
void ConsoleCmd_bbdummy(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bBbdummy = nValue != 0;
    }
    else
    {
        g_bBbdummy = !g_bBbdummy;
    }
    GDb::ConsoleOutput(L"Billboard dummy text is %s.", g_bBbdummy ? L"on" : L"off");
}

// retail 8232B318: console command "NewStartPoints".
void ConsoleCmd_NewStartPoints(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bNewStartPoints = nValue != 0;
    }
    else
    {
        g_bNewStartPoints = !g_bNewStartPoints;
    }
    GDb::ConsoleOutput(L"New start points are now %s.", g_bNewStartPoints ? L"on" : L"off");
}

// retail 8232B9B8: console command "NewDesignBuild".
void ConsoleCmd_NewDesignBuild(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bNewDesignBuild = nValue != 0;
    }
    else
    {
        g_bNewDesignBuild = !g_bNewDesignBuild;
    }
    GDb::ConsoleOutput(L"New Design build method is now %s.", g_bNewDesignBuild ? L"on" : L"off");
}

// retail 8232BD30: console command "pausecam".
void ConsoleCmd_pausecam(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bPausecam = nValue != 0;
    }
    else
    {
        g_bPausecam = !g_bPausecam;
    }
    GDb::ConsoleOutput(L"Pause camera is %s.", g_bPausecam ? L"on" : L"off");
}

// retail 82329DE0: console command "editscripts".
void ConsoleCmd_editscripts(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bEditscripts = nValue != 0;
    }
    else
    {
        g_bEditscripts = !g_bEditscripts;
    }
    GDb::ConsoleOutput(L"Loading individual script files %s.", g_bEditscripts ? L"on" : L"off");
}

// retail 82328BE0: console command "toggleopaquepass".
void ConsoleCmd_toggleopaquepass(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleopaquepass = nValue != 0;
    }
    else
    {
        g_bToggleopaquepass = !g_bToggleopaquepass;
    }
    GDb::ConsoleOutput(L"Opaque render pass is now %s.", g_bToggleopaquepass ? L"on" : L"off");
}

// retail 82328C88: console command "togglealphapass".
void ConsoleCmd_togglealphapass(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglealphapass = nValue != 0;
    }
    else
    {
        g_bTogglealphapass = !g_bTogglealphapass;
    }
    GDb::ConsoleOutput(L"Alpha render pass is now %s.", g_bTogglealphapass ? L"on" : L"off");
}

// retail 82328D30: console command "toggleoutlines".
void ConsoleCmd_toggleoutlines(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleoutlines = nValue != 0;
    }
    else
    {
        g_bToggleoutlines = !g_bToggleoutlines;
    }
    GDb::ConsoleOutput(L"Outline Rendering is now %s.", g_bToggleoutlines ? L"on" : L"off");
}

// retail 823287E0: console command "togglewaterpass".
void ConsoleCmd_togglewaterpass(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglewaterpass = nValue != 0;
    }
    else
    {
        g_bTogglewaterpass = !g_bTogglewaterpass;
    }
    GDb::ConsoleOutput(L"Water render pass is now %s.", g_bTogglewaterpass ? L"on" : L"off");
}

// retail 82328888: console command "togglewatere3hack".
void ConsoleCmd_togglewatere3hack(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglewatere3hack = nValue != 0;
    }
    else
    {
        g_bTogglewatere3hack = !g_bTogglewatere3hack;
    }
    GDb::ConsoleOutput(L"E3 water hack is now %s.", g_bTogglewatere3hack ? L"on" : L"off");
}

// retail 82328DD8: console command "togglebloom".
void ConsoleCmd_togglebloom(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglebloom = nValue != 0;
    }
    else
    {
        g_bTogglebloom = !g_bTogglebloom;
    }
    GDb::ConsoleOutput(L"Bloom Rendering is now %s.", g_bTogglebloom ? L"on" : L"off");
}

// retail 82328F28: console command "togglespeedgrass".
void ConsoleCmd_togglespeedgrass(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglespeedgrass = nValue != 0;
    }
    else
    {
        g_bTogglespeedgrass = !g_bTogglespeedgrass;
    }
    GDb::ConsoleOutput(L"SpeedGrass is now %s.", g_bTogglespeedgrass ? L"on" : L"off");
}

// retail 82329010: console command "togglecolE3".
void ConsoleCmd_togglecolE3(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglecolE3 = nValue != 0;
    }
    else
    {
        g_bTogglecolE3 = !g_bTogglecolE3;
    }
    GDb::ConsoleOutput(L"E3 Collision is now %s.", g_bTogglecolE3 ? L"on" : L"off");
}

// retail 82328E80: console command "togglespeedtree".
void ConsoleCmd_togglespeedtree(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglespeedtree = nValue != 0;
    }
    else
    {
        g_bTogglespeedtree = !g_bTogglespeedtree;
    }
    GDb::ConsoleOutput(L"SpeedTree is now %s.", g_bTogglespeedtree ? L"on" : L"off");
}

// retail 823290B8: console command "toggleafterlights".
void ConsoleCmd_toggleafterlights(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleafterlights = nValue != 0;
    }
    else
    {
        g_bToggleafterlights = !g_bToggleafterlights;
    }
    GDb::ConsoleOutput(L"Afterlight Rendering is now %s.", g_bToggleafterlights ? L"on" : L"off");
}

// retail 82329160: console command "toggleclutter".
void ConsoleCmd_toggleclutter(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleclutter = nValue != 0;
    }
    else
    {
        g_bToggleclutter = !g_bToggleclutter;
    }
    GDb::ConsoleOutput(L"Clutter is now %s.", g_bToggleclutter ? L"on" : L"off");
}

// retail 82329208: console command "toggledebugtools".
void ConsoleCmd_toggledebugtools(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggledebugtools = nValue != 0;
    }
    else
    {
        g_bToggledebugtools = !g_bToggledebugtools;
    }
    GDb::ConsoleOutput(L"Debug Graphics Rendering is now %s.", g_bToggledebugtools ? L"on" : L"off");
}

// retail 823292B0: console command "toggleparticleafterlights".
void ConsoleCmd_toggleparticleafterlights(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleparticleafterlights = nValue != 0;
    }
    else
    {
        g_bToggleparticleafterlights = !g_bToggleparticleafterlights;
    }
    GDb::ConsoleOutput(L"Particle Afterlights Rendering is now %s.", g_bToggleparticleafterlights ? L"on" : L"off");
}

// retail 82329358: console command "togglegloballights".
void ConsoleCmd_togglegloballights(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglegloballights = nValue != 0;
    }
    else
    {
        g_bTogglegloballights = !g_bTogglegloballights;
    }
    GDb::ConsoleOutput(L"Global Lights Rendering is now %s.", g_bTogglegloballights ? L"on" : L"off");
}

// retail 82329400: console command "toggleepilogdepthresolve".
void ConsoleCmd_toggleepilogdepthresolve(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleepilogdepthresolve = nValue != 0;
    }
    else
    {
        g_bToggleepilogdepthresolve = !g_bToggleepilogdepthresolve;
    }
    GDb::ConsoleOutput(L"Epilog depth resolve is now %s.", g_bToggleepilogdepthresolve ? L"on" : L"off");
}

// retail 823294D0: console command "toggleTFX".
void ConsoleCmd_toggleTFX(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleTFX = nValue != 0;
    }
    else
    {
        g_bToggleTFX = !g_bToggleTFX;
    }
    GDb::ConsoleOutput(L"Vehicle Transformation FX is now %s.", g_bToggleTFX ? L"on" : L"off");
}

// retail 82329578: console command "togglezcullcvp".
void ConsoleCmd_togglezcullcvp(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglezcullcvp = nValue != 0;
    }
    else
    {
        g_bTogglezcullcvp = !g_bTogglezcullcvp;
    }
    GDb::ConsoleOutput(L"Z Cull on Chars. and Vehicles is now %s.", g_bTogglezcullcvp ? L"on" : L"off");
}

// retail 82329620: console command "toggleocc".
void ConsoleCmd_toggleocc(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleocc = nValue != 0;
    }
    else
    {
        g_bToggleocc = !g_bToggleocc;
    }
    GDb::ConsoleOutput(L"Occlusion testing is now %s.", g_bToggleocc ? L"on" : L"off");
}

// retail 823296C8: console command "togglezwfademethod".
void ConsoleCmd_togglezwfademethod(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglezwfademethod = nValue != 0;
    }
    else
    {
        g_bTogglezwfademethod = !g_bTogglezwfademethod;
    }
    GDb::ConsoleOutput(L"Fade now %s.", g_bTogglezwfademethod ? L"uses mixed z-writes" : L"has z-writes disabled");
}

// retail 82327E80: console command "togglecrowdcol".
void ConsoleCmd_togglecrowdcol(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglecrowdcol = nValue != 0;
    }
    else
    {
        g_bTogglecrowdcol = !g_bTogglecrowdcol;
    }
    GDb::ConsoleOutput(L"Crowdcol is now %s.", g_bTogglecrowdcol ? L"on" : L"off");
}

// retail 82327FD0: console command "CrowdSpawnRadius".
void ConsoleCmd_CrowdSpawnRadius(void* /*pObject*/, wchar_t* pArgs)
{
    // ORIGINAL BUG: the value is parsed and echoed but never stored anywhere.
    float fValue = 0.0f;
    swscanf(pArgs, L"%f", &fValue);
    GDb::ConsoleOutput(L"Crowd spawn radius is now %f", fValue);
}

// retail 82328028: console command "CrowdMaxCount".
void ConsoleCmd_CrowdMaxCount(void* /*pObject*/, wchar_t* pArgs)
{
    // ORIGINAL BUG: the value is parsed and echoed but never stored anywhere.
    float fValue = 0.0f;
    swscanf(pArgs, L"%f", &fValue);
    GDb::ConsoleOutput(L"Crowd max count is now %f", fValue);
}

// retail 82328080: console command "CrowdLod1SwitchDist".
void ConsoleCmd_CrowdLod1SwitchDist(void* /*pObject*/, wchar_t* pArgs)
{
    // ORIGINAL BUG: the value is parsed and echoed but never stored anywhere.
    float fValue = 0.0f;
    swscanf(pArgs, L"%f", &fValue);
    GDb::ConsoleOutput(L"Crowd lod1 switch dist is now %f", fValue);
}

// retail 823280D8: console command "CrowdLod2SwitchDist".
void ConsoleCmd_CrowdLod2SwitchDist(void* /*pObject*/, wchar_t* pArgs)
{
    // ORIGINAL BUG: the value is parsed and echoed but never stored anywhere.
    float fValue = 0.0f;
    swscanf(pArgs, L"%f", &fValue);
    GDb::ConsoleOutput(L"Crowd lod2 switch dist is now %f", fValue);
}

// retail 82328130: console command "CrowdLod3SwitchDist".
void ConsoleCmd_CrowdLod3SwitchDist(void* /*pObject*/, wchar_t* pArgs)
{
    // ORIGINAL BUG: the value is parsed and echoed but never stored anywhere.
    float fValue = 0.0f;
    swscanf(pArgs, L"%f", &fValue);
    GDb::ConsoleOutput(L"Crowd lod3 switch dist is now %f", fValue);
}

// retail 82328188: console command "CrowdLod4SwitchDist".
void ConsoleCmd_CrowdLod4SwitchDist(void* /*pObject*/, wchar_t* pArgs)
{
    // ORIGINAL BUG: the value is parsed and echoed but never stored anywhere.
    float fValue = 0.0f;
    swscanf(pArgs, L"%f", &fValue);
    GDb::ConsoleOutput(L"Crowd lod4 switch dist is now %f", fValue);
}

// retail 823281E0: console command "CrowdLod5SwitchDist".
void ConsoleCmd_CrowdLod5SwitchDist(void* /*pObject*/, wchar_t* pArgs)
{
    // ORIGINAL BUG: the value is parsed and echoed but never stored anywhere.
    float fValue = 0.0f;
    swscanf(pArgs, L"%f", &fValue);
    GDb::ConsoleOutput(L"Crowd lod5 switch dist  is now %f", fValue);
}

// retail 82328238: console command "CrowdFleeSpeed".
void ConsoleCmd_CrowdFleeSpeed(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) > 0)
    {
        g_fCrowdFleeSpeed = fValue;
    }
    GDb::ConsoleOutput(L"Crowd Flee Max Speed is now %f", g_fCrowdFleeSpeed);
}

// retail 823282A8: console command "CrowdFleeTime".
void ConsoleCmd_CrowdFleeTime(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) > 0)
    {
        g_fCrowdFleeTime = fValue;
    }
    GDb::ConsoleOutput(L"Crowd Flee Time is now %f", g_fCrowdFleeTime);
}

// retail 82327F28: console command "ToggleCrowdLodDisplay".
void ConsoleCmd_ToggleCrowdLodDisplay(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleCrowdLodDisplay = nValue != 0;
    }
    else
    {
        g_bToggleCrowdLodDisplay = !g_bToggleCrowdLodDisplay;
    }
    GDb::ConsoleOutput(L"Crowd display LOD is now %s.", g_bToggleCrowdLodDisplay ? L"on" : L"off");
}

// retail 823284B0: console command "CrowdCarsShadowDist".
void ConsoleCmd_CrowdCarsShadowDist(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) > 0)
    {
        g_fCrowdCarsShadowDist = fValue;
    }
    GDb::ConsoleOutput(L"Crowd shadow dist is now %f", g_fCrowdCarsShadowDist);
}

// retail 82328440: console command "CrowdCarsFarCull".
void ConsoleCmd_CrowdCarsFarCull(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) > 0)
    {
        g_fCrowdCarsFarCull = fValue;
    }
    GDb::ConsoleOutput(L"Crowd far cull dist is now %f", g_fCrowdCarsFarCull);
}

// retail 823283D0: console command "CrowdCarsNearFade".
void ConsoleCmd_CrowdCarsNearFade(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) > 0)
    {
        g_fCrowdCarsNearFade = fValue;
    }
    GDb::ConsoleOutput(L"Crowd near fade dist is now %f", g_fCrowdCarsNearFade);
}

// retail 82328360: console command "CrowdCarsNearCull".
void ConsoleCmd_CrowdCarsNearCull(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) > 0)
    {
        g_fCrowdCarsNearCull = fValue;
    }
    GDb::ConsoleOutput(L"Crowd cars near cull dist is now %f", g_fCrowdCarsNearCull);
}

// retail 82328520: console command "aicharpixelcount".
void ConsoleCmd_aicharpixelcount(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bAicharpixelcount = nValue != 0;
    }
    else
    {
        g_bAicharpixelcount = !g_bAicharpixelcount;
    }
    GDb::ConsoleOutput(L"AI Char Pixel counts are now %s", g_bAicharpixelcount ? L"On" : L"Off");
}

// retail 82329788: console command "toggleshadows".
void ConsoleCmd_toggleshadows(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleshadows = nValue != 0;
    }
    else
    {
        g_bToggleshadows = !g_bToggleshadows;
    }
    GDb::ConsoleOutput(L"Shadow Mapping is now %s.", g_bToggleshadows ? L"on" : L"off");
}

// retail 8232B760: console command "toggleclip".
void ConsoleCmd_toggleclip(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleclip = nValue != 0;
    }
    else
    {
        g_bToggleclip = !g_bToggleclip;
    }
    GDb::ConsoleOutput(L"Clipping is now %s.", g_bToggleclip ? L"on" : L"off");
}

// retail 82329830: console command "shadvolume".
void ConsoleCmd_shadvolume(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bShadvolume = nValue != 0;
    }
    else
    {
        g_bShadvolume = !g_bShadvolume;
    }
    GDb::ConsoleOutput(L"Shadow Volume is now %s.", g_bShadvolume ? L"on" : L"off");
}

// retail 8232B3C0: console command "drawnr".
void ConsoleCmd_drawnr(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bDrawnr = nValue != 0;
    }
    else
    {
        g_bDrawnr = !g_bDrawnr;
    }
    GDb::ConsoleOutput(L"Debug-Drawing of Non-Renderable Objects is now %s.", g_bDrawnr ? L"on" : L"off");
}

// retail 8232B6B8: console command "defaultnr".
void ConsoleCmd_defaultnr(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bDefaultnr = nValue != 0;
    }
    else
    {
        g_bDefaultnr = !g_bDefaultnr;
    }
    GDb::ConsoleOutput(L"Default renderable state of Activity Volumes is now %s.", g_bDefaultnr ? L"on" : L"off");
}

// retail 82329FF8: console command "syncdebugger".
void ConsoleCmd_syncdebugger(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bSyncdebugger = true;
        GDb::ConsoleOutput(L"g_bSyncDebugger will be ENABLED");
    }
    else
    {
        g_bSyncdebugger = false;
        GDb::ConsoleOutput(L"g_bSyncDebugger will be DISABLED");
    }
}

// retail 8232A068: console command "extranetworklogging".
void ConsoleCmd_extranetworklogging(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bExtranetworklogging = true;
        GDb::ConsoleOutput(L"g_bSyncDebugger will be ENABLED");
    }
    else
    {
        g_bExtranetworklogging = false;
        GDb::ConsoleOutput(L"g_bSyncDebugger will be DISABLED");
    }
}

// retail 8232AC48: console command "recordallchecksums".
void ConsoleCmd_recordallchecksums(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bRecordallchecksums = true;
        GDb::ConsoleOutput(L"Checksum will be ENABLED");
    }
    else
    {
        g_bRecordallchecksums = false;
        GDb::ConsoleOutput(L"Checksum will be DISABLED");
    }
}

// retail 8232ACB8: console command "clearmem".
void ConsoleCmd_clearmem(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bClearmem = true;
        GDb::ConsoleOutput(L"ClearMem will be ENABLED");
    }
    else
    {
        g_bClearmem = false;
        GDb::ConsoleOutput(L"ClearMem will be DISABLED");
    }
}

// retail 8232B948: console command "allowrender".
void ConsoleCmd_allowrender(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bAllowrender = true;
        GDb::ConsoleOutput(L"Rendering will be ENABLED");
    }
    else
    {
        g_bAllowrender = false;
        GDb::ConsoleOutput(L"Rendering will be DISABLED");
    }
}

// retail 8232A5E0: console command "ToggleVehicleLod1DistOveride".
void ConsoleCmd_ToggleVehicleLod1DistOveride(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleVehicleLod1DistOveride = nValue != 0;
    }
    else
    {
        g_bToggleVehicleLod1DistOveride = !g_bToggleVehicleLod1DistOveride;
    }
    GDb::ConsoleOutput(L"VehicleLod1DistOveride is now %s.", g_bToggleVehicleLod1DistOveride ? L"1" : L"0");
}

// retail 8232ABA0: console command "ToggleAndrewKePerfTest".
void ConsoleCmd_ToggleAndrewKePerfTest(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleAndrewKePerfTest = nValue != 0;
    }
    else
    {
        g_bToggleAndrewKePerfTest = !g_bToggleAndrewKePerfTest;
    }
    GDb::ConsoleOutput(L"AndrewKePerfTest is now %s.", g_bToggleAndrewKePerfTest ? L"on" : L"off");
}

// retail 8232A538: console command "ToggleControllerSetup".
void ConsoleCmd_ToggleControllerSetup(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleControllerSetup = nValue != 0;
    }
    else
    {
        g_bToggleControllerSetup = !g_bToggleControllerSetup;
    }
    GDb::ConsoleOutput(L"ControllerSetup is now %s.", g_bToggleControllerSetup ? L"1" : L"0");
}

// retail 8232A490: console command "ToggleCameraRayCastOptimization".
void ConsoleCmd_ToggleCameraRayCastOptimization(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleCameraRayCastOptimization = nValue != 0;
    }
    else
    {
        g_bToggleCameraRayCastOptimization = !g_bToggleCameraRayCastOptimization;
    }
    GDb::ConsoleOutput(L"CameraRayCastOptimization is now %s.", g_bToggleCameraRayCastOptimization ? L"on" : L"off");
}

// retail 8232A3A8: console command "ToggleVehicleSortOptimization".
void ConsoleCmd_ToggleVehicleSortOptimization(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleVehicleSortOptimization = nValue != 0;
    }
    else
    {
        g_bToggleVehicleSortOptimization = !g_bToggleVehicleSortOptimization;
    }
    GDb::ConsoleOutput(L"VehicleSortOptimization is now %s.", g_bToggleVehicleSortOptimization ? L"on" : L"off");
}

// retail 8232A8C8: console command "ToggleOriginalHelicam".
void ConsoleCmd_ToggleOriginalHelicam(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleOriginalHelicam = nValue != 0;
    }
    else
    {
        g_bToggleOriginalHelicam = !g_bToggleOriginalHelicam;
    }
    GDb::ConsoleOutput(L"ToggleOriginalHelicam is now %s.", g_bToggleOriginalHelicam ? L"on" : L"off");
}

// retail 8232A820: console command "ToggleDebugCamFixY".
void ConsoleCmd_ToggleDebugCamFixY(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleDebugCamFixY = nValue != 0;
    }
    else
    {
        g_bToggleDebugCamFixY = !g_bToggleDebugCamFixY;
    }
    GDb::ConsoleOutput(L"ToggleDebugCamFixY is now %s.", g_bToggleDebugCamFixY ? L"on" : L"off");
}

// retail 8232A258: console command "gputiming".
void ConsoleCmd_gputiming(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bGputiming = nValue != 0;
    }
    else
    {
        g_bGputiming = !g_bGputiming;
    }
    GDb::ConsoleOutput(L"GPUTiming is now %s.", g_bGputiming ? L"on" : L"off");
}

// retail 8232A300: console command "perfgraph".
void ConsoleCmd_perfgraph(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bPerfgraph = nValue != 0;
    }
    else
    {
        g_bPerfgraph = !g_bPerfgraph;
    }
    GDb::ConsoleOutput(L"PerfGraph is now %s.", g_bPerfgraph ? L"on" : L"off");
}

// retail 8232BB28: console command "VehicleLearningEnabled".
void ConsoleCmd_VehicleLearningEnabled(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bVehicleLearningEnabled = true;
        GDb::ConsoleOutput(L"Vehicle Learning ENABLED");
    }
    else
    {
        g_bVehicleLearningEnabled = false;
        GDb::ConsoleOutput(L"Vehicle Training DISABLED");
    }
}

// retail 8232BC20: console command "HavokVisualDebugger".
void ConsoleCmd_HavokVisualDebugger(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bHavokVisualDebugger = true;
        GDb::ConsoleOutput(L"Havok Visual Debugger ENABLED");
    }
    else
    {
        g_bHavokVisualDebugger = false;
        GDb::ConsoleOutput(L"Havok Visual Debugger DISABLED");
    }
}

// retail 8232BC90: console command "HavokTimers".
void ConsoleCmd_HavokTimers(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bHavokTimers = true;
        GDb::ConsoleOutput(L"Havok Timers ENABLED");
    }
    else
    {
        g_bHavokTimers = false;
        GDb::ConsoleOutput(L"Havok Timers DISABLED");
    }
}

// retail 8232B610: console command "softlock".
void ConsoleCmd_softlock(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bSoftlock = nValue != 0;
    }
    else
    {
        g_bSoftlock = !g_bSoftlock;
    }
    GDb::ConsoleOutput(L"Soft-Lock for player is %s.", g_bSoftlock ? L"on" : L"off");
}

// retail 8232C540: console command "togglemassive".
void ConsoleCmd_togglemassive(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bTogglemassive = nValue != 0;
    }
    else
    {
        g_bTogglemassive = !g_bTogglemassive;
    }
    GDb::ConsoleOutput(L"Massive Textures are now %s.", g_bTogglemassive ? L"on" : L"off");
}

bool g_bDeathcam = false;         // retail 82DE279D PROVISIONAL name (from the output string)
float g_fDeathcamValueA = 0.0f;   // retail 82DE27D8 PROVISIONAL name: 1.0 while deathcam mode is on
float g_fDeathcamValueB = 0.0f;   // retail 82DE27DC
float g_fDeathcamValueC = 0.0f;   // retail 82DE27E0

// retail 82328B00: PROVISIONAL console command (name from output string "Deathcam mode is now %s.").
void ConsoleCmd_deathcam(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    bool bOn;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        bOn = nValue != 0;
    }
    else
    {
        bOn = !g_bDeathcam;
    }
    float fValue;
    if (bOn)
    {
        g_bDeathcam = true;
        fValue = 1.0f;
    }
    else
    {
        g_bDeathcam = false;
        fValue = 0.0f;
    }
    g_fDeathcamValueA = fValue;
    g_fDeathcamValueB = fValue;
    g_fDeathcamValueC = fValue;
    GDb::ConsoleOutput(L"Deathcam mode is now %s.", bOn ? L"on" : L"off");
}

// PROVISIONAL name: boolean toggle console command (on/true/1, off/false/0, else flip)
bool g_bConsoleToggle; // 82BAA55F

void ConsoleCmd_toggle(void*, wchar_t* pArgs)
{
    if (wcscmp(pArgs, L"on") == 0 || wcscmp(pArgs, L"true") == 0 || wcscmp(pArgs, L"1") == 0)
    {
        g_bConsoleToggle = true;
    }
    else if (wcscmp(pArgs, L"off") == 0 || wcscmp(pArgs, L"false") == 0 || wcscmp(pArgs, L"0") == 0)
    {
        g_bConsoleToggle = false;
    }
    else
    {
        g_bConsoleToggle = !g_bConsoleToggle;
    }
}

extern char* XL_SingletonInstance_821FA3D8();
extern void XL_cPreference_Save_82419108();

// retail 82329B38: sets the difficulty setting (easy/normal/hard; empty argument means easy) - PROVISIONAL name
void ConsoleCmd_difficulty(void* /*pObject*/, wchar_t* pArgs)
{
    std::wstring Arg(pArgs);
    int nDifficulty;
    if (Arg.size() == 0 || Arg == std::wstring(L"easy"))
        nDifficulty = 0;
    else if (Arg == std::wstring(L"normal"))
        nDifficulty = 1;
    else if (Arg == std::wstring(L"hard"))
        nDifficulty = 2;
    else
        return;
    *(int*)(XL_SingletonInstance_821FA3D8() + 0x6C0) = nDifficulty;
    XL_cPreference_Save_82419108();
}
