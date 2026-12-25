// zlib 1.2.3 inflate.c
#include <string.h>
#include "zlib_raw.h"


extern void* sub_826AC160(void* opaque, unsigned items, unsigned size);   // zcalloc
extern void sub_826AC168(void* opaque, void* address);                    // zcfree

// retail 826A9990 (inflateReset, zlib 1.2.3)
int sub_826A9990(z_stream_s* strm)
{
    if (strm == 0 || strm->state == 0)
        return -2;
    char* state = (char*)strm->state;
    strm->total_in = strm->total_out = *(unsigned long*)(state + 0x1C) = 0;
    strm->msg = 0;
    strm->adler = 1;
    *(unsigned*)(state + 0x00) = 0;
    *(int*)(state + 0x04) = 0;
    *(int*)(state + 0x0C) = 0;
    *(unsigned*)(state + 0x14) = 0x8000;
    *(void**)(state + 0x20) = 0;
    *(unsigned*)(state + 0x28) = 0;
    *(unsigned*)(state + 0x2C) = 0;
    *(unsigned*)(state + 0x30) = 0;
    *(unsigned long*)(state + 0x38) = 0;
    *(unsigned*)(state + 0x3C) = 0;
    *(void**)(state + 0x4C) = state + 0x530;
    *(void**)(state + 0x50) = state + 0x530;
    *(void**)(state + 0x6C) = state + 0x530;
    return 0;
}

// retail 826A9A18 (inflateInit2_ with the version/size/windowBits arguments pruned by LTCG: windowBits 15)
int inflateInit2_(z_stream_s* strm)
{
    if (strm == 0)
        return -2;
    strm->msg = 0;
    if (strm->zalloc == 0)
    {
        strm->opaque = 0;
        strm->zalloc = sub_826AC160;
    }
    if (strm->zfree == 0)
        strm->zfree = sub_826AC168;
    char* state = (char*)strm->zalloc(strm->opaque, 1, 0x2530);
    if (state == 0)
        return -4;
    strm->state = state;
    *(void**)(state + 0x34) = 0;
    *(int*)(state + 8) = 1;
    *(int*)(state + 0x24) = 15;
    return sub_826A9990(strm);
}

// retail 826A9AE0 (inflate.c updatewindow): copies the last `out` bytes of output into the sliding window.
// inflate_state: wbits +0x24, wsize +0x28, whave +0x2C, write +0x30, window +0x34.
int updatewindow(z_stream_s* strm, unsigned out)
{
    char* state = (char*)strm->state;
    unsigned copy, dist;

    if (*(unsigned char**)(state + 0x34) == 0)
    {
        *(void**)(state + 0x34) = strm->zalloc(strm->opaque, 1u << *(unsigned*)(state + 0x24), 1);
        if (*(unsigned char**)(state + 0x34) == 0)
            return 1;
    }
    if (*(unsigned*)(state + 0x28) == 0)
    {
        *(unsigned*)(state + 0x28) = 1u << *(unsigned*)(state + 0x24);
        *(unsigned*)(state + 0x30) = 0;
        *(unsigned*)(state + 0x2C) = 0;
    }
    copy = out - strm->avail_out;
    if (copy >= *(unsigned*)(state + 0x28))
    {
        memcpy(*(unsigned char**)(state + 0x34), strm->next_out - *(unsigned*)(state + 0x28), *(unsigned*)(state + 0x28));
        *(unsigned*)(state + 0x30) = 0;
        *(unsigned*)(state + 0x2C) = *(unsigned*)(state + 0x28);
    }
    else
    {
        dist = *(unsigned*)(state + 0x28) - *(unsigned*)(state + 0x30);
        if (dist > copy)
            dist = copy;
        memcpy(*(unsigned char**)(state + 0x34) + *(unsigned*)(state + 0x30), strm->next_out - copy, dist);
        copy -= dist;
        if (copy)
        {
            memcpy(*(unsigned char**)(state + 0x34), strm->next_out - copy, copy);
            *(unsigned*)(state + 0x30) = copy;
            *(unsigned*)(state + 0x2C) = *(unsigned*)(state + 0x28);
        }
        else
        {
            *(unsigned*)(state + 0x30) += dist;
            if (*(unsigned*)(state + 0x30) == *(unsigned*)(state + 0x28))
                *(unsigned*)(state + 0x30) = 0;
            if (*(unsigned*)(state + 0x2C) < *(unsigned*)(state + 0x28))
                *(unsigned*)(state + 0x2C) += dist;
        }
    }
    return 0;
}

// ---- retail 826A9C38 inflate() (zlib 1.2.3, GUNZIP + BUILDFIXED) ----
extern unsigned long adler32(unsigned long adler, const unsigned char* buf, unsigned int len);
extern unsigned long crc32(unsigned long crc, const unsigned char* buf, unsigned int len);

struct inflate_code {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
};
extern int inflate_table(int type, unsigned short* lens, unsigned codes,
                         inflate_code** table, unsigned* bits, unsigned short* work);
extern void inflate_fast(z_stream_s* strm, unsigned start);

#define ST(off, type) (*(type*)(state + (off)))
#define S_MODE    ST(0x00, unsigned)
#define S_LAST    ST(0x04, int)
#define S_WRAP    ST(0x08, int)
#define S_HAVEDICT ST(0x0C, int)
#define S_FLAGS   ST(0x10, int)
#define S_DMAX    ST(0x14, unsigned)
#define S_CHECK   ST(0x18, unsigned long)
#define S_TOTAL   ST(0x1C, unsigned long)
#define S_HEAD    ST(0x20, char*)
#define S_WBITS   ST(0x24, unsigned)
#define S_WSIZE   ST(0x28, unsigned)
#define S_WHAVE   ST(0x2C, unsigned)
#define S_WRITE   ST(0x30, unsigned)
#define S_WINDOW  ST(0x34, unsigned char*)
#define S_HOLD    ST(0x38, unsigned long)
#define S_BITS    ST(0x3C, unsigned)
#define S_LENGTH  ST(0x40, unsigned)
#define S_OFFSET  ST(0x44, unsigned)
#define S_EXTRA   ST(0x48, unsigned)
#define S_LENCODE ST(0x4C, inflate_code*)
#define S_DISTCODE ST(0x50, inflate_code*)
#define S_LENBITS ST(0x54, unsigned)
#define S_DISTBITS ST(0x58, unsigned)
#define S_NCODE   ST(0x5C, unsigned)
#define S_NLEN    ST(0x60, unsigned)
#define S_NDIST   ST(0x64, unsigned)
#define S_HAVE    ST(0x68, unsigned)
#define S_NEXT    ST(0x6C, inflate_code*)
#define S_LENS    ((unsigned short*)(state + 0x70))
#define S_WORK    ((unsigned short*)(state + 0x2F0))
#define S_CODES   ((inflate_code*)(state + 0x530))

// gz_header: time +4, xflags +8, os +0xC, extra +0x10, extra_len +0x14, extra_max +0x18,
// name +0x1C, name_max +0x20, comment +0x24, comm_max +0x28, hcrc +0x2C, done +0x30
#define H(off, type) (*(type*)(head + (off)))

static void inflate_fixedtables(char* state)
{
    static int virgin = 1;
    static inflate_code lenfix[512];
    static inflate_code distfix[32];

    if (virgin) {
        unsigned sym, bits;
        static inflate_code* next;

        sym = 0;
        while (sym < 144) S_LENS[sym++] = 8;
        while (sym < 256) S_LENS[sym++] = 9;
        while (sym < 280) S_LENS[sym++] = 7;
        while (sym < 288) S_LENS[sym++] = 8;
        next = lenfix;
        bits = 9;
        inflate_table(1, S_LENS, 288, &next, &bits, S_WORK);

        sym = 0;
        while (sym < 32) S_LENS[sym++] = 5;
        next = distfix;
        bits = 5;
        inflate_table(2, S_LENS, 32, &next, &bits, S_WORK);

        virgin = 0;
    }
    S_LENCODE = lenfix;
    S_LENBITS = 9;
    S_DISTCODE = distfix;
    S_DISTBITS = 5;
}

#define PULLBYTE() \
    do { \
        if (have == 0) goto inf_leave; \
        have--; \
        hold += (unsigned long)(*next++) << bits; \
        bits += 8; \
    } while (0)
#define NEEDBITS(n) \
    do { while (bits < (unsigned)(n)) PULLBYTE(); } while (0)
#define BITS(n) ((unsigned)hold & ((1U << (n)) - 1))
#define DROPBITS(n) \
    do { hold >>= (n); bits -= (unsigned)(n); } while (0)
#define INITBITS() \
    do { hold = 0; bits = 0; } while (0)
#define BYTEBITS() \
    do { hold >>= bits & 7; bits -= bits & 7; } while (0)
#define NEEDBITS_ZERO() 0
#define UPDATE_CHECK_CRC4() \
    do { hbuf[0] = (unsigned char)(hold); hbuf[1] = (unsigned char)(hold >> 8); \
         hbuf[2] = (unsigned char)(hold >> 16); hbuf[3] = (unsigned char)(hold >> 24); \
         S_CHECK = crc32(S_CHECK, hbuf, 4); } while (0)
#define CRC2() \
    do { hbuf[0] = (unsigned char)(hold); hbuf[1] = (unsigned char)(hold >> 8); \
         S_CHECK = crc32(S_CHECK, hbuf, 2); } while (0)
#define REVERSE(q) \
    ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

int inflate(z_stream_s* strm, int flush)
{
    char* state;
    const unsigned char* next;
    unsigned char* put;
    unsigned have, left;
    unsigned long hold;
    unsigned bits;
    unsigned in, out;
    unsigned copy;
    unsigned char* from;
    inflate_code this_;
    inflate_code last;
    unsigned len;
    int ret;
    unsigned char hbuf[4];
    static const unsigned short order[19] =
        {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};

    if (strm == 0 || strm->state == 0 || strm->next_out == 0 ||
        (strm->next_in == 0 && strm->avail_in != 0))
        return -2;

    state = (char*)strm->state;
    if (S_MODE == 11) S_MODE = 12;
    put = strm->next_out;
    left = strm->avail_out;
    next = strm->next_in;
    have = strm->avail_in;
    hold = S_HOLD;
    bits = S_BITS;
    in = have;
    out = left;
    ret = 0;
    for (;;)
        switch (S_MODE) {
        case 0:
            if (S_WRAP == 0) {
                S_MODE = 12;
                break;
            }
            NEEDBITS(16);
            if ((S_WRAP & 2) && hold == 0x8b1f) {
                S_CHECK = crc32(0L, 0, 0);
                CRC2();
                INITBITS();
                S_MODE = 1;
                break;
            }
            S_FLAGS = 0;
            if (S_HEAD != 0)
                *(int*)(S_HEAD + 0x30) = -1;
            if (!(S_WRAP & 1) ||
                ((BITS(8) << 8) + (hold >> 8)) % 31) {
                strm->msg = (char*)"incorrect header check";
                S_MODE = 27;
                break;
            }
            if (BITS(4) != 8) {
                strm->msg = (char*)"unknown compression method";
                S_MODE = 27;
                break;
            }
            DROPBITS(4);
            len = BITS(4) + 8;
            if (len > S_WBITS) {
                strm->msg = (char*)"invalid window size";
                S_MODE = 27;
                break;
            }
            S_DMAX = 1U << len;
            strm->adler = S_CHECK = adler32(0L, 0, 0);
            S_MODE = hold & 0x200 ? 10 : 11;
            INITBITS();
            break;
        case 1:
            NEEDBITS(16);
            S_FLAGS = (int)(hold);
            if ((S_FLAGS & 0xff) != 8) {
                strm->msg = (char*)"unknown compression method";
                S_MODE = 27;
                break;
            }
            if (S_FLAGS & 0xe000) {
                strm->msg = (char*)"unknown header flags set";
                S_MODE = 27;
                break;
            }
            if (S_HEAD != 0)
                *(int*)(S_HEAD + 0) = (int)((hold >> 8) & 1);
            if (S_FLAGS & 0x0200) CRC2();
            INITBITS();
            S_MODE = 2;
        case 2:
            NEEDBITS(32);
            if (S_HEAD != 0)
                *(unsigned long*)(S_HEAD + 4) = hold;
            if (S_FLAGS & 0x0200) UPDATE_CHECK_CRC4();
            INITBITS();
            S_MODE = 3;
        case 3:
            NEEDBITS(16);
            if (S_HEAD != 0) {
                *(int*)(S_HEAD + 8) = (int)(hold & 0xff);
                *(int*)(S_HEAD + 0xC) = (int)(hold >> 8);
            }
            if (S_FLAGS & 0x0200) CRC2();
            INITBITS();
            S_MODE = 4;
        case 4:
            if (S_FLAGS & 0x0400) {
                NEEDBITS(16);
                S_LENGTH = (unsigned)(hold);
                if (S_HEAD != 0)
                    *(unsigned*)(S_HEAD + 0x14) = (unsigned)hold;
                if (S_FLAGS & 0x0200) CRC2();
                INITBITS();
            }
            else if (S_HEAD != 0)
                *(void**)(S_HEAD + 0x10) = 0;
            S_MODE = 5;
        case 5:
            if (S_FLAGS & 0x0400) {
                copy = S_LENGTH;
                if (copy > have) copy = have;
                if (copy) {
                    if (S_HEAD != 0 && *(unsigned char**)(S_HEAD + 0x10) != 0) {
                        len = *(unsigned*)(S_HEAD + 0x14) - S_LENGTH;
                        memcpy(*(unsigned char**)(S_HEAD + 0x10) + len, next,
                               len + copy > *(unsigned*)(S_HEAD + 0x18) ?
                               *(unsigned*)(S_HEAD + 0x18) - len : copy);
                    }
                    if (S_FLAGS & 0x0200)
                        S_CHECK = crc32(S_CHECK, next, copy);
                    have -= copy;
                    next += copy;
                    S_LENGTH -= copy;
                }
                if (S_LENGTH) goto inf_leave;
            }
            S_LENGTH = 0;
            S_MODE = 6;
        case 6:
            if (S_FLAGS & 0x0800) {
                if (have == 0) goto inf_leave;
                copy = 0;
                do {
                    len = (unsigned)(next[copy++]);
                    if (S_HEAD != 0 && *(unsigned char**)(S_HEAD + 0x1C) != 0 &&
                        S_LENGTH < *(unsigned*)(S_HEAD + 0x20))
                        (*(unsigned char**)(S_HEAD + 0x1C))[S_LENGTH++] = (unsigned char)len;
                } while (len && copy < have);
                if (S_FLAGS & 0x0200)
                    S_CHECK = crc32(S_CHECK, next, copy);
                have -= copy;
                next += copy;
                if (len) goto inf_leave;
            }
            else if (S_HEAD != 0)
                *(void**)(S_HEAD + 0x1C) = 0;
            S_LENGTH = 0;
            S_MODE = 7;
        case 7:
            if (S_FLAGS & 0x1000) {
                if (have == 0) goto inf_leave;
                copy = 0;
                do {
                    len = (unsigned)(next[copy++]);
                    if (S_HEAD != 0 && *(unsigned char**)(S_HEAD + 0x24) != 0 &&
                        S_LENGTH < *(unsigned*)(S_HEAD + 0x28))
                        (*(unsigned char**)(S_HEAD + 0x24))[S_LENGTH++] = (unsigned char)len;
                } while (len && copy < have);
                if (S_FLAGS & 0x0200)
                    S_CHECK = crc32(S_CHECK, next, copy);
                have -= copy;
                next += copy;
                if (len) goto inf_leave;
            }
            else if (S_HEAD != 0)
                *(void**)(S_HEAD + 0x24) = 0;
            S_MODE = 8;
        case 8:
            if (S_FLAGS & 0x0200) {
                NEEDBITS(16);
                if (hold != (S_CHECK & 0xffff)) {
                    strm->msg = (char*)"header crc mismatch";
                    S_MODE = 27;
                    break;
                }
                INITBITS();
            }
            if (S_HEAD != 0) {
                *(int*)(S_HEAD + 0x2C) = (S_FLAGS >> 9) & 1;
                *(int*)(S_HEAD + 0x30) = 1;
            }
            strm->adler = S_CHECK = crc32(0L, 0, 0);
            S_MODE = 11;
            break;
        case 9:
            NEEDBITS(32);
            strm->adler = S_CHECK = REVERSE(hold);
            INITBITS();
            S_MODE = 10;
        case 10:
            if (S_HAVEDICT == 0) {
                strm->next_out = put;
                strm->avail_out = left;
                strm->next_in = next;
                strm->avail_in = have;
                S_HOLD = hold;
                S_BITS = bits;
                return 2;
            }
            strm->adler = S_CHECK = adler32(0L, 0, 0);
            S_MODE = 11;
        case 11:
            if (flush == 5) goto inf_leave;
        case 12:
            if (S_LAST) {
                BYTEBITS();
                S_MODE = 24;
                break;
            }
            NEEDBITS(3);
            S_LAST = BITS(1);
            DROPBITS(1);
            switch (BITS(2)) {
            case 0:
                S_MODE = 13;
                break;
            case 1:
                inflate_fixedtables(state);
                S_MODE = 18;
                break;
            case 2:
                S_MODE = 15;
                break;
            case 3:
                strm->msg = (char*)"invalid block type";
                S_MODE = 27;
            }
            DROPBITS(2);
            break;
        case 13:
            BYTEBITS();
            NEEDBITS(32);
            if ((hold & 0xffff) != ((hold >> 16) ^ 0xffff)) {
                strm->msg = (char*)"invalid stored block lengths";
                S_MODE = 27;
                break;
            }
            S_LENGTH = (unsigned)hold & 0xffff;
            INITBITS();
            S_MODE = 14;
        case 14:
            copy = S_LENGTH;
            if (copy) {
                if (copy > have) copy = have;
                if (copy > left) copy = left;
                if (copy == 0) goto inf_leave;
                memcpy(put, next, copy);
                have -= copy;
                next += copy;
                left -= copy;
                put += copy;
                S_LENGTH -= copy;
                break;
            }
            S_MODE = 11;
            break;
        case 15:
            NEEDBITS(14);
            S_NLEN = BITS(5) + 257;
            DROPBITS(5);
            S_NDIST = BITS(5) + 1;
            DROPBITS(5);
            S_NCODE = BITS(4) + 4;
            DROPBITS(4);
            if (S_NLEN > 286 || S_NDIST > 30) {
                strm->msg = (char*)"too many length or distance symbols";
                S_MODE = 27;
                break;
            }
            S_HAVE = 0;
            S_MODE = 16;
        case 16:
            while (S_HAVE < S_NCODE) {
                NEEDBITS(3);
                S_LENS[order[S_HAVE++]] = (unsigned short)BITS(3);
                DROPBITS(3);
            }
            while (S_HAVE < 19)
                S_LENS[order[S_HAVE++]] = 0;
            S_NEXT = S_CODES;
            S_LENCODE = S_NEXT;
            S_LENBITS = 7;
            ret = inflate_table(0, S_LENS, 19, &S_NEXT, &S_LENBITS, S_WORK);
            if (ret) {
                strm->msg = (char*)"invalid code lengths set";
                S_MODE = 27;
                break;
            }
            S_HAVE = 0;
            S_MODE = 17;
        case 17:
            while (S_HAVE < S_NLEN + S_NDIST) {
                for (;;) {
                    this_ = S_LENCODE[BITS(S_LENBITS)];
                    if ((unsigned)(this_.bits) <= bits) break;
                    PULLBYTE();
                }
                if (this_.val < 16) {
                    NEEDBITS(this_.bits);
                    DROPBITS(this_.bits);
                    S_LENS[S_HAVE++] = this_.val;
                }
                else {
                    if (this_.val == 16) {
                        NEEDBITS(this_.bits + 2);
                        DROPBITS(this_.bits);
                        if (S_HAVE == 0) {
                            strm->msg = (char*)"invalid bit length repeat";
                            S_MODE = 27;
                            break;
                        }
                        len = S_LENS[S_HAVE - 1];
                        copy = 3 + BITS(2);
                        DROPBITS(2);
                    }
                    else if (this_.val == 17) {
                        NEEDBITS(this_.bits + 3);
                        DROPBITS(this_.bits);
                        len = 0;
                        copy = 3 + BITS(3);
                        DROPBITS(3);
                    }
                    else {
                        NEEDBITS(this_.bits + 7);
                        DROPBITS(this_.bits);
                        len = 0;
                        copy = 11 + BITS(7);
                        DROPBITS(7);
                    }
                    if (S_HAVE + copy > S_NLEN + S_NDIST) {
                        strm->msg = (char*)"invalid bit length repeat";
                        S_MODE = 27;
                        break;
                    }
                    while (copy--)
                        S_LENS[S_HAVE++] = (unsigned short)len;
                }
            }
            if (S_MODE == 27) break;

            if (S_LENS[256] == 0) {
                strm->msg = (char*)"invalid code -- missing end-of-block";
                S_MODE = 27;
                break;
            }

            S_NEXT = S_CODES;
            S_LENCODE = S_NEXT;
            S_LENBITS = 9;
            ret = inflate_table(1, S_LENS, S_NLEN, &S_NEXT, &S_LENBITS, S_WORK);
            if (ret) {
                strm->msg = (char*)"invalid literal/lengths set";
                S_MODE = 27;
                break;
            }
            S_DISTCODE = S_NEXT;
            S_DISTBITS = 6;
            ret = inflate_table(2, S_LENS + S_NLEN, S_NDIST, &S_NEXT, &S_DISTBITS, S_WORK);
            if (ret) {
                strm->msg = (char*)"invalid distances set";
                S_MODE = 27;
                break;
            }
            S_MODE = 18;
        case 18:
            if (have >= 6 && left >= 258) {
                strm->next_out = put;
                strm->avail_out = left;
                strm->next_in = next;
                strm->avail_in = have;
                S_HOLD = hold;
                S_BITS = bits;
                inflate_fast(strm, out);
                put = strm->next_out;
                left = strm->avail_out;
                next = strm->next_in;
                have = strm->avail_in;
                hold = S_HOLD;
                bits = S_BITS;
                break;
            }
            for (;;) {
                this_ = S_LENCODE[BITS(S_LENBITS)];
                if ((unsigned)(this_.bits) <= bits) break;
                PULLBYTE();
            }
            if (this_.op && (this_.op & 0xf0) == 0) {
                last = this_;
                for (;;) {
                    this_ = S_LENCODE[last.val + (BITS(last.bits + last.op) >> last.bits)];
                    if ((unsigned)(last.bits + this_.bits) <= bits) break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
            }
            DROPBITS(this_.bits);
            S_LENGTH = (unsigned)this_.val;
            if ((int)(this_.op) == 0) {
                S_MODE = 23;
                break;
            }
            if (this_.op & 32) {
                S_MODE = 11;
                break;
            }
            if (this_.op & 64) {
                strm->msg = (char*)"invalid literal/length code";
                S_MODE = 27;
                break;
            }
            S_EXTRA = (unsigned)(this_.op) & 15;
            S_MODE = 19;
        case 19:
            if (S_EXTRA) {
                NEEDBITS(S_EXTRA);
                S_LENGTH += BITS(S_EXTRA);
                DROPBITS(S_EXTRA);
            }
            S_MODE = 20;
        case 20:
            for (;;) {
                this_ = S_DISTCODE[BITS(S_DISTBITS)];
                if ((unsigned)(this_.bits) <= bits) break;
                PULLBYTE();
            }
            if ((this_.op & 0xf0) == 0) {
                last = this_;
                for (;;) {
                    this_ = S_DISTCODE[last.val + (BITS(last.bits + last.op) >> last.bits)];
                    if ((unsigned)(last.bits + this_.bits) <= bits) break;
                    PULLBYTE();
                }
                DROPBITS(last.bits);
            }
            DROPBITS(this_.bits);
            if (this_.op & 64) {
                strm->msg = (char*)"invalid distance code";
                S_MODE = 27;
                break;
            }
            S_OFFSET = (unsigned)this_.val;
            S_EXTRA = (unsigned)(this_.op) & 15;
            S_MODE = 21;
        case 21:
            if (S_EXTRA) {
                NEEDBITS(S_EXTRA);
                S_OFFSET += BITS(S_EXTRA);
                DROPBITS(S_EXTRA);
            }
            S_MODE = 22;
        case 22:
            if (left == 0) goto inf_leave;
            copy = out - left;
            if (S_OFFSET > copy) {
                copy = S_OFFSET - copy;
                if (copy > S_WHAVE) {
                    strm->msg = (char*)"invalid distance too far back";
                    S_MODE = 27;
                    break;
                }
                if (copy > S_WRITE) {
                    copy -= S_WRITE;
                    from = S_WINDOW + (S_WSIZE - copy);
                }
                else
                    from = S_WINDOW + (S_WRITE - copy);
                if (copy > S_LENGTH) copy = S_LENGTH;
            }
            else {
                from = put - S_OFFSET;
                copy = S_LENGTH;
            }
            if (copy > left) copy = left;
            left -= copy;
            S_LENGTH -= copy;
            do {
                *put++ = *from++;
            } while (--copy);
            if (S_LENGTH == 0) S_MODE = 18;
            break;
        case 23:
            if (left == 0) goto inf_leave;
            *put++ = (unsigned char)(S_LENGTH);
            left--;
            S_MODE = 18;
            break;
        case 24:
            if (S_WRAP) {
                NEEDBITS(32);
                out -= left;
                strm->total_out += out;
                S_TOTAL += out;
                if (out)
                    strm->adler = S_CHECK =
                        (S_FLAGS ? crc32(S_CHECK, put - out, out) : adler32(S_CHECK, put - out, out));
                out = left;
                if ((S_FLAGS ? hold : REVERSE(hold)) != S_CHECK) {
                    strm->msg = (char*)"incorrect data check";
                    S_MODE = 27;
                    break;
                }
                INITBITS();
            }
            S_MODE = 25;
        case 25:
            if (S_WRAP && S_FLAGS) {
                NEEDBITS(32);
                if (hold != (S_TOTAL & 0xffffffffUL)) {
                    strm->msg = (char*)"incorrect length check";
                    S_MODE = 27;
                    break;
                }
                INITBITS();
            }
            S_MODE = 26;
        case 26:
            ret = 1;
            goto inf_leave;
        case 27:
            ret = -3;
            goto inf_leave;
        case 28:
            return -4;
        case 29:
        default:
            return -2;
        }

inf_leave:
    strm->next_out = put;
    strm->avail_out = left;
    strm->next_in = next;
    strm->avail_in = have;
    S_HOLD = hold;
    S_BITS = bits;

    if (S_WSIZE || (S_MODE < 27 && (S_MODE < 24 || flush != 4)))
        if (updatewindow(strm, out)) {
            S_MODE = 28;
            return -4;
        }
    in -= strm->avail_in;
    out -= strm->avail_out;
    strm->total_in += in;
    strm->total_out += out;
    S_TOTAL += out;
    if (S_WRAP && out)
        strm->adler = S_CHECK =
            (S_FLAGS ? crc32(S_CHECK, strm->next_out - out, out) : adler32(S_CHECK, strm->next_out - out, out));
    strm->data_type = (int)S_BITS + (S_LAST ? 64 : 0) +
                      (S_MODE == 11 ? 128 : 0);
    if (((in == 0 && out == 0) || flush == 4) && ret == 0)
        ret = -5;
    return ret;
}

// retail 826AB510. The inflate_state's window pointer is at +0x34.
int inflateEnd(z_stream_s* strm)
{
    if (strm == 0 || strm->state == 0 || strm->zfree == 0)
        return -2;
    char* state = (char*)strm->state;
    if (*(void**)(state + 0x34) != 0)
        strm->zfree(strm->opaque, *(void**)(state + 0x34));
    strm->zfree(strm->opaque, strm->state);
    strm->state = 0;
    return 0;
}
