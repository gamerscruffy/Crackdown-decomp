// Lazily created XL singleton accessors (static-local style guard). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"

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
