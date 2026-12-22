// z:\rtw\depts\prog\libraries\shared\rwstudio\game_framework\source\framework\core\resourcemanager\CResource.h
#include <string.h>
#include "fundamental/Memory.h"

extern void* sub_82380E50(unsigned nSize, int a, int nType, int b, int c, const char* pFile, int nLine); // FunMalloc

static const char s_CResourceFile[] =
    "z:\\rtw\\depts\\prog\\libraries\\shared\\rwstudio\\game_framework\\source\\framework\\core\\resourcemanager\\CResource.h"; // 820EC488

// PROVISIONAL name: frees the string at +0x10, then stores a heap copy of pStr (null when empty). retail 82711EC8
void CResource_SetString_82711EC8(char* pThis, const char* pStr)
{
    char*& rpBuf = *(char**)(pThis + 0x10);
    if (rpBuf != 0)
    {
        Fun_Runtime::cMemoryBlock blk(rpBuf, Fun_Runtime::eMemCtorType_None);
        blk.Deallocate();
        rpBuf = 0;
    }
    if (pStr != 0 && strlen(pStr) != 0)
    {
        unsigned n = (unsigned)strlen(pStr);
        char* p = (char*)sub_82380E50(n + 1, 0, 0x23, 0, 0, s_CResourceFile, 0xAD);
        rpBuf = p;
        memcpy(p, pStr, n);
        p[n] = 0;
        return;
    }
    rpBuf = 0;
}

// PROVISIONAL name: twin of the above with a different source line. retail 82711FC0
void CResource_SetString_82711FC0(char* pThis, const char* pStr)
{
    char*& rpBuf = *(char**)(pThis + 0x10);
    if (rpBuf != 0)
    {
        Fun_Runtime::cMemoryBlock blk(rpBuf, Fun_Runtime::eMemCtorType_None);
        blk.Deallocate();
        rpBuf = 0;
    }
    if (pStr != 0 && strlen(pStr) != 0)
    {
        unsigned n = (unsigned)strlen(pStr);
        char* p = (char*)sub_82380E50(n + 1, 0, 0x23, 0, 0, s_CResourceFile, 0xC6);
        rpBuf = p;
        memcpy(p, pStr, n);
        p[n] = 0;
        return;
    }
    rpBuf = 0;
}
