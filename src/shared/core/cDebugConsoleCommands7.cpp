// PROVISIONAL file: debug console commands registered by many retail registrars (see each comment). Which
// retail .cpp held them is unknown; command names come from the registration strings, globals are named
// after the command using them.
#include "graphicaldebug/console.h"
#include "fundamental/cParser.h"
#include "fundamental/cString.h"
#include <cstdio>
#include <cstring>
#include <string>

using namespace Fun_Runtime;

// PROVISIONAL: only the slot the command calls is known (vtable +0x0C).
class cHudElement
{
public:
    virtual void Unknown00();
    virtual void Unknown04();
    virtual void Unknown08();
    virtual void Refresh();
};

extern const wchar_t* g_apScriptErrorLevelNames[4]; // retail 82CFF5A8 (not decompiled yet)

unsigned int g_nScriptErrorLevel = 3;      // retail 82BA7AE0
bool g_bProbabilityOfSuccess = true;       // retail 82BA73FF
unsigned char* g_pHud = 0;                 // retail 82DE40A8 (PROVISIONAL type)

// retail 82562728: console command "setscripterrorlevel".
void ConsoleCmd_setscripterrorlevel(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    parser.InitString(pArgs);
    unsigned int nLevel = g_nScriptErrorLevel;
    parser.HaveInt32((int*)&nLevel);
    if (nLevel <= 3)
    {
        g_nScriptErrorLevel = nLevel;
        GDb::ConsoleOutput(L"Script error level set to %s", g_apScriptErrorLevelNames[nLevel]);
    }
    else
    {
        GDb::ConsoleOutput(L"Parameter must be one of:");
        GDb::ConsoleOutput(L"\t0(%s)", g_apScriptErrorLevelNames[0]);
        GDb::ConsoleOutput(L"\t1(%s)", g_apScriptErrorLevelNames[1]);
        GDb::ConsoleOutput(L"\t2(%s)", g_apScriptErrorLevelNames[2]);
        GDb::ConsoleOutput(L"\t3(%s)", g_apScriptErrorLevelNames[3]);
    }
}

// retail 825876F0: console command "SetProbabilityOfSuccess".
void ConsoleCmd_SetProbabilityOfSuccess(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    int nValue = 0;
    parser.InitString(pArgs);
    parser.HaveInt32(&nValue);
    if (nValue != 0)
    {
        unsigned char* pHud = g_pHud;
        g_bProbabilityOfSuccess = true;
        if (pHud != 0)
        {
            cHudElement* pElement = *(cHudElement**)(*(unsigned char**)(pHud + 0x6C) + 0x8);
            pElement->Refresh();
        }
    }
    else
    {
        g_bProbabilityOfSuccess = false;
    }
    GDb::ConsoleOutput(L"Probability of Success HUD element is now %s.", g_bProbabilityOfSuccess ? L"on" : L"off");
}

// PROVISIONAL stand-ins for the HUD voice/help prompt object at *(*(g_pHud + 0x6C) + 0x0C).
struct sStandInPromptId { unsigned int m_nLow, m_nHigh; };

class cStandInPromptTable
{
public:
    sStandInPromptId* Find(int* pKey); // retail 8258E068
};

class cStandInIndexedPromptTable
{
public:
    sStandInPromptId* Find(int* pKey); // retail 8258E1C8, key is {group, index}
};

class cStandInPrompts
{
public:
    void Play(); // retail 82589188
    char m_Unknown00[0x18];
    sStandInPromptId m_Current;                    // +0x18
    char m_Unknown20[8];
    cStandInPromptTable m_HelpPrompts;             // +0x28
    char m_Unknown29[0x34 - 0x29];
    cStandInPromptTable m_VoAPrompts;              // +0x34
    char m_Unknown35[0x40 - 0x35];
    cStandInIndexedPromptTable m_IndexedVoAPrompts; // +0x40
};

bool g_bHUDPrompts = true; // retail 82BA740C (PROVISIONAL name, after "SetHUDPrompts")

static inline cStandInPrompts* GetPrompts()
{
    return *(cStandInPrompts**)(*(unsigned char**)(g_pHud + 0x6C) + 0xC);
}

// retail 825895E8: console command "SetHUDPrompts".
void ConsoleCmd_SetHUDPrompts(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    int nValue = 0;
    parser.InitString(pArgs);
    parser.HaveInt32(&nValue);
    if (nValue != 0)
    {
        unsigned char* pHud = g_pHud;
        g_bHUDPrompts = true;
        if (pHud != 0 && pHud[0xD4C] != 0)
        {
            cHudElement* pElement = *(cHudElement**)(*(unsigned char**)(pHud + 0x6C) + 0xC);
            pElement->Refresh();
        }
    }
    else
    {
        g_bHUDPrompts = false;
    }
    GDb::ConsoleOutput(L"HUD prompts are now %s.", g_bHUDPrompts ? L"on" : L"off");
}

// retail 825892A0: console command "promptVoA".
void ConsoleCmd_promptVoA(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    int nPrompt = 0;
    parser.InitString(pArgs);
    parser.HaveInt32(&nPrompt);
    if (nPrompt >= 0)
    {
        cStandInPrompts* pPrompts = GetPrompts();
        if (g_bHUDPrompts)
        {
            pPrompts->m_Current = *pPrompts->m_VoAPrompts.Find(&nPrompt);
            pPrompts->Play();
        }
    }
}

// retail 82589358: console command "promptIndexedVoA".
void ConsoleCmd_promptIndexedVoA(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    int nGroup = 0;
    int anKey[2];
    anKey[0] = 0;
    parser.InitString(pArgs);
    parser.HaveInt32(&nGroup);
    parser.HaveInt32(&anKey[0]);
    if (nGroup >= 0 && anKey[0] >= 0)
    {
        cStandInPrompts* pPrompts = GetPrompts();
        if (g_bHUDPrompts)
        {
            anKey[1] = anKey[0];
            anKey[0] = nGroup;
            pPrompts->m_Current = *pPrompts->m_IndexedVoAPrompts.Find(anKey);
            pPrompts->Play();
        }
    }
}

// retail 82589430: console command "promptHelp".
void ConsoleCmd_promptHelp(void* /*pObject*/, wchar_t* pArgs)
{
    cParser parser;
    int nPrompt = 0;
    parser.InitString(pArgs);
    parser.HaveInt32(&nPrompt);
    if (nPrompt >= 0)
    {
        cStandInPrompts* pPrompts = GetPrompts();
        if (g_bHUDPrompts)
        {
            pPrompts->m_Current = *pPrompts->m_HelpPrompts.Find(&nPrompt);
            pPrompts->Play();
        }
    }
}

// Physics world as far as the layer commands use it (vtable +0x1C, PROVISIONAL).
class cStandInLayerWorld
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04();
    virtual void EnableCollisionBetween(unsigned char nLayerA, unsigned char nLayerB, int nA, int nB);
    virtual void V06();
    virtual void DisableCollisionBetween(unsigned char nLayerA, unsigned char nLayerB, int nA, int nB);
};
cStandInLayerWorld* g_pStandInLayerWorld = 0; // retail 82DE3EE8

// retail 8249C1B8: console command printing "Disable Collision Layers %d, %d".
void ConsoleCmd_DisableCollisionLayers(void* /*pObject*/, wchar_t* pArgs) // PROVISIONAL name
{
    unsigned int nLayerA = 0;
    unsigned int nLayerB = 0;
    if (swscanf(pArgs, L"%d %d", &nLayerA, &nLayerB) == 0)
    {
        nLayerA = 0;
        nLayerB = 0;
    }
    else if (nLayerA >= 32 || nLayerB >= 32)
    {
        return;
    }
    if ((unsigned char)nLayerA < 32 && (unsigned char)nLayerB < 32)
        g_pStandInLayerWorld->DisableCollisionBetween((unsigned char)nLayerA, (unsigned char)nLayerB, 1, 1);
    GDb::ConsoleOutput(cString::Format(L"Disable Collision Layers %d, %d", nLayerA, nLayerB).c_str());
}

// retail 8249C3A8: console command printing "Enable Collision Layers %d, %d".
void ConsoleCmd_EnableCollisionLayers(void* /*pObject*/, wchar_t* pArgs) // PROVISIONAL name
{
    unsigned int nLayerA = 0;
    unsigned int nLayerB = 0;
    if (swscanf(pArgs, L"%d %d", &nLayerA, &nLayerB) == 0)
    {
        nLayerA = 0;
        nLayerB = 0;
    }
    else if (nLayerA >= 32 || nLayerB >= 32)
    {
        return;
    }
    if ((unsigned char)nLayerA < 32 && (unsigned char)nLayerB < 32)
        g_pStandInLayerWorld->EnableCollisionBetween((unsigned char)nLayerA, (unsigned char)nLayerB, 1, 1);
    GDb::ConsoleOutput(cString::Format(L"Enable Collision Layers %d, %d", nLayerA, nLayerB).c_str());
}

bool g_bLocalPlayerOn = true; // retail 82BA914F (PROVISIONAL name)

// retail 82329C60: console command toggling the local player.
void ConsoleCmd_LocalPlayer(void* /*pObject*/, wchar_t* pArgs) // PROVISIONAL name
{
    std::wstring args(pArgs);
    if (args.size() == 0)
        g_bLocalPlayerOn = !g_bLocalPlayerOn;
    else if (args.compare(std::wstring(L"on")) == 0)
        g_bLocalPlayerOn = true;
    else if (args.compare(std::wstring(L"off")) == 0)
        g_bLocalPlayerOn = false;
    GDb::ConsoleOutputChannel(0, g_bLocalPlayerOn ? L"Local Player is On" : L"Local Player is Off");
}

bool g_bVsync = true;                          // retail 82BAA3CE (PROVISIONAL name)
unsigned char g_aStandInDisplayState[0x118];   // retail 82D07F98, present parameters at +0xB8
void sub_8232EF40(void* pParams, unsigned int nInterval);
void sub_82930868(void* pParams);              // presumably D3DDevice_Reset

// retail 8232B468: console command printing "Vsync is now %s."
void ConsoleCmd_Vsync(void* /*pObject*/, wchar_t* pArgs) // PROVISIONAL name
{
    int nValue = 0;
    if (swscanf(pArgs, L"%d", &nValue) > 0)
        g_bVsync = nValue != 0;
    else
        g_bVsync = !g_bVsync;
    GDb::ConsoleOutput(L"Vsync is now %s.", g_bVsync ? L"on" : L"off");
    unsigned char aParams[0x60];
    memcpy(aParams, g_aStandInDisplayState + 0xB8, sizeof(aParams));
    sub_8232EF40(aParams, g_bVsync ? 2 : 0);
    sub_82930868(aParams);
}

// Probability-of-success HUD element (PROVISIONAL stand-in) at *(*(g_pHud + 0x6C) + 8).
class cStandInPosElement
{
public:
    void SetShownMission(unsigned short nMission);  // retail 825871E8
    void Recalculate(unsigned short nMission);      // retail 82587148
    const wchar_t* GetMissionName(unsigned short nMission); // retail 825875C8
    char m_Unknown00[0x40];
    float m_fProbability; // +0x40
};
bool g_bStandInPosLocked = false; // retail 82DE282F

// retail 825877E0: console command printing "Showing PoS for %s. %f"
void ConsoleCmd_ShowProbabilityOfSuccess(void* /*pObject*/, wchar_t* pArgs) // PROVISIONAL name
{
    cParser parser;
    int nMission = 0;
    parser.InitString(pArgs);
    parser.HaveInt32(&nMission);
    if (nMission >= 1 && nMission <= 21 && !g_bStandInPosLocked)
    {
        unsigned short nIndex = (unsigned short)(nMission - 1);
        cStandInPosElement* pElement = *(cStandInPosElement**)(*(unsigned char**)(g_pHud + 0x6C) + 8);
        pElement->SetShownMission(nIndex);
        pElement->Recalculate(nIndex);
        float fProbability = pElement->m_fProbability;
        GDb::ConsoleOutput(L"Showing PoS for %s. %f", pElement->GetMissionName(nIndex), fProbability);
    }
}
