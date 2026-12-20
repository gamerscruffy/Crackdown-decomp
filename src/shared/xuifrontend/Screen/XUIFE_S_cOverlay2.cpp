// Z:\RTW\Depts\Prog\Libraries\Shared\XUIFrontEnd/Screen/XUIFE_S_cOverlay.h (part 2: XUI-using inline; kept apart so xui.h
// does not change code generation of the other overlay creators)
#include "fundamental/Memory.h"

#define OVERLAY_H "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\XUIFrontEnd/Screen/XUIFE_S_cOverlay.h"

#include <xtl.h>
#include <xui.h>
#include <string>

extern char Glob_820E61E8[];    // vtable
extern const wchar_t Glob_820E55FC[]; // child id string
extern int g_n82DE44A8;         // instance counter
extern void* XUIFE_SingletonInstance_82692260();
extern void sub_82695410(void* pThis, HXUIOBJ hObj);
extern void sub_82692990(void* pThis, int a);

// retail 8268E9E0: PROVISIONAL name; allocate the 0x10-byte overlay helper, look up its child element and cache it
void* XUIFE_S_Overlay_Create_8268E9E0(char* pOwner, char* pParent)
{
    char* p = new((eMemType)0x34, OVERLAY_H, 0x6F) char[0x10];
    if (p == 0)
        return 0;
    *(int*)(p + 0xC) = (int)pParent;
    *(int*)(p + 8) = *(int*)(pOwner + 4);
    *(int*)(p + 4) = 0;
    *(void**)(p + 0) = Glob_820E61E8;
    g_n82DE44A8 = g_n82DE44A8 + 1;
    std::wstring sId(Glob_820E55FC);
    HXUIOBJ hChild;
    XuiElementGetChildById(*(HXUIOBJ*)(pParent + 4), sId.c_str(), &hChild);
    void* pSingleton = XUIFE_SingletonInstance_82692260();
    sub_82695410(pSingleton, hChild);
    sub_82692990(pSingleton, 0x16D);
    return p;
}
