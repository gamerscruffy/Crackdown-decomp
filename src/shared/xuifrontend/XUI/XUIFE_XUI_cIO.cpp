// z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cIO.cpp (raw-offset pass; class not modelled)
#include <string>
#include "fundamental/Memory.h"

extern char Glob_820E6DD8[]; // vtable (retail address)
extern void sub_8261F010(void* pThis, void* pPath);
extern bool sub_8261FC80(void* pThis, std::wstring& sOut, std::wstring sPath);

// retail 8261F4F8: PROVISIONAL name; XUI IO open: wraps the resolved path in a 0x34-byte ref-counted stream
int XUIFE_XUI_cIO_Open_8261F4F8(char* pThis, const wchar_t* szPath, char** ppOut)
{
    std::wstring sResolved;
    if (!sub_8261FC80(pThis, sResolved, std::wstring(szPath)))
        {
        return (int)0x8030000D;
    }
    char* pStream = 0;
    char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cIO.cpp", 0x1DC) char[0x34];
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

extern void Dtor_82621080(void* pThis); // retail 82621080 (destroys the path member at +0xC)

// retail 826232B8 - PROVISIONAL name: deleting destructor of the 0x34-byte stream object built by XUIFE_XUI_cIO_Open_8261F4F8
// (vtable 820E6DD8): calls slot 1 of the owning cIO at +4, destroys the path at +0xC, frees the block when bit 0 of nFlags is set.
void* DeletingDtor_826232B8(char* pThis, unsigned int nFlags)
{
    *(void**)pThis = Glob_820E6DD8;
    char* pIO = *(char**)(pThis + 4);
    (*(void (**)(char*))(*(char**)pIO + 4))(pIO);
    Dtor_82621080(pThis + 0xC);
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}
