// XDK xuielement.h: the inline functions retail emitted out of line. Taking their addresses emits them here.
#include <xtl.h>
#pragma optimize("s", on) // retail built these for size (cr0 compares)
#include <xui.h>

extern void* const g_apfnXuiElementInlines[] = {
    (void*)&XuiCheckboxIsChecked,
    (void*)&XuiElementLocaleChanged,
    (void*)&XuiSceneSetBackScene,
    (void*)&XuiListSetCurSelVisible,
    (void*)&XuiListIsItemVisible,
    (void*)&XuiContainerGetTopItem,
    (void*)&XuiContainerGetVisibleItemCount,
    (void*)&XuiListIsItemEnabled,
    (void*)&XuiListIsItemChecked,
    (void*)&XuiContainerGetItemCount,
    (void*)&XuiContainerGetItemControl,
    (void*)&XuiContainerGetCurSel,
    (void*)&XuiSceneGetBackScene,
    (void*)&XuiControlIsPressed,
    (void*)&XuiControlIsEnabled,
};
