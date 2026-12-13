// Byte reversal of a big-endian attribute word (inlined wherever retail needs it; PROVISIONAL name).
#ifndef SWAPBYTES_H
#define SWAPBYTES_H

static inline unsigned int SwapBytes32(unsigned int v)
{
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v & 0xFF00) << 8) | (v << 24);
}

#endif // SWAPBYTES_H
