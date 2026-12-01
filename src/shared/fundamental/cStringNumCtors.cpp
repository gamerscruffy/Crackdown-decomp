// The cString number constructors (retail 821E8C20, 821E8C80), compiled without /GL (tools/tuflags.txt).
// Under LTCG our build gave them a 0x80 frame with a dead 16-byte slot; retail's frame is 0x70, which
// only non-LTCG code generation reproduces.
#include "cString.h"

namespace Fun_Runtime
{

// retail 821E8C20 (float is promoted to double for the varargs call)
cString::cString(float f)
{
    Printf(L"%.3f", f);
}

// retail 821E8C80
cString::cString(unsigned int n)
{
    Printf(L"%u", n);
}

} // namespace Fun_Runtime
