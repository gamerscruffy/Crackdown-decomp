// XUIFE_cXUIFrontEnd.cpp (raw-offset pass; owner class layout not modelled)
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
