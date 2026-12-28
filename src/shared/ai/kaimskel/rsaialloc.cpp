// z:\rtw\depts\prog\libraries\shared\ai\kaimskel/rsaialloc.cpp
// Owner evidenced by the __FILE__ string passed to the allocator. PROVISIONAL name.
#include "../../fundamental/Memory.h"

namespace Fun_Runtime
{
void* RsAiRealloc(void* p, unsigned int nSize) // retail 82163228
{
    return FunRealloc(p, nSize, 0, (eMemCtorType)0,
                      "z:\\rtw\\depts\\prog\\libraries\\shared\\ai\\kaimskel/rsaialloc.cpp", 0x46);
}
}
