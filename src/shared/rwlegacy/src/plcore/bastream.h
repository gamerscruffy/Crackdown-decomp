// z:\rtw\depts\prog\libraries\shared\rwlegacy\src\plcore\bastream.h (PARTIAL: only what callers use; bastream.cpp not written yet)
#ifndef RWLEGACY_BASTREAM_H
#define RWLEGACY_BASTREAM_H

struct RwStream;

// RenderWare's RwChunkHeaderInfo (20 bytes).
struct RwChunkHeaderInfo
{
    unsigned int type;     // +0x00
    unsigned int length;   // +0x04
    unsigned int version;  // +0x08
    unsigned int buildNum; // +0x0C
    int isComplex;         // +0x10
};

// retail 8254A778 (RenderWare API name; reads the chunk header, fills the info, 0 on failure)
RwStream* RwStreamReadChunkHeaderInfo(RwStream* pStream, RwChunkHeaderInfo* pChunkHeaderInfo);

// retail 8254AAF8 (Burn name; switches on the stream type: file, memory, custom callback, compressed)
unsigned int RwStreamRead(RwStream* pStream, void* pBuffer, unsigned int nLength);

// retail 8254A688 (RenderWare API name; reads nSize bytes, then byte-swaps them as 16-bit values; 0 on failure)
RwStream* RwStreamReadInt16(RwStream* pStream, void* pBuffer, unsigned int nSize);

// retail 8254ADC0 (RenderWare API name; advances the stream by nOffset bytes)
RwStream* RwStreamSkip(RwStream* pStream, unsigned int nOffset);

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

// The 16-bit form: swaps each halfword in place (retail inlines it; cGamePrototype::HandleAttributes 8238B6E0).
inline void RwMemNative16(void* mem, unsigned int size)
{
    unsigned short* pHalves = (unsigned short*)mem;
    for (unsigned int i = 0; i < size / 2; ++i)
    {
        unsigned short x = pHalves[i];
        pHalves[i] = (unsigned short)((x << 8) | (x >> 8));
    }
}

#endif // RWLEGACY_BASTREAM_H
