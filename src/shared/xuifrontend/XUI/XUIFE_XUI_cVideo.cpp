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

extern char Vtbl_8209EE30[];
extern void sub_82B672E4(void* pThis); // retail 82B672E4 (import thunk)

static __forceinline void* XUIFE_Video_BuildLock_82624C10()
{
    int* pMem = (int*)new((eMemType)0x34, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cVideo.cpp", 0x11A) char[0x20];
    if (pMem == 0)
        return 0;
    ((void**)pMem)[0] = Vtbl_8209EE30;
    sub_82B672E4(pMem + 1);
    return pMem;
}

// retail 82624C10 - PROVISIONAL name: lazily creates a 0x20-byte lock-style object (vtable 8209EE30, import-initialised member at +4; line 0x11A).
void* XUIFE_Video_GetLock_82624C10()
{
    static void* s_pInstance = XUIFE_Video_BuildLock_82624C10();
    return s_pInstance;
}

// retail 82624CD0 - PROVISIONAL name: lazily creates the object (line 0x128).
XUIFE_VideoList* XUIFE_Video_GetInstance_82624CD0()
{
    static XUIFE_VideoList* s_pInstance = new((eMemType)0x34, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\XUI/XUIFE_XUI_cVideo.cpp", 0x128) XUIFE_VideoList;
    return s_pInstance;
}
