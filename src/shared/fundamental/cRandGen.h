// z:\rtw\depts\prog\libraries\shared\fundamental\cRandGen.h
// Linear congruential generator. Every instance registers itself with the global cRandManager.
// Layout (size 8) and member names from Burn's PDB (Fun_Runtime::cRandGen); bodies from retail + 2007 Release.
#ifndef CRANDGEN_H
#define CRANDGEN_H

#include "cRandManager.h"
#include "Memory.h" // ASSERT

class cRandGen
{
public:
    // Release 82D24B18. Retail inlines it into ~130 static initializers (e.g. 82AF87F0); its out-of-line
    // copy (COMDAT, emitted after cRandManager.cpp) is retail 823782A8 (20 callers, e.g. cAiManager).
    cRandGen()
    {
        m_nNext = 0;
        m_nSeed = 0;
        if (g_pRandManager == 0)
            cRandManager::Create();
        g_pRandManager->Register(this);
    }

    // Out-of-line copy retail 82378308 (3 callers, e.g. cWater). Both members take the seed.
    cRandGen(unsigned int nSeed)
    {
        m_nNext = nSeed;
        m_nSeed = nSeed;
        if (g_pRandManager == 0)
            cRandManager::Create();
        g_pRandManager->Register(this);
    }

    // Retail: the atexit thunks (e.g. 82B520F8) tail-call cRandManager::Unregister(g_pRandManager, this).
    ~cRandGen()
    {
        g_pRandManager->Unregister(this);
    }

    // cRandGen.h(101): ASSERT(InMax > 0). Inlined at 154 retail sites.
    unsigned int Rand(unsigned int InMax)
    {
        ASSERT(InMax > 0);
        m_nNext = m_nNext * 0x41C64E6D + 12345;
        m_nSeed = 0;
        return ((m_nNext >> 16) & 0x7FFF) % InMax;
    }

    unsigned int Rand()
    {
        m_nNext = m_nNext * 0x41C64E6D + 12345;
        m_nSeed = 0;
        return (m_nNext >> 16) & 0x7FFF;
    }

    // Scale constant is 1/32767 (Release 8200A1A0 = 3.0518509e-05f).
    float FRand()
    {
        return (float)Rand() * (1.0f / 32767.0f);
    }

private:
    unsigned long m_nNext;
    unsigned int m_nSeed; // Burn's name; CD1 only ever writes 0 here (every Rand clears it)
};

#endif // CRANDGEN_H
