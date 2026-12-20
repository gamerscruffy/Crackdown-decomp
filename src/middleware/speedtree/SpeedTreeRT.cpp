// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\SpeedTreeRT.cpp
#include "fundamental/Memory.h"
#include <string.h>

struct sSpeedTreeStr // inlined MSVC8 std::string layout (0x1C)
{
    int pad;
    union { char buf[16]; char* ptr; } u;
    unsigned int size;
    unsigned int cap;
};

extern int sub_82726F90(void* pStream);
extern sSpeedTreeStr* sub_827271F0(sSpeedTreeStr* pOut, void* pStream);

// retail 827222E0: PROVISIONAL name; skip tokens until the 0x4A39 terminator, duplicating each 0x4A3A string payload
void SpeedTreeRT_SkipStrings_827222E0(void* unused, void* pStream)
{
    int tok = sub_82726F90(pStream);
    for (;;)
    {
        if (tok == 0x4A3A)
        {
            sSpeedTreeStr tmp;
            sSpeedTreeStr* p = sub_827271F0(&tmp, pStream);
            const char* pSrc = (p->cap >= 16) ? p->u.ptr : p->u.buf;
            const char* pEnd = pSrc;
            while (*pEnd++ != 0) {}
            unsigned int n = (unsigned int)(pEnd - pSrc);
            // ORIGINAL BUG: duplicated buffer is leaked
            void* pDup = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\SpeedTreeRT.cpp", 0xE1F) char[n];
            memcpy(pDup, pSrc, n);
            if (tmp.cap >= 16)
                operator delete(tmp.u.ptr);
            tmp.cap = 15;
            tmp.size = 0;
            tmp.u.buf[0] = 0;
        }
        tok = sub_82726F90(pStream);
        if (tok == 0x4A39)
            break;
    }
}
