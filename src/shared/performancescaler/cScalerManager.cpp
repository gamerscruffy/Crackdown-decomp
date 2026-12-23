// z:\rtw\depts\prog\libraries\shared\performancescaler\cScalerManager.cpp (part: INI loader only so far)
#include <string>
#include <vector>
#include "fundamental/cParser.h"

extern int sub_82AB9D98(const wchar_t* a, const wchar_t* b);   // wide-string compare (Version header check)
extern void sub_82552480(char* pVector, void* pPtr);            // std::vector<...>::push_back
extern void* Linear_8247BE18(void* pNew, void* pDef);           // cScaler copy-construct from a parsed definition

struct sScalerDef
{
    char m_Head[0x10];          // filled by cScalerManager_ParseScalerDef_8247BE80
    std::wstring m_Name;
};
extern void cScalerManager_ParseScalerDef_8247BE80(Fun_Runtime::cParser* pParser, sScalerDef* pDef);

// retail 8247C6A0 (PROVISIONAL name): parses "Version <n>" then "Number_Scalers <n> {" and one scaler definition each,
// appending them to the manager's vector (this+0x10..). Returns 0 unless the version is 6.
int cScalerManager_ParseScalers(char* pThis, Fun_Runtime::cParser* pParser)
{
    if (sub_82AB9D98(L"Version", *(const wchar_t**)((char*)pParser + 0x70)) == 0)
    {
        pParser->Have(L"Version");
        pParser->Have(L"=");
        pParser->HaveInt32((int*)(pThis + 0x10));
    }
    if (*(int*)(pThis + 0x10) != 6)
        return 0;

    int nScalers;
    pParser->Have(L"Number_Scalers");
    pParser->Have(L"=");
    pParser->HaveInt32(&nScalers);
    pParser->Have(L"{");
    for (int n = nScalers; n > 0; --n)
    {
        sScalerDef def;
        cScalerManager_ParseScalerDef_8247BE80(pParser, &def);
        void* pNew = new((eMemType)35, __FILE__, 0x71) char[0x2c];
        if (pNew)
            pNew = Linear_8247BE18(pNew, &def);
        sub_82552480(pThis, &pNew);
    }
    if (wcscmp(L"}", *(const wchar_t**)((char*)pParser + 0x70)) == 0)
        pParser->NextToken();
    return 1;
}

// retail 8247BE80 (PROVISIONAL name): parses one scaler definition: "Scaler =" <4 ints> [<string name>]
void cScalerManager_ParseScalerDef_8247BE80(Fun_Runtime::cParser* pParser, sScalerDef* pDef)
{
    wchar_t aName[0x100];
    int nA, nB, nC, nD;
    memset(aName, 0, sizeof(aName));
    pParser->Have(L"Scaler");
    pParser->Have(L"=");
    pParser->HaveInt32(&nA);
    pParser->HaveInt32(&nB);
    pParser->HaveInt32(&nC);
    pParser->HaveInt32(&nD);
    if (pParser->IsString(aName, 0xFF))
        pParser->NextToken();
    *(int*)(pDef->m_Head + 0) = nA;
    *(int*)(pDef->m_Head + 4) = nB;
    *(int*)(pDef->m_Head + 8) = nC;
    *(int*)(pDef->m_Head + 12) = nD;
    pDef->m_Name.assign(std::wstring(aName));
}

struct sScalerEntry;
extern void cPerformanceScaler_AddEntry_8247C270(std::vector<sScalerEntry*>* pList, int a, int b, int c, int d, const std::string& rName);

// retail 8247B8C0 (PROVISIONAL name): fills the manager's list (this+8) with the built-in default scalers
void cScalerManager_AddDefaultScalers_8247B8C0(char* pThis)
{
    std::vector<sScalerEntry*>* pList = (std::vector<sScalerEntry*>*)(pThis + 8);
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 40, 150, 1, std::string("Max Population Chars (0 => min; 150 => max)"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 5, 100, 1, std::string("Max Vehicles Spawned Per Tick"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 30, 32, 1, std::string("Max Population Vehicles (0 => min; 32 => max)"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 5, 100, 1, std::string("Max Pedestrians Spawned Per Tick"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 40, 100, 2, std::string("Props Spawned"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 2, 100, 1, std::string("Max Deferred Spawns Per Tick"));
    cPerformanceScaler_AddEntry_8247C270(pList, 2, 6000, 8000, 50, std::string("Far Clip"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 300, 2000, 5, std::string("Default LOD1"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 400, 2000, 5, std::string("Default LOD2"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 500, 2000, 5, std::string("Default LOD3"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 300, 2000, 5, std::string("Environment LOD1"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 400, 2000, 5, std::string("Environment LOD2"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 500, 2000, 5, std::string("Environment LOD3"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 50, 2000, 5, std::string("Vehicle LOD1"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 70, 2000, 5, std::string("Vehicle LOD2"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 100, 2000, 5, std::string("Vehicle LOD3"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 50, 2000, 5, std::string("Character LOD1"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 70, 2000, 5, std::string("Character LOD2"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 100, 2000, 5, std::string("Character LOD3"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 50, 2000, 5, std::string("Props LOD1"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 70, 2000, 5, std::string("Props LOD2"));
    cPerformanceScaler_AddEntry_8247C270(pList, 0, 100, 2000, 5, std::string("Props LOD3"));
}

extern void* sub_8270FD48(void* pEvt, const char* pName, int a);
extern void sub_827102D0(char* pThis, void* pEvt, int flags);
extern void sub_8247C158(char* pList);
extern void cScalerManager_AddDefaultScalers_8247B8C0(char* pThis);
extern void GDb_ConsoleOutput(const wchar_t* p);

// retail 8247B5A0 (PROVISIONAL name): constructor. Registers for iMsgBeginPlay, loads D:\PerformanceScaler.ini and
// falls back to the default scalers when the file is missing or its version is wrong.
char* cScalerManager_Ctor_8247B5A0(char* pThis)
{
    char* pList = pThis + 8;
    *(int*)(pThis + 4) = 1;
    *(int*)(pList + 4) = 0;
    *(int*)(pList + 8) = 0;
    *(int*)(pList + 0xC) = 0;
    pThis[0x1D] = 0;
    void* pEvt = (void*)0x8307100C;   // iMsgBeginPlay event id
    sub_8270FD48(pEvt, "iMsgBeginPlay", 0);
    if (*(int*)pEvt != *(int*)0x831A4BD8)
        sub_827102D0(pThis, pEvt, -0x8000);
    sub_8247C158(pList);
    pThis[0x1C] = 0;
    GDb_ConsoleOutput(L"Loading Performance Scalers");
    std::wstring ini(L"D:\\PerformanceScaler.ini");
    Fun_Runtime::cParser parser;
    unsigned char ok = 0;
    if (parser.Init(ini.c_str()))
        ok = (unsigned char)cScalerManager_ParseScalers(pList, &parser);
    if (!ok)
        cScalerManager_AddDefaultScalers_8247B8C0(pThis);
    return pThis;
}
