// z:\rtw\depts\prog\libraries\shared\xuifrontend\XUI/XUIFE_XUI_cVideo.cpp (part)
#include "fundamental/Memory.h"

// 0x10-byte lazily created object (PROVISIONAL: owner class unidentified; only the first word stays unset by this constructor).
struct XUIFE_VideoList
{
    unsigned m_Unknown00;
    unsigned m_Unknown04;
    unsigned m_Unknown08;
    unsigned m_Unknown0C;

    XUIFE_VideoList()
    {
        m_Unknown04 = 0;
        m_Unknown08 = 0;
        m_Unknown0C = 0;
    }
    void* operator new(size_t nSize, eMemType eType, const char* pFile, int nLine)
    {
        return ::operator new(nSize, eType, pFile, nLine);
    }
};

// retail 82624CD0 - PROVISIONAL name: lazily creates the object (line 0x128).
XUIFE_VideoList* XUIFE_Video_GetInstance_82624CD0()
{
    static XUIFE_VideoList* s_pInstance = new((eMemType)0x34, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cVideo.cpp", 0x128) XUIFE_VideoList;
    return s_pInstance;
}
