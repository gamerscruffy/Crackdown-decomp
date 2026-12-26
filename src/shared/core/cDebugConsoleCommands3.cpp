// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the registration strings, globals are named
// after the command using them. Callees that are not decompiled yet keep their retail address as name.
#include "graphicaldebug/console.h"
#include "fundamental/cString.h"
#include "fundamental/cSpew.h"
#include "fundamental/cParser.h"
#include "script/cScriptProfiler.h"
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <xboxmath.h>
#include "gameobjectmanager/cGameBase.h"
#include "gameobjectmanager/cNonGameBase.h"
#include <stdarg.h>
class cSkillSet;
class cVirtualCamera;

// The two GDb output helpers below belong next to GDb::ConsoleOutput (cConsole.cpp); they live here only
// until that file is extended (PROVISIONAL placement and names).
namespace GDb
{
    // retail 82321490: ConsoleOutput with an explicit channel.
    void ConsoleOutputChannel(int nChannel, const wchar_t* fmt, ...)
    {
        wchar_t buffer[255];
        va_list args;
        va_start(args, fmt);
        _vsnwprintf_s(buffer, 255, _TRUNCATE, fmt, args);
        va_end(args);
        buffer[254] = 0;
        CommonConsoleOutput(nChannel, buffer, true, false);
    }

    // retail 82321630: narrow-text output (no formatting); widens at most 0x57 characters.
    void ConsoleOutputA(const char* pText)
    {
        wchar_t buffer[0x58];
        unsigned int i = 0;
        while (pText[i] != 0 && i < 0x57)
        {
            buffer[i] = pText[i];
            ++i;
        }
        buffer[i] = 0;
        CommonConsoleOutput(0, buffer, true, false);
    }
}

// Not yet decompiled callees (PROVISIONAL names = retail addresses).
void* sub_8224F1C0();                         // returns the camera system object
void sub_8228B440(cVirtualCamera* pThis, int nValue); // selects camera mode nMode
void sub_8228A828();
void sub_82284A90(void* pObject, const char* pAnimName);
void sub_82295710();
void sub_823BD900();
extern void* g_pFortSurfMap_82DE4024; // retail 82DE4024 (PROVISIONAL name)
extern void* g_pFortSurfMap_82DE4028; // retail 82DE4028 (PROVISIONAL name)

// retail 82554CF0 - PROVISIONAL name: release the two fort surface map textures
void sub_82554CF0()
{
    if (g_pFortSurfMap_82DE4024 != 0)
        D3DResource_Release((D3DResource*)g_pFortSurfMap_82DE4024);
    if (g_pFortSurfMap_82DE4028 != 0)
        D3DResource_Release((D3DResource*)g_pFortSurfMap_82DE4028);
    g_pFortSurfMap_82DE4024 = 0;
    g_pFortSurfMap_82DE4028 = 0;
}
void sub_82554C88();
void sub_82568F78(void* pSpeedTree);
void sub_825AD270();

int g_nOutlinemode = 0;                    // retail 82DE4158
int g_nCmdbuf = 1;                         // retail 82BA9048
int g_nDownscaleafterlights = 1;           // retail 82BAA360
bool g_bSpewEnabled = true;                // retail 82BA9C64
bool g_bForcelowtextures = false;          // retail 82DE3F8F
void* g_pAnimcamObject = 0;                // retail 82DE2574
int g_nCltdisplayall = 0;                  // retail 82DE419C
int g_nCltzbias = 1;                       // retail 82BA70E0
wchar_t* g_pException = 0;                 // retail 82DE25FC
void* g_pSpeedTree = 0;                    // retail 82DE404C
int g_nCltsetdebugbossflags = -1;          // retail 82BA70DC
float g_fHelicamInversion = 1.0f;          // retail 82BA853C
float g_fMinusOne = -1.0f;                 // retail 82BA9090
int g_nSwitchanim = 1001;                  // retail 82BAA744
bool g_bPhylod = false;                    // retail 82DE3EE0
bool g_bHktimerdump = false;               // retail 82DE3EF8
int g_nHktimerdumpFrames = 0;              // retail 82DE3EF4
int g_nDesiredFPS = 32;                    // retail 82BAA330

// retail 8250AE48: console command "reloadfortsurfmaps".
void ConsoleCmd_reloadfortsurfmaps(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    sub_82554CF0();
    sub_82554C88();
}

// retail 82293FB0: console command "isocam".
void ConsoleCmd_isocam(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    sub_8228B440((cVirtualCamera*)sub_8224F1C0(), 0x17);
}

// retail 82294010: console command "attogocam".
void ConsoleCmd_attogocam(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    sub_8228B440((cVirtualCamera*)sub_8224F1C0(), 0xC);
}

extern void sub_82543DB0(void* pSkills, int nSkill, int nLevel, int nFlag);
extern char sub_82544950(cSkillSet* pThis, int nSkill);
extern unsigned char Glob_82BA84E8[]; // per-skill default level table (PROVISIONAL name)

// retail 825087A8: PROVISIONAL console helper shared by the per-skill level commands. Parses a level (1..5) from pArgs and
// applies it to skill nSkill of the owner's player, or stores it as the default when there is no owner.
void ConsoleSetSkillLevel_825087A8(wchar_t* pArgs, char* pOwner, int nSkill, const wchar_t* pName)
{
    int nLevel = 0;
    swscanf(pArgs, L"%d", &nLevel);
    if ((unsigned int)(nLevel - 1) <= 4)
    {
        if (pOwner != 0)
        {
            int nField = *(int*)(pOwner + 0x124);
            if (nField != 0 && (char*)(nField - 0x20) != 0)
            {
                char* pPlayer = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
                if (((bool (*)(char*))(*(int**)pPlayer)[0xC4 / 4])(pPlayer))
                {
                    nField = *(int*)(pOwner + 0x124);
                    pPlayer = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
                    sub_82543DB0(((char* (*)(char*))(*(int**)pPlayer)[0x4C4 / 4])(pPlayer), nSkill, (signed char)nLevel, 1);
                    nField = *(int*)(pOwner + 0x124);
                    pPlayer = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
                    int nNow = sub_82544950((cSkillSet*)((char* (*)(char*))(*(int**)pPlayer)[0x4C4 / 4])(pPlayer), nSkill);
                    GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), L"%s Skill is now %d", pName, (signed char)nNow);
                }
            }
        }
        else
        {
            Glob_82BA84E8[nSkill] = (unsigned char)nLevel;
            GDb::ConsoleOutput(L"Player %s skill default set to %d", pName, nLevel);
        }
    }
}

// retail 82508A60..82508B00: PROVISIONAL per-skill level console commands (names from the output strings), one thin wrapper each.
void ConsoleCmd_SetAthleticsLevel(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    char* pOwner = pChannel != 0 ? pChannel - 0xAB8 : (char*)0;
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner, 0, L"Athletics");
}

// retail 82508A88
void ConsoleCmd_SetDrivingLevel(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    char* pOwner = pChannel != 0 ? pChannel - 0xAB8 : (char*)0;
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner, 1, L"Driving");
}

// retail 82508AB0
void ConsoleCmd_SetExplosivesLevel(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    char* pOwner = pChannel != 0 ? pChannel - 0xAB8 : (char*)0;
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner, 2, L"Explosives");
}

// retail 82508AD8
void ConsoleCmd_SetFightingLevel(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    char* pOwner = pChannel != 0 ? pChannel - 0xAB8 : (char*)0;
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner, 3, L"Fighting");
}

// retail 82508B00
void ConsoleCmd_SetFireArmsLevel(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    char* pOwner = pChannel != 0 ? pChannel - 0xAB8 : (char*)0;
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner, 4, L"FireArms");
}

// retail 82508B28: PROVISIONAL console command (sets all five skills to the level in pArgs).
void ConsoleCmd_SetAllSkills(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    char* pOwner = pChannel != 0 ? pChannel - 0xAB8 : (char*)0;
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner != 0 ? pOwner : (char*)0, 0, L"Athletics");
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner != 0 ? pOwner : (char*)0, 1, L"Driving");
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner != 0 ? pOwner : (char*)0, 2, L"Explosives");
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner != 0 ? pOwner : (char*)0, 3, L"Fighting");
    ConsoleSetSkillLevel_825087A8(pArgs, pOwner != 0 ? pOwner : (char*)0, 4, L"FireArms");
}

// Shared shape of the "<skill> bonus level" console commands (retail 82508C60..82509160, one copy each). pChannel is the
// +0xAB8 sub-object of the owner; the owner's +0x124 field points 0x20 into the player object (null stays null).
extern void sub_82543A28(void* pSkills, int nSkill, float fValue);
static __forceinline char* BonusSkillObject(char* pOwner)
{
    int nField = *(int*)(pOwner + 0x124);
    return nField != 0 ? (char*)(nField - 0x20) : (char*)0;
}
static __forceinline char* BonusSkillTable(char* pPlayer)
{
    return ((char* (*)(char*))(*(int**)pPlayer)[0x4C4 / 4])(pPlayer);
}

// retail 82508C60: PROVISIONAL console command (name from output string "Athletics bonus level now %d").
void ConsoleCmd_AthleticsBonus(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            char* pPlayer = BonusSkillObject(pOwner);
            if (((bool (*)(char*))(*(int**)pPlayer)[0xC4 / 4])(pPlayer))
            {
                float fBonus = 0.0f;
                swscanf(pArgs, L"%f", &fBonus);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 0, fBonus);
                char* pTable = BonusSkillTable(BonusSkillObject(pOwner));
                // ORIGINAL BUG: a float is passed to a %d conversion
                Fun_Runtime::cString sMsg = Fun_Runtime::cString::Format(L"Athletics bonus level now %d", (double)*(float*)(pTable + 0x1c));
                GDb::ConsoleOutputChannel((int)pChannel, sMsg.c_str());
            }
        }
    }
}

// retail 82508DA0: PROVISIONAL console command (name from output string "Driving bonus level now %d").
void ConsoleCmd_DrivingBonus(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            char* pPlayer = BonusSkillObject(pOwner);
            if (((bool (*)(char*))(*(int**)pPlayer)[0xC4 / 4])(pPlayer))
            {
                float fBonus = 0.0f;
                swscanf(pArgs, L"%f", &fBonus);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 1, fBonus);
                char* pTable = BonusSkillTable(BonusSkillObject(pOwner));
                // ORIGINAL BUG: a float is passed to a %d conversion
                Fun_Runtime::cString sMsg = Fun_Runtime::cString::Format(L"Driving bonus level now %d", (double)*(float*)(pTable + 0x20));
                GDb::ConsoleOutputChannel((int)pChannel, sMsg.c_str());
            }
        }
    }
}

// retail 82508EE0: PROVISIONAL console command (name from output string "Explosives bonus level now %d").
void ConsoleCmd_ExplosivesBonus(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            char* pPlayer = BonusSkillObject(pOwner);
            if (((bool (*)(char*))(*(int**)pPlayer)[0xC4 / 4])(pPlayer))
            {
                float fBonus = 0.0f;
                swscanf(pArgs, L"%f", &fBonus);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 2, fBonus);
                char* pTable = BonusSkillTable(BonusSkillObject(pOwner));
                // ORIGINAL BUG: a float is passed to a %d conversion
                Fun_Runtime::cString sMsg = Fun_Runtime::cString::Format(L"Explosives bonus level now %d", (double)*(float*)(pTable + 0x24));
                GDb::ConsoleOutputChannel((int)pChannel, sMsg.c_str());
            }
        }
    }
}

// retail 82509020: PROVISIONAL console command (name from output string "FireArms bonus level now %d").
void ConsoleCmd_FireArmsBonus(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            char* pPlayer = BonusSkillObject(pOwner);
            if (((bool (*)(char*))(*(int**)pPlayer)[0xC4 / 4])(pPlayer))
            {
                float fBonus = 0.0f;
                swscanf(pArgs, L"%f", &fBonus);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 4, fBonus);
                char* pTable = BonusSkillTable(BonusSkillObject(pOwner));
                // ORIGINAL BUG: a float is passed to a %d conversion
                Fun_Runtime::cString sMsg = Fun_Runtime::cString::Format(L"FireArms bonus level now %d", (double)*(float*)(pTable + 0x2c));
                GDb::ConsoleOutputChannel((int)pChannel, sMsg.c_str());
            }
        }
    }
}

// retail 82509160: PROVISIONAL console command (name from output string "Fighting bonus level now %d").
void ConsoleCmd_FightingBonus(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            char* pPlayer = BonusSkillObject(pOwner);
            if (((bool (*)(char*))(*(int**)pPlayer)[0xC4 / 4])(pPlayer))
            {
                float fBonus = 0.0f;
                swscanf(pArgs, L"%f", &fBonus);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 3, fBonus);
                char* pTable = BonusSkillTable(BonusSkillObject(pOwner));
                // ORIGINAL BUG: a float is passed to a %d conversion
                Fun_Runtime::cString sMsg = Fun_Runtime::cString::Format(L"Fighting bonus level now %d", (double)*(float*)(pTable + 0x28));
                GDb::ConsoleOutputChannel((int)pChannel, sMsg.c_str());
            }
        }
    }
}

extern Fun_Runtime::cClass* g_pClass_cLandVehicle;
extern void sub_824E3078(char* pTyres, int nTyre, int nValue);
extern void sub_824E3490(char* pTyres, int nTyre);

// Returns the player's current land vehicle (owner+0x124 -> player; vehicle at player+0x15CC) when it is a cLandVehicle.
static __forceinline char* GetPlayerLandVehicle(char* pOwner)
{
    int nField = *(int*)(pOwner + 0x124);
    char* pPlayer = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
    return *(char**)(pPlayer + 0x15CC);
}

// retail 8250A870: PROVISIONAL console command (name from output string "Tyre %d has been blown").
void ConsoleCmd_TyreBlown(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            int nTyre = 0;
            if (swscanf(pArgs, L"%d", &nTyre) > 0)
            {
                char* pVehicle = GetPlayerLandVehicle(pOwner);
                if (nTyre < 8 && pVehicle != 0)
                {
                    char* pSub = pVehicle + 0x34;
                    if (((char (*)(void*, void*))(*(void***)pSub)[1])(pSub, g_pClass_cLandVehicle))
                    {
                        int nExtra = ((int (*)(char*))(*(int**)pVehicle)[0x498 / 4])(pVehicle);
                        sub_824E3078(pVehicle + 0x1244, (unsigned char)nTyre, nExtra);
                        Fun_Runtime::cString sMsg = Fun_Runtime::cString::Format(L"Tyre %d has been blown", nTyre);
                        GDb::ConsoleOutputChannel((int)pChannel, sMsg.c_str());
                    }
                }
            }
        }
    }
}

// retail 8250A998: PROVISIONAL console command (name from output string "Tyre %d has been inflated").
void ConsoleCmd_TyreInflated(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            int nTyre = 0;
            if (swscanf(pArgs, L"%d", &nTyre) > 0)
            {
                char* pVehicle = GetPlayerLandVehicle(pOwner);
                if (nTyre < 8 && pVehicle != 0)
                {
                    char* pSub = pVehicle + 0x34;
                    if (((char (*)(void*, void*))(*(void***)pSub)[1])(pSub, g_pClass_cLandVehicle))
                    {
                        sub_824E3490(pVehicle + 0x1244, (unsigned char)nTyre);
                        Fun_Runtime::cString sMsg = Fun_Runtime::cString::Format(L"Tyre %d has been inflated", nTyre);
                        GDb::ConsoleOutputChannel((int)pChannel, sMsg.c_str());
                    }
                }
            }
        }
    }
}

extern void cGameMessage_SendToOther_82506860(void* pThis, char* pOther);

// retail 82509F30: PROVISIONAL console command (name from output strings "God Mode On"/"God Mode Off"). Toggles bit 0x20 of the
// player's flag byte at +0x234E and sends the matching 0x1C-byte payload (vtable 820BC688, type 1, id 0x4E/0x4F) to the owner.
void ConsoleCmd_GodMode(void* /*pObject*/, wchar_t* /*pArgs*/, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            int nField = *(int*)(pOwner + 0x124);
            char* pPlayer = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            nField = *(int*)(pOwner + 0x124);
            char* pPlayer2 = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            pPlayer2[0x234E] = (pPlayer2[0x234E] & ~0x20) | (((~(pPlayer[0x234E] >> 5)) & 1) << 5);
            nField = *(int*)(pOwner + 0x124);
            pPlayer = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            int aPayload[7];
            if (pPlayer[0x234E] & 0x20)
            {
                GDb::ConsoleOutputChannel((int)pChannel, L"God Mode On");
                aPayload[3] = 0x4E;
            }
            else
            {
                GDb::ConsoleOutputChannel((int)pChannel, L"God Mode Off");
                aPayload[3] = 0x4F;
            }
            aPayload[0] = 0x820BC688;
            aPayload[1] = 0;
            aPayload[2] = 1;
            aPayload[4] = 0;
            aPayload[5] = 0;
            aPayload[6] = 0;
            cGameMessage_SendToOther_82506860(aPayload, pOwner);
        }
    }
}

extern float Glob_820EE530; // maximum skill bonus value (PROVISIONAL name)

// retail 825088E8: PROVISIONAL console command (name from output string "Agent Maxed!"). Sets every skill bonus to the maximum.
void ConsoleCmd_AgentMaxed(void* /*pObject*/, wchar_t* /*pArgs*/, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            char* pPlayer = BonusSkillObject(pOwner);
            if (((bool (*)(char*))(*(int**)pPlayer)[0xC4 / 4])(pPlayer))
            {
                float fMax = Glob_820EE530;
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 0, fMax);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 1, fMax);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 2, fMax);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 4, fMax);
                sub_82543A28(BonusSkillTable(BonusSkillObject(pOwner)), 3, fMax);
                GDb::ConsoleOutputChannel((int)pChannel, L"Agent Maxed!");
            }
        }
    }
}

float g_fSkillTimeScale;                   // retail 82C633B0

// retail 8250ABB0: PROVISIONAL console command (name from output string "Skill Time Scale set to %5.3f").
// pChannel is the +0xAB8 sub-object of its owner (retail subtracts and re-adds 0xAB8).
void ConsoleCmd_skilltimescale(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            float afScale[8];
            swscanf(pArgs, L"%f", &afScale[4]);
            float fScale = afScale[4];
            if (fScale > 0.0f)
            {
                g_fSkillTimeScale = fScale;
                GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), L"Skill Time Scale set to %5.3f", (double)fScale);
            }
            else
            {
                GDb::ConsoleOutputChannel((int)(pOwner + 0xAB8), L"Skill Time Scale must be > 0");
            }
        }
    }
}

// retail 8250B2B0: console command "reboot".
void ConsoleCmd_reboot(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    GDb::ConsoleOutput(L"This only works on Xbox 360");
}

// retail 825AB188: console command "outlinemode".
void ConsoleCmd_outlinemode(void* /*pObject*/, wchar_t* pArgs)
{
    g_nOutlinemode = _wtoi(pArgs);
}

// retail 823B5728: console command "cmdbuf".
void ConsoleCmd_cmdbuf(void* /*pObject*/, wchar_t* pArgs)
{
    g_nCmdbuf = _wtoi(pArgs);
}

// retail 8232C510: console command "downscaleafterlights".
void ConsoleCmd_downscaleafterlights(void* /*pObject*/, wchar_t* pArgs)
{
    g_nDownscaleafterlights = _wtoi(pArgs);
}

// retail 82327880: console command "reloadfarheadlights".
void ConsoleCmd_reloadfarheadlights(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    sub_823BD900();
    GDb::ConsoleOutput(L"Far headlights relaoded");
}

// retail 82293F78: console command "fpcam".
void ConsoleCmd_fpcam(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    unsigned char* pCameras = (unsigned char*)sub_8224F1C0();
    pCameras[0x17A6] = pCameras[0x17A6] == 0;
    sub_8228A828();
}

// retail 82320DB0: console command "spewexclude" (pObject is G_Spew): removes each quoted category from the inclusion list.
void ConsoleCmd_spewexclude(void* pObject, wchar_t* pArgs)
{
    Fun_Runtime::cSpew* pSpew = static_cast<Fun_Runtime::cSpew*>(pObject);
    Fun_Runtime::cParser parser;
    if (parser.InitString(pArgs))
    {
        while (!parser.HaveEOF())
        {
            wchar_t buffer[100];
            if (parser.IsString_Inlined(buffer, 100))
            {
                parser.NextToken();
                std::wstring sCategory(buffer);
                if (!pSpew->RemoveInclusion(sCategory))
                {
                    GDb::ConsoleOutput(L"'%s' is not in the Inclusion List", buffer);
                }
                else
                {
                    GDb::ConsoleOutput(L"Excluding Category '%s'", buffer);
                }
            }
            else
            {
                GDb::ConsoleOutput(L"Syntax error in Exclusions command...");
                GDb::ConsoleOutput(L"TokenName = %s, 	Lexeme = %s", parser.RetTokenName(), parser.RetLexeme());
                parser.NextToken();
            }
        }
    }
}

// retail 82320F90: console command "spewinclude": adds each quoted category to the inclusion list.
void ConsoleCmd_spewinclude(void* pObject, wchar_t* pArgs)
{
    Fun_Runtime::cSpew* pSpew = static_cast<Fun_Runtime::cSpew*>(pObject);
    Fun_Runtime::cParser parser;
    if (parser.InitString(pArgs))
    {
        while (!parser.HaveEOF())
        {
            wchar_t buffer[100];
            if (parser.IsString_Inlined(buffer, 100))
            {
                parser.NextToken();
                std::wstring sCategory(buffer);
                if (!pSpew->AddInclusion(sCategory))
                {
                    GDb::ConsoleOutput(L"Category '%s' already exists!", buffer);
                }
                else
                {
                    GDb::ConsoleOutput(L"Including Category '%s'", buffer);
                }
            }
            else
            {
                GDb::ConsoleOutput(L"Syntax error in Inclusions command...");
                GDb::ConsoleOutput(L"TokenName = %s, 	Lexeme = %s", parser.RetTokenName(), parser.RetLexeme());
                parser.NextToken();
            }
        }
    }
}

// retail 82321170: console command "spewincclear" (pObject is G_Spew).
void ConsoleCmd_spewincclear(void* pObject, wchar_t* /*pArgs*/)
{
    Fun_Runtime::cSpew* pSpew = static_cast<Fun_Runtime::cSpew*>(pObject);
    pSpew->m_Inclusions.erase(pSpew->m_Inclusions.begin(), pSpew->m_Inclusions.end());
    GDb::ConsoleOutputA("All spew inclusions cleared");
}

// retail 82321200: console command "spewinclist".
void ConsoleCmd_spewinclist(void* pObject, wchar_t* /*pArgs*/)
{
    Fun_Runtime::cSpew* pSpew = static_cast<Fun_Runtime::cSpew*>(pObject);
    GDb::ConsoleOutput(L"Listing spew inclusion categories...");
    for (std::vector<std::wstring>::iterator it = pSpew->m_Inclusions.begin(); it != pSpew->m_Inclusions.end(); ++it)
    {
        GDb::ConsoleOutput(it->c_str());
    }
    GDb::ConsoleOutput(L"");
}

// retail 823212A0: console command "spewdisable".
void ConsoleCmd_spewdisable(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bSpewEnabled = false;
    GDb::ConsoleOutput(L"All spew disabled.");
}

// retail 823212D8: console command "spewenable".
void ConsoleCmd_spewenable(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bSpewEnabled = true;
    GDb::ConsoleOutput(L"All spew re-enabled.");
}

// retail 823278B0: console command "forcelowtextures".
void ConsoleCmd_forcelowtextures(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bForcelowtextures = true;
    GDb::ConsoleOutput(L"Forcing use of low-memory texture dictionary");
}

// retail 82562808: console command "scriptprofile_start".
void ConsoleCmd_scriptprofile_start(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_ScriptProfiler.Start();
    GDb::ConsoleOutput(L"Script profiling initiated");
}

// retail 82294110: console command "animcam".
void ConsoleCmd_animcam(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    sub_82284A90(g_pAnimcamObject, "BoxSpin_anim.anm");
    sub_82295710();
}

// retail 82327CB0: console command "recassert". Parses the argument and does nothing with it.
void ConsoleCmd_recassert(void* /*pObject*/, wchar_t* pArgs)
{
    int nValue = 0;
    swscanf(pArgs, L"%d", &nValue);
}

// retail 8250AF38: console command "cltdisplayall".
void ConsoleCmd_cltdisplayall(void* /*pObject*/, wchar_t* pArgs)
{
    g_nCltdisplayall = _wtoi(pArgs) != 0;
}

// retail 8250AF70: console command "cltzbias".
void ConsoleCmd_cltzbias(void* /*pObject*/, wchar_t* pArgs)
{
    g_nCltzbias = _wtoi(pArgs) != 0;
}

// retail 82320BE8: console command "stop" (pObject is the console).
void ConsoleCmd_stop(void* pObject, wchar_t* /*pArgs*/)
{
    ((unsigned char*)pObject)[0x10AE4] = 0;
    GDb::ConsoleOutput(L"Stopping processing of command script");
}

// retail 82327D48: console command "exception". Dereferences a null pointer on purpose.
void ConsoleCmd_exception(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    wchar_t szBuffer[16];
    Fun_Runtime::Fun_snwprintf(szBuffer, 0xF, L"%c", *g_pException);
}

// retail 82328FD0: console command "speedtreeao".
void ConsoleCmd_speedtreeao(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_pSpeedTree != 0)
    {
        sub_82568F78(g_pSpeedTree);
    }
    GDb::ConsoleOutput(L"Speed Tree Data file written to D:\\SPEEDTREE_AO_DATA.TXT");
}

// retail 8250AEF8: console command "cltsetdebugbossflags".
void ConsoleCmd_cltsetdebugbossflags(void* /*pObject*/, wchar_t* pArgs)
{
    g_nCltsetdebugbossflags = _wtoi(pArgs) != 0;
    sub_825AD270();
}

// retail 8232A450: console command "ToggleNewHelicamInversion".
void ConsoleCmd_ToggleNewHelicamInversion(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_fHelicamInversion = g_fHelicamInversion * g_fMinusOne;
    GDb::ConsoleOutput(L"ToggleNewHelicamInversion toggled");
}

// retail 825D4780: console command "scissorwater" (pObject is the water renderer).
void ConsoleCmd_scissorwater(void* pObject, wchar_t* pArgs)
{
    ((bool*)pObject)[0x420] = _wtoi(pArgs) != 0;
}

// retail 825D48A0: console command "nextwater" (pObject owns the box list).
void ConsoleCmd_nextwater(void* pObject, wchar_t* /*pArgs*/)
{
    char* pThis = (char*)pObject;
    unsigned int& nIndex = *(unsigned int*)(pThis + 0x418);
    nIndex = (nIndex + 1) % *(unsigned int*)(pThis + 0x338);
    char* pLocal = (char*)g_pUnknown82DE3F3C;
    if (pLocal == 0)
        return;
    char* pEntity = *(char**)(pLocal + 0x124);
    if (pEntity == 0 || pEntity == (char*)0x20)
        return;
    GDb::ConsoleOutput(L"Teleporting to water box %d.", nIndex);
    XMVECTOR vPosition = XMVectorAdd(*(XMVECTOR*)(*(char**)(pThis + 0x348) + nIndex * 0x70 + 0x30),
                                     XMVectorSet(0.0f, 5.0f, 0.0f, 0.0f));
    ((cNonGameBase*)(pEntity - 0x20))->Virtual_A8(*(const sFloat3*)&vPosition);
}

// retail 825D4A80: console command "nextantiwater" (pObject owns the box list).
void ConsoleCmd_nextantiwater(void* pObject, wchar_t* /*pArgs*/)
{
    char* pThis = (char*)pObject;
    unsigned int& nIndex = *(unsigned int*)(pThis + 0x41C);
    nIndex = (nIndex + 1) % *(unsigned int*)(pThis + 0x33C);
    char* pLocal = (char*)g_pUnknown82DE3F3C;
    if (pLocal == 0)
        return;
    char* pEntity = *(char**)(pLocal + 0x124);
    if (pEntity == 0 || pEntity == (char*)0x20)
        return;
    GDb::ConsoleOutput(L"Teleporting to anti-water box %d.", nIndex);
    XMVECTOR vPosition = XMVectorAdd(*(XMVECTOR*)(*(char**)(pThis + 0x34C) + nIndex * 0x110 + 0x30),
                                     XMVectorSet(0.0f, 5.0f, 0.0f, 0.0f));
    ((cNonGameBase*)(pEntity - 0x20))->Virtual_A8(*(const sFloat3*)&vPosition);
}

// retail 825D49A0: console command "gotoantiwater".
void ConsoleCmd_gotoantiwater(void* pObject, wchar_t* pArgs)
{
    char* pThis = (char*)pObject;
    unsigned int& nIndex = *(unsigned int*)(pThis + 0x41C);
    nIndex = (unsigned int)_wtoi(pArgs) % *(unsigned int*)(pThis + 0x33C);
    char* pLocal = (char*)g_pUnknown82DE3F3C;
    if (pLocal == 0)
        return;
    char* pEntity = *(char**)(pLocal + 0x124);
    if (pEntity == 0 || pEntity == (char*)0x20)
        return;
    XMVECTOR vPosition = XMVectorAdd(*(XMVECTOR*)(*(char**)(pThis + 0x34C) + nIndex * 0x110 + 0x30),
                                     XMVectorSet(0.0f, 5.0f, 0.0f, 0.0f));
    ((cNonGameBase*)(pEntity - 0x20))->Virtual_A8(*(const sFloat3*)&vPosition);
}

// retail 825D47C0: console command "gotowater".
void ConsoleCmd_gotowater(void* pObject, wchar_t* pArgs)
{
    char* pThis = (char*)pObject;
    unsigned int& nIndex = *(unsigned int*)(pThis + 0x418);
    nIndex = (unsigned int)_wtoi(pArgs) % *(unsigned int*)(pThis + 0x338);
    char* pLocal = (char*)g_pUnknown82DE3F3C;
    if (pLocal == 0)
        return;
    char* pEntity = *(char**)(pLocal + 0x124);
    if (pEntity == 0 || pEntity == (char*)0x20)
        return;
    XMVECTOR vPosition = XMVectorAdd(*(XMVECTOR*)(*(char**)(pThis + 0x348) + nIndex * 0x70 + 0x30),
                                     XMVectorSet(0.0f, 5.0f, 0.0f, 0.0f));
    ((cNonGameBase*)(pEntity - 0x20))->Virtual_A8(*(const sFloat3*)&vPosition);
}

// retail 82213BD8: console command "switchanim".
void ConsoleCmd_switchanim(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_nSwitchanim = g_nSwitchanim == 1001 ? 5001 : 1001;
    GDb::ConsoleOutput(L"Switched Anim");
}

// retail 8249C310: console command "phylod".
void ConsoleCmd_phylod(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (g_bPhylod)
    {
        g_bPhylod = false;
    }
    else
    {
        g_bPhylod = true;
    }
    GDb::ConsoleOutput(L"Display Physics LOD On");
}

// retail 8249CFA0: console command "hktimerdump".
void ConsoleCmd_hktimerdump(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    g_bHktimerdump = true;
    g_nHktimerdumpFrames = 0;
    GDb::ConsoleOutputChannel(0, L"Dumping Havok timers for the next few frames.");
}

// retail 8232BDD8: console command "speedup".
void ConsoleCmd_speedup(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (++g_nDesiredFPS > 30)
    {
        g_nDesiredFPS = 30;
    }
    GDb::ConsoleOutput(L"Desired FPS is now %d", g_nDesiredFPS);
}

// retail 8232BE20: console command "speeddn".
void ConsoleCmd_speeddn(void* /*pObject*/, wchar_t* /*pArgs*/)
{
    if (--g_nDesiredFPS < 1)
    {
        g_nDesiredFPS = 1;
    }
    GDb::ConsoleOutput(L"Desired FPS is now %d", g_nDesiredFPS);
}

// retail 82507478: console command "teleportplayer" (name from its usage string). Parses "x,y,z", reports the player's position,
// calls the owner's vtable slot 0xA8 with the new position and reports the position again.
void ConsoleCmd_teleportplayer(void* /*pObject*/, wchar_t* pArgs, char* pChannel)
{
    typedef char (*tQuery)(char*);
    typedef void (*tGetPos)(char*, float*);
    typedef void (*tSetPos)(char*, float*);
    if (pChannel != 0)
    {
        char* pOwner = pChannel - 0xAB8;
        if (pOwner != 0)
        {
            int nField = *(int*)(pOwner + 0x124);
            char* pPlayer = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
            if ((*(tQuery**)pPlayer)[0xC4 / 4](pPlayer) != 0 && *(int*)(pOwner + 0x124) != 0 && *(int*)(pOwner + 0x124) != 0x20)
            {
                nField = *(int*)(pOwner + 0x124);
                pPlayer = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
                if ((*(tQuery**)pPlayer)[0xE4 / 4](pPlayer) != 0)
                {
                    float fX, fY, fZ;
                    if (swscanf(pArgs, L"%f,%f,%f", &fX, &fY, &fZ) < 3)
                    {
                        GDb::ConsoleOutput(L"Error, correct format is:");
                        GDb::ConsoleOutput(L"teleportplayer  <LocationX>, <LocationY>, <LocationZ>");
                        GDb::ConsoleOutput(L"(The commas are required)");
                    }
                    else
                    {
                        float __declspec(align(16)) aPos[4];
                        nField = *(int*)(pOwner + 0x124);
                        char* pObj = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
                        char* pSub = pObj + 0x20;
                        (*(tGetPos**)pSub)[0xC / 4](pSub, aPos);
                        GDb::ConsoleOutputChannel((int)pChannel, L"Pos was %f,%f,%f", (double)aPos[0], (double)aPos[1], (double)aPos[2]);
                        float aNew[3];
                        aNew[0] = fX;
                        aNew[1] = fY;
                        aNew[2] = fZ;
                        (*(tSetPos**)pOwner)[0xA8 / 4](pOwner, aNew);
                        nField = *(int*)(pOwner + 0x124);
                        pObj = nField != 0 ? (char*)(nField - 0x20) : (char*)0;
                        pSub = pObj + 0x20;
                        (*(tGetPos**)pSub)[0xC / 4](pSub, aPos);
                        GDb::ConsoleOutputChannel((int)pChannel, L"Pos now %f,%f,%f", (double)aPos[0], (double)aPos[1], (double)aPos[2]);
                    }
                }
            }
        }
    }
}
