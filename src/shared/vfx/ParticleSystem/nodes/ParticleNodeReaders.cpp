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
extern char Vtbl_820DB178[];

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

// ---------------------------------------------------------------------------------------------------------
// Virtual methods of the same data-stream node classes (PROVISIONAL names ParticleNode_SlotN_ADDR; node classes
// unmodeled). "Skip" slots advance the cursor past the node's packed data; "InPlace" slots construct the node
// into caller-provided memory (r5) and consume the cursor like the matching Read factory above.
// ---------------------------------------------------------------------------------------------------------
extern void* ParticleNodeConstruct_825E8940(void* pThis, void* pArg);
extern void* cLightningNode_Construct_825EA930(void* pThis, void* pArg);
extern void* sub_825F1890(void* pThis, void* pArg);
extern void* sub_825F1DD0(void* pThis, void* pArg);
extern void sub_825F4E28(unsigned nAddr, unsigned* pCursor);
extern void sub_825F4E88(unsigned nAddr, unsigned* pCursor);
extern void sub_825F4DC0(unsigned nAddr, unsigned* pCursor);
extern float g_f820722DC;
extern float g_f8206F394;

#define PNR_HEAD(vt) \
    if (!p) return 0; \
    p[1] = 0; \
    *(char**)p = vt; \
    p[2] = 0;

// retail 825F6258
void ParticleNode_Slot3_825F6258(void* pThis, unsigned* pCursor)
{
    *pCursor = ((*pCursor + 3) & 0xFFFFFFFC) + 4;
}

// retail 825F6308
void* ParticleNode_Slot4_825F6308(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
        p[1] = 0;
        *(char**)p = Vtbl_820DAC98;
        p[2] = 0;
        unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
        *pCursor = nAligned;
        p[3] = nAligned;
        *pCursor = *pCursor + 4;
        return p;
    }
    return 0;
}

// retail 825F6560
void* ParticleNode_Slot4_825F6560(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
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
    return 0;
}

// retail 825F6628
void* ParticleNode_Slot13_825F6628(void* pThis, void* pArg, void* pMem)
{
    if (pMem)
        return ParticleNodeConstruct_825E8940(pMem, pArg);
    return 0;
}

// retail 825F6740
void ParticleNode_Slot3_825F6740(void* pThis, unsigned* pCursor)
{
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned + 8;
    sub_825F4E28(nAligned, pCursor);
}

// retail 825F6800
void* ParticleNode_Slot4_825F6800(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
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
    return 0;
}

// retail 825F69B8
void ParticleNode_Slot3_825F69B8(void* pThis, unsigned* pCursor)
{
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned + 0xC;
    sub_825F4E88(nAligned + 4, pCursor);
}

// retail 825F6A80
void* ParticleNode_Slot4_825F6A80(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
        p[1] = 0;
        *(char**)p = Vtbl_820DADB8;
        p[2] = 0;
        unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
        *pCursor = nAligned;
        p[3] = nAligned;
        *pCursor = *pCursor + 0xC;
        p[4] = ((unsigned*)p[3])[1];
        return p;
    }
    return 0;
}

// retail 825F6AE0
void ParticleNode_Slot3_825F6AE0(void* pThis, unsigned* pCursor)
{
    *pCursor = *pCursor + 1;
}

// retail 825F6B80
void* ParticleNode_Slot4_825F6B80(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
        p[1] = 0;
        *(char**)p = Vtbl_820DADDC;
        p[2] = 0;
        p[3] = *pCursor;
        *pCursor = *pCursor + 1;
        return p;
    }
    return 0;
}

// retail 825F6BC8
void ParticleNode_Slot3_825F6BC8(void* pThis, unsigned* pCursor)
{
    *pCursor = ((*pCursor + 3) & 0xFFFFFFFC) + 0x10;
}

// retail 825F6C78
void* ParticleNode_Slot4_825F6C78(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
        p[1] = 0;
        *(char**)p = Vtbl_820DAE00;
        p[2] = 0;
        unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
        *pCursor = nAligned;
        p[3] = nAligned;
        *pCursor = *pCursor + 0x10;
        return p;
    }
    return 0;
}

// retail 825F6CC8
void ParticleNode_Slot3_825F6CC8(void* pThis, unsigned* pCursor)
{
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned;
    unsigned nEnd = nAligned + 0x34;
    unsigned nAligned2 = (nEnd + 3) & 0xFFFFFFFC;
    *pCursor = nEnd;
    unsigned nBytes = *(unsigned*)(nAligned + 0xC) << 2;
    *pCursor = nAligned2;
    *(unsigned*)(nAligned + 0x30) = nAligned2;
    *pCursor = nBytes + *pCursor;
}

// retail 825F6D70
void* ParticleNode_Slot4_825F6D70(void* pThis, void* pArg, void* pMem)
{
    if (pMem)
        return cLightningNode_Construct_825EA930(pMem, pArg);
    return 0;
}

// retail 825F6E20
void* ParticleNode_Slot10_825F6E20(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
        p[1] = 0;
        *(char**)p = Vtbl_820DAE34;
        p[2] = 0;
        p[0x50 / 4] = *pCursor;
        *pCursor = *pCursor + 1;
        return p;
    }
    return 0;
}

// retail 825F6F78
void* ParticleNode_Slot4_825F6F78(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
        p[1] = 0;
        *(char**)p = Vtbl_820DAE70;
        p[2] = 0;
        unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
        *pCursor = nAligned;
        p[0x34 / 4] = nAligned;
        *pCursor = *pCursor + 0x10;
        p[0x38 / 4] = *(unsigned*)p[0x34 / 4];
        p[0x3C / 4] = ((unsigned*)p[0x34 / 4])[2];
        return p;
    }
    return 0;
}

// retail 825F6FE8
void ParticleNode_Slot3_825F6FE8(void* pThis, unsigned* pCursor)
{
    *pCursor = ((*pCursor + 3) & 0xFFFFFFFC) + 0x14;
}

// retail 825F7098
void* ParticleNode_Slot4_825F7098(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
        p[1] = 0;
        *(char**)p = Vtbl_820DAE94;
        p[2] = 0;
        unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
        *pCursor = nAligned;
        p[3] = nAligned;
        *pCursor = *pCursor + 0x14;
        return p;
    }
    return 0;
}

// retail 825F7470: clamps the stream's float pairs (+4 to >= lo, +8 to >= 0.0f)
void ParticleNode_Slot3_825F7470(void* pThis, unsigned* pCursor)
{
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned + 8;
    sub_825F4DC0(nAligned, pCursor);
    unsigned* pRange = (unsigned*)nAligned;
    float* pElem = (float*)pRange[0];
    while ((unsigned)pElem <= pRange[1])
    {
        float f0 = pElem[1];
        if (f0 < g_f8206F394) f0 = g_f8206F394;
        pElem[1] = f0;
        f0 = pElem[2];
        if (f0 < g_f820722DC) f0 = g_f820722DC;
        pElem[2] = f0;
        pElem += 3;
    }
}

// retail 825F75B8
void* ParticleNode_Slot4_825F75B8(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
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
    return 0;
}

// retail 825F7898
void* ParticleNode_Slot4_825F7898(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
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
    return 0;
}

// retail 825F78F8
void ParticleNode_Slot3_825F78F8(void* pThis, unsigned* pCursor)
{
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned + 8;
    sub_825F4E88(nAligned, pCursor);
}

// retail 825F79B8
void* ParticleNode_Slot4_825F79B8(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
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
    return 0;
}

// retail 825F7FF0: skips a count-prefixed array of 0x20-byte entries (16-byte aligned), fixing up its pointers
void ParticleNode_Slot3_825F7FF0(void* pThis, unsigned* pCursor)
{
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    unsigned* pHdr = (unsigned*)nAligned;
    *pCursor = nAligned;
    *pCursor = nAligned + 8;
    unsigned nCount = pHdr[0];
    if (nCount)
    {
        unsigned nData = (nAligned + 8 + 0xF) & 0xFFFFFFF0;
        *pCursor = nData;
        pHdr[0] = nData;
        unsigned nLast = ((nCount << 5) + *pCursor - 0x11) & 0xFFFFFFF0;
        *pCursor = nLast;
        pHdr[1] = nLast;
        *pCursor = *pCursor + 0x20;
    }
    else
    {
        pHdr[1] = 0;
        pHdr[0] = 0;
    }
}

// retail 825F8108
void* ParticleNode_Slot4_825F8108(void* pThis, unsigned* pCursor, unsigned* p)
{
    if (p)
    {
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
    return 0;
}

// retail 825F8250
void* ParticleNode_Slot14_825F8250(void* pThis, void* pArg, void* pMem)
{
    if (pMem)
        return sub_825F1890(pMem, pArg);
    return 0;
}

// retail 825F82D0
void* ParticleNode_Slot23_825F82D0(void* pThis, void* pArg, void* pMem)
{
    if (pMem)
        return sub_825F1DD0(pMem, pArg);
    return 0;
}

// ---- Update/virtual overrides of unidentified node classes (moved from ParticleNodeFactoryVariants.cpp) ----
#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"
void sub_825E9880(unsigned* pCursor, unsigned nBlock);
extern char Vtbl_820D9E08[];
extern float g_Unknown82C63FD0[]; // retail 82C63FD0
// Keyframed parameter evaluators: sample a track at time t into *pOut (pCache holds the key position).
extern void sub_825FDF88(float t, void* pTrack, void* pCache, float* pOut);
extern void sub_825FE128(float t, void* pTrack, void* pCache, unsigned* pOut);
extern void sub_825FE1D0(float t, void* pTrack, void* pCache, __vector4* pOut);
extern void sub_825FE470(float t, void* pTrack, void* pCache, unsigned __int64* pOut);
extern void sub_825FEDE8(float t, void* pTrack, void* pCache, void* pOut);

#define NODE_BASE_UPDATE(pThis, dt, pAttr)                                                                         \
    ((VFX::cParticleEffectNode*)(pThis))->VFX::cParticleEffectNode::Update(                                        \
        dt, *(VFX::cParticleEffectNode::Attributes*)(pAttr))

extern void sub_825E7258(void* pObj, unsigned nEntry, float* pOutMatrix);
#define PN_INST() ((char*)VFX::cParticleEffectNode::ms_pUpdateInstance)

// retail 825E8408: replaces the attribute matrix with the indexed entry transform for the child update
void ParticleNodeUpdate_825E8408(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    __vector4 vSaved[4];
    vSaved[0] = ((__vector4*)pAttr)[0];
    vSaved[1] = ((__vector4*)pAttr)[1];
    vSaved[2] = ((__vector4*)pAttr)[2];
    vSaved[3] = ((__vector4*)pAttr)[3];
    float m[16];
    m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
    m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f;
    m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f;
    m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f;
    sub_825E7258(PN_INST() + 0xA0, ((unsigned*)*(char**)(PN_INST() + 0x94))[**(int**)(p + 0xC)], m);
    __vector4 v0, v1, v2, v3;
    v0.x = m[0]; v0.y = m[1]; v0.z = m[2]; v0.w = 0.0f;
    v1.x = m[4]; v1.y = m[5]; v1.z = m[6]; v1.w = 0.0f;
    v2.x = m[8]; v2.y = m[9]; v2.z = m[10]; v2.w = 0.0f;
    v3.x = m[12]; v3.y = m[13]; v3.z = m[14]; v3.w = 1.0f;
    ((__vector4*)pAttr)[0] = v0;
    ((__vector4*)pAttr)[1] = v1;
    ((__vector4*)pAttr)[2] = v2;
    ((__vector4*)pAttr)[3] = v3;
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    ((__vector4*)pAttr)[0] = vSaved[0];
    ((__vector4*)pAttr)[1] = vSaved[1];
    ((__vector4*)pAttr)[2] = vSaved[2];
    ((__vector4*)pAttr)[3] = vSaved[3];
}

extern void* XMMatrixInverse(void* pRet, void* pDet, unsigned __int64 a0, unsigned __int64 a1, unsigned __int64 a2,
                             unsigned __int64 a3, unsigned __int64 a4, unsigned __int64 a5, unsigned __int64 a6,
                             unsigned __int64 a7);
extern "C" void* memcpy(void*, const void*, unsigned);

// retail 825E89F8: when the transform is not frozen (flag at *(+0x110)), caches the attribute matrix and its inverse
void ParticleNodeUpdate_825E89F8(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    if (!(**(unsigned**)(p + 0x110) & 1))
    {
        __vector4* pA = (__vector4*)pAttr;
        ((__vector4*)(p + 0x10))[0] = pA[0];
        ((__vector4*)(p + 0x10))[1] = pA[1];
        ((__vector4*)(p + 0x10))[2] = pA[2];
        ((__vector4*)(p + 0x10))[3] = pA[3];
        unsigned __int64* q = (unsigned __int64*)pAttr;
        __vector4 vDet;
        __vector4 vInv[4];
        __vector4* pInv = (__vector4*)XMMatrixInverse(vInv, &vDet, q[0], q[1], q[2], q[3], q[4], q[5], q[6], q[7]);
        ((__vector4*)(p + 0x50))[0] = pInv[0];
        ((__vector4*)(p + 0x50))[1] = pInv[1];
        ((__vector4*)(p + 0x50))[2] = pInv[2];
        ((__vector4*)(p + 0x50))[3] = pInv[3];
    }
    NODE_BASE_UPDATE(pThis, dt, pAttr);
}

// retail 825E8B08 (vtable slot 11): copies the two cached matrices (+0x10, +0x50) to +0x90 and +0xD0
void ParticleNode_Slot11_825E8B08(void* pThis)
{
    char* p = (char*)pThis;
    for (int i = 0; i < 4; i++)
        ((__vector4*)(p + 0x90))[i] = ((__vector4*)(p + 0x10))[i];
    for (int i = 0; i < 4; i++)
        ((__vector4*)(p + 0xD0))[i] = ((__vector4*)(p + 0x50))[i];
}

extern float g_f82BA73BC; // retail 82BA73BC

// retail 825EA540: offsets the attribute translation (row 3) by a sampled vector, in world space (flag bit 0) or
// transformed by the attribute rotation rows
void ParticleNodeUpdate_825EA540(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    __vector4* pA = (__vector4*)pAttr;
    __vector4 vOff;
    vOff.x = 0.0f; vOff.y = 0.0f; vOff.z = 0.0f;
    char* pTrack = *(char**)(p + 0xC);
    sub_825FE1D0(*(float*)((char*)pAttr + 0x70), pTrack + 4, p + 0x10, &vOff);
    __vector4 vSaved = pA[3];
    __vector4 vNew;
    if (**(unsigned**)(p + 0xC) & 1)
    {
        const float fS = g_f82BA73BC;
        vNew.x = vSaved.x + vOff.x * fS;
        vNew.y = vSaved.y + vOff.y * fS;
        vNew.z = vSaved.z + vOff.z * fS;
        vNew.w = vSaved.w + vOff.w * fS;
    }
    else
    {
        __vector4 r0 = pA[0], r1 = pA[1], r2 = pA[2];
        vNew.x = vSaved.x + (vOff.x * r0.x + vOff.y * r1.x + vOff.z * r2.x);
        vNew.y = vSaved.y + (vOff.x * r0.y + vOff.y * r1.y + vOff.z * r2.y);
        vNew.z = vSaved.z + (vOff.x * r0.z + vOff.y * r1.z + vOff.z * r2.z);
        vNew.w = vSaved.w + (vOff.x * r0.w + vOff.y * r1.w + vOff.z * r2.w);
    }
    pA[3] = vNew;
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    pA[3] = vSaved;
}

#include <math.h>
#include <xtl.h>
#include <xboxmath.h>
extern float g_f82072F40; // retail 82072F40: loop-length factor of the ping-pong mode
extern float g_f820722DC; // retail 820722DC (0.0f)

// retail 825EA740: remaps the attribute time (+0x74) through a clamp / loop / ping-pong curve and sets the age (+0x70)
// as time / period. Track: +0 start offset, +4 period, +8 repeat count, +0xC mode (0 loop, 1 clamp, 2 ping-pong).
void ParticleNodeUpdate_825EA740(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    char* a = (char*)pAttr;
    float* pTrack = *(float**)(p + 0xC);
    const float fSavedTime = *(float*)(a + 0x74);
    const float fSavedAge = *(float*)(a + 0x70);
    const unsigned nSavedFlags = *(unsigned*)(a + 0x90);
    float fTime = fSavedTime - pTrack[0];
    if (fTime < g_f820722DC)
        fTime = g_f820722DC;
    *(float*)(a + 0x74) = fTime;
    unsigned nMode = ((unsigned*)*(char**)(p + 0xC))[3];
    if (nMode < 1)
    {
        if (((int*)*(char**)(p + 0xC))[2] != 0)
        {
            float fLimit = (float)((int*)*(char**)(p + 0xC))[2] * ((float*)*(char**)(p + 0xC))[1];
            if (!(*(float*)(a + 0x74) < fLimit))
            {
                *(float*)(a + 0x74) = fLimit;
                *(unsigned*)(a + 0x90) = nSavedFlags | 0x80000000;
            }
        }
        fTime = (float)fmod((double)*(float*)(a + 0x74), (double)((float*)*(char**)(p + 0xC))[1]);
        *(float*)(a + 0x74) = fTime;
    }
    else if (nMode == 1)
    {
        float fPeriod = pTrack[1];
        if (!(*(float*)(a + 0x74) < fPeriod))
        {
            *(unsigned*)(a + 0x90) = nSavedFlags | 0x80000000;
            *(float*)(a + 0x74) = fPeriod;
        }
    }
    else if (nMode < 3)
    {
        const float fFactor = g_f82072F40;
        if (((int*)*(char**)(p + 0xC))[2] != 0)
        {
            float fLimit = (float)((int*)*(char**)(p + 0xC))[2] * ((float*)*(char**)(p + 0xC))[1] * fFactor;
            if (!(*(float*)(a + 0x74) < fLimit))
            {
                *(unsigned*)(a + 0x90) = nSavedFlags | 0x80000000;
                *(float*)(a + 0x74) = fLimit;
            }
        }
        float* pT = *(float**)(p + 0xC);
        fTime = (float)fmod((double)*(float*)(a + 0x74), (double)(pT[1] * fFactor));
        *(float*)(a + 0x74) = fTime;
        if (fTime > pT[1])
        {
            float fOver = fTime - pT[1];
            fTime = pT[1] - fOver;
        }
        *(float*)(a + 0x74) = fTime;
    }
    *(float*)(a + 0x70) = *(float*)(a + 0x74) / (*(float**)(p + 0xC))[1];
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    *(float*)(a + 0x74) = fSavedTime;
    *(float*)(a + 0x70) = fSavedAge;
    if (*(unsigned*)(a + 0x90) & 0x80000000)
        *(unsigned*)(a + 0x90) &= 0x7FFFFFFF;
    *(unsigned*)(a + 0x90) = nSavedFlags | *(unsigned*)(a + 0x90);
}

// retail 825EB4E8 (vtable slot 11): copies the matrix at +0x50 over +0x10 and +0x98/+0x9C to +0xA0/+0xA4
void ParticleNode_Slot11_825EB4E8(void* pThis)
{
    char* p = (char*)pThis;
    for (int i = 0; i < 4; i++)
        ((__vector4*)(p + 0x10))[i] = ((__vector4*)(p + 0x50))[i];
    unsigned n98 = *(unsigned*)(p + 0x98);
    unsigned n9C = *(unsigned*)(p + 0x9C);
    *(unsigned*)(p + 0xA0) = n98;
    *(unsigned*)(p + 0xA4) = n9C;
}

// retail 825EB7D8: stores the attribute matrix at +0x10 then runs the base update
void ParticleNodeUpdate_825EB7D8(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    for (int i = 0; i < 4; i++)
        ((__vector4*)(p + 0x10))[i] = ((__vector4*)pAttr)[i];
    NODE_BASE_UPDATE(pThis, dt, pAttr);
}

// retail 825F1B60 (vtable slot 11): latches the +0x30/+0x50/+0x60 vectors and the +0x70 scalar into the second set
void ParticleNode_Slot11_825F1B60(void* pThis)
{
    char* p = (char*)pThis;
    *(float*)(p + 0xC0) = *(float*)(p + 0x70);
    __vector4 v0 = *(__vector4*)(p + 0x30);
    __vector4 v1 = *(__vector4*)(p + 0x50);
    __vector4 v2 = *(__vector4*)(p + 0x60);
    *(__vector4*)(p + 0x40) = v0;
    *(__vector4*)(p + 0x80) = v1;
    *(__vector4*)(p + 0x90) = v2;
}

// retail 825EB8A8: distance fade. Track (+0xC): +0 near, +4 far, +8 fade-in fraction, +0xC fade-out fraction.
// Scales the attribute alpha byte (+0x7C) by the fade, or flags the node as culled (0x40000000) outside the range.
void ParticleNodeUpdate_825EB8A8(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    char* a = (char*)pAttr;
    const unsigned nSavedFlags = *(unsigned*)(a + 0x90);
    const unsigned nSavedAlpha = *(unsigned*)(a + 0x7C);
    char* pCam = (char*)VFX::cParticleEffectNode::ms_pUpdateCamera;
    const float* pCamPos = (const float*)(pCam + 0x30);
    const float* pPos = (const float*)(a + 0x30);
    const float dx = pCamPos[0] - pPos[0];
    const float dy = pCamPos[1] - pPos[1];
    const float dz = pCamPos[2] - pPos[2];
    const float fDist = sqrtf(dx * dx + dy * dy + dz * dz);
    const float* pTrack = *(const float**)(p + 0xC);
    if (fDist > pTrack[0] && fDist < pTrack[1])
    {
        float fT = (fDist - pTrack[0]) / (pTrack[1] - pTrack[0]);
        const float fOne = g_Unknown82C63FD0[5];
        const float fOutStart = fOne - pTrack[3];
        const unsigned char nAlpha = *(unsigned char*)(a + 0x7C);
        if (fT < pTrack[2])
            *(unsigned char*)(a + 0x7C) = (unsigned char)(int)((fT / pTrack[2]) * (float)nAlpha);
        else if (fT > fOutStart)
            *(unsigned char*)(a + 0x7C) = (unsigned char)(int)(((fOne - fT) / pTrack[3]) * (float)nAlpha);
    }
    else
        *(unsigned*)(a + 0x90) = nSavedFlags | 0x40000000;
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    *(unsigned*)(a + 0x7C) = nSavedAlpha;
    *(unsigned*)(a + 0x90) = (*(unsigned*)(a + 0x90) & 0xBFFFFFFF) | nSavedFlags;
}

// retail 825EE228: pre-multiplies the attribute matrix by a translation matrix of a sampled vector (local-space
// offset), runs the base update, then restores the matrix
void ParticleNodeUpdate_825EE228(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    __vector4* pA = (__vector4*)pAttr;
    __vector4 vOff;
    vOff.x = 0.0f; vOff.y = 0.0f; vOff.z = 0.0f;
    sub_825FE1D0(*(float*)((char*)pAttr + 0x70), *(void**)(p + 0xC), p + 0x10, &vOff);
    __vector4 vSaved[4];
    vSaved[0] = pA[0]; vSaved[1] = pA[1]; vSaved[2] = pA[2]; vSaved[3] = pA[3];
    __vector4 r0 = pA[0], r1 = pA[1], r2 = pA[2], r3 = pA[3];
    __vector4 vNew;
    vNew.x = vOff.x * r0.x + vOff.y * r1.x + vOff.z * r2.x + r3.x;
    vNew.y = vOff.x * r0.y + vOff.y * r1.y + vOff.z * r2.y + r3.y;
    vNew.z = vOff.x * r0.z + vOff.y * r1.z + vOff.z * r2.z + r3.z;
    vNew.w = vOff.x * r0.w + vOff.y * r1.w + vOff.z * r2.w + r3.w;
    pA[3] = vNew;
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    pA[0] = vSaved[0]; pA[1] = vSaved[1]; pA[2] = vSaved[2]; pA[3] = vSaved[3];
}

// retail 825EE400: pre-multiplies the attribute matrix by a scale matrix of a sampled vector, runs the base update,
// then restores the matrix
void ParticleNodeUpdate_825EE400(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    __vector4* pA = (__vector4*)pAttr;
    __vector4 vScale;
    vScale.x = 0.0f; vScale.y = 0.0f; vScale.z = 0.0f;
    sub_825FE1D0(*(float*)((char*)pAttr + 0x70), *(void**)(p + 0xC), p + 0x10, &vScale);
    __vector4 vSaved[4];
    vSaved[0] = pA[0]; vSaved[1] = pA[1]; vSaved[2] = pA[2]; vSaved[3] = pA[3];
    __vector4 r0 = pA[0], r1 = pA[1], r2 = pA[2];
    r0.x *= vScale.x; r0.y *= vScale.x; r0.z *= vScale.x; r0.w *= vScale.x;
    r1.x *= vScale.y; r1.y *= vScale.y; r1.z *= vScale.y; r1.w *= vScale.y;
    r2.x *= vScale.z; r2.y *= vScale.z; r2.z *= vScale.z; r2.w *= vScale.z;
    pA[0] = r0; pA[1] = r1; pA[2] = r2;
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    pA[0] = vSaved[0]; pA[1] = vSaved[1]; pA[2] = vSaved[2]; pA[3] = vSaved[3];
}

extern void sub_825FEF68(float t, void* pTrack, void* pCache, __vector4* pOutQuat);

// retail 825F1650: pre-multiplies the attribute matrix by the rotation matrix of a sampled quaternion, runs the
// base update, then restores the matrix
void ParticleNodeUpdate_825F1650(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    __vector4* pA = (__vector4*)pAttr;
    __vector4 q;
    sub_825FEF68(*(float*)((char*)pAttr + 0x70), *(void**)(p + 0xC), p + 0x10, &q);
    __vector4 vSaved[4];
    vSaved[0] = pA[0]; vSaved[1] = pA[1]; vSaved[2] = pA[2]; vSaved[3] = pA[3];
    const float xx = q.x * (q.x + q.x), yy = q.y * (q.y + q.y), zz = q.z * (q.z + q.z);
    const float xy = q.x * (q.y + q.y), xz = q.x * (q.z + q.z), yz = q.y * (q.z + q.z);
    const float wx = q.w * (q.x + q.x), wy = q.w * (q.y + q.y), wz = q.w * (q.z + q.z);
    const float R[3][3] = {
        { 1.0f - yy - zz, xy + wz, xz - wy },
        { xy - wz, 1.0f - xx - zz, yz + wx },
        { xz + wy, yz - wx, 1.0f - xx - yy }
    };
    for (int i = 0; i < 3; i++)
    {
        __vector4 r;
        r.x = R[i][0] * vSaved[0].x + R[i][1] * vSaved[1].x + R[i][2] * vSaved[2].x;
        r.y = R[i][0] * vSaved[0].y + R[i][1] * vSaved[1].y + R[i][2] * vSaved[2].y;
        r.z = R[i][0] * vSaved[0].z + R[i][1] * vSaved[1].z + R[i][2] * vSaved[2].z;
        r.w = R[i][0] * vSaved[0].w + R[i][1] * vSaved[1].w + R[i][2] * vSaved[2].w;
        pA[i] = r;
    }
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    pA[0] = vSaved[0]; pA[1] = vSaved[1]; pA[2] = vSaved[2]; pA[3] = vSaved[3];
}

extern void* ParticleNodeConstruct_825EBDF8(void* pThis, void* pArg); // retail 825EBDF8 (ParticleNodeFactories.cpp)

// retail 825E9998 (vtable 820DACBC slot 2): latches the pending pair (+0x60/+0x64) into +0x58/+0x5C unless flag
// 0x40000000 of +0x54 is set, clears the pending pair, and swaps +0x7C/+0x84 into +0x80/+0x88
void ParticleNode_Slot2_825E9998(void* pThis)
{
    char* p = (char*)pThis;
    if (!(*(unsigned*)(p + 0x54) & 0x40000000))
    {
        unsigned n60 = *(unsigned*)(p + 0x60);
        unsigned n64 = *(unsigned*)(p + 0x64);
        *(unsigned*)(p + 0x58) = n60;
        *(unsigned*)(p + 0x5C) = n64;
    }
    else
    {
        *(unsigned*)(p + 0x58) = 0;
        *(unsigned*)(p + 0x5C) = 0;
    }
    unsigned n84 = *(unsigned*)(p + 0x84);
    unsigned n7C = *(unsigned*)(p + 0x7C);
    *(unsigned*)(p + 0x60) = 0;
    *(unsigned*)(p + 0x64) = 0;
    *(unsigned*)(p + 0x88) = n84;
    *(unsigned*)(p + 0x80) = n7C;
}

// retail 825F0580 (vtable 820DB07C slot 14): copies +0x24 to +0x28 and +0x2C to +0x34
void ParticleNode_Slot14_825F0580(void* pThis)
{
    char* p = (char*)pThis;
    unsigned n24 = *(unsigned*)(p + 0x24);
    unsigned n2C = *(unsigned*)(p + 0x2C);
    *(unsigned*)(p + 0x28) = n24;
    *(unsigned*)(p + 0x34) = n2C;
}

// retail 825F70E8 (vtable 820DAEB8 slot 3): skips the node's packed data (0x48 bytes, aligned) and relocates its arrays
void ParticleNode_Slot3_825F70E8(void* pThis, unsigned* pCursor)
{
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned + 0x48;
    sub_825E9880(pCursor, nAligned);
}

// retail 825F7A18 (vtable 820DAFAC slot 3): as above with a 0x44-byte block
void ParticleNode_Slot3_825F7A18(void* pThis, unsigned* pCursor)
{
    unsigned nAligned = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nAligned + 0x44;
    sub_825E9880(pCursor, nAligned);
}

// retail 825F7260 (vtable 820DAEB8 slot 17): constructs the node in place
void* ParticleNode_Slot17_825F7260(void* pThis, void* pArg, void* pMem)
{
    if (pMem)
        return ParticleNodeConstruct_825EBDF8(pMem, pArg);
    return 0;
}

// retail 825F72E8 (vtable 820DAEB8 slot 23): constructs a bare node (vtable 820D9E08) in place
void* ParticleNode_Slot23_825F72E8(void* pThis, void* pArg, void* pMem)
{
    if (!pMem) return 0;
    ((unsigned*)pMem)[1] = 0;
    ((unsigned*)pMem)[2] = 0;
    *(char**)pMem = Vtbl_820D9E08;
    return pMem;
}

extern void* cTrailNode_Construct_825EFFD0(void* pThis, void* pArg); // retail 825EFFD0 (cTrailNode.cpp)
extern void* sub_825EE8E8(void* pThis, void* pArg);                  // retail 825EE8E8
extern void* sub_825F0750(void* pThis, void* pArg);                  // retail 825F0750

// retail 825F0830 (vtable 820DB07C slot 24): latches attribute +0x78 into the node (+0x10) then runs the base update
void ParticleNodeUpdate_825F0830(void* pThis, const float dt, void* pAttr)
{
    *(float*)((char*)pThis + 0x10) = *(float*)((char*)pAttr + 0x78);
    NODE_BASE_UPDATE(pThis, dt, pAttr);
}

// retail 825F0840 (vtable 820DB07C slot 25): copies +0x10 to +0x14
void ParticleNode_Slot25_825F0840(void* pThis)
{
    *(float*)((char*)pThis + 0x14) = *(float*)((char*)pThis + 0x10);
}

// retail 825F7BA8 (vtable 820DB024 slot 17): constructs the node in place
void* ParticleNode_Slot17_825F7BA8(void* pThis, void* pArg, void* pMem)
{
    if (pMem)
        return sub_825EE8E8(pMem, pArg);
    return 0;
}

// retail 825F7E50 (vtable 820DB07C slot 18): constructs the trail node in place
void* ParticleNode_Slot18_825F7E50(void* pThis, void* pArg, void* pMem)
{
    if (pMem)
        return cTrailNode_Construct_825EFFD0(pMem, pArg);
    return 0;
}

// retail 825F7F50 (vtable 820DB07C slot 28): constructs the node in place
void* ParticleNode_Slot28_825F7F50(void* pThis, void* pArg, void* pMem)
{
    if (pMem)
        return sub_825F0750(pMem, pArg);
    return 0;
}

// retail 825F1E88 (vtable 820DB12C slot 19) - PROVISIONAL name: scalar deleting destructor; returns the node's
// pooled item (this+0x18) to the pool at 8310D940 and restores the base vtable
extern bool cGlobalLightManager_ReleasePoolLight_825F4A98(void* pPool, void* ppItem);
extern char g_aLightPool_8310D940[];
void* ParticleNode_Slot19_825F1E88(void* pThis, unsigned nFlags)
{
    char* p = (char*)pThis;
    *(char**)p = Vtbl_820DB178;
    cGlobalLightManager_ReleasePoolLight_825F4A98(g_aLightPool_8310D940, p + 0x18);
    *(char**)p = Vtbl_820D9E08;
    if (nFlags & 1)
    {
        Fun_Runtime::cMemoryBlock block(pThis, Fun_Runtime::eMemCtorType_New);
        block.Deallocate();
    }
    return pThis;
}

// retail 825F22A8 (vtable 820DB12C slot 30): copies +0xD0 to +0xD4, +0xB0 (16 bytes) to +0xC0 and the matrix at
// +0x10 over +0x50
void ParticleNode_Slot30_825F22A8(void* pThis)
{
    char* p = (char*)pThis;
    *(unsigned*)(p + 0xD4) = *(unsigned*)(p + 0xD0);
    *(unsigned __int64*)(p + 0xC0) = *(unsigned __int64*)(p + 0xB0);
    *(unsigned __int64*)(p + 0xC8) = *(unsigned __int64*)(p + 0xB8);
    *(__vector4*)(p + 0x50) = *(__vector4*)(p + 0x10);
    *(__vector4*)(p + 0x60) = *(__vector4*)(p + 0x20);
    *(__vector4*)(p + 0x70) = *(__vector4*)(p + 0x30);
    *(__vector4*)(p + 0x80) = *(__vector4*)(p + 0x40);
}

// retail 825F1498 (PROVISIONAL name): vtable 820DB07C slot 35; ring-buffer window (+0x24 end, +0x28 half capacity,
// +0x2C start): publishes the element count at +0x34 (wrapped) and the start at +0x38
void ParticleNodeReader_UpdateWindow_825F1498(char* pThis)
{
    int nStart = *(int*)(pThis + 0x2C);
    int nCount = *(int*)(pThis + 0x24) - nStart;
    if (nCount < 0)
        nCount += *(int*)(pThis + 0x28) * 2;
    *(int*)(pThis + 0x34) = nCount;
    *(int*)(pThis + 0x38) = nStart;
}

// retail 825F1590 (PROVISIONAL name, follows the ring window reader): draws the node's quad strip stream
extern unsigned g_Unknown82D07F98[]; // [1] = D3D device
void ParticleNodeReader_Draw_825F1590(char* pThis)
{
    if (**(int**)(pThis + 0xC) != -1 && *(D3DVertexBuffer**)(pThis + 0x1C) && *(unsigned*)(pThis + 0x38) > 2)
    {
        D3DDevice* pDevice = (D3DDevice*)g_Unknown82D07F98[1];
        pDevice->SetStreamSource(0, *(D3DVertexBuffer**)(pThis + 0x1C), 0, 0x10);
        pDevice->DrawVertices(D3DPT_QUADLIST, 0, ((*(int*)(pThis + 0x38) - 2) * 2) * *(int*)(pThis + 0x3C));
        pDevice->SetStreamSource(0, 0, 0, 0);
    }
}

// shader parameter written by the node readers: element kind at +0, value at +0x10
struct sParticleShaderParam
{
    int m_nKind;
    char m_Pad4[0xC];
    XMVECTOR m_vValue;
};

// retail 825F14C8 (PROVISIONAL name): ring window stream parameters
void ParticleNodeReader_GetParam_825F14C8(char* pThis, sParticleShaderParam* pOut)
{
    pOut->m_nKind = 2;
    pOut->m_vValue = XMVectorSet((float)*(unsigned*)(pThis + 0x34), (float)(*(unsigned*)(pThis + 0x28) * 2),
        g_Unknown82C63FD0[5] / (float)*(unsigned*)(pThis + 0x30), (float)((*(unsigned*)(pThis + 0x38) - 2) * 2));
}

// retail 825F0598 (PROVISIONAL name): stream parameters of the 16-byte element array at +0x1C/+0x20/+0x28
void ParticleNodeReader_GetParam_825F0598(char* pThis, sParticleShaderParam* pOut)
{
    pOut->m_nKind = 1;
    __vector4* pBegin = *(__vector4**)(pThis + 0x1C);
    pOut->m_vValue = XMVectorSet((float)(int)(*(__vector4**)(pThis + 0x28) - pBegin),
        (float)(int)(*(__vector4**)(pThis + 0x20) - pBegin - 2),
        g_Unknown82C63FD0[5] / (float)*(unsigned*)(pThis + 0x30), g_Unknown82C63FD0[4]);
}
