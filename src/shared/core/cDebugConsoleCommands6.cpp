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
#include "gameobjectmanager/cNonGameBase.h"
#include "gameobjectmanager/cGameBase.h"
#include "gamemanager/cGameManager.h"
#include "fundamental/cClass.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
class cSkillSet;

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

namespace GDb { void ConsoleOutputChannel(int nChannel, const wchar_t* fmt, ...); } // retail 82321490 (cDebugConsoleCommands3.cpp)

// Raw virtual call on a player's linked object (PROVISIONAL: class not modeled). The player owner is pChannel - 0xAB8; its
// link at owner+0x124 points at a +0x20 sub-object of the linked object (null link -> null object).
struct sPlayerPos { float x, y, z; };
static void* PlayerLinkObject(char* pOwner)
{
    int nLink = *(int*)(pOwner + 0x124);
    return nLink ? (void*)(nLink - 0x20) : 0;
}
#define PLAYER_VCALL_BOOL(pObj, off) (((char (*)(void*))(*(void***)(pObj))[(off) / 4])(pObj))

// retail 82507368: PROVISIONAL console command "pos" (name from output string "Pos is %f,%f,%f").
void ConsoleCmd_pos(void* /*pObject*/, wchar_t* /*pArgs*/, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            if (PLAYER_VCALL_BOOL(PlayerLinkObject(pOwner), 0xC4) != 0
                && *(int*)(pOwner + 0x124) != 0 && *(int*)(pOwner + 0x124) - 0x20 != 0)
            {
                if (PLAYER_VCALL_BOOL(PlayerLinkObject(pOwner), 0xE4) != 0)
                {
                    char* pSub = (char*)PlayerLinkObject(pOwner) + 0x20;
                    sPlayerPos vPos = ((sPlayerPos (*)(void*))(*(void***)pSub)[0xC / 4])(pSub);
                    GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), L"Pos is %f,%f,%f", (double)vPos.x, (double)vPos.y, (double)vPos.z);
                }
            }
        }
    }
}

// retail 82544950 / 82543DB0: read / set a player skill level (PROVISIONAL names; skill object = link object's virtual +0x4C4).
extern char sub_82544950(cSkillSet* pThis, int nSkill);
extern void sub_82543DB0(void* pSkills, int nSkill, char nLevel, int bFlag);
#define PLAYER_VCALL_PTR(pObj, off) (((void* (*)(void*))(*(void***)(pObj))[(off) / 4])(pObj))

// Skill debug commands (retail 82507A48..82508260, PROVISIONAL names, one increment and one decrement per skill).
// ORIGINAL BUG: the decrement variants only store the new level when it stays above 0, so a skill never drops to 0.
#define SKILL_CMD_UP(Name, nSkill, Fmt) \
void Name(void*, wchar_t*, char* pChannel) \
{ \
    if (pChannel != 0) \
    { \
        char* pOwner = pChannel - 0xAB8; \
        if (pOwner != 0) \
        { \
            if (PLAYER_VCALL_BOOL(PlayerLinkObject(pOwner), 0xC4) != 0) \
            { \
                char cLevel = (char)sub_82544950((cSkillSet*)PLAYER_VCALL_PTR(PlayerLinkObject(pOwner), 0x4C4), nSkill); \
                int nNew = cLevel + 1; \
                if (0 < nNew) \
                    sub_82543DB0(PLAYER_VCALL_PTR(PlayerLinkObject(pOwner), 0x4C4), nSkill, (char)nNew, 1); \
                char cNow = (char)sub_82544950((cSkillSet*)PLAYER_VCALL_PTR(PlayerLinkObject(pOwner), 0x4C4), nSkill); \
                GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), Fmt, (int)cNow); \
            } \
        } \
    } \
}
#define SKILL_CMD_DOWN(Name, nSkill, Fmt) \
void Name(void*, wchar_t*, char* pChannel) \
{ \
    if (pChannel != 0) \
    { \
        char* pOwner = pChannel - 0xAB8; \
        if (pOwner != 0) \
        { \
            if (PLAYER_VCALL_BOOL(PlayerLinkObject(pOwner), 0xC4) != 0) \
            { \
                char cLevel = (char)sub_82544950((cSkillSet*)PLAYER_VCALL_PTR(PlayerLinkObject(pOwner), 0x4C4), nSkill); \
                int nNew = cLevel - 1; \
                if (0 < nNew) \
                    sub_82543DB0(PLAYER_VCALL_PTR(PlayerLinkObject(pOwner), 0x4C4), nSkill, (char)nNew, 1); \
                char cNow = (char)sub_82544950((cSkillSet*)PLAYER_VCALL_PTR(PlayerLinkObject(pOwner), 0x4C4), nSkill); \
                GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), Fmt, (int)cNow); \
            } \
        } \
    } \
}

SKILL_CMD_UP(ConsoleCmd_skillup_athletics, 0, L"Athletics Skill is now %d")       // retail 82507A48
SKILL_CMD_DOWN(ConsoleCmd_skilldown_athletics, 0, L"Athletics Skill is now %d")   // retail 82507B70
SKILL_CMD_UP(ConsoleCmd_skillup_driving, 1, L"Driving Skill is now %d")           // retail 82507C98
SKILL_CMD_DOWN(ConsoleCmd_skilldown_driving, 1, L"Driving Skill is now %d")       // retail 82507DC0
SKILL_CMD_UP(ConsoleCmd_skillup_explosives, 2, L"Explosives Skill is now %d")     // retail 82507EE8
SKILL_CMD_DOWN(ConsoleCmd_skilldown_explosives, 2, L"Explosives Skill is now %d") // retail 82508010
SKILL_CMD_UP(ConsoleCmd_skillup_fighting, 3, L"Fighting Skill is now %d")         // retail 82508138
SKILL_CMD_DOWN(ConsoleCmd_skilldown_fighting, 3, L"Fighting Skill is now %d")     // retail 82508260
SKILL_CMD_UP(ConsoleCmd_skillup_firearms, 4, L"FireArms Skill is now %d")         // retail 82508388
SKILL_CMD_DOWN(ConsoleCmd_skilldown_firearms, 4, L"FireArms Skill is now %d")     // retail 825084B0

// retail 825085D8: PROVISIONAL console command raising every skill (name from output string "All skills incremented!").
void ConsoleCmd_allskillsup(void* pObject, wchar_t* pArgs, char* pChannel)
{
    char* pOwner = pChannel - 0xAB8;
    if (pChannel == 0)
        pOwner = 0;
    ConsoleCmd_skillup_athletics(pObject, pArgs, pChannel);
    ConsoleCmd_skillup_driving(pObject, pArgs, pChannel);
    ConsoleCmd_skillup_explosives(pObject, pArgs, pChannel);
    ConsoleCmd_skillup_firearms(pObject, pArgs, pChannel);
    ConsoleCmd_skillup_fighting(pObject, pArgs, pChannel);
    GDb::ConsoleOutputChannel(pOwner ? (int)(pOwner + 0xAB8) : 0, L"All skills incremented!");
}

// retail 825086C0: PROVISIONAL console command lowering every skill (name from output string "All skills decremented!").
void ConsoleCmd_allskillsdown(void* pObject, wchar_t* pArgs, char* pChannel)
{
    char* pOwner = pChannel - 0xAB8;
    if (pChannel == 0)
        pOwner = 0;
    ConsoleCmd_skilldown_athletics(pObject, pArgs, pChannel);
    ConsoleCmd_skilldown_driving(pObject, pArgs, pChannel);
    ConsoleCmd_skilldown_explosives(pObject, pArgs, pChannel);
    ConsoleCmd_skilldown_firearms(pObject, pArgs, pChannel);
    ConsoleCmd_skilldown_fighting(pObject, pArgs, pChannel);
    GDb::ConsoleOutputChannel(pOwner ? (int)(pOwner + 0xAB8) : 0, L"All skills decremented!");
}

// Player's current target object: virtual +0x20 of the object at linkObject+0x1420 (PROVISIONAL: classes not modeled).
static void* PlayerTarget(char* pOwner)
{
    char* pLink = (char*)PlayerLinkObject(pOwner);
    void* pHolder = *(void**)(pLink + 0x1420);
    return ((void* (*)(void*))(*(void***)pHolder)[0x20 / 4])(pHolder);
}

// retail 8250A440: PROVISIONAL console command (name from output strings "Deleting target... %S" / "No target to delete").
void ConsoleCmd_deletetarget(void* /*pObject*/, wchar_t* /*pArgs*/, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (*(int*)(pOwner + 0x124) != 0 && *(int*)(pOwner + 0x124) - 0x20 != 0 && PlayerTarget(pOwner) != 0)
        {
            char* pTarget = (char*)PlayerTarget(pOwner);
            int nName;
            if (*(int*)(pTarget + 0x98) == 0)
                nName = ((int (*)(void*))(*(void***)pTarget)[0x2C / 4])(pTarget);
            else
                nName = *(int*)(*(int*)(pTarget + 0x98) + 0x34);
            GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), L"Deleting target... %S", nName);
            ((cNonGameBase*)PlayerTarget(pOwner))->Unknown82392140();
        }
        else
        {
            GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), L"No target to delete");
        }
    }
}

extern float g_fMinusOne; // retail 82BA9090 (cDebugConsoleCommands3.cpp)

// retail 8250A740: PROVISIONAL console command (name from output strings "Killing target... %S (%S)" / "No target to kill").
void ConsoleCmd_killtarget(void* /*pObject*/, wchar_t* /*pArgs*/, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (*(int*)(pOwner + 0x124) != 0 && *(int*)(pOwner + 0x124) - 0x20 != 0 && PlayerTarget(pOwner) != 0)
        {
            char* pTarget = (char*)PlayerTarget(pOwner);
            char* pSub = pTarget + 0x20;
            int nName = ((int (*)(void*))(*(void***)pSub)[0x10 / 4])(pSub);
            GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), L"Killing target... %S (%S)", nName, " ");
            ((cGameBase*)PlayerTarget(pOwner))->SetHealth(g_fMinusOne);
        }
        else
        {
            GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), L"No target to kill");
        }
    }
}

extern Fun_Runtime::cClass* g_pClass_cProp; // retail 830A771C (cProp.cpp)
extern void cProp_SetAttachedLight_8251A020(void* pThis, unsigned char bOn); // makes a prop explosive (PROVISIONAL)

// retail 825284B8: PROVISIONAL console command (name from output strings "Target made explosive." / "No valid Target found.").
void ConsoleCmd_makeexplosive(void*, wchar_t*)
{
    bool bDone = false;
    int nPlayer = *(int*)((unsigned char*)g_pUnknown82DE27E4 + 0x418);
    if (nPlayer != 0 && *(int*)(nPlayer + 0x1DC) != 0)
    {
        char* pOwner = (char*)(*(int*)(nPlayer + 0x1DC));
        int nLink = *(int*)(pOwner + 0x124);
        char* pLinkObj = nLink ? (char*)(nLink - 0x20) : 0;
        void* pHolder = *(void**)(pLinkObj + 0x1420);
        char* pTarget = (char*)((void* (*)(void*))(*(void***)pHolder)[0x20 / 4])(pHolder);
        if (pTarget != 0)
        {
            void* pSub = pTarget + 0x34;
            if (((char (*)(void*, void*))(*(void***)pSub)[4 / 4])(pSub, g_pClass_cProp) != 0)
            {
                cProp_SetAttachedLight_8251A020(pTarget, 1);
                GDb::ConsoleOutputA("Target made explosive.");
                bDone = true;
            }
        }
    }
    if (!bDone)
        GDb::ConsoleOutputA("No valid Target found.");
}

// retail 8257AE38/8257AF00/8257AFC8/8257B090: lock-on subtarget selection commands (PROVISIONAL: command names
// unknown). param_3 is an embedded sub-object at +0xAB8 of its owner (null-adjusted); the owner's game object
// link (-0x994) leads to the object whose +0x1420 target-selection interface is driven through vtable slots.
static __forceinline void SelectSubtarget(int pEmbedded, int nSelectSlot)
{
    if (pEmbedded == 0 || pEmbedded == 0xAB8)
        return;
    int nLink = *(int*)(pEmbedded - 0x994);
    int nObj = nLink - 0x20;
    if (nLink == 0)
        nObj = 0;
    int* pTarget = *(int**)(nObj + 0x1420);
    int* pVtbl = (int*)*pTarget;
    if (((int (*)(int*))pVtbl[0x14 / 4])(pTarget) != 0)
    {
        ((void (*)(int*))pVtbl[nSelectSlot / 4])(pTarget);
        int nSub = ((int (*)(int*))pVtbl[0x74 / 4])(pTarget);
        GDb::ConsoleOutput(L"Selected subtarget now %d", nSub);
        return;
    }
    GDb::ConsoleOutput(L"No locked target");
}

void ConsoleCmd_8257AE38(int, int, int pEmbedded) { SelectSubtarget(pEmbedded, 0x80); }
void ConsoleCmd_8257AF00(int, int, int pEmbedded) { SelectSubtarget(pEmbedded, 0x84); }
void ConsoleCmd_8257AFC8(int, int, int pEmbedded) { SelectSubtarget(pEmbedded, 0x88); }
void ConsoleCmd_8257B090(int, int, int pEmbedded) { SelectSubtarget(pEmbedded, 0x8C); }

// ---- population console command registration (retail 8250F8B0; called by 82322F28) ----
extern void sub_82321728(void* pMgr, const void* pName, void* pCallback, int a, const void* pHelp, const void* pArgs, int b, int c); // Cmd::cConsoleCommand::Add
extern void ConsoleCmd_togglepop(void*, wchar_t*);
extern void ConsoleCmd_disablepop(void*, wchar_t*);
extern void ConsoleCmd_enablepop(void*, wchar_t*);
extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller
extern void ConsoleCmd_clearpop(void*, wchar_t*);
extern void ConsoleCmd_populate(void*, wchar_t*);
extern void ConsoleCmd_setmaxenforcerchars(void*, wchar_t*);
extern void ConsoleCmd_setmaxenforcervehicles(void*, wchar_t*);
extern void ConsoleCmd_setmaxpeacekeeperchars(void*, wchar_t*);
extern void ConsoleCmd_setbossalivemult(void*, wchar_t*);
extern char Glob_830A59EC[], Glob_830A5A0C[], Glob_830A5A4C[], Glob_830A5A2C[], Glob_830A5A6C[];
extern char Glob_830A5A8C[], Glob_830A5AAC[], Glob_830A5ACC[], Glob_830A5AEC[], Glob_830A5B0C[], Glob_830A5B2C[];
extern char Glob_820BCAE4[], Glob_820BCAF8[], Glob_820BCB10[], Glob_820BCB24[], Glob_820BCB40[], Glob_820BCB54[];
extern char Glob_820BCB74[], Glob_820BCB9C[], Glob_820BCBCC[], Glob_820BCBFC[], Glob_820BCC2C[];
extern char Glob_82065E90[], Glob_820BC838[];

// PROVISIONAL name: registers the population debug console commands
void Population_RegisterConsoleCommands_8250F8B0()
{
    sub_82321728(Glob_830A59EC, Glob_820BCAE4, (void*)ConsoleCmd_togglepop, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5A0C, Glob_820BCAF8, (void*)ConsoleCmd_disablepop, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5A4C, Glob_820BCB10, (void*)ConsoleCmd_clearpop, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5A2C, Glob_820BCB24, (void*)ConsoleCmd_populate, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5A6C, Glob_820BCB40, (void*)ConsoleCmd_enablepop, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5A8C, Glob_820BCB54, (void*)sub_82299000, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5AAC, Glob_820BCB74, (void*)ConsoleCmd_setmaxenforcerchars, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5ACC, Glob_820BCB9C, (void*)ConsoleCmd_setmaxenforcervehicles, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5AEC, Glob_820BCBCC, (void*)ConsoleCmd_setmaxpeacekeeperchars, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5B0C, Glob_820BCBFC, (void*)ConsoleCmd_setenforcersactivemult, 0, Glob_82065E90, Glob_820BC838, 1, 0);
    sub_82321728(Glob_830A5B2C, Glob_820BCC2C, (void*)ConsoleCmd_setbossalivemult, 0, Glob_82065E90, Glob_820BC838, 1, 0);
}
