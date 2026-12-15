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
