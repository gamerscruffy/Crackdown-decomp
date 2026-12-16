// Lazily created 0x20-byte container used by cAgencyGaragePlatform.h (line 0x65). PROVISIONAL name; element type unidentified.
#include "fundamental/Memory.h"

struct sAgencyGarageList
{
    unsigned m_Unknown00;
    unsigned m_Unknown04;
    unsigned m_Unknown08;
    unsigned m_Unknown0C;
    unsigned m_Unknown10;
    unsigned m_Unknown14;
    unsigned m_Unknown18;
    unsigned m_Unknown1C;

    sAgencyGarageList()
    {
        m_Unknown04 = 0;
        m_Unknown08 = 0;
        m_Unknown0C = 0;
        m_Unknown14 = 0;
        m_Unknown18 = 0;
        m_Unknown1C = 0;
    }
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

// retail 82133048
sAgencyGarageList* cAgencyGaragePlatform_GetList()
{
    static sAgencyGarageList* s_pInstance = new((eMemType)3, "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\Props/Constrained/cAgencyGaragePlatform.h", 0x65) sAgencyGarageList;
    return s_pInstance;
}
