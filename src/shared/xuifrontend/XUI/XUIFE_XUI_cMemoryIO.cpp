// z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cMemoryIO.cpp (raw-offset pass; class not modelled)
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E6DD8[]; // vtable (retail address)
extern void sub_8261F010(void* pThis, void* pPath);
extern bool sub_82621F98(void* pThis, std::wstring& sOut, std::wstring sPath);
extern void* g_p82DE0E94;    // retail 82DE0E94, default IO handler

// retail 82621860: PROVISIONAL name; XUI IO open: wraps the resolved path in a 0x34-byte ref-counted stream
int XUIFE_XUI_cMemoryIO_Open_82621860(char* pThis, const wchar_t* szPath, char** ppOut)
{
    std::wstring sResolved;
    if (!sub_82621F98(pThis, sResolved, std::wstring(szPath)))
        {
        void* pFallback = g_p82DE0E94;
        return (*(int (**)(void*, const wchar_t*, char**))(*(char**)pFallback + 0x14))(pFallback, szPath, ppOut);
    }
    char* pStream = 0;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cMemoryIO.cpp", 0x200) char[0x34];
    if (pMem != 0)
    {
        *(void**)pMem = Glob_820E6DD8;
        sub_8261F010(pMem + 0xC, &sResolved);
        *(char**)(pMem + 4) = pThis;
        (*(void (**)(char*))(*(char**)pThis))(pThis);
        *(int*)(pMem + 8) = 1;
        pStream = pMem;
    }
    *ppOut = pStream;
    return 0;
}
