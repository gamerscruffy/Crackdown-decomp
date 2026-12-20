// z:\rtw\depts\prog\libraries\middleware\speedtree\source\FileAccess.h inlines
#include "fundamental/Memory.h"

struct sSpeedTreeStr2 // inlined MSVC8 std::string layout (0x1C)
{
    int pad;
    union { char buf[16]; char* ptr; } u;
    unsigned int size;
    unsigned int cap;
};

extern sSpeedTreeStr2* sub_827271F0(sSpeedTreeStr2* pOut, void* pArg);
extern void* sub_8273F640(void* pMem, sSpeedTreeStr2* pStr);

// retail 82728C10: PROVISIONAL name; allocate (0x5C bytes) and construct an object from a temporary string
void* FileAccess_Create_82728C10(void* pArg)
{
    sSpeedTreeStr2 tmp;
    bool bBuilt = false;
    void* pObj;
    void* pMem = new ((eMemType)0x3E, "z:\\rtw\\depts\\prog\\libraries\\middleware\\speedtree\\source\\FileAccess.h", 0x12A) char[0x5C];
    if (pMem != 0)
    {
        bBuilt = true;
        pObj = sub_8273F640(pMem, sub_827271F0(&tmp, pArg));
    }
    else
        pObj = 0;
    if (bBuilt && tmp.cap >= 16)
        operator delete(tmp.u.ptr);
    return pObj;
}
