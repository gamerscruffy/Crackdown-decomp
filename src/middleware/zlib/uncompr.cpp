// zlib 1.2.3 uncompr.c
#include "zlib_raw.h"

extern int sub_826A9A18(char* pStream, int nWindowBits, const char* pVersion, int nStreamSize);   // inflateInit2_
extern int sub_826A9C38(char* pStream, int nFlush);                                              // inflate
extern int sub_826AB510(char* pStream);                                                          // inflateEnd

// retail 826A98B8
int uncompress(unsigned char* dest, unsigned long* destLen, const unsigned char* source, unsigned long sourceLen)
{
    z_stream_s stream;
    int err;

    stream.next_in = source;
    stream.avail_in = (unsigned)sourceLen;
    stream.next_out = dest;
    stream.avail_out = (unsigned)*destLen;
    stream.zalloc = 0;
    stream.zfree = 0;

    err = sub_826A9A18((char*)&stream, 15, "1.2.3", sizeof(z_stream_s));
    if (err != 0)
        return err;

    err = sub_826A9C38((char*)&stream, 4);
    if (err != 1)
    {
        sub_826AB510((char*)&stream);
        if (err == 2 || (err == -5 && stream.avail_in == 0))
            return -3;
        return err;
    }
    *destLen = stream.total_out;

    return sub_826AB510((char*)&stream);
}
