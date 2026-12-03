// z:\rtw\depts\prog\libraries\shared\rwlegacy\src\plcore\bastream.h (PARTIAL: only what callers use; bastream.cpp not written yet)
#ifndef RWLEGACY_BASTREAM_H
#define RWLEGACY_BASTREAM_H

struct RwStream;

// retail 8254AAF8 (Burn name; switches on the stream type: file, memory, custom callback, compressed)
unsigned int RwStreamRead(RwStream* pStream, void* pBuffer, unsigned int nLength);

// RenderWare's byte-order fix-up for little-endian stream data (RWS attribute payloads among them). On the big-endian
// Xbox 360 it swaps each 32-bit word in place; retail inlines the swap (as the CD2 decomp found in its HandleAttributes).
inline void RwMemNative32(void* mem, unsigned int size)
{
    unsigned int* pWords = (unsigned int*)mem;
    for (unsigned int i = 0; i < size / 4; ++i)
    {
        unsigned int x = pWords[i];
        pWords[i] = (x >> 24) | ((x >> 8) & 0xFF00) | ((x << 8) & 0xFF0000) | (x << 24);
    }
}

#endif // RWLEGACY_BASTREAM_H
