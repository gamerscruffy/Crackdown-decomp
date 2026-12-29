// Migration only file



// cParticleEffectNodeFactory::Create overrides that also patch the node's vptr after construction (PROVISIONAL names).
#include <xtl.h>
#include <xtl.h>
#include <xboxmath.h>
#include <xtl.h>
#include "fundamental/Memory.h"
#include "vfx/ParticleSystem/cParticleEffectResource.h"

extern void* sub_825E94E0(void* pThis, void* pArg, int nType);
extern char Vtbl_820DACBC[];
extern char Vtbl_820DAD34[];
extern char Vtbl_820DAD88[];
extern char Vtbl_820DAEB8[];
extern char Vtbl_820DAF28[];
extern char Vtbl_820DAFAC[];

// retail 825F6440: placement variant of the matching Create (vtable 820DACBC, copies +0x9C->+0x44 into +0xC0)
void* ParticleNodeFactoryPlace_825F6440(void* pThis, void* pArg, char* pMem)
{
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DACBC;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        return pMem;
    }
    return 0;
}

// retail 825F66D0: placement variant of the matching Create (vtable 820DAD34, copies +0x9C->+0x44 into +0xC0)
void* ParticleNodeFactoryPlace_825F66D0(void* pThis, void* pArg, char* pMem)
{
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DAD34;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        return pMem;
    }
    return 0;
}

// retail 825F6948: placement variant of the matching Create (vtable 820DAD88, copies +0x9C->+0x44 into +0xC0)
void* ParticleNodeFactoryPlace_825F6948(void* pThis, void* pArg, char* pMem)
{
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DAD88;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        return pMem;
    }
    return 0;
}

// retail 825F63B8
void* ParticleNodeFactoryCreate_825F63B8(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xd0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DACBC;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        return pMem;
    }
    return 0;
}

// retail 825F6648
void* ParticleNodeFactoryCreate_825F6648(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xd0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DAD34;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        return pMem;
    }
    return 0;
}

// retail 825F68C0
void* ParticleNodeFactoryCreate_825F68C0(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xd0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DAD88;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        return pMem;
    }
    return 0;
}

// retail 825F7180: placement variant of 825F7108 (constructs into the caller-supplied memory)
void* ParticleNodeFactoryPlace_825F7180(void* pThis, void* pArg, char* pMem)
{
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x48);
        *(char**)pMem = Vtbl_820DAEB8;
        return pMem;
    }
    return 0;
}

// retail 825F7408: placement variant (0x4C-byte base data, vtable 820DAF28)
void* ParticleNodeFactoryPlace_825F7408(void* pThis, void* pArg, char* pMem)
{
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DAF28;
        return pMem;
    }
    return 0;
}

// retail 825F7788: placement variant (0x44-byte base data, vtable 820DAFAC)
void* ParticleNodeFactoryPlace_825F7788(void* pThis, void* pArg, char* pMem)
{
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x44);
        *(char**)pMem = Vtbl_820DAFAC;
        return pMem;
    }
    return 0;
}

// retail 825F7108
void* ParticleNodeFactoryCreate_825F7108(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xc0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x48);
        *(char**)pMem = Vtbl_820DAEB8;
        return pMem;
    }
    return 0;
}

// retail 825F7390
void* ParticleNodeFactoryCreate_825F7390(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xc0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DAF28;
        return pMem;
    }
    return 0;
}

// retail 825F7710
void* ParticleNodeFactoryCreate_825F7710(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xc0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x44);
        *(char**)pMem = Vtbl_820DAFAC;
        return pMem;
    }
    return 0;
}

extern char Vtbl_820DAF7C[];
extern char Vtbl_820DB07C[];

// retail 825F7618
void* ParticleNodeFactoryCreate_825F7618(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xd0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DAF7C;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        return pMem;
    }
    return 0;
}

// retail 825F7C30
void* ParticleNodeFactoryCreate_825F7C30(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xd0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x54);
        *(char**)pMem = Vtbl_820DB07C;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        *(unsigned*)(pMem + 0xc4) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x4c);
        return pMem;
    }
    return 0;
}

#include "vfx/ParticleSystem/nodes/cParticleEffectNode.h"
extern char Vtbl_820DB024[];
extern void sub_825E7590(void* pArg);

// retail 825F7A38
void* ParticleNodeFactoryCreate_825F7A38(void* pThis, void* pArg)
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xc0];
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x44);
        *(char**)pMem = Vtbl_820DB024;
        sub_825E7590((char*)VFX::cParticleEffectNode::ms_pUpdateInstance + 0xa0);
        return pMem;
    }
    return 0;
}

// retail 825F7AC0 (same construction, in-place on a caller-supplied block)
void* ParticleNodeConstruct_825F7AC0(void* pThis, void* pArg, void* pMem)
{
    if (!pMem)
        return 0;
    sub_825E94E0(pMem, pArg, 0x44);
    *(char**)pMem = Vtbl_820DB024;
    sub_825E7590((char*)VFX::cParticleEffectNode::ms_pUpdateInstance + 0xa0);
    return pMem;
}

void sub_825E9880(unsigned* pCursor, unsigned nBlock);
extern void sub_825F4E28(unsigned nAddr, unsigned* pCursor);

// retail 825F7BC8: fixes up a 0x54-byte node data block (base part, then two sub-blocks at +0x44/+0x4C)
void ParticleNodeFixup_825F7BC8(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nBlock + 0x54;
    sub_825E9880(pCursor, nBlock);
    sub_825F4E28(nBlock + 0x44, pCursor);
    sub_825F4E28(nBlock + 0x4C, pCursor);
}

// retail 825F7CC0 (in-place construction of the 825F7C30 node)
void* ParticleNodeConstruct_825F7CC0(void* pThis, void* pArg, void* pMem)
{
    if (!pMem)
        return 0;
    sub_825E94E0(pMem, pArg, 0x54);
    *(char**)pMem = Vtbl_820DB07C;
    *(unsigned*)((char*)pMem + 0xc0) = *(unsigned*)(*(char**)((char*)pMem + 0x9c) + 0x44);
    *(unsigned*)((char*)pMem + 0xc4) = *(unsigned*)(*(char**)((char*)pMem + 0x9c) + 0x4c);
    return pMem;
}

extern void sub_825F4E88(unsigned nAddr, unsigned* pCursor);

extern void sub_825F4DC0(unsigned nAddr, unsigned* pCursor);

// retail 825EF058: fixes up a 0xD0-byte node data block: a word array, an optional array of 0x30-byte records
// (+0x94 first, +0x98 last) and five sub-blocks.
void ParticleNodeFixup_825EF058(unsigned* pCursor)
{
    const unsigned nBlock = (*pCursor + 0xF) & 0xFFFFFFF0;
    *pCursor = nBlock + 0xD0;
    *pCursor = (nBlock + 0xD3) & 0xFFFFFFFC;
    const unsigned nWords = *(unsigned*)(nBlock + 4);
    *(unsigned*)(nBlock + 0x90) = *pCursor;
    *pCursor += nWords * 4;
    const unsigned nRecords = *(unsigned*)(nBlock + 0x94);
    if (nRecords)
    {
        *pCursor = (*pCursor + 0xF) & 0xFFFFFFF0;
        *(unsigned*)(nBlock + 0x94) = *pCursor;
        *pCursor = (*pCursor + nRecords * 0x30 - 0x21) & 0xFFFFFFF0;
        *(unsigned*)(nBlock + 0x98) = *pCursor;
        *pCursor += 0x30;
    }
    else
    {
        *(unsigned*)(nBlock + 0x98) = 0;
        *(unsigned*)(nBlock + 0x94) = 0;
    }
    sub_825F4E88(nBlock + 0x9C, pCursor);
    sub_825F4E88(nBlock + 0xA4, pCursor);
    sub_825F4E28(nBlock + 0xAC, pCursor);
    sub_825F4DC0(nBlock + 0xB4, pCursor);
    sub_825F4DC0(nBlock + 0xBC, pCursor);
}

// retail 825F8168: fixes up a 0x44-byte node data block (sub-blocks at +0x1C..+0x3C)
void ParticleNodeFixup_825F8168(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nBlock + 0x44;
    sub_825F4E28(nBlock + 0x1C, pCursor);
    sub_825F4E88(nBlock + 0x24, pCursor);
    sub_825F4E28(nBlock + 0x2C, pCursor);
    sub_825F4E28(nBlock + 0x34, pCursor);
    sub_825F4E28(nBlock + 0x3C, pCursor);
}

// retail 825F82E8: fixes up a 0x24-byte node data block (sub-blocks at +0x14/+0x1C)
void ParticleNodeFixup_825F82E8(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nBlock + 0x24;
    sub_825F4E28(nBlock + 0x14, pCursor);
    sub_825F4E88(nBlock + 0x1C, pCursor);
}

// retail 825F6358: fixes up a 0x4C-byte node data block (sub-block at +0x44, variant 825F4E28)
void ParticleNodeFixup_825F6358(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nBlock + 0x4C;
    sub_825E9880(pCursor, nBlock);
    sub_825F4E28(nBlock + 0x44, pCursor);
}

// retail 825F6E70: fixes up a 0x10-byte node data block (sub-blocks at +0x0 and +0x8)
void ParticleNodeFixup_825F6E70(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nBlock + 0x10;
    sub_825F4E88(nBlock, pCursor);
    sub_825F4E28(nBlock + 0x8, pCursor);
}

// retail 825F6860: fixes up a 0x4C-byte node data block (sub-block at +0x44)
void ParticleNodeFixup_825F6860(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nBlock + 0x4C;
    sub_825E9880(pCursor, nBlock);
    sub_825F4E88(nBlock + 0x44, pCursor);
}

extern char Vtbl_820D9E08[];

// retail 825F7280: allocates a 0xC-byte empty node
void* ParticleNodeFactoryCreate_825F7280()
{
    char* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xC];
    if (pMem) {
        ((int*)pMem)[1] = 0;
        ((int*)pMem)[2] = 0;
        *(char**)pMem = Vtbl_820D9E08;
        return pMem;
    }
    return 0;
}

extern void sub_825F4DC0(unsigned nAddr, unsigned* pCursor);

// retail 825E9880 - PROVISIONAL name: relocates a particle node block, placing its arrays after the cursor.
__declspec(noinline) void sub_825E9880(unsigned* pCursor, unsigned nBlock)
{
    sub_825F4DC0(nBlock + 4, pCursor);
    unsigned* p = (unsigned*)nBlock;
    unsigned nCount = p[0xc / 4];
    if (nCount)
    {
        *pCursor = (*pCursor + 3) & ~3u;
        p[0xc / 4] = *pCursor;
        *pCursor = (*pCursor + nCount * 8 - 5) & ~3u;
        p[0x10 / 4] = *pCursor;
        *pCursor += 8;
    }
    else
    {
        p[0x10 / 4] = 0;
        p[0xc / 4] = 0;
    }
    unsigned nWide = p[0x14 / 4];
    if (nWide)
    {
        *pCursor = (*pCursor + 15) & ~15u;
        p[0x14 / 4] = *pCursor;
        *pCursor = (nWide * 48 + *pCursor - 0x21) & ~15u;
        p[0x18 / 4] = *pCursor;
        *pCursor += 0x30;
    }
    else
    {
        p[0x18 / 4] = 0;
        p[0x14 / 4] = 0;
    }
    sub_825F4DC0(nBlock + 0x1c, pCursor);
    sub_825F4DC0(nBlock + 0x24, pCursor);
    sub_825F4E28(nBlock + 0x2c, pCursor);
}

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

// PROVISIONAL names: Update overrides of unidentified node classes (vtable +0x4). Attributes: +0x70 age,
// +0x90 flags. Each sets attributes for the node's children, then runs the base update.

// retail 825E88E0
void ParticleNodeUpdate_825E88E0(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    char* a = (char*)pAttr;
    const unsigned nSaved = *(unsigned*)(a + 0x7C);
    sub_825FE128(*(float*)(a + 0x70), *(void**)(p + 0xC), p + 0x10, (unsigned*)(a + 0x7C));
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    *(unsigned*)(a + 0x7C) = nSaved;
}

// retail 825EDAC8
void ParticleNodeUpdate_825EDAC8(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    char* a = (char*)pAttr;
    const unsigned __int64 nSaved = *(unsigned __int64*)(a + 0x80);
    sub_825FE470(*(float*)(a + 0x70), *(void**)(p + 0xC), p + 0x10, (unsigned __int64*)(a + 0x80));
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    *(unsigned __int64*)(a + 0x80) = nSaved;
}

// retail 825E9138: scales attribute +0x88 by the sampled track
void ParticleNodeUpdate_825E9138(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    char* a = (char*)pAttr;
    float fScale;
    sub_825FDF88(*(float*)(a + 0x70), *(void**)(p + 0xC), p + 0x10, &fScale);
    const float fSaved = *(float*)(a + 0x88);
    *(float*)(a + 0x88) = fSaved * fScale;
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    *(float*)(a + 0x88) = fSaved;
}

// retail 825EA6C8
void ParticleNodeUpdate_825EA6C8(void* pThis, const float dt, void* pAttr)
{
    char* a = (char*)pAttr;
    const float fAge = *(float*)(a + 0x70);
    const unsigned nFlags = *(unsigned*)(a + 0x90);
    const bool bOld = !(fAge < g_Unknown82C63FD0[5]);
    NODE_BASE_UPDATE(pThis, dt, pAttr);
    *(float*)(a + 0x70) = fAge;
    if (bOld)
        *(unsigned*)(a + 0x90) &= ~1u;
    *(unsigned*)(a + 0x90) |= nFlags;
}

// retail 825EB818
void ParticleNodeUpdate_825EB818(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    char* a = (char*)pAttr;
    __vector4 vValue;
    vValue.x = 0.0f;
    vValue.y = 0.0f;
    vValue.z = 0.0f;
    sub_825FE1D0(*(float*)(a + 0x70), *(void**)(p + 0x34), p + 0x38, &vValue);
    *(__vector4*)(p + 0x20) = vValue;
    sub_825FDF88(*(float*)(a + 0x70), *(char**)(p + 0x34) + 8, p + 0x3C, (float*)(p + 0x30));
    *(__vector4*)(p + 0x10) = *(__vector4*)(a + 0x30);
    NODE_BASE_UPDATE(pThis, dt, pAttr);
}

// retail 825F21F8: samples two tracks and keeps a copy of the attribute matrix
void ParticleNodeUpdate_825F21F8(void* pThis, const float dt, void* pAttr)
{
    char* p = (char*)pThis;
    char* a = (char*)pAttr;
    *(unsigned*)(a + 0x90) |= 0x21;
    sub_825FE128(*(float*)(a + 0x70), *(char**)(p + 0xA0) + 0x14, p + 0xA4, (unsigned*)(p + 0xD0));
    sub_825FEDE8(*(float*)(a + 0x70), *(char**)(p + 0xA0) + 0x1C, p + 0xA8, p + 0xB0);
    *(__vector4*)(p + 0x10) = *(__vector4*)(a + 0x00);
    *(__vector4*)(p + 0x20) = *(__vector4*)(a + 0x10);
    *(__vector4*)(p + 0x30) = *(__vector4*)(a + 0x20);
    *(__vector4*)(p + 0x40) = *(__vector4*)(a + 0x30);
    NODE_BASE_UPDATE(pThis, dt, pAttr);
}

extern char Vtbl_820DAF7C[];
extern void sub_825F4E28(unsigned nAddr, unsigned* pCursor);
extern void sub_825F4E88(unsigned nAddr, unsigned* pCursor);
extern const float Glob_820ED6E4; // retail 820ED6E4 (size scale)

// retail 825F76A0: placement variant of the matching Create (vtable 820DAF7C, copies +0x9C->+0x44 into +0xC0)
void* ParticleNodeFactoryPlace_825F76A0(void* pThis, void* pArg, char* pMem)
{
    if (pMem) {
        sub_825E94E0(pMem, pArg, 0x4c);
        *(char**)pMem = Vtbl_820DAF7C;
        *(unsigned*)(pMem + 0xc0) = *(unsigned*)(*(char**)(pMem + 0x9c) + 0x44);
        return pMem;
    }
    return 0;
}

// retail 825F7318: fixes up a 0x4C-byte node data block (base part, then a word array at +0x48 sized by +0x44)
void ParticleNodeFixup_825F7318(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nBlock + 0x4C;
    sub_825E9880(pCursor, nBlock);
    unsigned nWords = *(unsigned*)(nBlock + 0x44);
    *pCursor = (*pCursor + 3) & 0xFFFFFFFC;
    *(unsigned*)(nBlock + 0x48) = *pCursor;
    *pCursor += nWords * 4;
}

// retail 825F7E70: fixes up a 0x40-byte node data block (sub-block at +0x30, word array at +0x1C sized by +0x8)
void ParticleNodeFixup_825F7E70(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 0xF) & 0xFFFFFFF0;
    *pCursor = nBlock + 0x40;
    sub_825F4E28(nBlock + 0x30, pCursor);
    unsigned nWords = *(unsigned*)(nBlock + 8);
    *pCursor = (*pCursor + 3) & 0xFFFFFFFC;
    *(unsigned*)(nBlock + 0x1C) = *pCursor;
    *pCursor += nWords * 4;
}

// retail 825F7D38: fixes up a 0x24-byte node data block (sub-blocks at +0xC/+0x14/+0x1C) and adds the size estimate derived from the float at +0x8 to the resource at +0x38
void ParticleNodeFixup_825F7D38(void* pThis, unsigned* pCursor)
{
    unsigned nBlock = (*pCursor + 3) & 0xFFFFFFFC;
    *pCursor = nBlock + 0x24;
    sub_825F4E88(nBlock + 0xC, pCursor);
    sub_825F4E88(nBlock + 0x14, pCursor);
    sub_825F4E28(nBlock + 0x1C, pCursor);
    int nScaled = (int)(*(float*)(nBlock + 8) * Glob_820ED6E4);
    char* pRes = (char*)VFX::cParticleEffectResource::ms_pFixupResource;
    *(unsigned*)(pRes + 0x38) = ((0xB0 - (nScaled << 5)) / 0x30) + *(unsigned*)(pRes + 0x38);
}

extern const float Glob_820722DC;
extern const float Glob_82C63FD0[];
// retail 825EA2C8 - PROVISIONAL name (vtable 820DACBC slot 3): fills the constant (scale / object size, c, c, c)
void ParticleNodeFactoryVariant_BuildConstant_825EA2C8(char* pThis, char* pOut)
{
    *(int*)pOut = 0;
    float fValue = Glob_820722DC;
    float fScale = Glob_82C63FD0[5] / *(float*)(*(char**)(pThis + 0x9C) + 0x40);
    *(XMVECTOR*)(pOut + 0x10) = XMVectorSet(fScale, fValue, fValue, fValue);
}

extern unsigned g_Unknown82D07F98[]; // [1] = D3D device

// retail 825EA338 - PROVISIONAL name (vtable 820DACBC slot 4): draws the live quads out of the index ring buffer
void ParticleNodeFactoryVariant_Draw_825EA338(char* pThis)
{
    if (*(unsigned*)(pThis + 0x88) == 0)
        return;
    D3DDevice* pDevice = (D3DDevice*)g_Unknown82D07F98[1];
    D3DDevice_SetStreamSource(pDevice, 0, *(D3DVertexBuffer**)(pThis + 0x8C), 0, 0x20, 1);
    D3DDevice_SetIndices(pDevice, *(D3DIndexBuffer**)(pThis + 0x90));
    unsigned short* pStart = *(unsigned short**)(pThis + 0x80) - *(unsigned*)(pThis + 0x88);
    unsigned short* pBase = *(unsigned short**)(pThis + 0x74);
    if (pStart < pBase)
    {
        unsigned short* pLimit = *(unsigned short**)(pThis + 0x78);
        pStart += pLimit - pBase;
        if (pStart < pLimit)
            D3DDevice_DrawIndexedVertices(pDevice, (D3DPRIMITIVETYPE)0xD, 0, pStart - pBase, pLimit - pStart);
        unsigned short* pEnd = *(unsigned short**)(pThis + 0x80);
        pBase = *(unsigned short**)(pThis + 0x74);
        if (pEnd > pBase)
            D3DDevice_DrawIndexedVertices(pDevice, (D3DPRIMITIVETYPE)0xD, 0, 0, pEnd - pBase);
    }
    else
    {
        unsigned short* pEnd = *(unsigned short**)(pThis + 0x80);
        D3DDevice_DrawIndexedVertices(pDevice, (D3DPRIMITIVETYPE)0xD, 0, pStart - pBase, pEnd - pStart);
    }
    D3DDevice_SetStreamSource(pDevice, 0, 0, 0, 0, 1);
    D3DDevice_SetIndices(pDevice, 0);
}
