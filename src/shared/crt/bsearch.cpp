// CRT bsearch.c (retail 82ABA548): VS2008-era implementation with parameter validation.
#include <stdlib.h>
#include <errno.h>

extern "C" void __cdecl _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);

extern "C" void* __cdecl bsearch(const void* key, const void* base, size_t num, size_t width,
                                 int(__cdecl* compare)(const void*, const void*))
{
    char* lo = (char*)base;
    char* hi = (char*)base + (num - 1) * width;
    char* mid;
    size_t half;
    int result;

    if (!(base != NULL || num == 0) || !(width > 0) || !(compare != NULL))
    {
        errno = EINVAL;
        _invalid_parameter(0, 0, 0, 0, 0);
        return NULL;
    }

    while (lo <= hi)
    {
        if ((half = num / 2) != 0)
        {
            mid = lo + (num & 1 ? half : (half - 1)) * width;
            if (!(result = (*compare)(key, mid)))
            {
                return mid;
            }
            else if (result < 0)
            {
                hi = mid - width;
                num = num & 1 ? half : half - 1;
            }
            else
            {
                lo = mid + width;
                num = half;
            }
        }
        else if (num)
        {
            return ((*compare)(key, lo) ? NULL : lo);
        }
        else
        {
            break;
        }
    }
    return NULL;
}
