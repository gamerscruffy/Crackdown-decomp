// z:\rtw\depts\prog\libraries\shared\performancescaler\cScalerManager.cpp (part: INI loader only so far)
#include <string>
#include "fundamental/cParser.h"

extern int sub_82AB9D98(const wchar_t* a, const wchar_t* b);   // wide-string compare (Version header check)
extern void sub_82552480(char* pVector, void* pPtr);            // std::vector<...>::push_back
extern void* Linear_8247BE18(void* pNew, void* pDef);           // cScaler copy-construct from a parsed definition

struct sScalerDef
{
    char m_Head[0x10];          // filled by sub_8247BE80
    std::wstring m_Name;
};
extern void sub_8247BE80(Fun_Runtime::cParser* pParser, sScalerDef* pDef);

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
        sub_8247BE80(pParser, &def);
        void* pNew = new((eMemType)35, __FILE__, 0x71) char[0x2c];
        if (pNew)
            pNew = Linear_8247BE18(pNew, &def);
        sub_82552480(pThis, &pNew);
    }
    if (wcscmp(L"}", *(const wchar_t**)((char*)pParser + 0x70)) == 0)
        pParser->NextToken();
    return 1;
}
