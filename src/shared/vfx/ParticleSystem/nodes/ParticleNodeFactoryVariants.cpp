// cParticleEffectNodeFactory::Create overrides that also patch the node's vptr after construction (PROVISIONAL names).
#include "fundamental/Memory.h"

extern void* sub_825E94E0(void* pThis, void* pArg, int nType);
extern char Vtbl_820DACBC[];
extern char Vtbl_820DAD34[];
extern char Vtbl_820DAD88[];
extern char Vtbl_820DAEB8[];
extern char Vtbl_820DAF28[];
extern char Vtbl_820DAFAC[];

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

extern void sub_825E9880(unsigned* pCursor, unsigned nBlock);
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
