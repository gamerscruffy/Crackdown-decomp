// Lazily created XUIFE singleton accessors (static-local style guard). PROVISIONAL names; owner classes unidentified.
#include "fundamental/Memory.h"

extern void* sub_8261B780(void* pThis);
extern void* sub_82652820(void* pThis, int arg);
extern void* sub_826511B0(void* pThis, int arg);
extern void* sub_8264F918(void* pThis, int arg);
extern void* sub_8266EE98(void* pThis, int arg);
extern void* sub_8266D9E8(void* pThis, int arg);
extern void* sub_82612AA8(void* pThis);
extern void* sub_82645460(void* pThis);
extern void* sub_82660238(void* pThis, int arg);
extern void* sub_826608E8(void* pThis, int arg);
extern void* sub_8265CB90(void* pThis, int arg);
extern void* sub_8266C658(void* pThis, int arg);

// retail 82282BA0
void* XUIFE_SingletonInstance_82282BA0()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x98]) ? sub_8261B780(pMem) : 0;
    return s_pInstance;
}

// retail 8232EB70
void* XUIFE_SingletonInstance_8232EB70()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x80]) ? sub_82652820(pMem, 1) : 0;
    return s_pInstance;
}

// retail 8232EC10
void* XUIFE_SingletonInstance_8232EC10()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x7c]) ? sub_826511B0(pMem, 1) : 0;
    return s_pInstance;
}

// retail 8232ECB0
void* XUIFE_SingletonInstance_8232ECB0()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x78]) ? sub_8264F918(pMem, 1) : 0;
    return s_pInstance;
}

// retail 82390910
void* XUIFE_SingletonInstance_82390910()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x18]) ? sub_8266EE98(pMem, 1) : 0;
    return s_pInstance;
}

// retail 823C6640
void* XUIFE_SingletonInstance_823C6640()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0xfc]) ? sub_8266D9E8(pMem, 1) : 0;
    return s_pInstance;
}

// retail 824700E8
void* XUIFE_SingletonInstance_824700E8()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x64]) ? sub_82612AA8(pMem) : 0;
    return s_pInstance;
}

// retail 8250E0D8
void* XUIFE_SingletonInstance_8250E0D8()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x28]) ? sub_82645460(pMem) : 0;
    return s_pInstance;
}

// retail 8268C930
void* XUIFE_SingletonInstance_8268C930()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0xa8]) ? sub_82660238(pMem, 1) : 0;
    return s_pInstance;
}

// retail 8268CA00
void* XUIFE_SingletonInstance_8268CA00()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x60]) ? sub_826608E8(pMem, 1) : 0;
    return s_pInstance;
}

// retail 8268D5D0
void* XUIFE_SingletonInstance_8268D5D0()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x70]) ? sub_8265CB90(pMem, 1) : 0;
    return s_pInstance;
}

// retail 8268D880
void* XUIFE_SingletonInstance_8268D880()
{
    void* pMem;
    static void* s_pInstance = (pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0xe4]) ? sub_8266C658(pMem, 1) : 0;
    return s_pInstance;
}
