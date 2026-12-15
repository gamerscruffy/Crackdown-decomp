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
