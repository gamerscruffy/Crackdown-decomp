// Lazily created XUIFE singleton with an inline constructor (PROVISIONAL names; owner class unidentified).
#include "fundamental/Memory.h"

extern char Vtbl_820E61E8[];
extern char Vtbl_820E6CA0[];
extern char Vtbl_820E6CA4[];

int g_nXUIFEObjectCount; // 82DE44A8

struct XUIFE_ObjectA
{
    void* m_pVTable;
    void* m_pVTable2;
    unsigned m_Unknown08;
    unsigned m_Unknown0C;
    unsigned m_Unknown10;
    unsigned m_Unknown14;
    unsigned m_Unknown18;

    XUIFE_ObjectA()
    {
        m_pVTable2 = Vtbl_820E61E8;
        g_nXUIFEObjectCount++;
        m_Unknown08 = 0;
        m_pVTable = Vtbl_820E6CA0;
        m_pVTable2 = Vtbl_820E6CA4;
        m_Unknown10 = 0;
        m_Unknown14 = 0;
        m_Unknown18 = 0;
    }
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

// retail 82405DA8
XUIFE_ObjectA* XUIFE_SingletonInstance_82405DA8()
{
    static XUIFE_ObjectA* s_pInstance = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) XUIFE_ObjectA;
    return s_pInstance;
}

extern char Vtbl_820E65E8[];
extern char Vtbl_820E65F0[];
extern void* sub_8266B668(void* pThis); // retail 8266B668, declared only (base constructor, returns this)

// retail 8250E018 (object size 0x188; the vtable stores precede the base constructor call)
void* XUIFE_SingletonInstance_8250E018()
{
    void* pMem;
    static void* s_pInstance;
    static bool s_bInit;
    if (!s_bInit)
    {
        s_bInit = true;
        pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x188];
        if (pMem == 0)
        {
            s_pInstance = 0;
            return 0;
        }
        ((void**)pMem)[0] = Vtbl_820E65E8;
        ((void**)pMem)[1] = Vtbl_820E65F0;
        s_pInstance = sub_8266B668(pMem);
    }
    return s_pInstance;
}

extern char Vtbl_820E6108[];
extern void sub_8260A250(void* pThis, int nArg); // retail 8260A250

static __forceinline void* XUIFE_Build_82282C38()
{
    void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x38];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[0] = Vtbl_820E6108;
    sub_8260A250((char*)pMem + 0x10, 1);
    ((int*)pMem)[2] = 0;
    return pMem;
}

// retail 82282C38 (object size 0x38)
void* XUIFE_SingletonInstance_82282C38()
{
    static void* s_pInstance = XUIFE_Build_82282C38();
    return s_pInstance;
}

extern char Vtbl_820E62D4[];

// retail 8232EAB8 (object size 0x9C)
void* XUIFE_SingletonInstance_8232EAB8()
{
    static void* s_pInstance;
    static bool s_bInit;
    if (!s_bInit)
    {
        s_bInit = true;
        void* pMem = new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x9C];
        if (pMem == 0)
        {
            s_pInstance = 0;
            return 0;
        }
        s_pInstance = pMem;
        ((void**)pMem)[0] = Vtbl_820E62D4;
        ((int*)pMem)[0x24] = 0;
        ((int*)pMem)[3] = 0;
        ((int*)pMem)[0x25] = 0;
        ((int*)pMem)[0x23] = 0;
        ((char*)pMem)[4] = 0;
        return pMem;
    }
    return s_pInstance;
}

// XUIFE_U_cSingleton.h:0x33 instances that only set the vtable (retail 8268xxxx/8269xxxx).
#define XUIFE_SINGLETON_FILE "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h"
#define XUIFE_VTABLE_ONLY_SINGLETON(ADDR, SIZE, VTBL)                                                      \
    extern char Vtbl_##VTBL[];                                                                              \
    static __forceinline void* XUIFE_Build_##ADDR()                                                         \
    {                                                                                                       \
        void* pMem = new((eMemType)0x34, XUIFE_SINGLETON_FILE, 0x33) char[SIZE];                            \
        if (pMem == 0)                                                                                      \
            return 0;                                                                                       \
        ((void**)pMem)[0] = Vtbl_##VTBL;                                                                    \
        return pMem;                                                                                        \
    }                                                                                                       \
    void* XUIFE_SingletonInstance_##ADDR()                                                                  \
    {                                                                                                       \
        static void* s_pInstance = XUIFE_Build_##ADDR();                                                    \
        return s_pInstance;                                                                                 \
    }

XUIFE_VTABLE_ONLY_SINGLETON(8268CAD0, 4, 820E5958)    // retail 8268CAD0
XUIFE_VTABLE_ONLY_SINGLETON(8268CB70, 8, 820E5958)    // retail 8268CB70
XUIFE_VTABLE_ONLY_SINGLETON(8268D168, 8, 820E5958)    // retail 8268D168
XUIFE_VTABLE_ONLY_SINGLETON(8268D318, 8, 820E62D4)    // retail 8268D318
XUIFE_VTABLE_ONLY_SINGLETON(8268D6D0, 4, 820E5958)    // retail 8268D6D0
XUIFE_VTABLE_ONLY_SINGLETON(8268DA10, 0x18, 820E62D4) // retail 8268DA10
XUIFE_VTABLE_ONLY_SINGLETON(8268DC40, 8, 820E5958)    // retail 8268DC40
XUIFE_VTABLE_ONLY_SINGLETON(8268DEF0, 4, 820E5958)    // retail 8268DEF0
XUIFE_VTABLE_ONLY_SINGLETON(8268E158, 8, 820E62D4)    // retail 8268E158
XUIFE_VTABLE_ONLY_SINGLETON(8268E200, 0xC, 820E62D4)  // retail 8268E200
XUIFE_VTABLE_ONLY_SINGLETON(8268E2A8, 8, 820E62D4)    // retail 8268E2A8
XUIFE_VTABLE_ONLY_SINGLETON(8268E350, 4, 820E62D4)    // retail 8268E350
XUIFE_VTABLE_ONLY_SINGLETON(826906E0, 8, 820E62D4)    // retail 826906E0
XUIFE_VTABLE_ONLY_SINGLETON(82690788, 8, 820E62D4)    // retail 82690788
XUIFE_VTABLE_ONLY_SINGLETON(82690D38, 8, 820E62D4)    // retail 82690D38
XUIFE_VTABLE_ONLY_SINGLETON(82690DD8, 0xC, 820E62D4)  // retail 82690DD8
XUIFE_VTABLE_ONLY_SINGLETON(826921C0, 4, 820E62D4)    // retail 826921C0

// Instances with extra field initialisation. BODY runs on pMem (as int* p).
#define XUIFE_SINGLETON_BODY(ADDR, SIZE, VTBL, BODY)                                                       \
    extern char Vtbl_##VTBL[];                                                                              \
    static __forceinline void* XUIFE_Build_##ADDR()                                                         \
    {                                                                                                       \
        void* pMem = new((eMemType)0x34, XUIFE_SINGLETON_FILE, 0x33) char[SIZE];                            \
        if (pMem == 0)                                                                                      \
            return 0;                                                                                       \
        int* p = (int*)pMem;                                                                                \
        ((void**)pMem)[0] = Vtbl_##VTBL;                                                                    \
        BODY;                                                                                               \
        return pMem;                                                                                        \
    }                                                                                                       \
    void* XUIFE_SingletonInstance_##ADDR()                                                                  \
    {                                                                                                       \
        static void* s_pInstance = XUIFE_Build_##ADDR();                                                    \
        return s_pInstance;                                                                                 \
    }

extern void sub_8213BFF8(void* pThis, int bBuilt, int nNewSize); // std::string::_Tidy
extern void sub_82694200(void* pThis, int nArg);                 // retail 82694200
extern void sub_823782A8(void* pThis);                           // retail 823782A8
extern char Vtbl_820ACE50[];

XUIFE_SINGLETON_BODY(8268CF30, 0x14, 820E5F70, p[2] = 0; p[3] = 0; p[4] = 0)                 // retail 8268CF30
XUIFE_SINGLETON_BODY(8268D7D0, 0x14, 820E615C, p[2] = 0; p[3] = 0; p[4] = 0)                 // retail 8268D7D0
XUIFE_SINGLETON_BODY(8268E098, 0x18, 820E6A94, p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[5] = p[2]) // retail 8268E098
XUIFE_SINGLETON_BODY(8268E3F0, 0xC, 820E65A0, ((void**)p)[1] = Vtbl_820ACE50)                // retail 8268E3F0
XUIFE_SINGLETON_BODY(82690BC8, 0x18, 820E6850, p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0)       // retail 82690BC8
XUIFE_SINGLETON_BODY(82692378, 0x34, 820E6AD4, sub_82694200(p + 1, 1))                       // retail 82692378
XUIFE_SINGLETON_BODY(82693518, 0x24, 820E6D3C, sub_8213BFF8(p + 1, 0, 0))                    // retail 82693518
XUIFE_SINGLETON_BODY(82693700, 0x1C, 820E6E68, sub_823782A8(p + 1))                          // retail 82693700
XUIFE_SINGLETON_BODY(826937C0, 0x18, 820E6E6C, p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0)       // retail 826937C0

extern char Vtbl_820E5958[];
extern char Vtbl_820E587C[];
extern char Vtbl_820E5880[];
extern char Vtbl_820E681C[];
extern char Vtbl_820E6040[];
extern void sub_82612CA0(void* pThis); // retail 82612CA0, declared only
extern void sub_82697740(void* pThis); // retail 82697740, declared only

static __forceinline void* XUIFE_Build_8268C720()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x34];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[0] = Vtbl_820E5958;
    sub_82612CA0(pMem + 1);
    ((void**)pMem)[0] = Vtbl_820E587C;
    ((void**)pMem)[1] = Vtbl_820E5880;
    ((void**)pMem)[8] = Vtbl_820E681C;
    pMem[9] = 0;
    pMem[0xB] = 0;
    ((void**)pMem)[10] = Vtbl_820E6040;
    sub_82697740(pMem + 10);
    pMem[0xB] = 0;
    return pMem;
}

// retail 8268C720 (object size 0x34)
void* XUIFE_SingletonInstance_8268C720()
{
    static void* s_pInstance = XUIFE_Build_8268C720();
    return s_pInstance;
}

extern char Vtbl_820E595C[];
extern char Vtbl_820E5964[];
extern char Vtbl_820E596C[];

static __forceinline void* XUIFE_Build_8268CC10()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x38];
    if (pMem == 0)
        return 0;
    pMem[1] = 0;
    ((void**)pMem)[0] = Vtbl_820E595C;
    g_nXUIFEObjectCount++;
    sub_8260A250(pMem + 3, 1);
    pMem[2] = 0;
    ((void**)pMem)[0xD] = Vtbl_820E5958;
    ((void**)pMem)[0] = Vtbl_820E5964;
    ((void**)pMem)[0xD] = Vtbl_820E596C;
    return pMem;
}

// retail 8268CC10 (object size 0x38)
void* XUIFE_SingletonInstance_8268CC10()
{
    static void* s_pInstance = XUIFE_Build_8268CC10();
    return s_pInstance;
}

extern char Vtbl_820E673C[];
extern char Vtbl_820E5F58[];
extern char Vtbl_820E5F5C[];
extern char Vtbl_820E5F60[];
extern void sub_8261AF98(void* pThis, int nArg); // retail 8261AF98, declared only (virtual-base constructor)

static __forceinline void* XUIFE_Build_8268CE20()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x14];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[1] = Vtbl_820E673C;
    pMem[4] = 0;
    ((void**)pMem)[3] = Vtbl_820E61E8;
    g_nXUIFEObjectCount++;
    sub_8261AF98(pMem, 0);
    ((void**)pMem)[2] = Vtbl_820E5958;
    ((void**)pMem)[0] = Vtbl_820E5F58;
    ((void**)pMem)[2] = Vtbl_820E5F5C;
    *(void**)((char*)pMem + *(int*)((char*)((void**)pMem)[1] + 4) + 4) = Vtbl_820E5F60;
    return pMem;
}

// retail 8268CE20 (object size 0x14, virtual-base layout)
void* XUIFE_SingletonInstance_8268CE20()
{
    static void* s_pInstance = XUIFE_Build_8268CE20();
    return s_pInstance;
}

extern char Vtbl_820E6220[];
extern char Vtbl_820E5F88[];
extern char Vtbl_820E5F8C[];
extern char Vtbl_820E5F90[];

static __forceinline void* XUIFE_Build_8268D060()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x14];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[2] = Vtbl_820E6220;
    pMem[4] = 0;
    ((void**)pMem)[3] = Vtbl_820E61E8;
    ((void**)pMem)[0] = Vtbl_820E5958;
    g_nXUIFEObjectCount++;
    sub_8261AF98(pMem + 1, 0);
    ((void**)pMem)[0] = Vtbl_820E5F88;
    ((void**)pMem)[1] = Vtbl_820E5F8C;
    *(void**)((char*)pMem + *(int*)((char*)((void**)pMem)[2] + 4) + 8) = Vtbl_820E5F90;
    return pMem;
}

// retail 8268D060 (object size 0x14, virtual-base layout)
void* XUIFE_SingletonInstance_8268D060()
{
    static void* s_pInstance = XUIFE_Build_8268D060();
    return s_pInstance;
}

extern char Vtbl_820E6C4C[];
extern char Vtbl_820E5FBC[];
extern char Vtbl_820E5FC0[];
extern char Vtbl_820E5FC4[];

static __forceinline void* XUIFE_Build_8268D208()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x24];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[2] = Vtbl_820E6C4C;
    pMem[8] = 0;
    ((void**)pMem)[7] = Vtbl_820E61E8;
    ((void**)pMem)[0] = Vtbl_820E5958;
    g_nXUIFEObjectCount++;
    sub_8261AF98(pMem + 1, 0);
    ((void**)pMem)[0] = Vtbl_820E5FBC;
    ((void**)pMem)[1] = Vtbl_820E5FC0;
    *(void**)((char*)pMem + *(int*)((char*)((void**)pMem)[2] + 4) + 8) = Vtbl_820E5FC4;
    pMem[4] = 0;
    pMem[5] = 0;
    pMem[6] = 0;
    return pMem;
}

// retail 8268D208 (object size 0x24, virtual-base layout)
void* XUIFE_SingletonInstance_8268D208()
{
    static void* s_pInstance = XUIFE_Build_8268D208();
    return s_pInstance;
}

extern char Vtbl_820E69C4[];
extern char Vtbl_820E5FDC[];
extern char Vtbl_820E5FE0[];
extern char Vtbl_820E5FE4[];

static __forceinline void* XUIFE_Build_8268D3B8()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x1C];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[2] = Vtbl_820E69C4;
    pMem[6] = 0;
    ((void**)pMem)[5] = Vtbl_820E61E8;
    ((void**)pMem)[0] = Vtbl_820E5958;
    g_nXUIFEObjectCount++;
    sub_8261AF98(pMem + 1, 0);
    ((void**)pMem)[0] = Vtbl_820E5FDC;
    ((void**)pMem)[1] = Vtbl_820E5FE0;
    *(void**)((char*)pMem + *(int*)((char*)((void**)pMem)[2] + 4) + 8) = Vtbl_820E5FE4;
    *(char*)(pMem + 3) = 0;
    pMem[4] = 0;
    return pMem;
}

// retail 8268D3B8 (object size 0x1C, virtual-base layout)
void* XUIFE_SingletonInstance_8268D3B8()
{
    static void* s_pInstance = XUIFE_Build_8268D3B8();
    return s_pInstance;
}

extern char Vtbl_820E5FEC[];
extern char Vtbl_820E5FF0[];
extern char Vtbl_820E5FF4[];
extern void sub_8261B0D8(void* pThis, int nArg); // retail 8261B0D8, declared only (virtual-base constructor)

static __forceinline void* XUIFE_Build_8268D4C8()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x14];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[2] = Vtbl_820E6220;
    pMem[4] = 0;
    ((void**)pMem)[3] = Vtbl_820E61E8;
    ((void**)pMem)[0] = Vtbl_820E5958;
    g_nXUIFEObjectCount++;
    sub_8261B0D8(pMem + 1, 0);
    ((void**)pMem)[0] = Vtbl_820E5FEC;
    ((void**)pMem)[1] = Vtbl_820E5FF0;
    *(void**)((char*)pMem + *(int*)((char*)((void**)pMem)[2] + 4) + 8) = Vtbl_820E5FF4;
    return pMem;
}

// retail 8268D4C8 (object size 0x14, virtual-base layout)
void* XUIFE_SingletonInstance_8268D4C8()
{
    static void* s_pInstance = XUIFE_Build_8268D4C8();
    return s_pInstance;
}

extern char Vtbl_820E61C0[];
extern int sub_8268C5B8(void* pThis); // retail 8268C5B8, declared only (allocates a map head node)

static __forceinline void* XUIFE_Build_8268D920()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x38];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[0] = Vtbl_820E61C0;
    int nHead = sub_8268C5B8(pMem + 1);
    pMem[2] = nHead;
    *(char*)(nHead + 0x41) = 1;
    *(int*)(pMem[2] + 4) = pMem[2];
    *(int*)pMem[2] = pMem[2];
    *(int*)(pMem[2] + 8) = pMem[2];
    pMem[3] = 0;
    sub_8213BFF8(pMem + 4, 0, 0);
    return pMem;
}

// retail 8268D920 (object size 0x38: map plus a string)
void* XUIFE_SingletonInstance_8268D920()
{
    static void* s_pInstance = XUIFE_Build_8268D920();
    return s_pInstance;
}

extern char Vtbl_820E61E4[];

static __forceinline void* XUIFE_Build_8268DB70()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x54];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[0] = Vtbl_820E61E4;
    sub_8260A250(pMem + 1, 1);
    sub_8260A250(pMem + 0xB, 1);
    return pMem;
}

// retail 8268DB70 (object size 0x54)
void* XUIFE_SingletonInstance_8268DB70()
{
    static void* s_pInstance = XUIFE_Build_8268DB70();
    return s_pInstance;
}

extern char Vtbl_820E621C[];

static __forceinline void* XUIFE_Build_8268DCE8()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x14];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[2] = Vtbl_820E6220;
    pMem[4] = 0;
    ((void**)pMem)[3] = Vtbl_820E61E8;
    ((void**)pMem)[0] = Vtbl_820E5958;
    g_nXUIFEObjectCount++;
    sub_8261AF98(pMem + 1, 0);
    ((void**)pMem)[0] = Vtbl_820E5F88;
    ((void**)pMem)[1] = Vtbl_820E621C;
    *(void**)((char*)pMem + *(int*)((char*)((void**)pMem)[2] + 4) + 8) = Vtbl_820E5F90;
    return pMem;
}

// retail 8268DCE8 (object size 0x14, virtual-base layout)
void* XUIFE_SingletonInstance_8268DCE8()
{
    static void* s_pInstance = XUIFE_Build_8268DCE8();
    return s_pInstance;
}

extern char Vtbl_820E628C[];
extern char Vtbl_820E6234[];
extern char Vtbl_820E6290[];

static __forceinline void* XUIFE_Build_8268DF90()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x18];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[2] = Vtbl_820E673C;
    pMem[5] = 0;
    ((void**)pMem)[4] = Vtbl_820E61E8;
    ((void**)pMem)[0] = Vtbl_820E5958;
    g_nXUIFEObjectCount++;
    sub_8261AF98(pMem + 1, 0);
    ((void**)pMem)[0] = Vtbl_820E628C;
    ((void**)pMem)[1] = Vtbl_820E6234;
    *(void**)((char*)pMem + *(int*)((char*)((void**)pMem)[2] + 4) + 8) = Vtbl_820E6290;
    *(char*)(pMem + 3) = 0;
    return pMem;
}

// retail 8268DF90 (object size 0x18, virtual-base layout)
void* XUIFE_SingletonInstance_8268DF90()
{
    static void* s_pInstance = XUIFE_Build_8268DF90();
    return s_pInstance;
}

extern char Vtbl_820E65C8[];
extern char Vtbl_820ACE50[];
extern void* XL_SingletonInstance_82459180(); // retail 82459180 (defined in live/utility/XL_SingletonInstances.cpp)

static __forceinline void* XUIFE_Build_8268E4A8()
{
    int* pMem = (int*)new((eMemType)0x34, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontend/Utility/XUIFE_U_cSingleton.h", 0x33) char[0x18];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[0] = Vtbl_820E65C8;
    ((void**)pMem)[1] = Vtbl_820ACE50;
    pMem[2] = 0;
    pMem[5] = 0;
    *(char*)(pMem + 3) = 0;
    void* pXL = XL_SingletonInstance_82459180();
    pMem[5] = *(int*)((char*)pXL + 0x18);
    return pMem;
}

// retail 8268E4A8 (object size 0x18)
void* XUIFE_SingletonInstance_8268E4A8()
{
    static void* s_pInstance = XUIFE_Build_8268E4A8();
    return s_pInstance;
}
