// cParticleEffectNodeFactory::Create overrides (one per node type): allocate in eMem 0x2c at cParticleEffectNode.h line 0x171 and
// run the node constructor (PROVISIONAL names: node classes unidentified).
#include <float.h>
#include <xtl.h>
#include "fundamental/Memory.h"

extern void* cLightningNode_Construct_825EA930(void* pThis, void* pArg); // cLightningNode.cpp
extern void* sub_825EE8E8(void* pThis, void* pArg);
extern void* cTrailNode_Construct_825EFFD0(void* pThis, void* pArg); // cTrailNode.cpp
extern void* sub_825F0750(void* pThis, void* pArg);
extern void* cMeshTrailNode_Construct_825F0F00(void* pThis, void* pArg); // cMeshTrailNode.cpp
extern void* sub_825F1890(void* pThis, void* pArg);
extern void* sub_825F1DD0(void* pThis, void* pArg);

extern char g_Unknown820DAD10[];             // retail 820DAD10 (node vtable)
extern char g_Unknown820DAEE8[];             // retail 820DAEE8 (node vtable)
extern void sub_825EC0C0(void* pThis, void* pStream); // retail 825EC0C0

// retail 825E8940 - PROVISIONAL name: node constructor (node class unidentified): two identity matrices, one 4-byte stream field.
void* ParticleNodeConstruct_825E8940(void* pThis, void* pArg)
{
    char* p = (char*)pThis;
    unsigned int* pCursor = (unsigned int*)pArg;
    *(int*)(p + 4) = 0;
    *(void**)p = g_Unknown820DAD10;
    *(int*)(p + 8) = 0;
    *pCursor = (*pCursor + 3) & ~3;
    *(unsigned int*)(p + 0x110) = *pCursor;
    *pCursor += 4;
    float* pA = (float*)(p + 0x10);
    float* pB = (float*)(p + 0x50);
    for (int i = 0; i < 16; ++i)
        pA[i] = pB[i] = (i % 5 == 0) ? 1.0f : 0.0f;
    return pThis;
}

// retail 825EBDF8 - PROVISIONAL name: node constructor (node class unidentified): 0xD0-byte stream block, seven of its words cached at +0x1C0.
void* ParticleNodeConstruct_825EBDF8(void* pThis, void* pArg)
{
    char* p = (char*)pThis;
    unsigned int* pCursor = (unsigned int*)pArg;
    *(float*)(p + 0x1BC) = FLT_MAX;
    *(void**)p = g_Unknown820DAEE8;
    *(int*)(p + 4) = 0;
    *(int*)(p + 8) = 0;
    *pCursor = (*pCursor + 0xF) & ~0xF;
    *(unsigned int*)(p + 0x1DC) = *pCursor;
    *pCursor += 0xD0;
    sub_825EC0C0(pThis, pArg);
    const char* pData = *(const char**)(p + 0x1DC);
    for (int i = 0; i < 7; ++i)
        *(int*)(p + 0x1C0 + i * 4) = *(const int*)(pData + 0x94 + i * 8);
    return pThis;
}

extern float g_Unknown82C63FD0[]; // retail 82C63FD0
extern char g_Unknown820DB150[];  // retail 820DB150 (node vtable)
extern char Vtbl_820DB178[];      // retail 820DB178 (node vtable)
extern char g_Pool_8310D940[];    // retail 8310D940 (pool: count at +0, 0x80-byte items from +0x10, back-pointers at +0x70)

// retail 825F1890 - node constructor (node class unidentified): 0x44-byte stream block; five words cached, reciprocal sizes of two stream words.
void* sub_825F1890(void* pThis, void* pArg)
{
    char* p = (char*)pThis;
    unsigned int* pCursor = (unsigned int*)pArg;
    *(int*)(p + 4) = 0;
    *(void**)p = g_Unknown820DB150;
    *(int*)(p + 8) = 0;
    *pCursor = (*pCursor + 3) & ~3;
    *(unsigned int*)(p + 0xC) = *pCursor;
    *pCursor += 0x44;
    const unsigned int* pData = *(const unsigned int**)(p + 0xC);
    *(unsigned int*)(p + 0x10) = pData[0x1C / 4];
    *(unsigned int*)(p + 0x14) = pData[0x24 / 4];
    *(unsigned int*)(p + 0x18) = pData[0x2C / 4];
    *(unsigned int*)(p + 0x1C) = pData[0x34 / 4];
    *(unsigned int*)(p + 0x20) = pData[0x3C / 4];
    float fA = (float)(double)(unsigned long long)pData[0xC / 4];
    float fB = (float)(double)(unsigned long long)pData[8 / 4];
    float fInvA = g_Unknown82C63FD0[5] / fA;
    float fInvB = g_Unknown82C63FD0[5] / fB;
    *(float*)(p + 0xA0) = fInvB;
    *(float*)(p + 0xA8) = fInvB;
    *(float*)(p + 0xA4) = (float)(double)(unsigned long long)pData[8 / 4];
    *(float*)(p + 0xB0) = fInvB;
    *(float*)(p + 0xB8) = fInvB;
    *(float*)(p + 0xB4) = fInvA;
    *(float*)(p + 0xBC) = fInvA;
    *(float*)(p + 0xAC) = (float)(double)(unsigned long long)pData[8 / 4];
    return pThis;
}

// retail 825F1DD0 - node constructor (node class unidentified): 0x10-byte stream block; claims a slot in the 8310D940 pool (max 0xCB2) at +0x18.
void* sub_825F1DD0(void* pThis, void* pArg)
{
    char* p = (char*)pThis;
    unsigned int* pCursor = (unsigned int*)pArg;
    void** pSlot = (void**)(p + 0x18);
    *(int*)(p + 4) = 0;
    *(void**)p = Vtbl_820DB178;
    *(int*)(p + 8) = 0;
    *pSlot = 0;
    *pCursor = (*pCursor + 3) & ~3;
    *(unsigned int*)(p + 0xC) = *pCursor;
    *pCursor += 0x10;
    const unsigned int* pData = *(const unsigned int**)(p + 0xC);
    *(unsigned int*)(p + 0x10) = pData[0];
    *(unsigned int*)(p + 0x14) = pData[2];
    int nUsed = *(int*)g_Pool_8310D940;
    if (nUsed != 0xCB2)
    {
        *pSlot = g_Pool_8310D940 + 0x10 + nUsed * 0x80;
        *(void***)(g_Pool_8310D940 + 0x70 + *(int*)g_Pool_8310D940 * 0x80) = pSlot;
        *(int*)g_Pool_8310D940 = *(int*)g_Pool_8310D940 + 1;
    }
    if (*pSlot)
        *(unsigned long long*)((char*)*pSlot + 0x10) = 0xFF;
    return pThis;
}

extern char g_Unknown820DB19C[];  // retail 820DB19C (node vtable)

// retail 825F20F0 - PROVISIONAL name: node constructor (node class unidentified): sized against the screen aspect.
void* ParticleNodeConstruct_825F20F0(void* pThis, void* pArg)
{
    char* p = (char*)pThis;
    unsigned int* pCursor = (unsigned int*)pArg;
    *(int*)(p + 4) = 0;
    *(int*)(p + 8) = 0;
    *(void**)p = g_Unknown820DB19C;
    *(float*)(p + 0xB0) = 0.0f;
    *(float*)(p + 0xB4) = 0.0f;
    *(float*)(p + 0xC0) = 0.0f;
    *(float*)(p + 0xC4) = 0.0f;
    *pCursor = (*pCursor + 3) & ~3;
    *(unsigned int*)(p + 0xA0) = *pCursor;
    *pCursor += 0x24;
    const char* pData = *(const char**)(p + 0xA0);
    *(int*)(p + 0xA4) = *(const int*)(pData + 0x14);
    *(int*)(p + 0xA8) = *(const int*)(pData + 0x1C);
    XVIDEO_MODE mode;
    XGetVideoMode(&mode);
    const float fAspect = mode.fIsWideScreen ? 1.7777778f : 1.3333334f;
    pData = *(const char**)(p + 0xA0);
    *(float*)(p + 0x90) = *(const float*)(pData + 0x10);
    *(float*)(p + 0x94) = *(const float*)(pData + 0x10) / fAspect;
    *(float*)(p + 0x98) = 0.0f;
    *(float*)(p + 0x9C) = (*(const int*)pData & 4) ? g_Unknown82C63FD0[4] : g_Unknown82C63FD0[5];
    return pThis;
}

// retail 825F65C0
void* ParticleNodeFactoryCreate_825F65C0(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0x120];
    return pMem ? ParticleNodeConstruct_825E8940(pMem, pArg) : 0;
}

// retail 825F6D08
void* ParticleNodeFactoryCreate_825F6D08(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0xb0];
    return pMem ? cLightningNode_Construct_825EA930(pMem, pArg) : 0;
}

// retail 825F71F8
void* ParticleNodeFactoryCreate_825F71F8(void* pThis, void* pArg)
{
    void* pMem = new((eMemType)0x2C, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\particlesystem\\Nodes/cParticleEffectNode.h", 0x171) char[0x1e0];
    return pMem ? ParticleNodeConstruct_825EBDF8(pMem, pArg) : 0;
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
    return pMem ? cTrailNode_Construct_825EFFD0(pMem, pArg) : 0;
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
    return pMem ? cMeshTrailNode_Construct_825F0F00(pMem, pArg) : 0;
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
    return pMem ? ParticleNodeConstruct_825F20F0(pMem, pArg) : 0;
}
