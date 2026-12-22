// XUIFE_cXUIFrontEnd.cpp (raw-offset pass; owner class layout not modelled)
#include <stdlib.h>
#include <string>

extern std::string sub_82186658(void* pSrc);  // wide to narrow copy
extern void sub_821E2BB0(void* pString);      // trims a std::wstring in place
extern void* XUIFE_SingletonInstance_824700E8();
extern void* XUIFE_SingletonInstance_8268D880();
extern void* XUIFE_SingletonInstance_823C6640();
extern void* XUIFE_SingletonInstance_8268DCE8();
extern void sub_8267D8A8(void* p);
extern void sub_8266DD30();
extern char* sub_82460250();
extern void XUIFE_G_cServer_ReleaseListener_82619560(char* pThis); // XUIFE_G_cServer.cpp
extern int sub_826542E8();
extern int sub_823508F8();
extern void sub_82628918(int a, int b, int c, int d, int e);
extern char* Glob_835AA6C4; // retail 835AA6C4 (state block, +0x28 = current mode)

extern void* XUIFE_SingletonInstance_8232EA18();
extern int wcscmp(const wchar_t* a, const wchar_t* b);

// retail 8260CF30: PROVISIONAL name; parse an "on"/"off" token (leading whitespace skipped) into a flag byte at singleton+0x98
void XUIFE_cXUIFrontEnd_ParseOnOff_8260CF30(void* pUnused, const wchar_t* pArg)
{
    while (*pArg != 0 && (*pArg == 0x20 || *pArg == 9 || *pArg == 10 || *pArg == 13))
        pArg++;
    if (wcscmp(pArg, L"on") == 0)
        *((char*)XUIFE_SingletonInstance_8232EA18() + 0x98) = 1;
    else if (wcscmp(pArg, L"off") == 0)
        *((char*)XUIFE_SingletonInstance_8232EA18() + 0x98) = 0;
}

// retail 8260D188: PROVISIONAL name; parse an "on"/"off" token into the flag byte at state+0x328
void XUIFE_cXUIFrontEnd_ParseOnOff2_8260D188(void* pUnused, const wchar_t* pArg)
{
    while (*pArg != 0 && (*pArg == 0x20 || *pArg == 9 || *pArg == 10 || *pArg == 13))
        pArg++;
    if (wcscmp(pArg, L"on") == 0)
        Glob_835AA6C4[0x328] = 1;
    else if (wcscmp(pArg, L"off") == 0)
        Glob_835AA6C4[0x328] = 0;
}

// retail 82611470: PROVISIONAL name, leaves the screen the front end is on
void XUIFE_cXUIFrontEnd_Exit_82611470(char* pThis)
{
    sub_8267D8A8(pThis + 0x20);
    char* pFE = (char*)XUIFE_SingletonInstance_824700E8();
    *(int*)(pFE + 8) = 1;
    int nArg = 1;
    void* pTarget = pFE + 0xC;
    (*(void (**)(void*, int*))(**(int**)pTarget))(pTarget, &nArg); // vslot 0
    unsigned int nMode = *(unsigned int*)(Glob_835AA6C4 + 0x28);
    if (nMode >= 1)
    {
        if (nMode >= 5)
            return;
    }
    else
    {
        if (sub_826542E8() != 10)
        {
            int nScreen = sub_826542E8();
            int nObj = sub_823508F8();
            sub_82628918(nObj, nScreen, 0, 0, 0);
            return;
        }
    }
    char* pMgr = (char*)XUIFE_SingletonInstance_8268D880();
    XUIFE_SingletonInstance_823C6640();
    sub_8266DD30();
    XUIFE_SingletonInstance_8268DCE8();
    XUIFE_G_cServer_ReleaseListener_82619560(sub_82460250());
    *(int*)(pMgr + 0xC) = 1;
}

// retail 8260E4B8: console command "gamma".
void ConsoleCmd_gamma(void* pObject, wchar_t* pArgs)
{
    std::wstring sValue(pArgs);
    sub_821E2BB0(&sValue);
    *(float*)((char*)pObject + 0x394) = (float)atof(sub_82186658(&sValue).c_str());
}

// retail 8260E548: console command "brightness".
void ConsoleCmd_brightness(void* pObject, wchar_t* pArgs)
{
    std::wstring sValue(pArgs);
    sub_821E2BB0(&sValue);
    *(float*)((char*)pObject + 0x398) = (float)atof(sub_82186658(&sValue).c_str());
}

// retail 8260E3F0: console command "attract_timeout"; 0 turns attract mode off, otherwise at least 10 seconds.
void ConsoleCmd_attract_timeout(void* pObject, wchar_t* pArgs)
{
    std::wstring sValue(pArgs);
    sub_821E2BB0(&sValue);
    float fTimeout = (float)atof(sub_82186658(&sValue).c_str());
    bool bEnabled = true;
    if (fTimeout == 0.0f)
        bEnabled = false;
    else if (fTimeout < 10.0f)
        fTimeout = 10.0f;
    *(float*)((char*)pObject + 0x350) = fTimeout;
    *(bool*)((char*)pObject + 0x34C) = bEnabled;
}

// retail 8260EA88: console command "jip_timeout".
void ConsoleCmd_jip_timeout(void* pObject, wchar_t* pArgs)
{
    float fTimeout = (float)_wtof(pArgs);
    if (!(fTimeout < 0.5f))
        *(float*)((char*)pObject + 0x468) = fTimeout;
}

bool g_bHudNpcs; // retail 82BA888F (PROVISIONAL name)

// "on"/"1" turn a setting on, anything else turns it off
static __forceinline bool ParseSwitch(wchar_t* pArgs)
{
    std::wstring sValue(pArgs);
    sub_821E2BB0(&sValue);
    bool bOn = false;
    if (wcscmp(sValue.c_str(), L"on") == 0 || wcscmp(sValue.c_str(), L"1") == 0)
        bOn = true;
    else if (wcscmp(sValue.c_str(), L"off") == 0 || wcscmp(sValue.c_str(), L"0") == 0)
        bOn = false;
    return bOn;
}

// retail 8260E648: console command "hud_npcs".
void ConsoleCmd_hud_npcs(void* /*pObject*/, wchar_t* pArgs)
{
    g_bHudNpcs = ParseSwitch(pArgs);
}

// retail 8260E730: console command "reboot_between_games".
void ConsoleCmd_reboot_between_games(void* pObject, wchar_t* pArgs)
{
    *(bool*)((char*)pObject + 0x3DC) = ParseSwitch(pArgs);
}

// retail 8260E838: console command "save_game".
void ConsoleCmd_save_game(void* pObject, wchar_t* pArgs)
{
    *(bool*)((char*)pObject + 0x400) = ParseSwitch(pArgs);
}

// retail 8260E978: console command "banned".
void ConsoleCmd_banned(void* pObject, wchar_t* pArgs)
{
    *(bool*)((char*)pObject + 0x444) = ParseSwitch(pArgs);
}

// retail 8260EAD0: console command "qos_tests".
void ConsoleCmd_qos_tests(void* pObject, wchar_t* pArgs)
{
    *(bool*)((char*)pObject + 0x48C) = ParseSwitch(pArgs);
}

extern char* sub_8232EB70(); // singletons (PROVISIONAL)
extern char* sub_82693518();

// drops the surrounding double quotes of a longer-than-two-character string
static __forceinline void StripQuotes(std::wstring& s)
{
    if (s.size() > 2 && s[0] == L'"' && s[s.size() - 1] == L'"')
        s.assign(std::wstring(s.begin() + 1, s.end() - 1));
}

// retail 8260D250: console command "startlevel" (<level>).
void ConsoleCmd_startlevel(void* pObject, wchar_t* pArgs)
{
    while (*pArgs != 0 && (*pArgs == 0x20 || *pArgs == 9 || *pArgs == 10 || *pArgs == 13))
        ++pArgs;
    if (*pArgs != 0)
    {
        std::wstring& sLevel = *(std::wstring*)((char*)pObject + 0xC);
        sLevel.assign(std::wstring(pArgs));
        StripQuotes(sLevel);
    }
}

// retail 8260CFF8: console command "playvideo" (<file>).
void ConsoleCmd_playvideo(void* /*pObject*/, wchar_t* pArgs)
{
    std::wstring sVideo(pArgs);
    sub_821E2BB0(&sVideo);
    StripQuotes(sVideo);
    char* pPlayer = sub_8232EB70();
    *(int*)(pPlayer + 0x6C) = 0;
    *(int*)(pPlayer + 0x70) = 0;
    ((std::wstring*)(sub_82693518() + 4))->assign(sVideo);
    *(sub_82693518() + 0x20) = 0;
    sub_82628918(sub_823508F8(), 0x59, 0, 0, 0);
}

extern char* sub_823C65A0(); // Live::cSingleton<Live::cLocalPlayer>::Instance

// retail 8260E110: console command "signin"; only "off" or "0" clear the flag.
void ConsoleCmd_signin(void* /*pObject*/, wchar_t* pArgs)
{
    std::wstring sValue(pArgs);
    sub_821E2BB0(&sValue);
    bool bOn = true;
    if (wcscmp(sValue.c_str(), L"on") != 0 && wcscmp(sValue.c_str(), L"1") != 0
        && (wcscmp(sValue.c_str(), L"off") == 0 || wcscmp(sValue.c_str(), L"0") == 0))
        bOn = false;
    char* pLocalPlayer = sub_823C65A0();
    *(bool*)(pLocalPlayer + 0x14) = bOn;
    void* pSignIn = pLocalPlayer + 0x1C;
    ((void (*)(void*))(*(void***)pSignIn)[1])(pSignIn);
}

extern bool sub_82628050(int nManager, int* pScreen, const void* pName); // screen ID from its name
extern void sub_82628628(int nManager, int nScreen);                     // shows a screen

// retail 8260E220: console command "show_screen" (<name>).
void ConsoleCmd_show_screen(void* /*pObject*/, wchar_t* pArgs)
{
    std::wstring sName(pArgs);
    sub_821E2BB0(&sName);
    if (sName.size() > 2 && sName[0] == L'"' && sName[sName.size() - 1] == L'"')
    {
        // ORIGINAL BUG: the character before the closing quote is dropped too
        sName.assign(std::wstring(sName.begin() + 1, sName.begin() + (sName.size() - 2)));
    }
    int nScreen;
    if (sub_82628050(sub_823508F8(), &nScreen, &sName))
        sub_82628628(sub_823508F8(), nScreen);
}

static __forceinline bool IsSpaceChar(wchar_t c)
{
    return c == L' ' || c == L'\t' || c == L'\n' || c == L'\r';
}

// retail 8260DD58: console command "agent_model" (<model>).
void ConsoleCmd_agent_model(void* pObject, wchar_t* pArgs)
{
    std::wstring sModel(pArgs);
    while (sModel.size() != 0 && IsSpaceChar(sModel[0]))
        sModel.assign(std::wstring(sModel.begin() + 1, sModel.end()));
    while (sModel.size() != 0 && IsSpaceChar(sModel[sModel.size() - 1]))
        sModel.assign(std::wstring(sModel.begin(), sModel.end() - 1));
    StripQuotes(sModel);
    if (sModel.size() != 0)
        ((std::wstring*)((char*)pObject + 0x1F4))->assign(sModel);
}

void sub_8260D490(void* pThis, const std::wstring* pArguments); // acts on the remaining arguments

// retail 8260D910: console command "xuifrontend_skip_client" (<name> <arguments>).
void ConsoleCmd_xuifrontend_skip_client(void* pObject, wchar_t* pArgs)
{
    std::wstring sRest;
    std::wstring& sName = *(std::wstring*)((char*)pObject + 0x2C);
    sName.assign(std::wstring(pArgs));
    sub_821E2BB0(&sName);
    for (unsigned int i = 0; i < sName.size(); ++i)
    {
        if (IsSpaceChar(sName[i]))
        {
            sRest.assign(std::wstring(sName.begin() + i, sName.end()));
            sName.assign(std::wstring(sName.begin(), sName.begin() + i));
            break;
        }
    }
    sub_821E2BB0(&sName);
    StripQuotes(sName);
    sub_8260D490(pObject, &sRest);
}
