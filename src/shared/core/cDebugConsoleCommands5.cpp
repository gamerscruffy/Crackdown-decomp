// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the registration strings, globals are named
// after the command using them. Callees that are not decompiled yet keep their retail address as name.
#include "graphicaldebug/console.h"
#include "fundamental/cString.h"
#include "fundamental/cParser.h"
#include "fundamental/cClass.h"
#include "fundamental/cFile.h"
#include "fundamental/Fundamental.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

using namespace Fun_Runtime;

namespace GDb
{
    void ConsoleOutputChannel(int nChannel, const wchar_t* fmt, ...); // retail 82321490 (cDebugConsoleCommands3.cpp)
}

// Not yet decompiled callees (PROVISIONAL names = retail addresses).
void sub_8250C578();
void sub_82393390(const cClass* pClass, int nDepth);   // prints the hierarchy below pClass
void sub_82566D00(void* pTimeOfDay);
FILE* sub_825625A0(const char* pFileName, const char* pMode); // fopen replacement that reports Lua file access
void sub_8259A260(void* pVehicleTrainer);

extern bool g_bToggleVehicleLod1DistOveride;   // retail 82BAA3B4 (cDebugConsoleCommands.cpp)
extern bool g_bEditscripts;                    // retail 82DE4007 (cDebugConsoleCommands.cpp)
extern void* g_pTimeOfDay;                     // retail 82DE4044 (cDebugConsoleCommands4.cpp)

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
unsigned char g_nMaxEnforcerChars;         // retail 830A5B86
unsigned char g_nMaxPeacekeeperChars;      // retail 830A5B87
unsigned char g_nMaxEnforcerVehicles;      // retail 830A5B88
bool g_bShowEnforcerRating = false;        // retail 82DE279F
bool g_bLoopPlayback = false;              // retail 82DE3F8E
void* g_pLuaManager = 0;                   // retail 82DE403C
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
    g_nPresentImmediateThreshold = (int)fValue;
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

// retail 82393560: console command "sizeof".
void ConsoleCmd_sizeof(void* /*pObject*/, wchar_t* pArgs)
{
    char szName[1024];
    Fun_snprintf(szName, 0x3FF, "%S", pArgs);
    const cClass& Class = cClass::RetClass(szName);
    if (Class == cClass::ms_NullClass)
    {
        GDb::ConsoleOutput(L"Could not find class \"%s\"", pArgs);
        return;
    }
    GDb::ConsoleOutput(L"%S - %d bytes.", Class.RetName(), Class.RetSize());
}

// retail 823934C0: console command "classhierarchy".
void ConsoleCmd_classhierarchy(void* /*pObject*/, wchar_t* pArgs)
{
    char szName[1024];
    Fun_snprintf(szName, 0x3FF, "%S", pArgs);
    const cClass& Class = cClass::RetClass(szName);
    if (Class == cClass::ms_NullClass)
    {
        GDb::ConsoleOutput(L"Could not find class \"%s\"", pArgs);
        return;
    }
    GDb::ConsoleOutput(L"");
    GDb::ConsoleOutput(L"%s Class Hierarchy:", pArgs);
    GDb::ConsoleOutput(L"");
    sub_82393390(&Class, 0);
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
        g_bInfiniteWorld = nValue != 0;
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
        g_bBertCam = nValue != 0;
    }
    else
    {
        g_bBertCam = !g_bBertCam;
    }
    GDb::ConsoleOutput(L"Bert Cam is %s.", g_bBertCam ? L"on" : L"off");
    sub_8250C578();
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
    if (g_pLuaManager != 0 && nFrames > 0)
    {
        *(int*)((unsigned char*)g_pLuaManager + 0x488) = nFrames;
        GDb::ConsoleOutput(L"Profiling %d frames", nFrames);
    }
}
