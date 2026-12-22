// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the registration strings, globals are named
// after the command using them. Callees that are not decompiled yet keep their retail address as name.
#include "graphicaldebug/console.h"
#include "physics/vehiclepartnames.h"
#include "sim/cTimeOfDay.h"
#include "fundamental/cString.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <string.h>
#include "fundamental/Matrix.h"
#include "core/NetVersion.h"

namespace GDb
{
    // retail 82321490. PROVISIONAL name: formats like ConsoleOutput, then passes nChannel to CommonConsoleOutput.
    void ConsoleOutputChannel(int nChannel, const wchar_t* fmt, ...);
    // retail 82321630. PROVISIONAL name: narrow-string ConsoleOutput.
    void ConsoleOutputA(const char* pText);
}

// Not yet decompiled callees (PROVISIONAL names = retail addresses).
void* sub_8213BF98(void* pString);            // constructs a temporary string object (32 bytes)
void sub_8213BFF8(void* pString, int nFlag, int nUnused);
void* sub_82284B00(void* pCameraSystem);
void sub_82289C18(void* pCamera, bool bEnable);
void sub_823C54D0(void* pObject, bool bEnable);
void sub_8239E408();
void sub_823A1648(int nMode);
void sub_82510FF8(void* pPopulation, int nUnused);
void sub_82566258(int nPhase);

extern void* g_pAnimcamObject;                // retail 82DE2574 (cDebugConsoleCommands3.cpp)

extern int sub_82387280();                                      // retail 82387280
extern void* sub_82284BE0(void* pObj);                          // retail 82284BE0
extern Fun_Runtime::Mtx sub_8213C980(const Fun_Runtime::Mtx& m); // retail 8213C980
extern char* g_pUnknown82D990A8;

// retail 82505020 - PROVISIONAL name: copies the player's transform (through 8213C980) into the camera object's +0x160 matrix.
void DebugConsole_CopyPlayerTransform_82505020()
{
    if (!sub_82387280() || !g_pAnimcamObject || !sub_82284BE0(g_pAnimcamObject) || !g_pUnknown82D990A8)
        return;
    void* pPlayer = sub_82284BE0(g_pAnimcamObject);
    typedef const Fun_Runtime::Mtx& (*tGetTransform)(void*);
    Fun_Runtime::Mtx m = sub_8213C980((*(tGetTransform**)pPlayer)[0x150 / 4](pPlayer));
    memcpy(g_pUnknown82D990A8 + 0x160, &m, sizeof(m));
}
extern int g_nDesiredFPS;                     // retail 82BAA330 (cDebugConsoleCommands3.cpp)
extern const wchar_t* g_apShadowModeNames[];  // retail 82CFF144 (not decompiled yet)
extern float g_fTimeOfDay;                    // retail 82BA7ACC (not decompiled yet)

unsigned int g_nMorphTarget = 500;         // retail 82BAA0E8
int g_nCltsetdatasource = 1;               // retail 82BA70E4
bool g_bShowcamera = false;                // retail 82DE253F
int g_nNetVersion = 0;                     // retail 82DE25DC
bool g_bNetThreaded = true;                // retail 82BAA3A1
bool g_bDownsampleparticles = true;        // retail 82BA7103
bool g_bDownsampleparticles2 = false;      // retail 82DE40A7
bool g_bCharcollision = false;             // retail 82DE3EDF
bool g_bSpeedo = false;                    // retail 82DE3EDE
int g_nCrowdCars = 0;                      // retail 82FDE4B0
bool g_bCollisionmodel = false;            // retail 8309889A
bool g_bSubtargets = false;                // retail 82DE4049
bool g_bTargetinfo = false;                // retail 82DE404A
bool g_bSpherecast = false;                // retail 82DE404B
struct sResCacheSettings                   // PROVISIONAL: only the config name is known
{
    unsigned char m_Unknown00[0x44];
    wchar_t m_szConfig[0x20];              // 0x44
};
sResCacheSettings g_ResCacheSettings;      // retail 830B6F58
bool g_bShowskeletons = false;             // retail 82DE2687
bool g_bHideskinned = false;               // retail 82DE26C0
bool g_bShowHudInScreenshots = false;      // retail 82DE25E4
bool g_bTogglecrowd = true;                // retail 82BAA3CA
bool g_bTogglenewchanges = true;           // retail 82BA84ED
bool g_bSplineperformance = false;         // retail 82DE4072
bool g_bShowsplinemode = false;            // retail 82DE406D
bool g_bShowsplineroute = false;           // retail 82DE406E
bool g_bShowsplinedata = false;            // retail 82DE406F
bool g_bDisabledamage = false;             // retail 82DE3EDD
void* g_pFlymodeObject = 0;                // retail 82DE27E4
int g_nTilingmode = 0;                     // retail 82DE25F8
int g_nSetgpr = 36;                        // retail 82BAA35C
bool g_bTogglespawn = false;               // retail 82D75077
void* g_pPopulationManager = 0;            // retail 82DE3F50
int g_nCrowdDebugRendering = 0;            // retail 82E6A274 (PROVISIONAL: member 0x8544 of the crowd object at 82E61D30)
int g_nParticlebuffersize = 2;             // retail 82BA729C
bool g_bHelicam = false;                   // retail 82DE25B3
void* g_pHelicamBlocker = 0;               // retail 82DE3EA8
int g_nDemoTimeout = 1800000;              // retail 82BAA0DC (milliseconds)
bool g_bToggleBlackShirt = false;          // retail 82BAA3CD
int g_nForcelod = 0;                       // retail 82DE2718
int g_nVehicleshadowbias = 2;              // retail 82BA9058
bool g_bChecksumDisabled = true;           // retail 82BAA3A0
bool g_bChecksum = false;                  // retail 82DE25C7
bool g_bPPPTool = false;                   // retail 82DE2686
float g_fSpeedTreeClipDistSq;              // retail 82BAA3BC
float g_fSpeedTreeBillboardDistSq;         // retail 82BAA3C0
float g_fDebugCamYawPitchDampen;           // retail 82BA8538
float g_fDebugCamTurnMultiplier;           // retail 82BA84F4
float g_fDebugCamSpeed;                    // retail 82BA8540
bool g_bTodtoggle = true;                  // retail 82BA740D
void* g_pTimeOfDay = 0;                    // retail 82DE4044

// retail 82328318: console command "CrowdTransitionDist".
void ConsoleCmd_CrowdTransitionDist(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    swscanf(pArgs, L"%f", &fValue);
    GDb::ConsoleOutput(L"COMMAND DISABLED - see PW for more info");
}

// retail 82348950: console command "incmorphtarget".
void ConsoleCmd_incmorphtarget(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (++g_nMorphTarget > 500)
    {
        g_nMorphTarget = 0;
    }
    GDb::ConsoleOutput(L"Morph Damage Target set to %d", g_nMorphTarget);
}

// retail 82348998: console command "decmorphtarget".
void ConsoleCmd_decmorphtarget(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    unsigned int anLimits[2] = { 500, 0 };
    --g_nMorphTarget;
    const unsigned int& nClamped = g_nMorphTarget > anLimits[0] ? anLimits[0] : g_nMorphTarget;
    g_nMorphTarget = nClamped;
    GDb::ConsoleOutput(L"Morph Damage Target set to %d", g_nMorphTarget);
}

// retail 823209A8: console command "exec". Script execution is compiled out; always reports failure.
void ConsoleCmd_exec(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cString sScript(pArgs); // unused: script loading is compiled out
    GDb::ConsoleOutput(L"Command script %s could not be found.", pArgs);
}

// retail 8250AE90: console command "cltsetdatasource".
void ConsoleCmd_cltsetdatasource(void* /*pObject*/, wchar_t* pArgs)
{
    bool bValue = _wtoi(pArgs) != 0;
    g_nCltsetdatasource = 1;
    if (bValue == true)
    {
        g_nCltsetdatasource = 0;
    }
}

// retail 82294390: console command "showcamera".
void ConsoleCmd_showcamera(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bShowcamera)
    {
        g_bShowcamera = false;
        GDb::ConsoleOutput(L"Display of camera positions OFF");
    }
    else
    {
        g_bShowcamera = true;
        GDb::ConsoleOutput(L"Display of camera positions ON");
    }
}

// retail 82327CF8: console command "warning". The comparison results are unused.
void ConsoleCmd_warning(void* /*pObject*/, wchar_t* pArgs)
{
    if (_wcsicmp(pArgs, L"rws") != 0)
    {
        _wcsicmp(pArgs, L"long");
    }
}

// retail 8232A158: console command "NetVersion".
void ConsoleCmd_NetVersion(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    g_nNetVersion = nValue;
    GDb::ConsoleOutput(L"NetVersion set");
}

// retail 8232A1A8: console command "NetThreaded".
void ConsoleCmd_NetThreaded(void* /*pObject*/, wchar_t* pArgs)
{
    bool bValue = false;
    swscanf(pArgs, L"%d", &bValue); // ORIGINAL BUG: %d writes an int into a bool
    g_bNetThreaded = bValue;
    GDb::ConsoleOutput(L"NetThreaded set");
}

// retail 825E4F78: console command "downsampleparticles".
void ConsoleCmd_downsampleparticles(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = _wtoi(pArgs);
    g_bDownsampleparticles = nValue != 0;
    g_bDownsampleparticles2 = nValue > 1;
}

// retail 8249C168: console command "charcollision".
void ConsoleCmd_charcollision(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bCharcollision)
    {
        g_bCharcollision = false;
        GDb::ConsoleOutput(L"Character Detailed Collision Test OFF");
    }
    else
    {
        g_bCharcollision = true;
        GDb::ConsoleOutput(L"Character Detailed Collision Test ON");
    }
}

// retail 8249C358: console command "speedo".
void ConsoleCmd_speedo(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (!g_bSpeedo)
    {
        g_bSpeedo = true;
        GDb::ConsoleOutput(L"Speedo On");
    }
    else
    {
        g_bSpeedo = false;
        GDb::ConsoleOutput(L"Speedo Off");
    }
}

// retail 825663B0: console command "tode3advance".
void ConsoleCmd_tode3advance(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    sub_82566258((int)(g_fTimeOfDay * 4.0f + 1.5f) & 3);
}

// retail 8232F798: console command "togglecrowdcars".
void ConsoleCmd_togglecrowdcars(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_nCrowdCars ^= 1;
    GDb::ConsoleOutput(L"Crowd Car Rendering is now %s.", g_nCrowdCars != 0 ? L"on" : L"off");
}

// retail 8249C2B8: console command "collisionmodel".
void ConsoleCmd_collisionmodel(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (!g_bCollisionmodel)
    {
        g_bCollisionmodel = true;
        GDb::ConsoleOutput(L"Collision Model On");
    }
    else
    {
        g_bCollisionmodel = false;
        GDb::ConsoleOutput(L"Collision Model Off");
    }
}

// retail 8250AAA8: console command "subtargets".
void ConsoleCmd_subtargets(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bSubtargets)
    {
        g_bSubtargets = false;
        GDb::ConsoleOutputChannel(0, L"Display of sub-targets now OFF");
    }
    else
    {
        g_bSubtargets = true;
        GDb::ConsoleOutputChannel(0, L"Display of sub-targets now ON");
    }
}

// retail 8250AB00: console command "targetinfo".
void ConsoleCmd_targetinfo(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bTargetinfo)
    {
        g_bTargetinfo = false;
        GDb::ConsoleOutputChannel(0, L"Display of target info now OFF");
    }
    else
    {
        g_bTargetinfo = true;
        GDb::ConsoleOutputChannel(0, L"Display of target info now ON");
    }
}

// retail 8250AB58: console command "spherecast".
void ConsoleCmd_spherecast(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bSpherecast)
    {
        g_bSpherecast = false;
        GDb::ConsoleOutputChannel(0, L"Display of spherecast info now OFF");
    }
    else
    {
        g_bSpherecast = true;
        GDb::ConsoleOutputChannel(0, L"Display of spherecast info now ON");
    }
}

// retail 82504ED0: console command "hcspinradius" (pObject is the helicam).
void ConsoleCmd_hcspinradius(void* pObject, wchar_t* pArgs)
{
    float* pRadius = (float*)((unsigned char*)pObject + 0x1F0);
    swscanf(pArgs, L"%f", pRadius);
    GDb::ConsoleOutput(L"Helicam spin radius is now %f metres.", *pRadius);
}

// retail 82504F28: console command "hcspinspeed" (pObject is the helicam).
void ConsoleCmd_hcspinspeed(void* pObject, wchar_t* pArgs)
{
    float* pSpeed = (float*)((unsigned char*)pObject + 0x1F4);
    swscanf(pArgs, L"%f", pSpeed);
    GDb::ConsoleOutput(L"Helicam spin speed is now %f degrees per second.", *pSpeed);
}

// retail 82320C28: console command "onload" (pObject is the console).
void ConsoleCmd_onload(void* pObject, wchar_t* pArgs)
{
    wchar_t* pFunction = (wchar_t*)((unsigned char*)pObject + 0x10980);
    wcsncpy(pFunction, pArgs, 0x57);
    pFunction[0x57] = 0;
    GDb::ConsoleOutput(L"onload function set to: \"%s\"", pArgs);
}

// retail 82320C88: console command "ongamestart" (pObject is the console).
void ConsoleCmd_ongamestart(void* pObject, wchar_t* pArgs)
{
    wchar_t* pFunction = (wchar_t*)((unsigned char*)pObject + 0x10A32);
    wcsncpy(pFunction, pArgs, 0x57);
    pFunction[0x57] = 0;
    GDb::ConsoleOutput(L"ongamestart function set to: \"%s\"", pArgs);
}

// retail 8232C228: console command "setrescacheconfig".
void ConsoleCmd_setrescacheconfig(void* /*pObject*/, wchar_t* pArgs)
{
    wcsncpy(g_ResCacheSettings.m_szConfig, pArgs, 0x1F);
    g_ResCacheSettings.m_szConfig[0x1F] = 0;
    GDb::ConsoleOutput(L"Resource Cache set to congif\"%s\"", pArgs);
}

// retail 82329F38: console command "showskeletons".
void ConsoleCmd_showskeletons(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowskeletons = !g_bShowskeletons;
    GDb::ConsoleOutput(L"Drawing Skeletons - %s", g_bShowskeletons ? L"ON" : L"OFF");
}

// retail 82329F98: console command "hideskinned".
void ConsoleCmd_hideskinned(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bHideskinned = !g_bHideskinned;
    GDb::ConsoleOutput(L"Hiding Skinned Clumps - %s", g_bHideskinned ? L"ON" : L"OFF");
}

// retail 82328780: console command "toggleshowhudinscreenshots".
void ConsoleCmd_toggleshowhudinscreenshots(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bShowHudInScreenshots = !g_bShowHudInScreenshots;
    GDb::ConsoleOutput(L"Rendering HUD in screenshots now %s.", g_bShowHudInScreenshots ? L"on" : L"off");
}

// retail 8232F6D0: console command "togglecrowd".
void ConsoleCmd_togglecrowd(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bTogglecrowd = !g_bTogglecrowd;
    GDb::ConsoleOutput(L"Crowd is now %s.", g_bTogglecrowd ? L"on" : L"off");
}

// retail 8249B3A8: console command "togglenewchanges".
void ConsoleCmd_togglenewchanges(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bTogglenewchanges)
    {
        GDb::ConsoleOutput(L"Latest Changes OFF");
        g_bTogglenewchanges = false;
    }
    else
    {
        GDb::ConsoleOutput(L"Latest changes ON");
        g_bTogglenewchanges = true;
    }
}

// retail 8249B348: console command "splineperformance".
void ConsoleCmd_splineperformance(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bSplineperformance)
    {
        GDb::ConsoleOutput(L"Draw Spline Follow Performance OFF");
        g_bSplineperformance = false;
    }
    else
    {
        GDb::ConsoleOutput(L"Draw Spline Follow Performance ON");
        g_bSplineperformance = true;
    }
}

// retail 8249B7D8: console command "showsplinemode".
void ConsoleCmd_showsplinemode(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bShowsplinemode)
    {
        GDb::ConsoleOutput(L"Draw Spline Follow Mode OFF");
        g_bShowsplinemode = false;
    }
    else
    {
        GDb::ConsoleOutput(L"Draw Spline Follow Mode ON");
        g_bShowsplinemode = true;
    }
}

// retail 8249B838: console command "showsplineroute".
void ConsoleCmd_showsplineroute(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bShowsplineroute)
    {
        GDb::ConsoleOutput(L"Draw Spline Route OFF");
        g_bShowsplineroute = false;
    }
    else
    {
        GDb::ConsoleOutput(L"Draw Spline Route ON");
        g_bShowsplineroute = true;
    }
}

// retail 8249B898: console command "showsplinedata".
void ConsoleCmd_showsplinedata(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bShowsplinedata)
    {
        GDb::ConsoleOutput(L"Draw Spline Data OFF");
        g_bShowsplinedata = false;
    }
    else
    {
        GDb::ConsoleOutput(L"Draw Spline Data ON");
        g_bShowsplinedata = true;
    }
}

// retail 8249B8F8: console command "disabledamage".
void ConsoleCmd_disabledamage(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bDisabledamage)
    {
        GDb::ConsoleOutput(L"Disable Damage OFF");
        g_bDisabledamage = false;
    }
    else
    {
        GDb::ConsoleOutput(L"Disable Damage ON");
        g_bDisabledamage = true;
    }
}

// retail 82294040: console command "flymode".
void ConsoleCmd_flymode(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    unsigned char* pCamera = (unsigned char*)sub_82284B00(g_pAnimcamObject);
    if (pCamera != 0)
    {
        bool bFly = pCamera[0x1AE8] == 0;
        pCamera[0x1AE8] = bFly;
        sub_823C54D0(g_pFlymodeObject, !bFly);
    }
}

// retail 8232C080: console command "tilingmode". The parsed value is ignored: a successful parse sets 0.
void ConsoleCmd_tilingmode(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_nTilingmode = 0;
    }
    GDb::ConsoleOutput(L"Tiling mode is now %d.", g_nTilingmode);
}

// retail 8232A1F8: console command "setgpr".
void ConsoleCmd_setgpr(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_nSetgpr = nValue;
    }
    GDb::ConsoleOutput(L"SetGPR is now %d.", g_nSetgpr);
}

// retail 8250AFA8: console command "togglespawn".
void ConsoleCmd_togglespawn(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bTogglespawn = !g_bTogglespawn;
    if (g_bTogglespawn)
    {
        GDb::ConsoleOutput(L"Spawn points activated");
        return;
    }
    GDb::ConsoleOutput(L"Spawn points deactivated");
}

// retail 8250F3D8: console command "clearpop".
void ConsoleCmd_clearpop(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    void* pPopulation = g_pPopulationManager;
    if (pPopulation != 0)
    {
        GDb::ConsoleOutputA("Deleting population....");
        sub_82510FF8(pPopulation, 0);
        GDb::ConsoleOutputA("...Population deleted.");
    }
    else
    {
        GDb::ConsoleOutputA("Cannot delete population - no population manager has been added to the level.");
    }
}

// retail 8232F730: console command "togglecrowdblue".
void ConsoleCmd_togglecrowdblue(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_nCrowdDebugRendering ^= 1;
    GDb::ConsoleOutput(L"Crowd Debug Rendering is now %s.", g_nCrowdDebugRendering != 0 ? L"on" : L"off");
}

// retail 822940A0: console command "dcav".
void ConsoleCmd_dcav(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    unsigned char* pCamera = (unsigned char*)sub_82284B00(g_pAnimcamObject);
    if (pCamera != 0)
    {
        sub_82289C18(pCamera, pCamera[0x162A] == 0);
        GDb::ConsoleOutput(pCamera[0x162A] != 0 ? L"Debug camera activity volume on" : L"Debug camera activity volume off");
    }
}

// retail 82566400: console command "tode3setphase".
void ConsoleCmd_tode3setphase(void* /*pObject*/, wchar_t* pArgs)
{
    float fPhase = 0.0f;
    swscanf(pArgs, L"%f", &fPhase);
    sub_82566258((int)(fPhase * 4.0f + 0.5f) & 3);
}

// retail 8232BEE0: console command "shadow".
void ConsoleCmd_shadow(void* /*pObject*/, wchar_t* pArgs)
{
    int nMode = 0;
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        nMode = nValue;
    }
    sub_823A1648(nMode);
    GDb::ConsoleOutput(L"Shadow mode is now %d - %s", nMode, g_apShadowModeNames[nMode]);
}

// retail 825E4FC8: console command "particlebuffersize".
void ConsoleCmd_particlebuffersize(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = _wtoi(pArgs);
    if (nValue < 0)
    {
        g_nParticlebuffersize = 0;
    }
    else if ((unsigned int)nValue > 4)
    {
        g_nParticlebuffersize = 4;
    }
    else
    {
        g_nParticlebuffersize = nValue;
    }
}

// retail 8232BE68: console command "setfps".
void ConsoleCmd_setfps(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = g_nDesiredFPS;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_nDesiredFPS = nValue;
    }
    if (g_nDesiredFPS < 1)
    {
        g_nDesiredFPS = 1;
    }
    GDb::ConsoleOutput(L"Desired FPS is now %d", g_nDesiredFPS);
}

// retail 8232ADE8: console command "helicam".
void ConsoleCmd_helicam(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pHelicamBlocker == 0)
    {
        g_bHelicam = !g_bHelicam;
        DebugConsole_CopyPlayerTransform_82505020();
        GDb::ConsoleOutput(L"HeliCam mode %s", g_bHelicam ? L"ON" : L"OFF");
    }
}

// retail 82327C30: console command "demotimeout".
void ConsoleCmd_demotimeout(void* /*pObject*/, wchar_t* pArgs)
{
    int nSeconds = 0;
    if (swscanf(pArgs, L"%d", &nSeconds) == 1)
    {
        GDb::ConsoleOutput(L"Demo timeout set to %d seconds", nSeconds);
        g_nDemoTimeout = nSeconds * 1000;
        return;
    }
    GDb::ConsoleOutput(L"Please enter demo timeout in seconds");
}

// retail 8232C5E8: console command "ToggleBlackShirt".
void ConsoleCmd_ToggleBlackShirt(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bToggleBlackShirt = nValue != 0;
        return;
    }
    g_bToggleBlackShirt = !g_bToggleBlackShirt;
}

// retail 823B5908: console command "forcelod".
void ConsoleCmd_forcelod(void* /*pObject*/, wchar_t* pArgs)
{
    swscanf(pArgs, L"%d", &g_nForcelod);
    if ((unsigned int)(g_nForcelod - 1) <= 3)
    {
        GDb::ConsoleOutput(L"Forcing display to LOD %d", g_nForcelod);
        return;
    }
    GDb::ConsoleOutput(L"Forcing display of specific LOD disabled");
}

// retail 8232BF58: console command "vehicleshadowbias".
void ConsoleCmd_vehicleshadowbias(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_nVehicleshadowbias = nValue > 3 ? 3 : (nValue < 0 ? 0 : nValue);
    }
    else
    {
        g_nVehicleshadowbias = 2;
    }
    GDb::ConsoleOutput(L"Vehicle shadow bias is now %d", g_nVehicleshadowbias);
}

// retail 8232A0D8: console command "checksum".
void ConsoleCmd_checksum(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bChecksumDisabled = false;
        g_bChecksum = true;
        GDb::ConsoleOutput(L"Checksum will be ENABLED");
    }
    else
    {
        g_bChecksumDisabled = true;
        g_bChecksum = false;
        GDb::ConsoleOutput(L"Checksum will be DISABLED");
    }
}

// retail 8232BB98: console command "ppptool".
void ConsoleCmd_ppptool(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bPPPTool = true;
        sub_8239E408();
        GDb::ConsoleOutput(L"PPP Tool ENABLED");
        return;
    }
    g_bPPPTool = false;
    GDb::ConsoleOutput(L"PPP Tool DISABLED");
}

// retail 8232A970: console command "SetSpeedTreeClipDistSq".
void ConsoleCmd_SetSpeedTreeClipDistSq(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) <= 0)
    {
        GDb::ConsoleOutput(L"SetSpeedTreeClipDistSq failed");
        return;
    }
    g_fSpeedTreeClipDistSq = fValue;
    GDb::ConsoleOutput(L"SetSpeedTreeClipDistSq is now on and set to %f.", fValue);
}

// retail 8232AA88: console command "SetSpeedTreeBillboardDistSq".
void ConsoleCmd_SetSpeedTreeBillboardDistSq(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) <= 0)
    {
        GDb::ConsoleOutput(L"SetSpeedTreeBillboardDistSq failed");
        return;
    }
    g_fSpeedTreeBillboardDistSq = fValue;
    GDb::ConsoleOutput(L"SetSpeedTreeBillboardDistSq is now on and set to %f.", fValue);
}

// retail 8232A798: console command "SetDebugCamYawPitchDampen".
void ConsoleCmd_SetDebugCamYawPitchDampen(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) <= 0)
    {
        GDb::ConsoleOutput(L"SetDebugCamYawPitchDampen failed");
        return;
    }
    g_fDebugCamYawPitchDampen = fValue;
    GDb::ConsoleOutput(L"SetDebugCamYawPitchDampen (0.80 - 0.99) is now on and set to %f.", fValue);
}

// retail 8232A710: console command "SetDebugCamTurnMultiplier".
void ConsoleCmd_SetDebugCamTurnMultiplier(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) <= 0)
    {
        GDb::ConsoleOutput(L"SetDebugCamTurnMultiplier failed");
        return;
    }
    g_fDebugCamTurnMultiplier = fValue;
    GDb::ConsoleOutput(L"SetDebugCamTurnMultiplier is now on and set to %f.", fValue);
}

// retail 8232A688: console command "SetDebugCamSpeed".
void ConsoleCmd_SetDebugCamSpeed(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) <= 0)
    {
        GDb::ConsoleOutput(L"SetDebugCamSpeed failed");
        return;
    }
    g_fDebugCamSpeed = fValue;
    GDb::ConsoleOutput(L"SetDebugCamSpeed is now on and set to %f.", fValue);
}

// retail 82565F40: console command "todtoggle".
void ConsoleCmd_todtoggle(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    bool bOn = !g_bTodtoggle;
    g_bTodtoggle = bOn;
    if (g_pTimeOfDay != 0)
    {
        ((bool*)g_pTimeOfDay)[0x50] = bOn;
    }
    GDb::ConsoleOutput(L"Time of day change is now %s.", bOn ? L"on" : L"off");
}

extern void sub_82510C60(void* pManager, int nArg0, int nArg1);

// retail 8250F440: console command that populates the level immediately (PROVISIONAL name "populate")
void ConsoleCmd_populate(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* pManager = (char*)g_pPopulationManager;
    if (pManager)
    {
        for (void*** ppEntry = (void***)(pManager + 0x100); ppEntry != (void***)(pManager + 0x108); ppEntry++)
            ((void (*)(void*))(*(void***)*ppEntry)[8])(*ppEntry);
        GDb::ConsoleOutputA("Performing immediate population....");
        sub_82510C60(pManager, 0, 1);
        GDb::ConsoleOutputA("...Population spawned.");
    }
    else
        GDb::ConsoleOutputA("Cannot populate - no population manager has been added to the level.");
}
