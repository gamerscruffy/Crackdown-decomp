// zlib 1.2.3 crc32.c, BYFOUR big-endian path (retail 826ABDC0)
// crc_table[4..7] in retail at 8206D660 (4 contiguous 256-word tables)
extern const unsigned int Glob_8206D660[4][256];
#define crc_table_big Glob_8206D660

#define REV(w) ((((w)>>24)&0xff)+(((w)>>8)&0xff00)+(((w)&0xff00)<<8)+(((w)&0xff)<<24))

#define DOBIG4 c ^= *++buf4; \
        c = crc_table_big[0][c & 0xff] ^ crc_table_big[1][(c >> 8) & 0xff] ^ \
            crc_table_big[2][(c >> 16) & 0xff] ^ crc_table_big[3][c >> 24]
#define DOBIG32 DOBIG4; DOBIG4; DOBIG4; DOBIG4; DOBIG4; DOBIG4; DOBIG4; DOBIG4

unsigned long crc32_big(unsigned long crc, const unsigned char* buf, unsigned int len);

unsigned long crc32(unsigned long crc, const unsigned char* buf, unsigned int len)
{
    if (buf == 0) return 0UL;
    return crc32_big(crc, buf, len);
}

unsigned long crc32_big(unsigned long crc, const unsigned char* buf, unsigned int len)
{
    unsigned int c;
    const unsigned int* buf4;

    c = REV((unsigned int)crc);
    c = ~c;
    while (len && ((unsigned long)buf & 3)) {
        c = crc_table_big[0][(c >> 24) ^ *buf++] ^ (c << 8);
        len--;
    }

    buf4 = (const unsigned int*)(const void*)buf;
    buf4--;
    while (len >= 32) {
        DOBIG32;
        len -= 32;
    }
    while (len >= 4) {
        DOBIG4;
        len -= 4;
    }
    buf4++;
    buf = (const unsigned char*)buf4;

    if (len) do {
        c = crc_table_big[0][(c >> 24) ^ *buf++] ^ (c << 8);
    } while (--len);
    c = ~c;
    return (unsigned long)(REV(c));
}
