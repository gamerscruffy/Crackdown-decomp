// z:\rtw\depts\prog\libraries\shared\xuifrontend\Screen/WarChest/XUIFE_S_WC_cSelectAvatar.cpp (raw-offset pass; class not modelled)
#include "fundamental/Memory.h"

extern char Glob_820E61E8[]; // vtables (retail addresses)
extern char Glob_820E681C[];
extern int g_n82DE44A8;      // retail 82DE44A8, instance counter
extern void sub_82695300(void* pThis);
extern void* sub_826119A0(void* pMem, int a);

struct XUIFE_cRefStub
{
    void* m_pVtbl;
    char* m_pObj;
};

// retail 82655A10: PROVISIONAL name; one-shot open: takes a ref on the current selection, or creates a 0xF8-byte one
void XUIFE_S_WC_cSelectAvatar_Open_82655A10(char* pThis)
{
    if (pThis[0x1C] != 0)
        return;
    if (pThis[0xC] != 0)
    {
        XUIFE_cRefStub ref;
        char* p = *(char**)(*(char**)(pThis + 0x10) + 4);
        ref.m_pObj = p;
        if (p != 0)
            ++*(int*)(p + 4);
        *(int*)(pThis + 0x20) = 0;
        ref.m_pVtbl = Glob_820E681C;
        sub_82695300(&ref);
    }
    else
    {
        char* pMem = new ((eMemType)52, "z:\\rtw\\depts\\prog\\libraries\\shared\\xuifrontend\\Screen/WarChest/XUIFE_S_WC_cSelectAvatar.cpp", 0xD6) char[0xF8];
        char* p = 0;
        if (pMem != 0)
            p = (char*)sub_826119A0(pMem, 0);
        XUIFE_cRefStub refNew;
        XUIFE_cRefStub ref;
        refNew.m_pObj = p;
        ref.m_pObj = p;
        if (p != 0)
        {
            ++*(int*)(p + 4);
            ++*(int*)(p + 4);
        }
        *(int*)(pThis + 0x20) = 0;
        ref.m_pVtbl = Glob_820E681C;
        sub_82695300(&ref);
        refNew.m_pVtbl = Glob_820E681C;
        sub_82695300(&refNew);
    }
    pThis[0x1C] = 1;
}
