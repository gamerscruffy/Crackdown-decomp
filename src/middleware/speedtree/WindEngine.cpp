// z:\rtw\depts\prog\libraries\middleware\speedtree\source\WindEngine.h inlines
#include "fundamental/Memory.h"

extern void sub_8273C678(void* pElem);
extern void sub_827201A0(void* pThis, int n);

// retail 8272C7D0: PROVISIONAL name; constructor allocating four 0x40-byte elements
void* WindEngine_Ctor_8272C7D0(char* pThis)
{
    *(short*)pThis = 0;
    char* pArr = new ((eMemType)0x3E, "z:\\rtw\\depts\\prog\\libraries\\middleware\\speedtree\\source\\WindEngine.h", 0x2C) char[0x100];
    if (pArr != 0)
    {
        char* p = pArr;
        for (int i = 3; i >= 0; --i)
        {
            sub_8273C678(p);
            p += 0x40;
        }
    }
    *(char**)(pThis + 4) = pArr;
    sub_827201A0(pThis, 4);
    return pThis;
}
