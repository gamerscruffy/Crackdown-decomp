// z:\rtw\depts\prog\libraries\shared\xuifrontend\XUI/XUIFE_XUI_cRadioGroup.cpp (part)
#include <xtl.h>
#include <xui.h>

extern int sub_826E0418(HXUIOBJ hObj); // retail 826E0418 (predicate on an item control, declared only)

// retail 82624198 - PROVISIONAL name: returns the index of the first item control of the group for which 826E0418 is non-zero (no bounds check).
// ORIGINAL BUG: loops forever past the last item when no item control matches.
int XUIFE_RadioGroup_FindIndex_82624198(char* pThis)
{
    HXUIOBJ hObj = *(HXUIOBJ*)(pThis + 4);
    int nIndex = 0;
    while (sub_826E0418(XuiContainerGetItemControl(hObj, nIndex)) == 0)
        nIndex++;
    return nIndex;
}
