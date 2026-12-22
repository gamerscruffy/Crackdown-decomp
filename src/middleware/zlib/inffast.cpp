// zlib 1.2.3 inffast.c (retail 826AB8D0), raw inflate_state offsets
#include "zlib_raw.h"

struct code_s {
    unsigned char op;
    unsigned char bits;
    unsigned short val;
};

// inflate_state: mode +0, wsize +0x28, whave +0x2C, write +0x30, window +0x34,
// hold +0x38, bits +0x3C, lencode +0x4C, distcode +0x50, lenbits +0x54, distbits +0x58
void inflate_fast(z_stream_s* strm, unsigned start)
{
    char* state;
    unsigned char* in;
    unsigned char* last;
    unsigned char* out;
    unsigned char* beg;
    unsigned char* end;
    unsigned wsize;
    unsigned whave;
    unsigned write;
    unsigned char* window;
    unsigned long hold;
    unsigned bits;
    code_s* lcode;
    code_s* dcode;
    unsigned lmask;
    unsigned dmask;
    code_s this_;
    unsigned op;
    unsigned len;
    unsigned dist;
    unsigned char* from;

    state = (char*)strm->state;
    in = (unsigned char*)strm->next_in - 1;
    last = in + (strm->avail_in - 5);
    out = strm->next_out - 1;
    beg = out - (start - strm->avail_out);
    end = out + (strm->avail_out - 257);
    wsize = *(unsigned*)(state + 0x28);
    whave = *(unsigned*)(state + 0x2C);
    write = *(unsigned*)(state + 0x30);
    window = *(unsigned char**)(state + 0x34);
    hold = *(unsigned*)(state + 0x38);
    bits = *(unsigned*)(state + 0x3C);
    lcode = *(code_s**)(state + 0x4C);
    dcode = *(code_s**)(state + 0x50);
    lmask = (1U << *(unsigned*)(state + 0x54)) - 1;
    dmask = (1U << *(unsigned*)(state + 0x58)) - 1;

    do {
        if (bits < 15) {
            hold += (unsigned long)(*++in) << bits;
            bits += 8;
            hold += (unsigned long)(*++in) << bits;
            bits += 8;
        }
        this_ = lcode[hold & lmask];
    dolen:
        op = (unsigned)(this_.bits);
        hold >>= op;
        bits -= op;
        op = (unsigned)(this_.op);
        if (op == 0) {
            *++out = (unsigned char)(this_.val);
        }
        else if (op & 16) {
            len = (unsigned)(this_.val);
            op &= 15;
            if (op) {
                if (bits < op) {
                    hold += (unsigned long)(*++in) << bits;
                    bits += 8;
                }
                len += (unsigned)hold & ((1U << op) - 1);
                hold >>= op;
                bits -= op;
            }
            if (bits < 15) {
                hold += (unsigned long)(*++in) << bits;
                bits += 8;
                hold += (unsigned long)(*++in) << bits;
                bits += 8;
            }
            this_ = dcode[hold & dmask];
        dodist:
            op = (unsigned)(this_.bits);
            hold >>= op;
            bits -= op;
            op = (unsigned)(this_.op);
            if (op & 16) {
                dist = (unsigned)(this_.val);
                op &= 15;
                if (bits < op) {
                    hold += (unsigned long)(*++in) << bits;
                    bits += 8;
                    if (bits < op) {
                        hold += (unsigned long)(*++in) << bits;
                        bits += 8;
                    }
                }
                dist += (unsigned)hold & ((1U << op) - 1);
                hold >>= op;
                bits -= op;
                op = (unsigned)(out - beg);
                if (dist > op) {
                    op = dist - op;
                    if (op > whave) {
                        strm->msg = (char*)"invalid distance too far back";
                        *(unsigned*)state = 27;
                        break;
                    }
                    from = window - 1;
                    if (write == 0) {
                        from += wsize - op;
                        if (op < len) {
                            len -= op;
                            do {
                                *++out = *++from;
                            } while (--op);
                            from = out - dist;
                        }
                    }
                    else if (write < op) {
                        from += wsize + write - op;
                        op -= write;
                        if (op < len) {
                            len -= op;
                            do {
                                *++out = *++from;
                            } while (--op);
                            from = window - 1;
                            if (write < len) {
                                op = write;
                                len -= op;
                                do {
                                    *++out = *++from;
                                } while (--op);
                                from = out - dist;
                            }
                        }
                    }
                    else {
                        from += write - op;
                        if (op < len) {
                            len -= op;
                            do {
                                *++out = *++from;
                            } while (--op);
                            from = out - dist;
                        }
                    }
                    while (len > 2) {
                        *++out = *++from;
                        *++out = *++from;
                        *++out = *++from;
                        len -= 3;
                    }
                    if (len) {
                        *++out = *++from;
                        if (len > 1)
                            *++out = *++from;
                    }
                }
                else {
                    from = out - dist;
                    do {
                        *++out = *++from;
                        *++out = *++from;
                        *++out = *++from;
                        len -= 3;
                    } while (len > 2);
                    if (len) {
                        *++out = *++from;
                        if (len > 1)
                            *++out = *++from;
                    }
                }
            }
            else if ((op & 64) == 0) {
                this_ = dcode[this_.val + (hold & ((1U << op) - 1))];
                goto dodist;
            }
            else {
                strm->msg = (char*)"invalid distance code";
                *(unsigned*)state = 27;
                break;
            }
        }
        else if ((op & 64) == 0) {
            this_ = lcode[this_.val + (hold & ((1U << op) - 1))];
            goto dolen;
        }
        else if (op & 32) {
            *(unsigned*)state = 11;
            break;
        }
        else {
            strm->msg = (char*)"invalid literal/length code";
            *(unsigned*)state = 27;
            break;
        }
    } while (in < last && out < end);

    len = bits >> 3;
    in -= len;
    bits -= len << 3;
    hold &= (1U << bits) - 1;

    strm->next_in = in + 1;
    strm->next_out = out + 1;
    strm->avail_in = (unsigned)(in < last ? 5 + (last - in) : 5 - (in - last));
    strm->avail_out = (unsigned)(out < end ? 257 + (end - out) : 257 - (out - end));
    *(unsigned*)(state + 0x38) = (unsigned)hold;
    *(unsigned*)(state + 0x3C) = bits;
}
