// \Rtw\Depts\Prog\Libraries\Middleware\SpeedTree\Source\BranchInfo.cpp (part; PROVISIONAL layout)
// Owner evidence: allocation-assert path string of retail 8273F798.
#include "fundamental/Memory.h"

extern void* IdvSpline_Ctor_8273F580(char* pThis);
extern const float Glob_8200197C;
extern const float Glob_82000A90;
extern const float Glob_82000A94;
extern const float Glob_82000B80;
extern const float Glob_82000B88;
extern const float Glob_82000BAC;
extern const float Glob_82000A7C;
extern const float Glob_82000BA4;

#define BRANCHINFO_NEW_SPLINE(nLine) \
    ((char*)new ((eMemType)0x3E, "\\Rtw\\Depts\\Prog\\Libraries\\Middleware\\SpeedTree\\Source\\BranchInfo.cpp", nLine) char[0x5C])

static void* NewSpline(char* pMem)
{
    return pMem ? IdvSpline_Ctor_8273F580(pMem) : 0;
}

// retail 8273F798 (PROVISIONAL name): branch-info constructor; defaults plus six IdvSpline members (+0x54..+0x6C).
char* BranchInfo_Ctor_8273F798(char* pThis)
{
    float fA = Glob_8200197C;
    *(float*)(pThis + 0x08) = fA;
    *(float*)(pThis + 0x10) = fA;
    *(float*)(pThis + 0x44) = fA;
    *(int*)(pThis + 0x00) = 6;
    float fB = Glob_82000A90;
    *(float*)(pThis + 0x0C) = fB;
    *(int*)(pThis + 0x04) = 3;
    *(float*)(pThis + 0x14) = fB;
    pThis[0x1C] = 1;
    *(float*)(pThis + 0x18) = fB;
    pThis[0x1D] = 0;
    *(float*)(pThis + 0x24) = fB;
    pThis[0x1E] = 0;
    *(float*)(pThis + 0x20) = Glob_82000A94;
    *(int*)(pThis + 0x28) = 0;
    *(float*)(pThis + 0x2C) = fB;
    *(int*)(pThis + 0x50) = 0;
    *(float*)(pThis + 0x38) = fB;
    *(int*)(pThis + 0x5C) = 0;
    *(float*)(pThis + 0x4C) = fB;
    *(int*)(pThis + 0x70) = 0;
    *(float*)(pThis + 0x30) = Glob_82000B80;
    *(int*)(pThis + 0x54) = 0;
    *(int*)(pThis + 0x58) = 0;
    *(int*)(pThis + 0x60) = 0;
    *(int*)(pThis + 0x64) = 0;
    *(float*)(pThis + 0x34) = Glob_82000B88;
    *(int*)(pThis + 0x68) = 0;
    *(int*)(pThis + 0x6C) = 0;
    *(float*)(pThis + 0x3C) = Glob_82000BAC;
    *(float*)(pThis + 0x40) = Glob_82000A7C;
    *(float*)(pThis + 0x48) = Glob_82000BA4;
    *(void**)(pThis + 0x58) = NewSpline(BRANCHINFO_NEW_SPLINE(0x3F));
    *(void**)(pThis + 0x54) = NewSpline(BRANCHINFO_NEW_SPLINE(0x40));
    *(void**)(pThis + 0x64) = NewSpline(BRANCHINFO_NEW_SPLINE(0x41));
    *(void**)(pThis + 0x6C) = NewSpline(BRANCHINFO_NEW_SPLINE(0x42));
    *(void**)(pThis + 0x68) = NewSpline(BRANCHINFO_NEW_SPLINE(0x43));
    *(void**)(pThis + 0x60) = NewSpline(BRANCHINFO_NEW_SPLINE(0x44));
    return pThis;
}
