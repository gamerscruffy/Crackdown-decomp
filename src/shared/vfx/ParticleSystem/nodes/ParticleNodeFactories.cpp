// cParticleEffectNodeFactory::Create overrides (one per node type): allocate in eMem 0x2c at cParticleEffectNode.h line 0x171 and
// run the node constructor (PROVISIONAL names: node classes unidentified).
#include "fundamental/Memory.h"

extern void* sub_825E8940(void* pThis, void* pArg);
extern void* sub_825EA930(void* pThis, void* pArg);
extern void* sub_825EBDF8(void* pThis, void* pArg);
extern void* sub_825EE8E8(void* pThis, void* pArg);
extern void* sub_825EFFD0(void* pThis, void* pArg);
extern void* sub_825F0750(void* pThis, void* pArg);
extern void* sub_825F0F00(void* pThis, void* pArg);
extern void* sub_825F1890(void* pThis, void* pArg);
extern void* sub_825F1DD0(void* pThis, void* pArg);
extern void* sub_825F20F0(void* pThis, void* pArg);

// retail 825F65C0
void* ParticleNodeFactoryCreate_825F65C0(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0x120];
    return pMem ? sub_825E8940(pMem, pArg) : 0;
}

// retail 825F6D08
void* ParticleNodeFactoryCreate_825F6D08(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xb0];
    return pMem ? sub_825EA930(pMem, pArg) : 0;
}

// retail 825F71F8
void* ParticleNodeFactoryCreate_825F71F8(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0x1e0];
    return pMem ? sub_825EBDF8(pMem, pArg) : 0;
}

// retail 825F7B40
void* ParticleNodeFactoryCreate_825F7B40(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0x100];
    return pMem ? sub_825EE8E8(pMem, pArg) : 0;
}

// retail 825F7DE8
void* ParticleNodeFactoryCreate_825F7DE8(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0x48];
    return pMem ? sub_825EFFD0(pMem, pArg) : 0;
}

// retail 825F7EE8
void* ParticleNodeFactoryCreate_825F7EE8(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xd0];
    return pMem ? sub_825F0750(pMem, pArg) : 0;
}

// retail 825F7F70
void* ParticleNodeFactoryCreate_825F7F70(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0x44];
    return pMem ? sub_825F0F00(pMem, pArg) : 0;
}

// retail 825F81E8
void* ParticleNodeFactoryCreate_825F81E8(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xd0];
    return pMem ? sub_825F1890(pMem, pArg) : 0;
}

// retail 825F8268
void* ParticleNodeFactoryCreate_825F8268(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0x1c];
    return pMem ? sub_825F1DD0(pMem, pArg) : 0;
}

// retail 825F8340
void* ParticleNodeFactoryCreate_825F8340(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xe0];
    return pMem ? sub_825F20F0(pMem, pArg) : 0;
}
