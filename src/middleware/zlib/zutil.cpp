// zlib 1.2.3 zutil.c
#include <stdlib.h>

// retail 826AC160 (zcalloc; the default z_stream zalloc installed by inflateInit2_)
void* sub_826AC160(void* opaque, unsigned items, unsigned size)
{
    return malloc(items * size);
}

// retail 826AC168 (zcfree; the default z_stream zfree installed by inflateInit2_)
void sub_826AC168(void* opaque, void* address)
{
    free(address);
}
