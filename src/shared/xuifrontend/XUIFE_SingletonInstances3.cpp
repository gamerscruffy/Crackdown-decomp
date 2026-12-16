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
