// z:\rtw\depts\prog\libraries\shared\rwlegacy\src\plcore\bastream.h (PARTIAL: only what callers use; bastream.cpp not written yet)
#ifndef RWLEGACY_BASTREAM_H
#define RWLEGACY_BASTREAM_H

struct RwStream;

// retail 8254AAF8 (Burn name; switches on the stream type: file, memory, custom callback, compressed)
unsigned int RwStreamRead(RwStream* pStream, void* pBuffer, unsigned int nLength);

#endif // RWLEGACY_BASTREAM_H
