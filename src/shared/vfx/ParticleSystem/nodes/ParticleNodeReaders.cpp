// cParticleEffectNode-derived property nodes created from a packed data stream (PROVISIONAL names: the node
// classes are unmodeled). Each factory allocates the node, stores its vtable, and consumes the data cursor
// (*pCursor), either word-aligned (+3 & ~3, node keeps the aligned pointer) or as a plain index.
#include "fundamental/Memory.h"

extern char Vtbl_820DAC98[];
extern char Vtbl_820DACEC[];
extern char Vtbl_820DAD64[];
extern char Vtbl_820DADB8[];
extern char Vtbl_820DADDC[];
extern char Vtbl_820DAE00[];
extern char Vtbl_820DAE34[];
extern char Vtbl_820DAE70[];
extern char Vtbl_820DAE94[];
extern char Vtbl_820DAF58[];
extern char Vtbl_820DAFDC[];
extern char Vtbl_820DB000[];

#define PNR_FILE "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h"

// Node holding an aligned pointer into the data stream at slot nSlot (+0xC or +0x34).
#define PNR_ALLOC(nSize) new((eMemType)0x2C, PNR_FILE, 0x171) char[nSize]

// retail 825F6270
void* ParticleNodeRead_825F6270(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x10);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DAC98;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 4;
    return p;
}

// retail 825F64B8
void* ParticleNodeRead_825F64B8(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x14);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DACEC;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 8;
    p[4] = *(unsigned*)p[3];
    return p;
}

// retail 825F6758
void* ParticleNodeRead_825F6758(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x14);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DAD64;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 8;
    p[4] = *(unsigned*)p[3];
    return p;
}

// retail 825F69D8
void* ParticleNodeRead_825F69D8(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x14);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DADB8;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 0xC;
    p[4] = *(unsigned*)(p[3] + 4);
    return p;
}

// retail 825F6AF0 (unaligned index cursor)
void* ParticleNodeRead_825F6AF0(void* pThis, int* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x10);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DADDC;
    p[2] = 0;
    p[3] = *pCursor;
    *pCursor = *pCursor + 1;
    return p;
}

// retail 825F6BE0
void* ParticleNodeRead_825F6BE0(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x10);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DAE00;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 0x10;
    return p;
}

// retail 825F6D90 (unaligned index cursor, index stored at +0x50)
void* ParticleNodeRead_825F6D90(void* pThis, int* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x60);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DAE34;
    p[2] = 0;
    p[0x14] = *pCursor;
    *pCursor = *pCursor + 1;
    return p;
}

// retail 825F6EC8
void* ParticleNodeRead_825F6EC8(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x40);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DAE70;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[0xD] = nAligned;
    *pCursor = *pCursor + 0x10;
    p[0xE] = *(unsigned*)p[0xD];
    p[0xF] = ((unsigned*)p[0xD])[2];
    return p;
}

// retail 825F7000
void* ParticleNodeRead_825F7000(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x10);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DAE94;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 0x14;
    return p;
}

// retail 825F7510
void* ParticleNodeRead_825F7510(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x14);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DAF58;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 8;
    p[4] = *(unsigned*)p[3];
    return p;
}

// retail 825F77F0
void* ParticleNodeRead_825F77F0(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x14);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DAFDC;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 8;
    p[4] = *(unsigned*)p[3];
    return p;
}

// retail 825F7910
void* ParticleNodeRead_825F7910(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x14);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DB000;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 8;
    p[4] = *(unsigned*)p[3];
    return p;
}

extern char Vtbl_820DB12C[];

// retail 825F8060
void* ParticleNodeRead_825F8060(void* pThis, unsigned* pCursor)
{
    unsigned* p = (unsigned*)PNR_ALLOC(0x14);
    if (!p) return 0;
    p[1] = 0;
    *(char**)p = Vtbl_820DB12C;
    p[2] = 0;
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    p[3] = nAligned;
    *pCursor = *pCursor + 8;
    p[4] = *(unsigned*)p[3];
    return p;
}
