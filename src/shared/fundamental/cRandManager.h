// z:\rtw\depts\prog\libraries\shared\fundamental\cRandManager.h
// Global registry of every cRandGen. Size 0x2c (operator new size in Create).
#ifndef CRANDMANAGER_H
#define CRANDMANAGER_H

#include <xtl.h>
#include <list>
#include "Memory.h"

class cRandGen;

class cRandManager
{
public:
    static void Create();                 // retail 823780A8
    void Register(cRandGen* pGen);        // retail 82378150
    void Unregister(cRandGen* pGen);      // retail 823781C0

private:
    std::list<cRandGen*, Fun_Runtime::cAllocator<cRandGen*, eMem_Game> > m_Gens; // +0x00 (allocator, _Myhead, _Mysize)
    CRITICAL_SECTION m_Lock;              // +0x0c
    int m_nNumGens;                       // +0x28
};

extern cRandManager* g_pRandManager;      // retail 82DE2648

#endif // CRANDMANAGER_H
