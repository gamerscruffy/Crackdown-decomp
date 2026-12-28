#include <float.h>
class cVirtualCamera;
#include "vfx/ParticleSystem/cParticleEffectManager.h"
// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the registration strings, globals are named
// after the command using them. Callees that are not decompiled yet keep their retail address as name.
#include "graphicaldebug/console.h"
#include "physics/vehiclepartnames.h"
#include "sim/cTimeOfDay.h"
#include "fundamental/cString.h"
#include "fundamental/cParser.h"
#include "fundamental/cClass.h"
#include "fundamental/cFile.h"
#include "fundamental/Fundamental.h"
#include "script/cScriptManager.h"
#include "props/Constrained/ConstrainedPropCommand.h"
#include "gamemanager/cGameManager.h"
#include "ai/cAiManager.h"
#include "ai/cInfo.h"
#include "ai/cCharacterEntityIF.h"
#include "fundamental/cLog.h"
#include "gameobjectmanager/GOMManager.h"
#include "gameobjectmanager/cManagerBase.h"
#include "gameobjectmanager/cSpawner.h"
#include "fundamental/Matrix.h"
#include "rws/message.h"
#include "../../middleware/lua/lua.h"
#include "../../middleware/lua/lauxlib.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <string.h>

using namespace Fun_Runtime;

namespace GDb
{
    void ConsoleOutputChannel(int nChannel, const wchar_t* fmt, ...); // retail 82321490 (cDebugConsoleCommands3.cpp)
}

// Not yet decompiled callees (PROVISIONAL names = retail addresses).
void UpdateLockOnTargeting();
void sub_82566D00(void* pTimeOfDay);
FILE* sub_825625A0(const char* pFileName, const char* pMode); // fopen replacement that reports Lua file access
void sub_8259A260(void* pVehicleTrainer);
void sub_8259BDB8(void* pVehicleTrainer); // skip to the next vehicle
extern void* g_pHelicamBlocker;               // retail 82DE3EA8
extern char g_szGlobalLevel[];
extern bool g_bUnknown82BAA3A0;   // retail 82BAA3A0
extern bool g_bUnknown82DE25C7;   // retail 82DE25C7
extern bool g_bUnknown82C631F0;   // retail 82C631F0
extern char* g_pReplay_82DE3F94;  // retail 82DE3F94: the replay recorder (PROVISIONAL name)
extern float g_fGammaRamp;     // retail 82BAA3C4 (PROVISIONAL name)
extern float g_fMinusOne;      // retail 82BA9090
extern Fun_Runtime::cClass* g_pClass_82E523F0; // retail 82E523F0: the player controller class (PROVISIONAL name)
void* sub_822A30D8(char* p);          // the controller's local player
extern float g_afUnknown82CFEB48[3];   // retail 82CFEB48 (PROVISIONAL name)
char* sub_821FA3D8();                  // the controller settings singleton
extern char* g_pUnknown82DE3F4C;   // retail 82DE3F4C: the summoner settings (PROVISIONAL name)
extern char g_Unknown830B6F58[];   // retail 830B6F58: the resource cache config
void sub_823C3C68(void* pGameManager);                        // leaves the current level
void cGameSessionManager_SetName_823C4728(void* pGameManager, const char* pLevel);     // selects a level
bool sub_823C5068(void* pGameManager);                         // loads it
void sub_826A6168();
void sub_8294EF20(void* pStream, const char* pFileName);     // hkOfstream constructor
void sub_8294F000(void* pStream);                             // hkOfstream destructor
extern void* g_pUnknown82D1AEE8;                              // retail 82D1AEE8: the Havok memory system
extern int g_nHavokMemoryDumps;                               // retail 835AA830 (PROVISIONAL name)
void sub_8253B268(void* pCache, void* pLog);   // dumps the resource cache
void sub_8253AB78(void* pCache, const wchar_t* pType, const wchar_t* pConfig, int nItems);
extern bool g_bToggleshadows;       // retail 82BAA3B5 (cDebugConsoleCommands.cpp)
extern bool g_bToggleoutlines;      // retail 82BAA3A7
extern bool g_bToggleafterlights;   // retail 82BAA3A8
extern bool g_bTogglebloom;         // retail 82BAA3AA
void sub_82597E98(void* pPilot, int nMode);   // re-enables a vehicle's AI pilot
void sub_82599A58(int* pOut, void* pRoute, void* pFileName);   // loads a training route
void sub_82599CE0(int* pOut, void* pRoute, void* pFileName);   // saves a training route
void sub_82599610(void* pRoute);                               // clears the route being recorded
extern int g_i_82DE403C;                                       // retail 82DE403C (cScriptManager instance)
void sub_8255F200(void* pScriptManager, const char* pFileName); // runs a .lua file
extern Fun_Runtime::cClass* g_pClass_cVehicle; // retail 8309E218 (cVehicle.cpp)
void sub_8234BDC0(void* pPane);
void sub_8234D000(void* pPanel);
void sub_8240C368(void* pQueue, int nSound, int nFrom, int nTo, int nCondition, int nType, float fValue, int a, int b);
void sub_82415ED8(void** ppNode, void* pMap, const std::wstring* pKey); // map find
extern char* g_pUnknown83085658[2];       // retail 83085658: key name map, +4 is its end node
extern char* g_pUnknown83083AA0[2];       // retail 83083AA0: name map, +4 is its end node
extern char* g_pUnknown82D94DD8;          // retail 82D94DD8: per-player message queues, 0x780 apart
extern unsigned char g_nUnknown82DE284B;  // retail 82DE284B: current player index
extern Fun_Runtime::cClass* g_pClass_8306BBFC;                     // retail 8306BBFC: the weapon class
void sub_822B7210(void* pPlayer, void* pPrototype, int a, int b, int c); // gives a weapon
void sub_82543DB0(void* pSkills, int nSkill, int nLevel, int nUnknown);
void sub_8247C328(int nValue, unsigned short nScaler);   // stores one of the first six scalers
extern void* g_pDecalManager;                   // retail 82DE4344 (PROVISIONAL name)
extern const XMMATRIX g_mCamera82CF7370;        // retail 82CF7370: the camera matrix (PROVISIONAL name)
void* sub_825D9A80(const char* pName);          // loads d:\\Textures\\<name>.dds
void sub_825D90A8(void* pDecals, int nType, void* pTexture, const XMMATRIX* pMatrix, float fSize, int nA, int nB, int nC,
    const float* pUV, const float* pScale);
extern void* g_pCameraManager;                                  // retail 82DE2574 (PROVISIONAL name)
extern bool g_bFlyCamera;                                       // retail 82DE2580
extern bool g_bUnknown82DE253E;                                 // retail 82DE253E
char* sub_82284A90(void* pCameras);                             // the game camera
char* sub_82284B00(void* pCameras);                             // the fly camera
void sub_82284D60(void* pCameras);
void sub_82284CB8(int p);
void sub_8228DFE0(void* pCamera, void* pSource, int nMode);
void sub_8228B440(cVirtualCamera* pThis, int nValue);
void sub_823C54D0(void* pGameManager, bool nUnknown);
extern Fun_Runtime::cClass* g_pClass_cProp;              // retail 830A771C (cProp.cpp)
void cProp_SetAttachedLight_8251A020(void* pThis, unsigned char bOn); // makes a prop explosive (PROVISIONAL)
extern const char g_Unknown82C3E430[];  // retail 82C3E430: the identity location
void sub_82547B40(void* pPickups, unsigned short nCount, const XMVECTOR* pPosition, int nType, float fSpeed);
struct sKeyID { int m_nButton; unsigned short m_nKey; };       // PROVISIONAL
void sub_82410978(sKeyID* pOut, const wchar_t* pName);         // key or button from its name               // opens a hood or boot                // smashes one glass pane                 // retail 82BA6CF8 (PROVISIONAL name)

extern bool g_bToggleVehicleLod1DistOveride;   // retail 82BAA3B4 (cDebugConsoleCommands.cpp)
extern bool g_bEditscripts;                    // retail 82DE4007 (cDebugConsoleCommands.cpp)

void* g_pCaptureObject = 0;                // retail 82DE26F0
int g_nCaptureFrame = 0;                   // retail 82DE26F4
float g_fVehicleLod1DistOveride = 25.0f;   // retail 82BAA3B8
int g_nPresentImmediateThreshold = 0;      // retail 82DE25EC
bool g_bPresentImmediate = false;          // retail 82DE25EA
bool g_bSettrails = false;                 // retail 82D763AE
bool g_bSettracers = false;                // retail 82D763AF
bool g_bUseDefaultSpawnPrototypes = true;  // retail 82BAAA45
typedef FILE* (*tLuaFOpen)(const char* pFileName, const char* pMode);
tLuaFOpen g_pfnLuaFOpen = fopen;           // retail 82BA6CD0
bool g_bWaterreflect = false;              // retail 82DE40A2
bool g_bReflectSimpleEnv = true;           // retail 82BA7102
int g_nTimeTrialMission = 0;               // retail 82DE44E4
bool g_bInfiniteWorld = false;             // retail 82DE2582
bool g_bEditroutes = false;                // retail 82DE239C
bool g_bVehicleTraining = false;           // retail 82DE4076
void* g_pVehicleTrainer = 0;               // retail 82DE40AC
bool g_bBertCam = false;                   // retail 82DE3F46
bool g_bPreprocessScripts = true;          // retail 82BA740F
#include "populationmanager/PopulationLimits.h"
unsigned char g_nMaxEnforcerChars;         // retail 830A5B86
unsigned char g_nMaxPeacekeeperChars;      // retail 830A5B87
unsigned char g_nMaxEnforcerVehicles;      // retail 830A5B88
bool g_bShowEnforcerRating = false;        // retail 82DE279F
bool g_bLoopPlayback = false;              // retail 82DE3F8E
float g_fTimeOfDay = 0.63f;                // retail 82BA7ACC
float g_fTimeOfDayMin = 0.0f;              // retail 82C63904
float g_fTimeOfDayMax = 1.0f;              // retail 82C63908

// retail 8232AF40: console command "setcaptureframe".
void ConsoleCmd_setcaptureframe(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nFrame;
    if (parser.HaveInt32(&nFrame))
    {
        if (g_pCaptureObject == 0)
        {
            g_nCaptureFrame = nFrame;
        }
        else
        {
            *(int*)((unsigned char*)g_pCaptureObject + 0x40) = nFrame;
        }
    }
}

// retail 8232AB10: console command "SetVehicleLod1DistOveride".
void ConsoleCmd_SetVehicleLod1DistOveride(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) <= 0)
    {
        GDb::ConsoleOutput(L"SetVehicleLod1DistOveride failed");
        return;
    }
    g_fVehicleLod1DistOveride = fValue;
    g_bToggleVehicleLod1DistOveride = true;
    GDb::ConsoleOutput(L"SetVehicleLod1DistOveride is now on and set to %f.", fValue);
}

// retail 8232A9F8: console command "SetPresentImmediateThreshold".
void ConsoleCmd_SetPresentImmediateThreshold(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = 0.0f;
    if (swscanf(pArgs, L"%f", &fValue) <= 0)
    {
        GDb::ConsoleOutput(L"SetPresentImmediateThreshold failed");
        return;
    }
    g_nPresentImmediateThreshold = (unsigned int)fValue; // retail converts through fctidz (unsigned)
    g_bPresentImmediate = true;
    GDb::ConsoleOutput(L"SetPresentImmediateThreshold is now on and set to %d.", g_nPresentImmediateThreshold);
}

// retail 825B8578: console command "settrails".
void ConsoleCmd_settrails(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bSettrails = nValue != 0;
    }
    GDb::ConsoleOutput(L"Trails now %s", g_bSettrails ? L"on" : L"off");
}

// retail 825B8608: console command "settracers".
void ConsoleCmd_settracers(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bSettracers = nValue != 0;
    }
    GDb::ConsoleOutput(L"Tracers now %s", g_bSettracers ? L"on" : L"off");
}

// retail 82144330: console command "usedefaultspawnprototypes".
void ConsoleCmd_usedefaultspawnprototypes(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nValue = g_bUseDefaultSpawnPrototypes != 0;
    if (parser.HaveInt32(&nValue))
    {
        g_bUseDefaultSpawnPrototypes = nValue > 0;
    }
    else
    {
        g_bUseDefaultSpawnPrototypes = true;
    }
}

// retail 825625F0: console command "emitluafileaccess".
void ConsoleCmd_emitluafileaccess(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nValue;
    parser.HaveInt32(&nValue);
    GDb::ConsoleOutput(L"Lua file access emits enabled");
    g_pfnLuaFOpen = sub_825625A0;
}

// retail 82504F80: console command "dohcspin" (pObject is the helicam).
void ConsoleCmd_dohcspin(void* pObject, wchar_t* pArgs)
{
    bool* pSpin = (bool*)((unsigned char*)pObject + 0x1DC);
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        *pSpin = nValue != 0;
    }
    else
    {
        *pSpin = !*pSpin;
    }
    GDb::ConsoleOutput(L"Spinning Helicam is %s.", *pSpin ? L"on" : L"off");
}

// retail 8232C288: console command "saveclasshierarchy".
void ConsoleCmd_saveclasshierarchy(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    cString fileName = G_Fundamental.RetOutputDir() + L"LogFiles\\classes.txt";
    cClass::OutputClassList(fileName.c_str());
}

// retail 8232C0E0: console command "waterreflect".
void ConsoleCmd_waterreflect(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bWaterreflect = nValue != 0;
    }
    else
    {
        g_bWaterreflect = !g_bWaterreflect;
    }
    GDb::ConsoleOutput(L"WaterReflect is now %s.", g_bWaterreflect ? L"on" : L"off");
}

// retail 825345C8: console command "DeleteRunNumFile".
void ConsoleCmd_DeleteRunNumFile(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    cString fileName = G_Fundamental.RetOutputDir() + L"LogFiles\\RunNum.txt";
    cFile::Delete(fileName.c_str());
}

// retail 82562688: console command "preprocessscripts".
void ConsoleCmd_preprocessscripts(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nValue = 1;
    parser.HaveInt32(&nValue);
    g_bPreprocessScripts = nValue > 0;
    GDb::ConsoleOutput(L"Lua script preprocessing %s", g_bPreprocessScripts ? L"enabled" : L"disabled");
}

// retail 825660E8: console command "todsetphase".
void ConsoleCmd_todsetphase(void* /*pObject*/, wchar_t* pArgs)
{
    g_fTimeOfDay = g_fTimeOfDayMin;
    swscanf(pArgs, L"%f", &g_fTimeOfDay);
    const float* pClamped;
    if (g_fTimeOfDay > g_fTimeOfDayMax)
    {
        pClamped = &g_fTimeOfDayMax;
    }
    else
    {
        pClamped = g_fTimeOfDayMin > g_fTimeOfDay ? &g_fTimeOfDayMin : &g_fTimeOfDay;
    }
    g_fTimeOfDay = *pClamped;
    if (g_pTimeOfDay != 0)
    {
        sub_82566D00(g_pTimeOfDay);
    }
}

// retail 8232C438: console command "timetrial".
void ConsoleCmd_timetrial(void* /*pObject*/, wchar_t* pArgs)
{
    int nMission;
    if (swscanf(pArgs, L"%d", &nMission) == 0)
    {
        GDb::ConsoleOutput(L"Error format is    timetrial <number 0 - 20>");
        return;
    }
    int nMax = 20;
    int nMin = 0;
    const int& nClamped = nMission > nMax ? nMax : (nMission < nMin ? nMin : nMission);
    nMission = nClamped;
    g_nTimeTrialMission = nMission;
    GDb::ConsoleOutput(L"Time trial mission set to %d", nMission);
}

// retail 8232C180: console command "waterreflectsimple".
void ConsoleCmd_waterreflectsimple(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bReflectSimpleEnv = nValue != 0;
    }
    else
    {
        g_bReflectSimpleEnv = !g_bWaterreflect; // ORIGINAL BUG: toggles from the WaterReflect flag
    }
    GDb::ConsoleOutput(L"ReflectSimpleEnv is now %s.", g_bReflectSimpleEnv ? L"on" : L"off");
}

// retail 8250F4D0: console command "setmaxenforcerchars".
void ConsoleCmd_setmaxenforcerchars(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nValue;
    if (parser.HaveInt32(&nValue))
    {
        g_nMaxEnforcerChars = (unsigned char)nValue;
    }
}

// retail 8250F578: console command "setmaxenforcervehicles".
void ConsoleCmd_setmaxenforcervehicles(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nValue;
    if (parser.HaveInt32(&nValue))
    {
        g_nMaxEnforcerVehicles = (unsigned char)nValue;
    }
}

// retail 8250F620: console command "setmaxpeacekeeperchars".
void ConsoleCmd_setmaxpeacekeeperchars(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nValue;
    if (parser.HaveInt32(&nValue))
    {
        g_nMaxPeacekeeperChars = (unsigned char)nValue;
    }
}

// retail 8250C778: console command "ToggleInfiniteWorld".
void ConsoleCmd_ToggleInfiniteWorld(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bInfiniteWorld = nValue > 0;
    }
    else
    {
        g_bInfiniteWorld = !g_bInfiniteWorld;
    }
    GDb::ConsoleOutput(L"InfiniteWorld is %s.", g_bInfiniteWorld ? L"on" : L"off");
}

// retail 82329E88: console command "editroutes".
void ConsoleCmd_editroutes(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bEditroutes = nValue != 0;
    }
    else
    {
        g_bEditroutes = !g_bEditscripts; // ORIGINAL BUG: toggles from the editscripts flag
    }
    GDb::ConsoleOutput(L"Loading individual script files %s.", g_bEditroutes ? L"on" : L"off");
}

// retail 8232BA78: console command "VehicleTraining".
void ConsoleCmd_VehicleTraining(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
    if (nValue != 0)
    {
        g_bVehicleTraining = true;
        GDb::ConsoleOutput(L"Vehicle Training ENABLED");
        void* pTrainer = g_pVehicleTrainer;
        if (pTrainer != 0)
        {
            sub_8259A260(pTrainer);
            *(int*)((unsigned char*)pTrainer + 0x100) = 1;
        }
        return;
    }
    g_bVehicleTraining = false;
    GDb::ConsoleOutput(L"Vehicle Training DISABLED");
}

// retail 8250C618: console command "ToggleBertCam".
void ConsoleCmd_ToggleBertCam(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bBertCam = nValue > 0;
    }
    else
    {
        g_bBertCam = !g_bBertCam;
    }
    GDb::ConsoleOutput(L"Bert Cam is %s.", g_bBertCam ? L"on" : L"off");
    UpdateLockOnTargeting();
}

// retail 823C6840: console command "showenforcerrating".
void ConsoleCmd_showenforcerrating(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nValue = 1;
    parser.HaveInt32(&nValue);
    g_bShowEnforcerRating = nValue > 0;
}

// retail 82534668: console command "loopplayback".
void ConsoleCmd_loopplayback(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nValue = 1;
    parser.HaveInt32(&nValue);
    g_bLoopPlayback = nValue > 0;
}

// retail 82562900: console command "scriptprofile_frames".
void ConsoleCmd_scriptprofile_frames(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nFrames = 0;
    parser.HaveInt32(&nFrames);
    if (cScriptManager::ms_pInstance != 0 && nFrames > 0)
    {
        *(int*)((unsigned char*)cScriptManager::ms_pInstance + 0x488) = nFrames; // TODO typed member
        GDb::ConsoleOutput(L"Profiling %d frames", nFrames);
    }
}

// retail 8249CCC8: console command "SkipVehicle".
void ConsoleCmd_SkipVehicle(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pVehicleTrainer != 0)
    {
        sub_8259BDB8(g_pVehicleTrainer);
        GDb::ConsoleOutput(cString::Format(L"Skip to next vehicle").c_str());
    }
    else
    {
        GDb::ConsoleOutput(cString::Format(L"ERROR: Must add vehicle trainer behaviour to level").c_str());
    }
}

// retail 82328668: console command "globallevel" (<level name>).
void ConsoleCmd_globallevel(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cParser parser;
    wchar_t szLevel[0x400];
    if (parser.InitString(pArgs) && parser.HaveString(szLevel, 0x3FF))
    {
        unsigned int i = 0;
        for (const wchar_t* p = szLevel; *p != 0 && i < 0xFE; ++p)
            g_szGlobalLevel[i++] = (char)*p;
        g_szGlobalLevel[i] = '\0';
    }
}

// retail 8249CBC0: console command "RestartTraining".
void ConsoleCmd_RestartTraining(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pVehicleTrainer == 0)
    {
        GDb::ConsoleOutput(cString::Format(L"ERROR: Must add vehicle trainer behaviour to level").c_str());
    }
    else
    {
        sub_8259A260(g_pVehicleTrainer);
        GDb::ConsoleOutput(cString::Format(L"Training restarted").c_str());
    }
}

// retail 8249BC28: console command "deactivate"; calls virtual +0x25C on the local player's target.
void ConsoleCmd_deactivate(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* pLocal = g_pHelicamBlocker ? *(char**)((char*)g_pHelicamBlocker + 0x7C) : (char*)g_pUnknown82DE3F3C;
    if (pLocal != 0 && *(char**)(pLocal + 0x124) != 0 && *(char**)(pLocal + 0x124) != (char*)0x20
        && RetCommandTarget(pLocal, 0x20) != 0)
    {
        void* pTarget = RetCommandTarget(pLocal, 0x20);
        ((void (*)(void*))(*(void***)pTarget)[0x25C / 4])(pTarget);
        GDb::ConsoleOutput(L"Deactivate NOW");
    }
    else
    {
        GDb::ConsoleOutput(L"Deactivate - nothing targeted");
    }
}

// retail 825286F0: console command "smashglass"; breaks every pane of the targeted vehicle.
void ConsoleCmd_smashglass(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* pPlayer = *(char**)((unsigned char*)g_pUnknown82DE27E4 + 0x418);
    char* pLocal = pPlayer ? *(char**)(pPlayer + 0x1DC) : 0;
    if (pLocal == 0 || *(char**)(pLocal + 0x124) == 0 || *(char**)(pLocal + 0x124) == (char*)0x20)
        return;
    void* pVehicle = RetCommandTarget(pLocal, 0x20);
    if (pVehicle == 0 || !IsKindOf(pVehicle, g_pClass_cVehicle))
        return;
    typedef char* (*tRetGlass)(void*);
    tRetGlass pfnRetGlass = (tRetGlass)(*(void***)pVehicle)[0x4D8 / 4];
    if (pfnRetGlass(pVehicle) == 0)
        return;
    char* pGlass = pfnRetGlass(pVehicle);
    for (unsigned int i = 0; i < *(unsigned char*)(pGlass + 0x317); ++i)
        sub_8234BDC0(((void**)(pGlass + 0xE4))[i]);
    sub_8234BDC0(*(void**)(pGlass + 0xBC));
    sub_8234BDC0(*(void**)(pGlass + 0xC0));
    sub_8234BDC0(*(void**)(pGlass + 0xC4));
    sub_8234BDC0(*(void**)(pGlass + 0xC8));
}

// retail 82144028: console command "SummonAiVehicle" (<node> [<mission> [<speed>]]).
void ConsoleCmd_SummonAiVehicle(void* /*pObject*/, wchar_t* pArgs)
{
    int nNode = -1;
    int nMission = -1;
    float fSpeed = 0.5f;
    Fun_Runtime::cParser parser;
    if (parser.InitString(pArgs) && parser.HaveInt32(&nNode))
    {
        parser.HaveInt32(&nMission);
        parser.HaveFloat(&fSpeed);
        cAiManager::ms_pInstance->SummonAiVehicleAtNode(nNode, (void*)nMission, fSpeed);
    }
}

// retail 82143678: console command "luafile" (<file name>).
void ConsoleCmd_luafile(void* /*pObject*/, wchar_t* pArgs)
{
    sub_8255F200((void*)g_i_82DE403C, Fun_Runtime::cStringc(Fun_Runtime::cString(pArgs)).c_str());
}

// the trainer's car pilot (entity of the link at trainer+0x114 -> +0x850): +0x8DC mode, +0x8E0 requested mode
static __forceinline void SetPilotMode(int nMode)
{
    char* pTrainer = (char*)g_pVehicleTrainer;
    char* pLink = *(char**)(*(char**)(pTrainer + 0x114) + 0x850);
    char* pPilot = pLink ? pLink - 0x20 : 0;
    if (*(int*)(pPilot + 0x8DC) != nMode)
        *(int*)(pPilot + 0x8E0) = nMode;
    *(int*)(pPilot + 0x8DC) = nMode;
}

// retail 8249CAA8: console command "loadpath".
void ConsoleCmd_loadpath(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pVehicleTrainer == 0)
    {
        GDb::ConsoleOutput(cString::Format(L"ERROR: Must add vehicle trainer behaviour to level").c_str());
        return;
    }
    GDb::ConsoleOutput(cString::Format(L"Load path from disk").c_str());
    std::wstring sFileName(L"LastSavedWaypoints.txt");
    int nResult;
    sub_82599A58(&nResult, (char*)g_pVehicleTrainer + 0x15C, &sFileName);
    SetPilotMode(2);
    *((char*)g_pVehicleTrainer + 0x16E) = 0;
}

// retail 8249C948: console command "savepath".
void ConsoleCmd_savepath(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pVehicleTrainer == 0)
    {
        GDb::ConsoleOutput(cString::Format(L"ERROR: Must add vehicle trainer behaviour to level").c_str());
        return;
    }
    if (*((char*)g_pVehicleTrainer + 0x16E) == 0)
    {
        GDb::ConsoleOutput(cString::Format(L"Not recording so can't save path to disk").c_str());
        return;
    }
    GDb::ConsoleOutput(cString::Format(L"Saving path to disk").c_str());
    std::wstring sFileName(L"LastSavedWaypoints.txt");
    int nResult;
    sub_82599CE0(&nResult, (char*)g_pVehicleTrainer + 0x15C, &sFileName);
    SetPilotMode(2);
    *((char*)g_pVehicleTrainer + 0x16E) = 0;
}

// retail 8249C7A8: console command "recordpath"; toggles recording.
void ConsoleCmd_recordpath(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pVehicleTrainer == 0)
    {
        GDb::ConsoleOutput(cString::Format(L"ERROR: Must add vehicle trainer behaviour to level").c_str());
        return;
    }
    if (*((char*)g_pVehicleTrainer + 0x16E) == 0)
    {
        GDb::ConsoleOutput(cString::Format(L"Record Path ON").c_str());
        SetPilotMode(0);
        sub_82599610((char*)g_pVehicleTrainer + 0x15C);
        *((char*)g_pVehicleTrainer + 0x16E) = 1;
    }
    else
    {
        GDb::ConsoleOutput(cString::Format(L"Record Path OFF").c_str());
        SetPilotMode(2);
        *((char*)g_pVehicleTrainer + 0x16E) = 0;
    }
}

bool g_bRunFast = false; // retail 82DE25DB (PROVISIONAL name)

// retail 8232C328: console command "runfast"; with no number it toggles, with one it switches off.
void ConsoleCmd_runfast(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    g_bRunFast = swscanf(pArgs, L"%d", &nValue) < 1 && !g_bRunFast;
    // ORIGINAL BUG: the ini file name is built and then never used
    std::wstring sIniFile(g_bRunFast ? L"RunFast.ini" : L"UndoRunFast.ini");
    GDb::ConsoleOutput(L"Setting the game to run %s.", g_bRunFast ? L"Fast" : L"Normally");
}

// retail 82143ED8: console command "EnableTargetAiVehicle".
void ConsoleCmd_EnableTargetAiVehicle(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cParser parser;
    int nUnused;
    if (parser.InitString(pArgs))
        parser.HaveInt32(&nUnused);
    char* pLocal = (char*)g_pUnknown82DE3F3C;
    if (pLocal == 0 || *(char**)(pLocal + 0x124) == 0 || *(char**)(pLocal + 0x124) == (char*)0x20)
        return;
    char* pVehicle = (char*)RetCommandTarget(pLocal, 0x20);
    if (pVehicle == 0 || !IsKindOf(pVehicle, g_pClass_cVehicle))
        return;
    bool bEnabled = false;
    char* pLink = *(char**)(pVehicle + 0x850);
    char* pPilot = pLink ? pLink - 0x20 : 0;
    if (pPilot != 0)
    {
        sub_82597E98(pPilot, 3);
        bEnabled = true;
    }
    if (bEnabled)
        GDb::ConsoleOutputA("Vehicle is enabled");
}

// the local player's current target (the camera's subject while 82DE3EA8 is set), or 0
static __forceinline void* RetDropTarget(char*& pLocal)
{
    pLocal = g_pHelicamBlocker ? *(char**)((char*)g_pHelicamBlocker + 0x7C) : (char*)g_pUnknown82DE3F3C;
    if (pLocal == 0 || *(char**)(pLocal + 0x124) == 0 || *(char**)(pLocal + 0x124) == (char*)0x20
        || RetCommandTarget(pLocal, 0x20) == 0)
        return 0;
    return RetCommandTarget(pLocal, 0x20);
}

// position of the object, from virtual +0xC of its sub-object at +0x20
static __forceinline XMVECTOR RetTargetPosition(void* pTarget)
{
    void* pSub = (char*)pTarget + 0x20;
    XMVECTOR vPosition;
    ((void (*)(XMVECTOR*, void*))(*(void***)pSub)[0xC / 4])(&vPosition, pSub);
    return vPosition;
}

// retail 8249B958: console command "phydrop" (<height>); lifts the target and lets it fall.
void ConsoleCmd_phydrop(void* /*pObject*/, wchar_t* pArgs)
{
    unsigned int nHeight = 5;
    swscanf(pArgs, L"%d", &nHeight);
    char* pLocal;
    void* pTarget = RetDropTarget(pLocal);
    if (pTarget == 0)
    {
        GDb::ConsoleOutput(L"Drop - nothing targeted");
        return;
    }
    XMVECTOR vPosition = RetTargetPosition(pTarget);
    vPosition.y += (float)nHeight;
    void* pObjectToMove = RetCommandTarget(pLocal, 0x20);
    ((void (*)(void*, XMVECTOR*))(*(void***)pObjectToMove)[0xA4 / 4])(pObjectToMove, &vPosition);
    GDb::ConsoleOutput(L"Drop NOW");
}

// retail 8249BA98: console command "phydropud" (<height>); as phydrop, but upside down.
void ConsoleCmd_phydropud(void* /*pObject*/, wchar_t* pArgs)
{
    unsigned int nHeight = 5;
    swscanf(pArgs, L"%d", &nHeight);
    char* pLocal;
    void* pTarget = RetDropTarget(pLocal);
    if (pTarget == 0)
    {
        GDb::ConsoleOutput(L"Drop - nothing targeted");
        return;
    }
    XMVECTOR vPosition = RetTargetPosition(pTarget);
    XMMATRIX m;
    m.r[0] = XMVectorSet(-1.0f, 0.0f, 0.0f, 0.0f);
    m.r[1] = XMVectorSet(0.0f, -1.0f, 0.0f, 0.0f);
    m.r[2] = XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f);
    m.r[3] = vPosition;
    m.r[3].y += (float)nHeight;
    void* pObjectToMove = RetCommandTarget(pLocal, 0x20);
    ((void (*)(void*, XMMATRIX*))(*(void***)pObjectToMove)[0xAC / 4])(pObjectToMove, &m);
    GDb::ConsoleOutput(L"Drop NOW");
}

extern RWS::CEventId iMsgUnknown830B3914; // retail 830B3914 (PROVISIONAL name): stops the replay

// retail 825346D8: console command "killreplay".
void ConsoleCmd_killreplay(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    RWS::CMsg msg(iMsgUnknown830B3914, -1);
    RWS::SendMsg(msg);
}

// retail 823298D8: console command "SaveVisualSettings".
void ConsoleCmd_SaveVisualSettings(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    FILE* pFile = fopen("d:\\visual_settings.ini", "w");
    if (pFile != 0)
    {
        fprintf(pFile, "EnableShadows %i\n", g_bToggleshadows);
        fprintf(pFile, "EnableOutlines %i\n", g_bToggleoutlines);
        fprintf(pFile, "EnableAfterLights %i\n", g_bToggleafterlights);
        fprintf(pFile, "EnableLightBloom %i\n", g_bTogglebloom);
        fclose(pFile);
    }
}

// retail 82138728: console command "nonphy_target"; makes the targeted object non-physical.
void ConsoleCmd_nonphy_target(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    bool bDone = false;
    char* pPlayer = *(char**)((unsigned char*)g_pUnknown82DE27E4 + 0x418);
    char* pLocal = pPlayer ? *(char**)(pPlayer + 0x1DC) : 0;
    if (pLocal != 0)
    {
        char* pLink = *(char**)(pLocal + 0x124);
        char* pEntity = pLink ? pLink - 0x20 : 0;
        if (*(void**)(pEntity + 0x1420) != 0)
        {
            char* pTarget = (char*)RetCommandTarget(pLocal, 0x20);
            if (pTarget != 0 && (*(unsigned char*)(pTarget + 0xBB) & 1) != 0)
            {
                ((void (*)(void*))(*(void***)pTarget)[0x7C / 4])(pTarget);
                ((void (*)(void*))(*(void***)pTarget)[0x68 / 4])(pTarget);
                GDb::ConsoleOutputA("Target made non-physical.");
                bDone = true;
            }
        }
    }
    if (!bDone)
        GDb::ConsoleOutputA("No valid Target found.");
}

// retail 821388E8: console command "nonphy_type" (<class name>).
void ConsoleCmd_nonphy_type(void* /*pObject*/, wchar_t* pArgs)
{
    char szClass[0x20];
    Fun_Runtime::Fun_snprintf(szClass, 0x20, "%S", pArgs);
    const Fun_Runtime::cClass& cls = Fun_Runtime::cClass::RetClass(szClass);
    if (cls == Fun_Runtime::cClass::ms_NullClass)
    {
        GDb::ConsoleOutput(L"Invalid class: %S", szClass);
        return;
    }
    const Fun_Runtime::cClass* pBase = GOM::g_pGameObjectManager->SpawnableBaseClassOf(cls);
    cManagerBase::tObjectList* pList = GOM::g_pGameObjectManager->RetObjectList(*pBase);
    for (cManagerBase::tObjectList::iterator it = pList->begin(); it != pList->end(); ++it)
    {
        char* pObject = (char*)*it;
        if (pObject == 0)
            continue;
        void* pSub = pObject + 0x34;
        if (((char (*)(void*, const void*))(*(void***)pSub)[1])(pSub, &cls) != 0
            && (*(unsigned char*)(pObject + 0xBB) & 1) != 0)
        {
            ((void (*)(void*))(*(void***)pObject)[0x7C / 4])(pObject);
            ((void (*)(void*))(*(void***)pObject)[0x68 / 4])(pObject);
        }
    }
    GDb::ConsoleOutput(L"All objects of type %S made non-physical.", szClass);
}

// retail 825096D0: console command "inflatetyre" (<vehicle class>); selects the class the summoner spawns.
void ConsoleCmd_inflatetyre(void* /*pObject*/, wchar_t* pArgs)
{
    char szClass[0x100];
    unsigned int n = 0;
    for (const wchar_t* p = pArgs; *p != 0 && n < 0xFE; ++p)
        szClass[n++] = (char)*p;
    szClass[n] = '\0';
    const Fun_Runtime::cClass& cls = Fun_Runtime::cClass::RetClass(szClass);
    if (cls == Fun_Runtime::cClass::ms_NullClass)
    {
        GDb::ConsoleOutput(L"\"%s\" is not a valid class name", pArgs);
        return;
    }
    char* pSettings = g_pUnknown82DE3F4C;
    const Fun_Runtime::cClass** ppClass = (const Fun_Runtime::cClass**)(pSettings + 0x14);
    for (unsigned int i = 0; i < 6; ++i)
    {
        if (*ppClass[i] == cls)
        {
            *(unsigned int*)(pSettings + 0x90) = i;
            *(unsigned int*)(pSettings + 0x8C) = 0;
            return;
        }
    }
    GDb::ConsoleOutput(L"\"%S\" is not a type listed in the summoner", cls.RetName());
}

// retail 8253C238: console command "addrescacheconfig" (<type> <config> <items>).
void ConsoleCmd_addrescacheconfig(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cParser parser;
    wchar_t szType[0x20] = L"";
    wchar_t szConfig[0x20] = L"";
    int nItems;
    if (parser.InitString(pArgs))
    {
        if (parser.HaveIdent(szType, 0x20) && parser.HaveIdent(szConfig, 0x20) && parser.HaveInt32(&nItems) && nItems >= 0)
        {
            GDb::ConsoleOutput(L"Setting %d items for config %s of type %s", nItems, szConfig, szType);
            sub_8253AB78(g_Unknown830B6F58, szType, szConfig, nItems);
        }
        else
        {
            GDb::ConsoleOutput(L"Invalid format - must be  addrescacheconfig <Type> <Config> <NumItems>");
        }
    }
}

// retail 8232B808: console command "angle" (<x> <y> <z>).
void ConsoleCmd_angle(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cParser parser;
    int x, y, z;
    if (parser.InitString(pArgs) && parser.HaveInt32(&x) && parser.HaveInt32(&y) && parser.HaveInt32(&z))
    {
        g_afUnknown82CFEB48[0] = (float)x;
        g_afUnknown82CFEB48[1] = (float)y;
        g_afUnknown82CFEB48[2] = (float)z;
        GDb::ConsoleOutput(cString::Format(L"Angles set to X=%d Y=%d Z=%d", x, y, z).c_str());
    }
    else
    {
        GDb::ConsoleOutput(L"ERROR wrong format");
    }
}

// retail 82329980: console command "toggletactilefeedback" [on|off|1|0]; mode 3 is on, 0 off.
void ConsoleCmd_toggletactilefeedback(void* /*pObject*/, wchar_t* pArgs)
{
    std::wstring sArgs(pArgs);
    char* pSettings;
    int nMode;
    if (sArgs.size() == 0)
    {
        int nOld = *(int*)(sub_821FA3D8() + 0x25C);
        pSettings = sub_821FA3D8();
        nMode = nOld == 3 ? 0 : 3;
    }
    else if (sArgs.compare(L"on") == 0)
    {
        pSettings = sub_821FA3D8();
        nMode = 3;
    }
    else if (sArgs.compare(L"off") == 0)
    {
        pSettings = sub_821FA3D8();
        nMode = 0;
    }
    else if (sArgs.compare(L"1") == 0)
    {
        pSettings = sub_821FA3D8();
        nMode = 3;
    }
    else if (sArgs.compare(L"0") == 0)
    {
        pSettings = sub_821FA3D8();
        nMode = 0;
    }
    else
    {
        return;
    }
    *(int*)(pSettings + 0x25C) = nMode;
    void* pListener = pSettings + 0x1E0;
    ((void (*)(void*))(*(void***)pListener)[0])(pListener);
}

// retail 82144168: console command "warptoinfoobject" (<info object>).
void ConsoleCmd_warptoinfoobject(void* /*pObject*/, wchar_t* pArgs)
{
    cInfo* pInfo = cInfo::RetInfoByName(Fun_Runtime::cStringc(Fun_Runtime::cString(pArgs)).c_str());
    if (pInfo == 0)
    {
        GDb::ConsoleOutputA("Could not find info object!");
        return;
    }
    bool bMoved = false;
    cManagerBase::tObjectList* pList = GOM::g_pGameObjectManager->RetObjectList(*g_pClass_82E523F0);
    for (cManagerBase::tObjectList::iterator it = pList->begin(); it != pList->end(); ++it)
    {
        void* pController = *it;
        if (sub_822A30D8((char*)pController) == 0)
            continue;
        char* pLink = *(char**)((char*)sub_822A30D8((char*)pController) + 0x124);
        char* pEntity = pLink ? pLink - 0x20 : 0;
        XMMATRIX m = *((const XMMATRIX* (*)(void*))(*(void***)pEntity)[0x150 / 4])(pEntity);
        const float* pPosition = (const float*)pInfo;
        m.r[3].x = pPosition[0];
        m.r[3].y = pPosition[1];
        m.r[3].z = pPosition[2];
        ((void (*)(void*, XMMATRIX*))(*(void***)pController)[0xAC / 4])(pController, &m);
        bMoved = true;
        break;
    }
    if (!bMoved)
        GDb::ConsoleOutputA("Could not find player!");
}

// retail 8253C640: console command "dumprescache"; writes the resource cache to a ResCache log.
void ConsoleCmd_dumprescache(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    Fun_Runtime::cString sFileName = Fun_Runtime::BuildLogfileName(Fun_Runtime::cString(L"ResCache"), Fun_Runtime::cString(L".txt"));
    Fun_Runtime::cLog& log = Fun_Runtime::cLog::AddNewLog(sFileName.c_str(), 0x4000);
    sub_8253B268(g_Unknown830B6F58, &log);
    *((bool*)&log + 0x258) = true;
}

// retail 823285C8: console command "open" (<level>).
void ConsoleCmd_open(void* /*pObject*/, wchar_t* pArgs)
{
    char szLevel[0x100];
    unsigned int n = 0;
    for (const wchar_t* p = pArgs; *p != 0 && n < 0xFE; ++p)
        szLevel[n++] = (char)*p;
    szLevel[n] = '\0';
    sub_823C3C68(g_pUnknown82DE27E4);
    cGameSessionManager_SetName_823C4728(g_pUnknown82DE27E4, szLevel);
    if (sub_823C5068(g_pUnknown82DE27E4))
        sub_826A6168();
}

// retail 8249CE38: console command "hkmemorydump".
void ConsoleCmd_hkmemorydump(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char szFileName[0x20];
    Fun_Runtime::Fun_snprintf(szFileName, 0x20, "D:\\LogFiles\\HK_MEMORY%03d.TXT", g_nHavokMemoryDumps++);
    char stream[0x10];
    sub_8294EF20(stream, szFileName);
    ((void (*)(void*, void*))(*(void***)g_pUnknown82D1AEE8)[0x24 / 4])(g_pUnknown82D1AEE8, stream);
    sub_8294F000(stream);
}

// retail 82328930: console command "setgammaramp" (<value 0..1> or <preset 0..3>).
void ConsoleCmd_setgammaramp(void* /*pObject*/, wchar_t* pArgs)
{
    float fValue = g_fMinusOne;
    int nPreset = -1;
    int nHavePreset = swscanf(pArgs, L"%d", &nPreset);
    if (swscanf(pArgs, L"%f", &fValue) > 0 && fValue > 0.0f && fValue < 1.0f)
    {
        g_fGammaRamp = fValue;
        Fun_Runtime::cString sMessage(pArgs);
        sMessage.Printf(L"Brightness preset set to %f.", fValue);
        GDb::ConsoleOutput(sMessage.c_str());
    }
    else if (nHavePreset > 0)
    {
        const float afPresets[4] = { 0.75f, 0.5f, 0.4f, 0.65f };
        const wchar_t* apNames[4] = { L"CRT", L"LCD", L"Plasma", L"DLP" };
        if ((unsigned int)nPreset <= 3)
        {
            g_fGammaRamp = afPresets[nPreset];
            Fun_Runtime::cString sMessage(pArgs);
            sMessage.Printf(L"Brightness preset set to %s (%f).", apNames[nPreset], g_fGammaRamp);
            GDb::ConsoleOutput(sMessage.c_str());
        }
    }
}

// retail 82535280: console command "recordandplayback" (<name> [<value>]).
void ConsoleCmd_recordandplayback(void* /*pObject*/, wchar_t* pArgs)
{
    g_bUnknown82DE25C7 = true;
    g_bUnknown82C631F0 = true;
    Fun_Runtime::cParser parser;
    parser.InitString(pArgs);
    char* pReplay = g_pReplay_82DE3F94;
    wchar_t* pName = (wchar_t*)(pReplay + 0x24);
    if (parser.HaveString(pName, 0x104))
    {
        {
            Fun_Runtime::cString sName(pName);
            ((std::wstring*)(pReplay + 0x230))->assign(Fun_Runtime::BuildLogfileName(Fun_Runtime::cString(sName.c_str()), Fun_Runtime::cString(L".rap")).c_str());
            Fun_Runtime::CleanUpLogFiles(Fun_Runtime::cString(sName.c_str()), Fun_Runtime::cString(L".rap"));
        }
        int nValue;
        if (parser.HaveInt32(&nValue))
            *(int*)(pReplay + 0x250) = nValue;
    }
    *(bool*)(pReplay + 0x45E) = true;
}

// retail 82535028: console command "record" (<name> [<value>] [TXT|BIN]).
void ConsoleCmd_record(void* /*pObject*/, wchar_t* pArgs)
{
    g_bUnknown82DE25C7 = !g_bUnknown82BAA3A0;
    if (*(g_pReplay_82DE3F94 + 0x580) != 0)
        return;
    g_bUnknown82C631F0 = true;
    Fun_Runtime::cParser parser;
    parser.InitString(pArgs);
    char* pRecorder = g_pReplay_82DE3F94 + 0x24;
    wchar_t* pName = (wchar_t*)pRecorder;
    if (parser.HaveString(pName, 0x104))
    {
        {
            Fun_Runtime::cString sName(pName);
            ((std::wstring*)(pRecorder + 0x20C))->assign(
                Fun_Runtime::BuildLogfileName(Fun_Runtime::cString(sName.c_str()), Fun_Runtime::cString(L".rap")).c_str());
            Fun_Runtime::CleanUpLogFiles(Fun_Runtime::cString(sName.c_str()), Fun_Runtime::cString(L".rap"));
        }
        int nValue;
        if (parser.HaveInt32(&nValue))
            *(int*)(pRecorder + 0x22C) = nValue;
    }
    *(int*)(pRecorder + 0x228) = 1;
    wchar_t szFormat[10] = L"";
    if (parser.HaveIdent(szFormat, 10))
    {
        if (wcscmp(szFormat, L"TXT") == 0)
            *(int*)(pRecorder + 0x228) = 3;
        else if (wcscmp(szFormat, L"BIN") == 0)
            *(int*)(pRecorder + 0x228) = 1;
    }
}

// the body of the vehicle the local player drives (flag +0x1551 bit 4) or targets through virtual +0x1C, else 0
static __forceinline char* RetCarBody()
{
    char* pLocal = (char*)g_pUnknown82DE3F3C;
    if (pLocal == 0)
        return 0;
    char* pVehicle;
    if (RetCommandTarget(pLocal, 0x1C) == 0)
    {
        char* pLink = *(char**)(pLocal + 0x124);
        char* pEntity = pLink ? pLink - 0x20 : 0;
        if ((*(unsigned char*)(pEntity + 0x1551) & 0x10) == 0)
            return 0;
        pLink = *(char**)(pLocal + 0x124);
        pEntity = pLink ? pLink - 0x20 : 0;
        pVehicle = *(char**)(pEntity + 0x15CC);
    }
    else
    {
        if (RetCommandTarget(pLocal, 0x1C) == 0)
            return 0;
        void* pSub = (char*)RetCommandTarget(pLocal, 0x1C) + 0x14;
        if (((char (*)(void*, const void*))(*(void***)pSub)[1])(pSub, g_pClass_cVehicle) == 0)
            return 0;
        char* pTarget = (char*)RetCommandTarget(pLocal, 0x1C);
        if (pTarget == 0)
            return 0;
        pVehicle = pTarget - 0x20;
    }
    if (pVehicle == 0)
        return 0;
    return ((char* (*)(void*))(*(void***)pVehicle)[0x4D8 / 4])(pVehicle);
}

// retail 825280E8: console command "opencarcomponent" (hood|boot|anything else for the doors).
void ConsoleCmd_opencarcomponent(void* /*pObject*/, wchar_t* pArgs)
{
    char* pBody = RetCarBody();
    if (pBody == 0)
        return;
    char szName[0x80];
    unsigned int n = 0;
    for (const wchar_t* p = pArgs; *p != 0 && n < 0x7F; ++p)
        szName[n++] = (char)*p;
    szName[n] = '\0';
    if (strstr(szName, "hood") != 0)
        sub_8234D000(*(void**)(pBody + 0xCC));
    else if (strstr(szName, "boot") != 0)
        sub_8234D000(*(void**)(pBody + 0xD0));
    else
    {
        void* pDoors = *(void**)(pBody + 0xAC);
        if (pDoors != 0)
            ((void (*)(void*, float))(*(void***)pDoors)[0x10 / 4])(pDoors, 0.2f);
    }
}

// retail 82528320: console command "closecarcomponent"; closes the doors.
void ConsoleCmd_closecarcomponent(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* pBody = RetCarBody();
    if (pBody == 0)
        return;
    void* pDoors = *(void**)(pBody + 0xAC);
    if (pDoors != 0)
        ((void (*)(void*, float))(*(void***)pDoors)[0x14 / 4])(pDoors, 0.2f);
}

// retail 823205F8: console command "bind" (<key name or digit> "<command>"); pObject keeps the bound commands.
void ConsoleCmd_bind(void* pObject, wchar_t* pArgs)
{
    Fun_Runtime::cParser parser;
    if (!parser.InitString(pArgs))
        return;
    wchar_t szKey[0x20];
    int nDigit;
    bool bHaveKey = false;
    if (parser.IsIdent(szKey, 0x20))
    {
        parser.MustBeIdent(szKey, 0x20);
        bHaveKey = true;
    }
    else if (parser.HaveInt32(&nDigit) && (unsigned int)nDigit <= 9)
    {
        Fun_Runtime::Fun_snwprintf(szKey, 0x20, L"%d", nDigit);
        bHaveKey = true;
    }
    wchar_t szCommand[0x58];
    if (bHaveKey && parser.HaveString(szCommand, 0x58))
    {
        sKeyID key;
        sub_82410978(&key, szKey);
        GDb::ConsoleOutput(L"Command \"%s\" successfully bound to key  %s", szCommand, szKey);
        int nSlot = key.m_nKey < 0x1E ? key.m_nButton + 0x80 : key.m_nKey;
        wchar_t* pBound = (wchar_t*)((char*)pObject + (nSlot + 2) * 0xB0);
        wcsncpy(pBound, szCommand, 0x57);
        pBound[0x57] = 0;
    }
    else
    {
        GDb::ConsoleOutput(L"ERROR - command must be of form  bind <key> \"<command>\"");
    }
}

// retail 825474A0: console command "createskillpickups" (<count> [<type 0..4> [<speed>]]).
void ConsoleCmd_createskillpickups(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cParser parser;
    parser.InitString(pArgs);
    float fSpeed = 1.0f;
    int nType = 4;
    int nCount = 10;
    if (parser.HaveInt32(&nCount))
    {
        nCount = abs(nCount);
        if (parser.HaveInt32(&nType))
        {
            nType = nType > 4 ? 4 : (nType < 0 ? 0 : nType);
            parser.HaveFlint(&fSpeed);
        }
    }
    char* pLocal = (char*)g_pUnknown82DE3F3C;
    if (pLocal == 0)
        return;
    Fun_Runtime::Vec3 vHeading = ((cCharacterEntityIF*)pLocal)->RetHeadingDirection();
    void* pSub = pLocal + 0x20;
    XMVECTOR vFeet;
    ((void (*)(XMVECTOR*, void*))(*(void***)pSub)[0xC / 4])(&vFeet, pSub);
    XMVECTOR vPosition = XMVectorAdd(vFeet, *(const XMVECTOR*)&vHeading);
    sub_82547B40(pLocal + 0x1670, (unsigned short)nCount, &vPosition, nType, fSpeed);
}

// retail 8249CEB0: console command "vmt"; spawns 32 test hatchbacks and deletes them again.
void ConsoleCmd_vmt(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    GOM::cGameObjectManager* pManager = GOM::g_pGameObjectManager;
    const Fun_Runtime::cClass* pBase = pManager->SpawnableBaseClassOf(*g_pClass_cVehicle);
    if (pBase == 0)
        pBase = &Fun_Runtime::cClass::ms_NullClass;
    GOM::cObjectPrototype* pPrototype = pManager->FindPrototype("CIV_007_HatchBack", *pBase);
    cNonGameBase* apObjects[0x20];
    for (int i = 0; i < 0x20; ++i)
    {
        GOM::cSpawner spawner;
        spawner.m_pObject = 0;
        spawner.m_pPrototype = pPrototype;
        spawner.m_pLocation = (const Fun_Runtime::Mtx*)g_Unknown82C3E430;
        spawner.m_pOwner = 0;
        spawner.m_nUnknown10 = 2;
        spawner.m_nUniqueID = 0;
        spawner.m_fUnknown18 = 0.0f;
        spawner.m_bUnknown1C = false;
        spawner.m_bUnknown1D = false;
        apObjects[i] = GOM::g_pGameObjectManager->Spawn(spawner);
    }
    for (int j = 0; j < 0x20; ++j)
    {
        if (apObjects[j] != 0)
            apObjects[j]->Unknown82392140();
    }
}

// retail 82528598: console command "duck"; drops explosive ducks above the targeted object.
void ConsoleCmd_duck(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* pPlayer = *(char**)((unsigned char*)g_pUnknown82DE27E4 + 0x418);
    char* pLocal = pPlayer ? *(char**)(pPlayer + 0x1DC) : 0;
    if (pLocal == 0 || *(char**)(pLocal + 0x124) == 0 || *(char**)(pLocal + 0x124) == (char*)0x20)
        return;
    void* pTarget = RetCommandTarget(pLocal, 0x20);
    if (pTarget == 0)
        return;
    XMVECTOR vPosition = XMVectorAdd(RetTargetPosition(pTarget), XMVectorSet(0.0f, 30.0f, 0.0f, 0.0f));
    Fun_Runtime::Mtx m;
    m.m_Matrix = XMMatrixIdentity();
    m.m_Matrix.r[3] = vPosition;
    for (int i = 0; i < 30; ++i)
    {
        cNonGameBase* pDuck = SpawnClassAtMatrix(g_pClass_cProp, "PROP_Duck_001", m, 0, true, 0, 0, 1, 0.0f);
        if (pDuck == 0)
            break;
        cProp_SetAttachedLight_8251A020(pDuck, 1);
    }
}

// retail 82143540: console command "lua"; runs the rest of the line as a chunk and prints any error.
void ConsoleCmd_lua(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cStringc sChunk = Fun_Runtime::cStringc(Fun_Runtime::cString(pArgs));
    lua_State* L = *(lua_State**)((char*)g_i_82DE403C + 0x4AC);
    if (luaL_loadbuffer(L, sChunk.c_str(), sChunk.size(), "line") != 0 || lua_pcall(L, 0, LUA_MULTRET, 0) != 0)
    {
        Fun_Runtime::cStringc sError(lua_tostring(L, -1));
        GDb::ConsoleOutput(L"%S", sError.c_str());
        lua_pop(L, 1);
    }
}

extern char* sub_82284BE0(void* pCameras); // retail 82284BE0 (camera lookup for a player), declared only

// retail 82294148: console command "flycam"; toggles the fly camera on the local player's camera.
void ConsoleCmd_flycam_82294148(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pHelicamBlocker != 0)
        return;
    char* pPlayerHost = *(char**)((unsigned char*)g_pUnknown82DE27E4 + 0x418);
    char* pPlayer = (pPlayerHost != 0) ? *(char**)(pPlayerHost + 0x1DC) : (char*)0;
    void* pCameras = g_pCameraManager;
    char* pGame = sub_82284BE0(pCameras);
    if (pPlayer == 0)
        return;
    char* pFly = sub_82284B00(pCameras);
    if (pGame == 0 || pFly == 0)
        return;
    char* pPlayer2 = (pPlayerHost != 0) ? *(char**)(pPlayerHost + 0x1DC) : (char*)0;
    if (pPlayer == pPlayer2)
        pFly[0x1A4] = 0;
    else
        pFly[0x1A4] = 0; // ORIGINAL BUG: retail stores an uninitialised register here (unreachable branch)
    if (!g_bFlyCamera)
    {
        sub_82284D60(pCameras);
        sub_8228DFE0(pFly, pGame + 0x110, 0);
        char* pNext = *(char**)(pGame + 0x1640);
        *(char**)(pFly + 0x1640) = pNext;
        *(char**)(pNext + 0x163C) = pFly;
        g_bFlyCamera = true;
        GDb::ConsoleOutputChannel(0, L"Fly camera activated.");
    }
    else
    {
        sub_82284CB8((int)pCameras);
        sub_8228B440((cVirtualCamera*)pFly, *(int*)(pFly + 0x1AEC));
        sub_823C54D0(g_pUnknown82DE27E4, 1);
        *(char**)(*(char**)(pGame + 0x1640) + 0x163C) = pGame;
        g_bFlyCamera = false;
        GDb::ConsoleOutputChannel(0, L"Fly camera deactivated.");
    }
}

// retail 82294280: console command "flycamonsecondcontrol"; toggles a fly camera on the second controller.
void ConsoleCmd_flycamonsecondcontrol(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pHelicamBlocker != 0 || g_pUnknown82DE3F3C == 0)
        return;
    void* pCameras = g_pCameraManager;
    char* pGame = sub_82284A90(pCameras);
    char* pFly = sub_82284B00(pCameras);
    if (pGame == 0 || pFly == 0)
        return;
    if (!g_bFlyCamera)
    {
        sub_82284D60(pCameras);
        sub_8228DFE0(pFly, pGame + 0x110, 1);
        char* pNext = *(char**)(pGame + 0x1640);
        *(char**)(pFly + 0x1640) = pNext;
        *(char**)(pNext + 0x163C) = pFly;
        g_bFlyCamera = true;
        GDb::ConsoleOutputChannel(0, L"Fly camera on second control activated.");
        g_bUnknown82DE253E = true;
    }
    else
    {
        sub_82284CB8((int)pCameras);
        sub_8228B440((cVirtualCamera*)pFly, *(int*)(pFly + 0x1AEC));
        sub_823C54D0(g_pUnknown82DE27E4, 1);
        *(char**)(*(char**)(pGame + 0x1640) + 0x163C) = pGame;
        g_bFlyCamera = false;
        g_bUnknown82DE253E = false;
        GDb::ConsoleOutputChannel(0, L"Fly camera on second control deactivated.");
    }
}

// arguments of the decal test commands: <texture> <distance> <size> <u> <v> <su> <sv> <a> <b> <c>
struct sDecalTest
{
    char m_szTexture[0x80];
    float m_fDistance;  // ORIGINAL BUG: distance and size are not initialised when left out
    float m_fSize;
    float m_afUV[2];
    float m_afScale[2];
    int m_nA, m_nB, m_nC;

    __forceinline bool Parse(const wchar_t* pArgs)
    {
        if (wcslen(pArgs) == 0)
            return false;
        char szArgs[0x100];
        wcstombs(szArgs, pArgs, 0x100);
        m_afUV[0] = 0.0f;
        m_afUV[1] = 0.0f;
        m_afScale[0] = 1.0f;
        m_afScale[1] = 1.0f;
        m_nA = 0;
        m_nB = 4;
        m_nC = 0;
        sscanf(szArgs, "%128s %f %f %f %f %f %f %d %d %d", m_szTexture, &m_fDistance, &m_fSize, &m_afUV[0], &m_afUV[1],
            &m_afScale[0], &m_afScale[1], &m_nA, &m_nB, &m_nC);
        return true;
    }

    __forceinline void Spawn(int nType, const XMMATRIX& mDecal)
    {
        sub_825D90A8(g_pDecalManager, nType, sub_825D9A80(m_szTexture), &mDecal, m_fSize, m_nA, m_nB, m_nC, m_afUV, m_afScale);
    }

    // an upright matrix in front of the camera, at the camera's height
    __forceinline void SpawnUpright(int nType)
    {
        XMVECTOR vForward = g_mCamera82CF7370.r[2];
        vForward.y = 0.0f;
        XMMATRIX mDecal = XMMatrixIdentity();
        mDecal.r[3] = XMVectorAdd(g_mCamera82CF7370.r[3],
            XMVectorMultiply(XMVector3Normalize(vForward), XMVectorReplicate(m_fDistance)));
        Spawn(nType, mDecal);
    }
};

// retail 825D9378: console command "testdecal".
void ConsoleCmd_testdecal(void* /*pObject*/, wchar_t* pArgs)
{
    sDecalTest test;
    if (test.Parse(pArgs))
        test.SpawnUpright(0);
}

// retail 825D9570: console command "testplanardecal"; uses the camera's own orientation.
void ConsoleCmd_testplanardecal(void* /*pObject*/, wchar_t* pArgs)
{
    sDecalTest test;
    if (test.Parse(pArgs))
    {
        XMMATRIX mDecal = g_mCamera82CF7370;
        mDecal.r[3] = XMVectorAdd(mDecal.r[3], XMVectorMultiply(mDecal.r[2], XMVectorReplicate(test.m_fDistance)));
        test.Spawn(1, mDecal);
    }
}

// retail 825D96F8: console command "testhemidecal".
void ConsoleCmd_testhemidecal(void* /*pObject*/, wchar_t* pArgs)
{
    sDecalTest test;
    if (test.Parse(pArgs))
        test.SpawnUpright(2);
}

// retail 82528820: console command "spawnfadedebug"; drops a large dumpster 4 units above the local player.
void ConsoleCmd_spawnfadedebug(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    XMVECTOR vPosition = XMVectorZero();
    char* pPlayer = *(char**)((unsigned char*)g_pUnknown82DE27E4 + 0x418);
    char* pLocal = pPlayer ? *(char**)(pPlayer + 0x1DC) : 0;
    if (pLocal != 0)
    {
        char* pLink = *(char**)(pLocal + 0x124);
        char* pEntity = pLink ? pLink - 0x20 : 0;
        vPosition = XMLoadFloat4((const XMFLOAT4*)(pEntity + 0x140));
    }
    static const XMVECTOR s_vOffset = XMVectorSet(0.0f, 4.0f, 0.0f, 0.0f);
    Fun_Runtime::Mtx m;
    m.m_Matrix = XMMatrixIdentity();
    m.m_Matrix.r[3] = XMVectorAdd(s_vOffset, vPosition);
    SpawnClassAtMatrix(g_pClass_cProp, "PROP_Dumpster_Lge_001", m, 0, true, 0, 0, 0, 0.0f);
}

// one tunable listed by the scaler menu (PROVISIONAL layout)
struct sScaler
{
    unsigned int m_nMin;       // +0x00
    unsigned int m_nValue;     // +0x04
    unsigned int m_nMax;       // +0x08
    char m_Unknown0C[4];
    std::wstring m_sName;      // +0x10
};

// retail 8247BF90: console command "setscaler" ("<name>" <value>); pObject holds the scaler pointers at +4/+8.
void ConsoleCmd_setscaler(void* pObject, wchar_t* pArgs)
{
    if (pObject == 0)
        return;
    wchar_t szName[0x80] = L"";
    float fValue;
    Fun_Runtime::cParser parser;
    parser.InitString(pArgs);
    if (!parser.HaveString(szName, 0x80) || !parser.HaveFlint(&fValue))
    {
        GDb::ConsoleOutput(L"Incorrect format. Usage:");
        GDb::ConsoleOutput(L"setscaler \"<name>\" <value>");
        return;
    }
    sScaler** ppFirst = *(sScaler***)((char*)pObject + 4);
    int nFound = -1;
    {
        std::wstring sName(szName);
        int i = 0;
        for (sScaler** pp = ppFirst; pp != *(sScaler***)((char*)pObject + 8); ++pp, ++i)
        {
            if ((*pp)->m_sName.compare(sName) == 0)
            {
                nFound = i;
                break;
            }
        }
    }
    if (nFound == -1)
    {
        GDb::ConsoleOutput(L"Couldn't find Scaler named %s", szName);
        return;
    }
    sScaler* pScaler = (*(sScaler***)((char*)pObject + 4))[nFound];
    if (pScaler->m_nValue <= pScaler->m_nMax && pScaler->m_nValue >= pScaler->m_nMin)
        pScaler->m_nValue = (unsigned int)fValue;
    if ((unsigned short)nFound <= 5)
        sub_8247C328((*(sScaler***)((char*)pObject + 4))[nFound]->m_nValue, (unsigned short)nFound);
}

// resets every vehicle pilot's spline following to nMode (+0x8E4)
static __forceinline void SetSplineMode(int nMode, const wchar_t* pMessage)
{
    cManagerBase::tObjectList* pList = GOM::g_pGameObjectManager->RetObjectList(*g_pClass_cVehicle);
    for (cManagerBase::tObjectList::iterator it = pList->begin(); it != pList->end(); ++it)
    {
        char* pLink = *(char**)((char*)*it + 0x850);
        char* pPilot = pLink ? pLink - 0x20 : 0;
        pPilot[0x7A8] = 0;
        *(int*)(pPilot + 0x78C) = -1;
        *(int*)(pPilot + 0x8E4) = nMode;
        GDb::ConsoleOutput(pMessage);
    }
}

// retail 8249B408: console command "splinemode" (0 unforced, 1 full, 2 simple, 3 off).
void ConsoleCmd_splinemode(void* /*pObject*/, wchar_t* pArgs)
{
    unsigned int nMode = 1;
    if (swscanf(pArgs, L"%d", &nMode) == 0)
        nMode = 1;
    switch (nMode)
    {
    case 0:
        SetSplineMode(-1, L"Forced Spline Mode OFF");
        break;
    case 1:
        SetSplineMode(2, L"Spline follow FULL simulation");
        break;
    case 2:
        SetSplineMode(1, L"Spline follow SIMPLE");
        break;
    case 3:
        SetSplineMode(0, L"Spline follow OFF");
        break;
    }
}

// retail 82143730: console command "dan"; every weapon and maximum skills.
void ConsoleCmd_dan(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    char* pPlayer = *(char**)((unsigned char*)g_pUnknown82DE27E4 + 0x418);
    char* pLocal = pPlayer ? *(char**)(pPlayer + 0x1DC) : 0;
    if (g_pHelicamBlocker != 0 || pLocal == 0 || *(char**)(pLocal + 0x124) == 0 || *(char**)(pLocal + 0x124) == (char*)0x20)
        return;
    if (((char (*)(void*))(*(void***)pLocal)[0xC4 / 4])(pLocal) == 0)
        return;
    static const char* const s_apWeapons[] = {
        "HomingLauncher", "RocketLauncher", "GrenadeLauncher", "Shotgun", "SMG", "M16", "Riley_Panther",
        "SniperRifle", "SuperSniperRifle", "M60", "Grenade" };
    for (int i = 0; i < 11; ++i)
    {
        GOM::cObjectPrototype* pWeapon = GOM::g_pGameObjectManager->FindPrototype(s_apWeapons[i], *g_pClass_8306BBFC);
        sub_822B7210(pLocal, pWeapon, 1, 0, 0);
    }
    *(unsigned char*)(*(char**)(pLocal + 0x124) - 0x20 + 0x234E) |= 0x20;
    *(unsigned char*)(*(char**)(pLocal + 0x124) - 0x20 + 0x234E) |= 0x10;
    static const int s_anSkills[5] = { 0, 1, 2, 4, 3 };
    for (int j = 0; j < 5; ++j)
    {
        char* pEntity = *(char**)(pLocal + 0x124) - 0x20;
        void* pSkills = ((void* (*)(void*))(*(void***)pEntity)[0x4C4 / 4])(pEntity);
        sub_82543DB0(pSkills, s_anSkills[j], 5, 1);
    }
    GDb::ConsoleOutput(L"!!! Dan Mode Activated !!!");
}

// retail 82414848: PROVISIONAL name; key/target code from its name used by "minp" (-1 when unknown)
int MinpTargetFromName_82414848(const wchar_t* pName)
{
    std::wstring sName(pName);
    void* pNode;
    sub_82415ED8(&pNode, g_pUnknown83085658, &sName);
    if (pNode != g_pUnknown83085658[1])
        return *(int*)((char*)pNode + 0x28);
    return -1;
}

// retail 82411568: PROVISIONAL name; message type from its name used by "minp" (0 when unknown)
int MinpTypeFromName_82411568(const wchar_t* pName)
{
    std::wstring sName(pName);
    if (sName.compare(std::wstring(L"press")) == 0)
        return 1;
    if (sName.compare(std::wstring(L"state")) == 0)
        return 2;
    if (sName.compare(std::wstring(L"doubletap")) == 0)
        return 3;
    if (sName.compare(std::wstring(L"heldpress")) == 0)
        return 4;
    if (sName.compare(std::wstring(L"heldstate")) == 0)
        return 5;
    if (sName.compare(std::wstring(L"heldless")) == 0)
        return 6;
    if (sName.compare(std::wstring(L"threshgreater")) == 0)
        return 9;
    if (sName.compare(std::wstring(L"threshless")) == 0)
        return 10;
    if (sName.compare(std::wstring(L"pressgreater")) == 0)
        return 11;
    if (sName.compare(std::wstring(L"pressless")) == 0)
        return 12;
    if (sName.compare(std::wstring(L"timedelay")) == 0)
        return 7;
    if (sName.compare(std::wstring(L"timedelayonce")) == 0)
        return 8;
    if (sName.compare(std::wstring(L"analoggreater")) == 0)
        return 13;
    if (sName.compare(std::wstring(L"analogless")) == 0)
        return 14;
    return 0;
}

// retail 82411B18: PROVISIONAL name; condition code from its name used by "minp" (not/and/or/analog, 0 when unknown)
int MinpConditionFromName_82411B18(const wchar_t* pName)
{
    std::wstring sName(pName);
    if (sName.compare(std::wstring(L"not")) == 0)
        return 3;
    if (sName.compare(std::wstring(L"and")) == 0)
        return 2;
    if (sName.compare(std::wstring(L"or")) == 0)
        return 1;
    if (sName.compare(std::wstring(L"analog")) == 0)
        return 4;
    return 0;
}

// retail 82411D88: console command "minp" (<type> [<value>] <from> [<condition> <to>] "<name>"); queues a test message.
void ConsoleCmd_minp(void* /*pObject*/, wchar_t* pArgs)
{
    Fun_Runtime::cParser parser;
    if (!parser.InitString(pArgs))
        return;
    wchar_t szType[0x20];
    wchar_t szFrom[0x20];
    wchar_t szCondition[0x10];  // ORIGINAL BUG: printed uninitialised when left out
    wchar_t szTo[0x20];
    wchar_t szName[0x40];
    float fValue = 0.0f;
    int nCondition = 0;
    int nTo = 0;
    if (!parser.MustBeIdent(szType, 0x20))
    {
        GDb::ConsoleOutput(L"ERROR - command must be of form  mapinput <activationtype> <key 0> <operand 0> <key 1>... <openand n> <key n>\"<command>\"");
        return;
    }
    int nType = MinpTypeFromName_82411568(szType);
    if (nType >= 3 && nType <= 14)
        parser.HaveFlint(&fValue);
    if (!parser.MustBeIdent(szFrom, 0x20))
    {
        GDb::ConsoleOutput(L"ERROR - command must be of form  mapinput <activationtype> <key 0> <operand 0> <key 1>... <openand n> <key n>\"<command>\"");
        return;
    }
    int nFrom = MinpTargetFromName_82414848(szFrom);
    if (parser.MustBeIdent(szCondition, 0x10))
    {
        nCondition = MinpConditionFromName_82411B18(szCondition);
        if (!parser.MustBeIdent(szTo, 0x20))
        {
            GDb::ConsoleOutput(L"ERROR - command must be of form  mapinput <activationtype> <joypadkey> <operand> <joypadkey2> \"<command>\"");
            return;
        }
        nTo = MinpTargetFromName_82414848(szTo);
    }
    if (!parser.HaveString(szName, 0x40))
    {
        GDb::ConsoleOutput(L"ERROR - command must be of form  mapinput <activationtype> <key 0> <operand 0> <key 1>... <openand n> <key n>\"<command>\"");
        return;
    }
    int nSound = -1;
    {
        std::wstring sName(szName);
        void* pNode;
        sub_82415ED8(&pNode, g_pUnknown83083AA0, &sName);
        if (pNode != g_pUnknown83083AA0[1])
            nSound = *(int*)((char*)pNode + 0x28);
    }
    if (nFrom == -1 || nTo == -1 || nSound == -1)
        return;
    static const int s_anQueues[4] = { 0x20, 0xF20, 0x1E20, 0x2D20 };
    for (int i = 0; i < 4; ++i)
    {
        sub_8240C368(g_pUnknown82D94DD8 + g_nUnknown82DE284B * 0x780 + s_anQueues[i], nSound, nFrom, nTo, nCondition,
            nType, fValue, 0, 0);
    }
    GDb::ConsoleOutput(L"Action \"%s\" successfully bound to keys %s %s %s", szName, szFrom, szCondition, szTo);
}

extern "C" int wsprintfW(wchar_t* pOut, const wchar_t* pFormat, ...);

// one water setting editable from the console (PROVISIONAL names)
struct sWaterSetting
{
    const wchar_t* m_pName;            // +0x00
    unsigned int m_nType;              // +0x04: 0..3 = one to four floats, 4 = int
    char* m_pData;                     // +0x08
    int m_Unknown0C;
    void (*m_pfnChanged)(void* pThis); // +0x10
    int m_nThisOffset;                 // +0x14
    int m_nStride;                     // +0x18
    unsigned int m_nCount;             // +0x1C
};

extern sWaterSetting g_aWaterSettings[20]; // retail 82CFEC10

// retail 825D4038: console command "water" (<name>[<index>]=<value>, or "dump").
void ConsoleCmd_water(void* pObject, wchar_t* pArgs)
{
    if (wcslen(pArgs) == 0)
        return;
    wchar_t* pEquals = wcschr(pArgs, L'=');
    if (pEquals != 0)
    {
        int nIndex = 0;
        wchar_t* pBracket = wcschr(pArgs, L'[');
        if (pBracket == 0)
            pBracket = wcschr(pArgs, L'(');
        if (pBracket != 0)
            nIndex = _wtoi(pBracket + 1);
        else
            pBracket = pEquals;
        int nLength = (int)(pBracket - pArgs);
        int i = 0;
        while (wcsncmp(pArgs, g_aWaterSettings[i].m_pName, nLength) != 0)
        {
            if (++i >= 20)
                return;
        }
        // ORIGINAL BUG: the index is not checked against the count
        char* pData = g_aWaterSettings[i].m_pData + g_aWaterSettings[i].m_nStride * nIndex;
        float* pFloat = (float*)pData;
        switch (g_aWaterSettings[i].m_nType)
        {
        case 0:
            *pFloat = (float)_wtof(pEquals + 1);
            break;
        case 1:
            swscanf(pEquals + 1, L"%f,%f", pFloat, pFloat + 1);
            break;
        case 2:
            swscanf(pEquals + 1, L"%f,%f,%f", pFloat, pFloat + 1, pFloat + 2);
            break;
        case 3:
            swscanf(pEquals + 1, L"%f,%f,%f,%f", pFloat, pFloat + 1, pFloat + 2, pFloat + 3);
            break;
        case 4:
            *(int*)pData = _wtoi(pEquals + 1);
            break;
        }
        if (g_aWaterSettings[i].m_pfnChanged != 0)
            g_aWaterSettings[i].m_pfnChanged((char*)pObject + g_aWaterSettings[i].m_nThisOffset);
    }
    else if (wcscmp(pArgs, L"dump") == 0)
    {
        // the lines are built but never printed
        wchar_t szLine[0x400];
        for (int i = 0; i < 20; ++i)
        {
            const sWaterSetting& setting = g_aWaterSettings[i];
            unsigned int nCount = setting.m_nCount < 1 ? 1 : setting.m_nCount;
            for (unsigned int j = 0; j < nCount; ++j)
            {
                wchar_t* pOut = szLine + swprintf_s(szLine, 0x400, L"water %s", setting.m_pName);
                if (setting.m_nCount != 0)
                    pOut += wsprintfW(pOut, L"(%d)", j);
                *pOut++ = L'=';
                char* pData = setting.m_pData + setting.m_nStride * j;
                const float* pFloat = (const float*)pData;
                switch (setting.m_nType)
                {
                case 0:
                    pOut += swprintf_s(pOut, 0x400, L"%f", pFloat[0]);
                    break;
                case 1:
                    pOut += swprintf_s(pOut, 0x400, L"%f,%f", pFloat[0], pFloat[1]);
                    break;
                case 2:
                    pOut += swprintf_s(pOut, 0x400, L"%f,%f,%f", pFloat[0], pFloat[1], pFloat[2]);
                    break;
                case 3:
                    pOut += swprintf_s(pOut, 0x400, L"%f,%f,%f,%f", pFloat[0], pFloat[1], pFloat[2], pFloat[3]);
                    break;
                case 4:
                    pOut += swprintf_s(pOut, 0x400, L"%d", *(const int*)pData);
                    break;
                }
                pOut[0] = L'\n';
                pOut[1] = 0;
            }
        }
    }
}

extern void* g_pUnknown82D9D8F0;              // retail 82D9D8F0: the particle effect manager
extern float g_fTestParticleHeight;            // retail 82C63FE0
extern float g_fTestParticleScale;             // retail 82C63FE4
extern const XMMATRIX g_mCamera82CF7830;       // retail 82CF7830 (PROVISIONAL name)

// retail 825E3FC8: console command "test_particles" (<effect> [<scale> [<distance> [<height>]]]).
void ConsoleCmd_test_particles(void* /*pObject*/, wchar_t* pArgs)
{
    if (wcslen(pArgs) == 0)
        return;
    char szArgs[0x100];
    wcstombs(szArgs, pArgs, 0x100);
    char* pScale = strchr(szArgs, ' ');
    char* pDistance = pScale ? strchr(pScale + 1, ' ') : 0;
    char* pHeight = pDistance ? strchr(pDistance + 1, ' ') : 0;
    char szName[0x100];
    size_t nLength = pScale ? (size_t)(pScale - szArgs) : strlen(szArgs);
    strncpy_s(szName, 0x100, szArgs, nLength);
    szName[nLength] = 0;
    VFX::cParticleEffectManager* pManager = (VFX::cParticleEffectManager*)g_pUnknown82D9D8F0;
    int nEffect = pManager->RetEffectId(szName);
    if (nEffect == -1)
        return;
    float fDistance = 5.0f;
    float fScale = g_fTestParticleScale;
    float fHeight = g_fTestParticleHeight;
    if (pScale != 0)
        fScale = (float)atof(pScale + 1);
    if (pDistance != 0)
        fDistance = (float)atof(pDistance + 1);
    if (pHeight != 0)
        fHeight = (float)atof(pHeight + 1);
    XMVECTOR vForward = g_mCamera82CF7830.r[2];
    vForward.y = 0.0f;
    Fun_Runtime::Mtx m;
    m.m_Matrix = XMMatrixIdentity();
    m.m_Matrix.r[0] = XMVectorScale(m.m_Matrix.r[0], fScale);
    m.m_Matrix.r[1] = XMVectorScale(m.m_Matrix.r[1], fScale);
    m.m_Matrix.r[2] = XMVectorScale(m.m_Matrix.r[2], fScale);
    m.m_Matrix.r[3] = XMVectorAdd(
        XMVectorAdd(g_mCamera82CF7830.r[3], XMVectorScale(XMVector3Normalize(vForward), fDistance)),
        XMVectorSet(0.0f, fHeight, 0.0f, 0.0f));
    ((VFX::cParticleEffectManager*)g_pUnknown82D9D8F0)->SpawnParticleEffect(nEffect, &m, 0, 0, FLT_MAX, true);
}

extern void* g_pUnknown82DE2574;               // retail 82DE2574
extern void** g_ppSpawnedVFX;                  // retail 82CF7100: append cursor of spawned effects
extern Fun_Runtime::cClass* g_pClass_83194EB4; // retail 83194EB4: the ambient VFX class
char* sub_82284B60(void* pUnknown);            // returns the object holding the view matrix at +0x110

// retail 825D65C8: console command "spawnambientvfx" (<name> [<scale> [<distance> [<height>]]]).
void ConsoleCmd_spawnambientvfx(void* /*pObject*/, wchar_t* pArgs)
{
    if (wcslen(pArgs) == 0)
        return;
    char szArgs[0x100];
    wcstombs(szArgs, pArgs, 0x100);
    char* pScale = strchr(szArgs, ' ');
    char* pDistance = pScale ? strchr(pScale + 1, ' ') : 0;
    char* pHeight = pDistance ? strchr(pDistance + 1, ' ') : 0;
    char szName[0x100];
    size_t nLength = pScale ? (size_t)(pScale - szArgs) : strlen(szArgs);
    strncpy(szName, szArgs, nLength);
    szName[nLength] = 0;
    float fDistance = 5.0f;
    float fScale = g_fTestParticleScale;
    float fHeight = g_fTestParticleHeight;
    if (pScale != 0)
        fScale = (float)atof(pScale + 1);
    if (pDistance != 0)
        fDistance = (float)atof(pDistance + 1);
    if (pHeight != 0)
        fHeight = (float)atof(pHeight + 1);
    char* pView = sub_82284B60(g_pUnknown82DE2574);
    if (pView == 0)
        return;
    const XMMATRIX& mView = *(const XMMATRIX*)(pView + 0x110);
    XMVECTOR vForward = mView.r[2];
    vForward.y = 0.0f;
    Fun_Runtime::Mtx m;
    m.m_Matrix = XMMatrixIdentity();
    m.m_Matrix.r[0] = XMVectorScale(m.m_Matrix.r[0], fScale);
    m.m_Matrix.r[1] = XMVectorScale(m.m_Matrix.r[1], fScale);
    m.m_Matrix.r[2] = XMVectorScale(m.m_Matrix.r[2], fScale);
    m.m_Matrix.r[3] = XMVectorAdd(XMVectorAdd(mView.r[3], XMVectorScale(XMVector3Normalize(vForward), fDistance)),
        XMVectorSet(0.0f, fHeight, 0.0f, 0.0f));
    void* pEffect = (void*)SpawnClassAtMatrix(g_pClass_83194EB4, szName, m, 0, true, 0, 0, 0, 0.0f);
    if (pEffect != 0)
    {
        if (g_ppSpawnedVFX != 0)
            *g_ppSpawnedVFX = pEffect;
        ++g_ppSpawnedVFX;
    }
}
