// Helpers retail's LTCG could not see into (compiled without /GL, see tools/tuflags.txt): retail
// 821E2268 is char_traits<wchar_t>::compare's wmemcmp body, called out of line from rfind (821E27D0).
// Because LTCG cannot prove it leaves memory alone, callers of rfind re-read the string after the call.
#include <stddef.h>

namespace Fun_Runtime
{

// retail 821E2268
int StlWmemcmp(const wchar_t* _S1, const wchar_t* _S2, size_t _N)
{
    for (; 0 < _N; ++_S1, ++_S2, --_N)
        if (*_S1 != *_S2)
            return (*_S1 < *_S2 ? -1 : +1);
    return (0);
}

} // namespace Fun_Runtime
