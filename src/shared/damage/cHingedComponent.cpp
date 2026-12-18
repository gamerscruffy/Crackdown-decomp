// z:\rtw\depts\prog\libraries\shared\damage\cHingedComponent.cpp (PARTIAL; class not modeled, members are touched through raw offsets)
#include "fundamental/Memory.h"

extern void sub_8234BDC0(char* pGlass);                       // retail 8234BDC0 (vehicle glass break), declared only
extern void sub_8234D000(char* pThis);                        // retail 8234D000 (cHingedComponent.cpp, not written yet)

// retail 8234BD40 - PROVISIONAL name (owner inferred: it passes `this` on to the cHingedComponent.cpp function 8234D000): once the component is unflagged (+0x12) and its trigger time (+0x24) has been reached, breaks the glass child (+0x88) if present, then runs 8234D000.
void HingedComponent_Update_8234BD40(char* pThis, float fTime)
{
    if (pThis[0x12] == 0 && *reinterpret_cast<float*>(pThis + 0x24) <= fTime && *reinterpret_cast<int*>(pThis + 0x88) != 0)
        sub_8234BDC0(*reinterpret_cast<char**>(pThis + 0x88));
    if (pThis[0x12] == 0 && *reinterpret_cast<float*>(pThis + 0x24) <= fTime)
        sub_8234D000(pThis);
}
