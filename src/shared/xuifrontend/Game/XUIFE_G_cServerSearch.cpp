// \Rtw\Depts\Prog\Libraries\Shared\XUIFrontend\Game\XUIFE_G_cServerSearch.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E761C[]; // vtables (retail addresses)
extern char Glob_820ACE24[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern void sub_8243C318(void* pThis);                     // retail 8243C318 (Live::cUpdate::cUpdate), declared only
extern char VbTable_820ACFE8[], Vtbl_820ACE6C[], Vtbl_820ACE70[];

// retail 824213B0 - PROVISIONAL name: constructor of the server search operation (virtual base at +8, cUpdate at +0x6C)
void* sub_824213B0(void* pMem, __int64 nId, __int64 nKey, int a)
{
    char* p = (char*)pMem;
    *(char**)(p + 8) = VbTable_820ACFE8;
    sub_8243C318(p + 0x6C);
    int* pVbTable = *(int**)(p + 8);
    *(int*)(p + 4) = 0;
    *(char**)p = Vtbl_820ACE6C;
    *(char**)(p + pVbTable[1] + 8) = Vtbl_820ACE70;
    int nOffset = (*(int**)(p + 8))[1];
    *(int*)(p + nOffset + 4) = nOffset - 0x64;
    *(int*)(p + 0x4C) = 0;
    *(int*)(p + 0x50) = 0;
    *(int*)(p + 0x54) = 0;
    *(int*)(p + 0x24) = 0;
    *(int*)(p + 0x20) = 0;
    *(int*)(p + 0x5C) = 0;
    *(__int64*)(p + 0x60) = 0;
    *(__int64*)(p + 0x10) = nId;
    *(__int64*)(p + 0x18) = nKey;
    return p;
}
extern void sub_8245B9B8(void* pThis);

// shared body of both constructors: copies the 8-byte id and key, then creates the ref-counted 0x70-byte request
#define XUIFE_G_CSERVERSEARCH_CTOR(NAME, IDOFF, KEYOFF, LINE)                                                        \
    char* NAME(char* pThis, const char* pSrc)                                                                        \
    {                                                                                                                \
        char* pObj = 0;                                                                                              \
        char* pRef = pThis + 0x18;                                                                                   \
        *(void**)pThis = Glob_820E761C;                                                                              \
        *(int*)(pThis + 4) = 0;                                                                                      \
        *(int*)(pRef + 4) = 0;                                                                                       \
        *(void**)pRef = Glob_820ACE24;                                                                               \
        *(void**)(pThis + 0x5C) = Glob_820ACE24;                                                                     \
        *(int*)(pThis + 0x60) = 0;                                                                                   \
        ++g_n82DE44A8;                                                                                               \
        for (int i = 0; i < 8; ++i)                                                                                  \
            pThis[8 + i] = pSrc[IDOFF + i];                                                                          \
        *(__int64*)(pThis + 0x10) = *(const __int64*)(pSrc + KEYOFF);                                                \
        char* pMem = new ((eMemType)52,                                                                              \
            "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend\\Game\\XUIFE_G_cServerSearch.cpp", LINE) char[0x70]; \
        if (pMem != 0)                                                                                               \
            pObj = (char*)sub_824213B0(pMem, *(__int64*)(pThis + 8), *(__int64*)(pThis + 0x10), 1);                  \
        sub_8245B9B8(pRef);                                                                                          \
        *(char**)(pRef + 4) = pObj;                                                                                  \
        if (pObj != 0)                                                                                               \
            ++*(int*)(pObj + 4);                                                                                     \
        return pThis;                                                                                                \
    }

// retail 8269D758: PROVISIONAL name; constructor from a search result (id at +0x22, key at +6)
XUIFE_G_CSERVERSEARCH_CTOR(XUIFE_G_cServerSearch_ConstructFromResult_8269D758, 0x22, 6, 0x224)

// retail 8269D848: PROVISIONAL name; constructor from an invite (id at +0x14, key at +8)
XUIFE_G_CSERVERSEARCH_CTOR(XUIFE_G_cServerSearch_ConstructFromInvite_8269D848, 0x14, 8, 0x22B)
