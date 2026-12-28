// \Rtw\Depts\Prog\Libraries\Shared\RWSkeleton\gcore\host\xbox2\skgcoremain.cpp
// The host's memory callbacks. Owner evidenced by the __FILE__ string passed to the allocator.
// PROVISIONAL names (no retail symbols).
#include "../../../../fundamental/Memory.h"

namespace Fun_Runtime
{
void* SkGcoreRealloc(void* p, unsigned int nSize) // retail 826A9778
{
    return FunRealloc(p, nSize, 0, (eMemCtorType)0,
                      "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\RWSkeleton\\gcore\\host\\xbox2\\skgcoremain.cpp", 0x6B);
}

void* SkGcoreMalloc(unsigned int nSize, unsigned int nAlignment) // retail 826A9790
{
    return FunMalloc(nSize, nAlignment, (eMemType)eMem_Game, false, (eMemCtorType)0,
                     "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\RWSkeleton\\gcore\\host\\xbox2\\skgcoremain.cpp", 0x6F);
}

void* SkGcoreReallocAligned(void* p, unsigned int nSize, unsigned int nAlignment) // retail 826A97B0
{
    return FunRealloc(p, nSize, nAlignment, (eMemCtorType)0,
                      "\\Rtw\\Depts\\Prog\\Libraries\\Shared\\RWSkeleton\\gcore\\host\\xbox2\\skgcoremain.cpp", 0x73);
}
}
