// XUIFE_S_GT_cDuration.cpp - game type duration screen
#include <stddef.h>

extern void* sub_82381650(unsigned size, unsigned align, const char* file, unsigned line); // operator_new
extern void sub_8213BF98(void* pStr, const void* pLiteral);   // std::string ctor
extern void sub_8213BFF8(void* pStr, int bFree, int nZero);   // std::string::_Tidy
extern void sub_826939A8(void* pThis, void* pName, int nId);
extern void sub_826804D0(void* pThis, void* pRef);
extern void sub_82695300(void* pRef);
extern char Vtbl_820E74F0[];
extern char Vtbl_820E681C[];
extern char Glob_820E3F90[];
extern char Glob_820E3FE8[];
extern char Glob_820E3FF8[];

struct RefHolder { void* vtbl; char* ptr; };

namespace XUIFE { namespace S { namespace GT {

static char* MakeItem(void* pName, const void* pLiteral, int nId, int nValue, unsigned nLine)
{
    char* p = (char*)sub_82381650(0x48, 0x34, Glob_820E3F90, nLine);
    if (p) {
        sub_8213BF98(pName, pLiteral);
        sub_826939A8(p, pName, nId);
        *(void**)p = Vtbl_820E74F0;
        *(int*)(p + 0x44) = nValue;
    }
    return p;
}

// 0x8265A4E8  PROVISIONAL name: adds the Career/Sports duration items to the list
void cDuration_AddItems_8265A4E8(void* unused, char* pList)
{
    char name[0x20];
    RefHolder ref;

    char* p = MakeItem(name, Glob_820E3FE8, 0x1A5, 0, 0x32);
    ref.vtbl = Vtbl_820E681C;
    ref.ptr = p;
    if (p) *(int*)(p + 4) = *(int*)(p + 4) + 1;
    sub_826804D0(pList, &ref);
    ref.vtbl = Vtbl_820E681C;
    sub_82695300(&ref);
    if (p) sub_8213BFF8(name, 1, 0);

    p = MakeItem(name, Glob_820E3FF8, 0x1A6, 1, 0x33);
    ref.vtbl = Vtbl_820E681C;
    ref.ptr = p;
    if (p) *(int*)(p + 4) = *(int*)(p + 4) + 1;
    sub_826804D0(pList, &ref);
    ref.vtbl = Vtbl_820E681C;
    sub_82695300(&ref);
    if (p) sub_8213BFF8(name, 1, 0);
}

}}}
