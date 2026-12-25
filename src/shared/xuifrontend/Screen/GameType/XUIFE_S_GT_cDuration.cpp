// XUIFE_S_GT_cDuration.cpp - game type duration screen
#include <stddef.h>
#include <xtl.h>
#include <xui.h>
#include <string>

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

extern char Glob_820E74E8[];
extern char Glob_820E61E8[];
extern char Glob_820E74A4[];
extern char Glob_820E74AC[];
extern char Glob_820E74D8[];
extern char Glob_820E74E0[];
extern int g_n82DE44A8;                                        // retail 82DE44A8, instance counter
extern void sub_82627528(void* pThis, int a, int b, int nZero); // retail 82627528 (base constructor)
extern char* XUIFE_SingletonInstance_826938D8();
extern void* XUIFE_SingletonInstance_82692260();
extern void* sub_82695410(void* pThis, HXUIOBJ hObj);
extern void sub_82692990(void* pObj, int nId);
extern void* Linear_826270D8(void* pMem, int nArg);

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

// 0x8265A210  PROVISIONAL name: constructor (virtual base at +4); sets the "Title" child's text id to 0x1A3 and holds a ref-counted 0x7C-byte helper at +0x98
void* cDuration_Ctor_8265A210(char* pThis, int nArg1, int nArg2)
{
    char* pObj = 0;
    *(void**)(pThis + 4) = Glob_820E74E8;
    *(void**)(pThis + 0xA0) = Glob_820E61E8;
    *(int*)(pThis + 0xA4) = 0;
    ++g_n82DE44A8;
    sub_82627528(pThis, nArg1, nArg2, 0);
    *(void**)pThis = Glob_820E74A4;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E74AC;
    *(int*)(pThis + 0x8C) = 0;
    *(int*)(pThis + 0x90) = 0;
    *(int*)(pThis + 0x94) = 0;
    *(void**)pThis = Glob_820E74D8;
    *(void**)(pThis + *(int*)(*(int*)(pThis + 4) + 4) + 4) = Glob_820E74E0;
    *(void**)(pThis + 0x98) = Vtbl_820E681C;
    *(int*)(pThis + 0x9C) = 0;
    char* pSingleton = XUIFE_SingletonInstance_826938D8();
    pSingleton[0x24] = 0;
    typedef void (*tBuild)(void*, void*);
    (*(tBuild**)pThis)[1](pThis, pThis + 0x88);
    char** pIt = *(char***)(pThis + 0x8C);
    if (pIt != *(char***)(pThis + 0x90))
    {
        typedef void (*tSlot3)(void*, void*);
        do
        {
            void* pChild = pIt[1];
            (*(tSlot3**)pChild)[3](pChild, *(void**)(pThis + 0x84));
            pIt += 2;
        } while (pIt != *(char***)(pThis + 0x90));
    }
    HXUIOBJ hChild = 0;
    void* pTitle;
    {
        std::wstring sName(L"Title");
        XuiElementGetChildById(*(HXUIOBJ*)(*(char**)(pThis + 0x84) + 4), sName.c_str(), &hChild);
        pTitle = sub_82695410(XUIFE_SingletonInstance_82692260(), hChild);
    }
    sub_82692990(pTitle, 0x1A3);
    char* pMem = (char*)sub_82381650(0x7C, 0x34, Glob_820E3F90, 0x29);
    if (pMem)
        pObj = (char*)Linear_826270D8(pMem, nArg2);
    sub_82695300(pThis + 0x98);
    *(char**)(pThis + 0x9C) = pObj;
    if (pObj)
        *(int*)(pObj + 4) = *(int*)(pObj + 4) + 1;
    return pThis;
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
