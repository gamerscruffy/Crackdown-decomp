// z:\rtw\depts\prog\libraries\middleware\speedtree\source\WindEngine.h inlines
#include "fundamental/Memory.h"

extern void sub_8273C678(void* pElem);
extern void sub_827201A0(char* pThis, unsigned short nCount);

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

// retail 827201A0: PROVISIONAL name; reallocates the element array (nCount 0x40-byte elements) and constructs them
void sub_827201A0(char* pThis, unsigned short nCount)
{
    delete[] *(char**)(pThis + 4);
    *(unsigned short*)pThis = nCount;
    char* pArr = new ((eMemType)0x3E, "z:\\rtw\\depts\\prog\\libraries\\middleware\\speedtree\\source\\WindEngine.h", 0x3D) char[(unsigned)nCount << 6];
    if (pArr != 0)
    {
        char* p = pArr;
        for (int i = nCount - 1; i >= 0; --i)
        {
            sub_8273C678(p);
            p += 0x40;
        }
    }
    *(char**)(pThis + 4) = pArr;
    char* q = *(char**)(pThis + 4);
    for (unsigned short i = nCount; i != 0; --i)
    {
        sub_8273C678(q);
        q += 0x40;
    }
}
