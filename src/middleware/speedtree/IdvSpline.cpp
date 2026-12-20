// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\LibSpline_Source\IdvSpline.cpp
#include "fundamental/Memory.h"

extern void* Linear_8273F438(void* pMem);
extern void* Glob_82D024FC;
extern const float Glob_82000A90;
extern const float Glob_82000A94;

// retail 8273F580: PROVISIONAL name; spline constructor, lazily creates the shared 0xC-byte helper
void* IdvSpline_Ctor_8273F580(char* pThis)
{
    float fA = Glob_82000A94;
    *(float*)(pThis + 0x00) = fA;
    *(int*)(pThis + 0x10) = 0;
    *(float*)(pThis + 0x08) = fA;
    *(int*)(pThis + 0x14) = 0;
    *(int*)(pThis + 0x18) = 0;
    float fB = Glob_82000A90;
    *(int*)(pThis + 0x20) = 0;
    *(int*)(pThis + 0x24) = 0;
    *(float*)(pThis + 0x04) = fB;
    *(int*)(pThis + 0x28) = 0;
    void* pShared = Glob_82D024FC;
    *(int*)(pThis + 0x30) = 0;
    *(int*)(pThis + 0x34) = 0;
    *(int*)(pThis + 0x38) = 0;
    *(int*)(pThis + 0x40) = 0;
    *(int*)(pThis + 0x44) = 0;
    *(int*)(pThis + 0x48) = 0;
    *(int*)(pThis + 0x50) = 0;
    *(int*)(pThis + 0x54) = 0;
    *(int*)(pThis + 0x58) = 0;
    if (pShared == 0)
    {
        void* pMem = new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\LibSpline_Source\\IdvSpline.cpp", 0x2C) char[0xC];
        if (pMem != 0)
            Glob_82D024FC = Linear_8273F438(pMem);
        else
            Glob_82D024FC = 0;
    }
    return pThis;
}
