// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the registration strings, globals are named
// after the command using them. Callees that are not decompiled yet keep their retail address as name.
#include "graphicaldebug/console.h"
#include "physics/vehiclepartnames.h"
#include "fundamental/cString.h"
#include "fundamental/cParser.h"
#include "script/cScriptProfiler.h"
#include "fundamental/tGlobalConstants.h"
#include "gameobjectmanager/GOMManager.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

using namespace Fun_Runtime;

// Not yet decompiled callees (PROVISIONAL names = retail addresses).
void UpdateLockOnTargeting();
void sub_82506610(const wchar_t* pFileName);   // starts recording the helicam path
void sub_82506700(const wchar_t* pFileName);   // plays a recorded helicam path back

extern unsigned int g_nMorphTarget;            // retail 82BAA0E8 (cDebugConsoleCommands4.cpp)
extern int g_nPresentImmediateThreshold;       // retail 82DE25EC (cDebugConsoleCommands5.cpp)
extern bool g_bPresentImmediate;               // retail 82DE25EA (cDebugConsoleCommands5.cpp)
extern bool g_bPhyskids;                       // retail 82DE3EDA (cDebugConsoleCommands_8249CFE8.cpp)
extern bool g_bSpeedo;                         // retail 82DE3EDE (cDebugConsoleCommands4.cpp)
extern bool g_bDisabledamage;                  // retail 82DE3EDD (cDebugConsoleCommands4.cpp)
extern bool g_bShowsplineroute;                // retail 82DE406E (cDebugConsoleCommands4.cpp)
extern void* g_pCaptureObject;                 // retail 82DE26F0 (cDebugConsoleCommands5.cpp)

bool g_bBertMovement = false;              // retail 82DE3F47
bool g_bAudioUseFiles = false;             // retail 82DE253C
bool g_bAudioReloadFiles = false;          // retail 82DE2444
bool g_bVLock = false;                     // retail 82DE25B2
int g_nFixSplineMode = -1;                 // retail 82BA73F4
float g_fEnforcersActiveMult;              // retail 830A5BBC
float g_fMovieCaptureFPSDefault = 0.0f;    // retail 82BAEC44
float g_fMovieCaptureFPSMin = 1.0f;        // retail 82BAEC48
float g_fMovieCaptureFPS;                  // retail 83077F18
bool g_bPhysicsTestSteer = false;          // retail 82DE3EF9
bool g_bPhysicsTestEng = false;            // retail 82DE3EFA
bool g_bDrawpath = false;                  // retail 82DE4073
bool g_bTogglesparks = true;               // retail 82BA84EE

// retail 8250C6C8: console command "ToggleBertMovement".
void ConsoleCmd_ToggleBertMovement(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bBertMovement = nValue != 0;
    }
    else
    {
        g_bBertMovement = !g_bBertMovement;
    }
    GDb::ConsoleOutput(L"Bert Movement is %s.", g_bBertMovement ? L"on" : L"off");
    UpdateLockOnTargeting();
}

// retail 8226F2F0: console command "A_UseFiles".
void ConsoleCmd_A_UseFiles(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bAudioUseFiles = nValue != 0;
    }
    else
    {
        g_bAudioUseFiles = !g_bAudioUseFiles;
    }
    GDb::ConsoleOutput(L"Audio Logic Reading Data from Text Files is %s.", g_bAudioUseFiles ? L"on" : L"off");
    g_bAudioReloadFiles = true;
}

// retail 82348898: console command "setmorphtarget".
void ConsoleCmd_setmorphtarget(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    int nTarget;
    if (!parser.HaveInt32(&nTarget))
    {
        GDb::ConsoleOutput(L"Error: Must give a target index");
    }
    else
    {
        g_nMorphTarget = nTarget;
        GDb::ConsoleOutput(L"Morph Damage Target set to %d", g_nMorphTarget);
    }
}

// retail 8232B550: console command "vlock".
void ConsoleCmd_vlock(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
    {
        g_bVLock = nValue != 0;
    }
    else
    {
        g_bVLock = !g_bVLock;
    }
    if (g_bVLock)
    {
        g_nPresentImmediateThreshold = 0;
        g_bPresentImmediate = true;
    }
    GDb::ConsoleOutput(L"VLock is now %s.", g_bVLock ? L"on" : L"off");
}

// retail 8249B710: console command "fixsplinemode".
void ConsoleCmd_fixsplinemode(void* /*pObject*/, wchar_t* pArgs)
{
    int nMode = 1;
    if (swscanf(pArgs, L"%d", &nMode) == 0)
    {
        nMode = 1;
    }
    switch (nMode)
    {
    case 0:
        g_nFixSplineMode = -1;
        GDb::ConsoleOutput(L"Forced Fixed Spline Mode OFF");
        break;
    case 1:
        g_nFixSplineMode = 2;
        GDb::ConsoleOutput(L"Forced Fixed Spline follow FULL simulation");
        break;
    case 2:
        g_nFixSplineMode = 1;
        GDb::ConsoleOutput(L"Forced Fixed Spline follow SIMPLE");
        break;
    case 3:
        g_nFixSplineMode = 0;
        GDb::ConsoleOutput(L"Forced Fixed Spline follow OFF");
        break;
    }
}

// retail 8249CD70: console command "car" (physics skids, speedo and damage toggles in one).
void ConsoleCmd_car(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bPhyskids = !g_bPhyskids;
    GDb::ConsoleOutput(g_bPhyskids ? L"Physics Skids ON" : L"Physics Skids OFF");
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

// retail 82504E00: console command "hcspincenter" (pObject is the helicam). The usage text names
// teleportplayer: copied from that command.
void ConsoleCmd_hcspincenter(void* pObject, wchar_t* pArgs)
{
    float fX, fY, fZ;
    if (swscanf(pArgs, L"%f,%f,%f", &fX, &fY, &fZ) < 3)
    {
        GDb::ConsoleOutput(L"Error, correct format is:");
        GDb::ConsoleOutput(L"teleportplayer  <LocationX>, <LocationY>, <LocationZ>");
        GDb::ConsoleOutput(L"(The commas are required)");
        return;
    }
    float* pCentre = (float*)((unsigned char*)pObject + 0x1E0);
    pCentre[0] = fX;
    pCentre[1] = fY;
    pCentre[2] = fZ;
    GDb::ConsoleOutput(L"Pos now %f,%f,%f", fX, fY, fZ);
}

// retail 8250F6C8: console command "setenforcersactivemult".
void ConsoleCmd_setenforcersactivemult(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    float fValue;
    if (!parser.HaveFlint(&fValue))
    {
        GDb::ConsoleOutput(L"This command requires a parameter in the range 0 to 1");
    }
    else
    {
        g_fEnforcersActiveMult = fValue;
        GDb::ConsoleOutput(L"Civilian density multiplier set to %f", fValue);
    }
}

float g_fActivityVolumeRadius;                  // retail 82BAAC08
float g_fActivityVolumeRadiusPad;               // retail 82BAAC0C
float g_fActivityVolumeRadiusSq;                // retail 82DE6D4C
float g_fActivityVolumeOuterRadius;             // retail 82DE6D50
float g_fActivityVolumeOuterRadiusSq;           // retail 82DE6D54

// retail 82138AA0: PROVISIONAL console command (name from output string "Activity volume radius set to %f metres.").
void ConsoleCmd_activityvolumeradius(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    float fRadius = g_fActivityVolumeRadius;
    parser.HaveFlint(&fRadius);
    if (fRadius > Fun_Runtime::g_GlobalConstants.CONST_FLOAT_0)
    {
        g_fActivityVolumeRadius = fRadius;
        g_fActivityVolumeRadiusPad = 5.0f;
        g_fActivityVolumeOuterRadius = fRadius + 5.0f;
        g_fActivityVolumeRadiusSq = fRadius * fRadius;
        g_fActivityVolumeOuterRadiusSq = g_fActivityVolumeOuterRadius * g_fActivityVolumeOuterRadius;
        GDb::ConsoleOutput(L"Activity volume radius set to %f metres.", fRadius);
    }
    else
    {
        GDb::ConsoleOutput(L"Invalid Radius < g_GlobalConstants.CONST_FLOAT_0.");
    }
}

// Slots +0x68 / +0x7C of the object found by UID (class unmodelled; both are called back to back).
struct cNonPhysicalTarget
{
    virtual void Slot00() {} virtual void Slot01() {} virtual void Slot02() {} virtual void Slot03() {}
    virtual void Slot04() {} virtual void Slot05() {} virtual void Slot06() {} virtual void Slot07() {}
    virtual void Slot08() {} virtual void Slot09() {} virtual void Slot10() {} virtual void Slot11() {}
    virtual void Slot12() {} virtual void Slot13() {} virtual void Slot14() {} virtual void Slot15() {}
    virtual void Slot16() {} virtual void Slot17() {} virtual void Slot18() {} virtual void Slot19() {}
    virtual void Slot20() {} virtual void Slot21() {} virtual void Slot22() {} virtual void Slot23() {}
    virtual void Slot24() {} virtual void Slot25() {}
    virtual void MakeNonPhysical() {}   // +0x68
    virtual void Slot27() {} virtual void Slot28() {} virtual void Slot29() {} virtual void Slot30() {}
    virtual void PrepareNonPhysical() {} // +0x7C
};

// retail 82138828: PROVISIONAL console command (name from output string "Object with UID: %d made non-physical.").
void ConsoleCmd_nonphysobject(void* /*pObject*/, wchar_t* pArgs)
{
    if (wcslen(pArgs) != 0)
    {
        int nUID = _wtoi(pArgs);
        cNonPhysicalTarget* pTarget = (cNonPhysicalTarget*)GOM::FindObjectByUniqueID(nUID, Fun_Runtime::cClass::ms_NullClass);
        if (pTarget != 0)
        {
            pTarget->PrepareNonPhysical();
            pTarget->MakeNonPhysical();
            GDb::ConsoleOutput(L"Object with UID: %d made non-physical.", nUID);
        }
        else
        {
            GDb::ConsoleOutput(L"Invalid UID: %d.", nUID);
        }
    }
    else
    {
        GDb::ConsoleOutputA("A UID must be provided.");
    }
}

float g_fActivityVolumeOffset;                  // retail 82BA84F0

// retail 82138A30: PROVISIONAL console command (name from output string "Activity volume offset by %f metres.").
void ConsoleCmd_activityvolumeoffset(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    parser.HaveFlint(&g_fActivityVolumeOffset);
    GDb::ConsoleOutput(L"Activity volume offset by %f metres.", g_fActivityVolumeOffset);
}

// retail 8232AE78: console command "moviecapture".
void ConsoleCmd_moviecapture(void* /*pObject*/, wchar_t* pArgs)
{
    float fFPS = g_fMovieCaptureFPSDefault;
    cParser parser;
    parser.InitString(pArgs);
    if (parser.HaveFloat(&fFPS))
    {
        if (fFPS < g_fMovieCaptureFPSMin)
        {
            fFPS = g_fMovieCaptureFPSMin;
        }
        else if (fFPS > 2500.0f)
        {
            fFPS = 2500.0f;
        }
        unsigned char* pCapture = (unsigned char*)g_pCaptureObject;
        if (pCapture == 0)
        {
            g_fMovieCaptureFPS = fFPS;
        }
        else
        {
            *(float*)(pCapture + 0x30) = fFPS;
            pCapture[0x3C] = 1;
            pCapture[0x3D] = 1;
        }
    }
}

// retail 8249C4A8: console command "steer".
void ConsoleCmd_steer(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (!g_bPhysicsTestEng)
    {
        GDb::ConsoleOutput(cString::Format(L"Physics Test ON").c_str());
        g_bPhysicsTestSteer = false;
        g_bPhysicsTestEng = true;
    }
    else
    {
        GDb::ConsoleOutput(cString::Format(L"Physics Test OFF").c_str());
        g_bPhysicsTestEng = false;
    }
}

// retail 8249C628: console command "eng".
void ConsoleCmd_eng(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (!g_bPhysicsTestSteer)
    {
        GDb::ConsoleOutput(cString::Format(L"Physics Test ON").c_str());
        g_bPhysicsTestEng = false;
        g_bPhysicsTestSteer = true;
    }
    else
    {
        GDb::ConsoleOutput(cString::Format(L"Physics Test OFF").c_str());
        g_bPhysicsTestSteer = false;
    }
}

// retail 8249C6F0: console command "drawpath".
void ConsoleCmd_drawpath(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    // ORIGINAL BUG: tests the drawpath flag but sets the spline-route flag, so it never toggles off.
    if (!g_bDrawpath)
    {
        GDb::ConsoleOutput(cString::Format(L"VC Draw Path ON").c_str());
        g_bShowsplineroute = true;
    }
    else
    {
        GDb::ConsoleOutput(cString::Format(L"VC Draw Path OFF").c_str());
        g_bShowsplineroute = false;
    }
}

// retail 8249C570: console command "togglesparks".
void ConsoleCmd_togglesparks(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bTogglesparks = !g_bTogglesparks;
    if (g_bTogglesparks)
    {
        GDb::ConsoleOutput(cString::Format(L"Vehicle Sparks ON").c_str());
    }
    else
    {
        GDb::ConsoleOutput(cString::Format(L"Vehicle Sparks OFF").c_str());
    }
}

// retail 82562840: console command "scriptprofile_stop".
void ConsoleCmd_scriptprofile_stop(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    wchar_t szFileName[0x104] = { 0 };
    if (parser.IsString(szFileName, 0x104))
    {
        parser.NextToken();
    }
    else
    {
        Fun_snwprintf(szFileName, 0x104, L"ScriptProfile");
    }
    g_ScriptProfiler.Stop(szFileName);
    GDb::ConsoleOutput(L"Script profiling terminated");
}

// retail 8250B398: console command "recordhelicam".
void ConsoleCmd_recordhelicam(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    wchar_t szFileName[0x40] = { 0 };
    if (parser.IsString(szFileName, 0x40))
    {
        parser.NextToken();
    }
    sub_82506610(szFileName);
}

// retail 8250B458: console command "playbackhelicam".
void ConsoleCmd_playbackhelicam(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    wchar_t szFileName[0x40] = { 0 };
    if (parser.IsString(szFileName, 0x40))
    {
        parser.NextToken();
    }
    sub_82506700(szFileName);
}

extern bool g_bBertCam;
bool g_bLockOnTargeting = false; // retail 82BA84E1

// retail 8250B2D8: PROVISIONAL console command (name from output string "Targing is %s.").
void ConsoleCmd_targing(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            int anValue[4];
            anValue[0] = 0;
            if (swscanf(pArgs, L"%d", &anValue[0]) > 0)
                g_bLockOnTargeting = anValue[0] > 0;
            else
                g_bLockOnTargeting = !g_bLockOnTargeting;
            GDb::ConsoleOutput(L"Targing is %s.", g_bLockOnTargeting ? L"on" : L"off");
        }
    }
}

// retail 8250C578: keeps lock-on targeting enabled only while neither Bert cam nor Bert movement is active (PROVISIONAL name)
void UpdateLockOnTargeting()
{
    if (!g_bLockOnTargeting)
    {
        if (!g_bBertCam && !g_bBertMovement)
            g_bLockOnTargeting = true;
    }
    else if (g_bBertCam || g_bBertMovement)
        g_bLockOnTargeting = false;
    GDb::ConsoleOutput(L"Lock On Targeting is %s.", g_bLockOnTargeting ? L"on" : L"off");
}
