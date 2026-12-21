// Lazily created XL singleton accessors (static-local style guard). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"
#include <map>
#include <new>

extern void* sub_821FA5C0(void* pThis);
extern void* sub_8242BDA0(void* pThis);
extern void* sub_8242FF00(void* pThis);
extern void* sub_82434358(void* pThis);
extern void* sub_82437E70(void* pThis, int arg);

// retail 821FA3D8
void* XL_SingletonInstance_821FA3D8()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x15b4]) ? sub_821FA5C0(pMem) : 0;
    return s_pInstance;
}

// retail 82459180
void* XL_SingletonInstance_82459180()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x20]) ? sub_8242BDA0(pMem) : 0;
    return s_pInstance;
}

// retail 82459218
void* XL_SingletonInstance_82459218()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x60]) ? sub_8242FF00(pMem) : 0;
    return s_pInstance;
}

// retail 82459340
void* XL_SingletonInstance_82459340()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x28]) ? sub_82434358(pMem) : 0;
    return s_pInstance;
}

// retail 82690A50
void* XL_SingletonInstance_82690A50()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x9c]) ? sub_82437E70(pMem, 1) : 0;
    return s_pInstance;
}

extern char Vtbl_820E5958[];
extern void sub_824593D8(); // retail 824593D8 (Live::cSingleton<>::Instance)
extern void sub_824594D0(); // retail 824594D0
extern void sub_82458B88(); // retail 82458B88
extern void sub_82459568(); // retail 82459568
extern void sub_8243F4F0(); // retail 8243F4F0

static __forceinline void* XL_Build_8232EE68()
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[4];
    if (pMem == 0)
        return 0;
    *(char**)pMem = Vtbl_820E5958;
    sub_824593D8();
    sub_824594D0();
    sub_82458B88();
    sub_82459568();
    sub_8243F4F0();
    return pMem;
}

// retail 8232EE68
void* XL_SingletonInstance_8232EE68()
{
    static void* s_pInstance = XL_Build_8232EE68();
    return s_pInstance;
}

#define XL_SINGLETON_FILE "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h"

extern char Vtbl_820AC948[];
extern char Vtbl_820ACE28[];
extern char Vtbl_820ACE2C[];
extern void sub_823782A8(void* pThis);  // retail 823782A8 (cRandGen::cRandGen)
extern void sub_824240D8(void* pThis);  // retail 824240D8

static __forceinline void* XL_Build_82457E00()
{
    void* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[0xC];
    if (pMem == 0)
        return 0;
    sub_823782A8((char*)pMem + 4);
    *(char**)pMem = Vtbl_820AC948;
    return pMem;
}

// retail 82457E00
void* XL_SingletonInstance_82457E00()
{
    static void* s_pInstance = XL_Build_82457E00();
    return s_pInstance;
}

// inlined std::_Tree head allocation: links point at the head, black, nil
static __forceinline void XL_InitTreeHead(char* pTree, void* pHead, int nNil)
{
    char* p = (char*)pHead;
    if (p != 0)
        *(int*)p = 0;
    if (p + 4 != 0)
        *(int*)(p + 4) = 0;
    if (p + 8 != 0)
        *(int*)(p + 8) = 0;
    p[nNil] = 0;
    p[nNil - 1] = 1;
    *(char**)(pTree + 4) = p;
    p[nNil] = 1;
    *(char**)(*(char**)(pTree + 4) + 4) = *(char**)(pTree + 4);
    **(char***)(pTree + 4) = *(char**)(pTree + 4);
    *(char**)(*(char**)(pTree + 4) + 8) = *(char**)(pTree + 4);
    *(int*)(pTree + 8) = 0;
}

extern char Vtbl_820AC9E4[];
extern void* cAllocator_Allocate_82456FF0(void* pAlloc, int nCount);

static __forceinline void* XL_Build_82458858()
{
    char* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[0x10];
    if (pMem == 0)
        return 0;
    *(char**)pMem = Vtbl_820AC9E4;
    XL_InitTreeHead(pMem + 4, cAllocator_Allocate_82456FF0(pMem + 5, 1), 0x59);
    return pMem;
}

// retail 82458858
void* XL_SingletonInstance_82458858()
{
    static void* s_pInstance = XL_Build_82458858();
    return s_pInstance;
}

static __forceinline void* XL_Build_82458CB8()
{
    void* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[8];
    if (pMem == 0)
        return 0;
    ((char*)pMem)[4] = 0;
    *(char**)pMem = Vtbl_820E5958;
    return pMem;
}

// retail 82458CB8
void* XL_SingletonInstance_82458CB8()
{
    static void* s_pInstance = XL_Build_82458CB8();
    return s_pInstance;
}

extern void sub_8243C318(void* pThis);   // retail 8243C318 (Live::cUpdate::cUpdate)
extern char Vtbl_820ACB70[];
extern char Vtbl_820ACB74[];
extern char Vtbl_820ACB50[];
extern char Vtbl_820ACB58[];
extern char Vtbl_820ACB60[];
extern char Vtbl_820ACE50[];

static __forceinline void* XL_Build_82458F58()
{
    char* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[0x88];
    if (pMem == 0)
        return 0;
    *(char**)pMem = Vtbl_820E5958;
    sub_8243C318(pMem + 4);
    *(char**)pMem = Vtbl_820ACB70;
    *(char**)(pMem + 4) = Vtbl_820ACB74;
    *(int*)(pMem + 0x10) = 0;
    *(int*)(pMem + 0x14) = 0;
    *(int*)(pMem + 0x18) = 0;
    *(int*)(pMem + 0x1C) = 0;
    *(char**)(pMem + 0x28) = Vtbl_820ACE50;
    *(int*)(pMem + 0x2C) = 0;
    *(char**)(pMem + 0x34) = Vtbl_820ACB50;
    *(int*)(pMem + 0x38) = 0;
    *(int*)(pMem + 0x54) = 0;
    *(int*)(pMem + 0x58) = 0;
    *(int*)(pMem + 0x5C) = 0;
    *(int*)(pMem + 0x64) = 0;
    pMem[0x40] = 0;
    pMem[0x41] = 0;
    pMem[0x60] = 0;
    *(int*)(pMem + 0x84) = 0;
    *(int*)(pMem + 8) = 0;
    return pMem;
}

// retail 82458F58
void* XL_SingletonInstance_82458F58()
{
    static void* s_pInstance = XL_Build_82458F58();
    return s_pInstance;
}

static __forceinline void* XL_Build_82459078()
{
    char* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[0x70];
    if (pMem == 0)
        return 0;
    sub_8243C318(pMem);
    *(char**)(pMem + 4) = Vtbl_820E5958;
    *(char**)pMem = Vtbl_820ACB58;
    *(char**)(pMem + 4) = Vtbl_820ACB60;
    *(int*)(pMem + 0x10) = 0;
    *(int*)(pMem + 0x14) = 0;
    *(int*)(pMem + 0x18) = 0;
    *(int*)(pMem + 0x1C) = 0;
    *(char**)(pMem + 0x30) = Vtbl_820ACE50;
    *(int*)(pMem + 0x34) = 0;
    *(int*)(pMem + 0x38) = 0;
    *(int*)(pMem + 0x3C) = 0;
    *(int*)(pMem + 0x40) = 0;
    *(int*)(pMem + 8) = 0;
    return pMem;
}

// retail 82459078
void* XL_SingletonInstance_82459078()
{
    static void* s_pInstance = XL_Build_82459078();
    return s_pInstance;
}

static __forceinline void* XL_Build_82459848()
{
    void* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[0x108];
    if (pMem == 0)
        return 0;
    *(char**)pMem = Vtbl_820E5958;
    sub_824240D8((char*)pMem + 4);
    *(char**)pMem = Vtbl_820ACE28;
    ((char**)pMem)[1] = Vtbl_820ACE2C;
    return pMem;
}

// retail 82459848
void* XL_SingletonInstance_82459848()
{
    static void* s_pInstance = XL_Build_82459848();
    return s_pInstance;
}

extern char Vtbl_820ACE44[];
extern char Vtbl_820ACE48[];
extern void* cAllocator_Allocate_82456670(void* pAlloc, int nCount);

static __forceinline void* XL_Build_82459910()
{
    char* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[0x14];
    if (pMem == 0)
        return 0;
    *(char**)pMem = Vtbl_820E5958;
    sub_8243C318(pMem + 4);
    *(char**)pMem = Vtbl_820ACE44;
    *(char**)(pMem + 4) = Vtbl_820ACE48;
    XL_InitTreeHead(pMem + 8, cAllocator_Allocate_82456670(pMem + 9, 1), 0x61);
    return pMem;
}

// retail 82459910
void* XL_SingletonInstance_82459910()
{
    static void* s_pInstance = XL_Build_82459910();
    return s_pInstance;
}

extern void* sub_824189A0(void* pThis, int nArg); // retail 824189A0 (Live::cPreferenceManager ctor)

static __forceinline void* XL_Build_82459AD0()
{
    void* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[0x2C];
    if (pMem == 0)
        return 0;
    return sub_824189A0(pMem, 1);
}

// retail 82459AD0
void* XL_SingletonInstance_82459AD0()
{
    static void* s_pInstance = XL_Build_82459AD0();
    return s_pInstance;
}

static __forceinline void* XL_Build_82459BD8()
{
    void* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[8];
    if (pMem == 0)
        return 0;
    ((char*)pMem)[4] = 0;
    *(char**)pMem = Vtbl_820E5958;
    return pMem;
}

// retail 82459BD8
void* XL_SingletonInstance_82459BD8()
{
    static void* s_pInstance = XL_Build_82459BD8();
    return s_pInstance;
}

extern char Vtbl_820ACA24[];
extern char Vtbl_820ACA18[];
extern char Vtbl_820ACA1C[];
extern char Vtbl_820ACA2C[];
extern void sub_8243C318(void* pThis);
extern int sub_82744568(int n); // retail 82744568 (import thunk)

// retail 82693218 (object size 0x90, virtual-base layout)
static __forceinline void* XL_Build_82693218()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x90];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[1] = Vtbl_820ACA24;
    sub_8243C318(pMem + 0x23);
    ((void**)pMem)[0] = Vtbl_820ACA18;
    int off = *(int*)((char*)((void**)pMem)[1] + 4);
    *(void**)((char*)pMem + off + 4) = Vtbl_820ACA1C;
    *(int*)((char*)pMem + off) = off - 0x88;
    ((void**)pMem)[0x19] = Vtbl_820ACA2C;
    pMem[0x1B] = 0;
    pMem[0x1C] = 0;
    pMem[0x1D] = 0;
    pMem[0x1F] = 0;
    pMem[0x20] = 0;
    pMem[0x21] = 0;
    *((char*)pMem + 9) = 0;
    *(char*)(pMem + 2) = 0;
    pMem[0x18] = sub_82744568(2);
    return pMem;
}

void* XL_SingletonInstance_82693218()
{
    static void* s_pInstance = XL_Build_82693218();
    return s_pInstance;
}

extern char Vtbl_820E5958[];
extern char Vtbl_820ACA34[];
extern char Vtbl_820ACA38[];
extern char Vtbl_820AC9D8[];

// retail 82693340 (object size 0x70)
static __forceinline void* XL_Build_82693340()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Live/Utility/XL_U_cSingleton.h", 0x2f) char[0x70];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[0] = Vtbl_820E5958;
    sub_8243C318(pMem + 1);
    ((void**)pMem)[0] = Vtbl_820ACA34;
    ((void**)pMem)[1] = Vtbl_820ACA38;
    pMem[4] = 0;
    pMem[5] = 0;
    pMem[6] = 0;
    pMem[7] = 0;
    ((void**)pMem)[0x13] = Vtbl_820AC9D8;
    pMem[0x15] = 0;
    pMem[0x16] = 0;
    pMem[0x17] = 0;
    pMem[0x19] = 0;
    pMem[0x1A] = 0;
    pMem[0x1B] = 0;
    pMem[8] = 0;
    pMem[2] = 0;
    return pMem;
}

void* XL_SingletonInstance_82693340()
{
    static void* s_pInstance = XL_Build_82693340();
    return s_pInstance;
}

extern char Vtbl_820AC98C[];
extern char Vtbl_820AC994[];

static __forceinline void* XL_Build_8252D9E0()
{
    char* pMem = new((eMemType)0x34, XL_SINGLETON_FILE, 0x2f) char[0x40];
    if (pMem == 0)
        return 0;
    sub_8243C318(pMem);
    *(char**)(pMem + 4) = Vtbl_820E5958;
    *(char**)pMem = Vtbl_820AC98C;
    *(char**)(pMem + 4) = Vtbl_820AC994;
    *(int*)(pMem + 0xc) = 0;
    *(int*)(pMem + 0x10) = 0;
    *(int*)(pMem + 0x14) = 0;
    pMem[0x18] = 0;
    new (pMem + 0x1c) std::map<int, int>; // PROVISIONAL: element types unknown
    new (pMem + 0x28) std::map<int, int>; // PROVISIONAL: element types unknown
    pMem[0x34] = 0;
    return pMem;
}

// retail 8252D9E0
void* XL_SingletonInstance_8252D9E0()
{
    static void* s_pInstance = XL_Build_8252D9E0();
    return s_pInstance;
}
