// Reads the next record of game:\crowd\crowdConcat.ccf. Retail has this body twice (82332488 in crowdCarRTW.cpp and
// 823458B8 in testbedRTW.cpp), so it is a header function inlined into each owner's function.
#pragma once
#include "fundamental/Memory.h"
#include <stdio.h>
#include <xtl.h>

// Reader state at retail 8305DEF0 (only the touched members are named).
struct sCrowdConcatState
{
    char m_Unknown00[0x44];
    int m_bInitialised;       // +0x44, retail 8305DF34
    int m_nRecord;            // +0x48, retail 8305DF38: index of the next record (the offset table has 8 bytes per record)
    int m_nBufferSize;        // +0x4C, retail 8305DF3C (0x100)
    int m_nCount;             // +0x50, retail 8305DF40
    int m_Unknown54;
    int m_nFile;              // +0x58, retail 8305DF48: index into the file handle table 82D805F0
};

extern sCrowdConcatState g_CrowdConcat_8305DEF0;
extern HANDLE g_ahCrowdFiles_82D805F0[];                      // retail 82D805F0
extern int CrowdFile_Open_8232EFF0(const char* pName);                   // retail 8232EFF0, opens the file and returns its table index
extern const char g_szCrowdConcat_82096660[];                 // retail 82096660 "game:\crowd\crowdConcat.ccf"

using namespace Fun_Runtime;

__forceinline void* CrowdConcat_ReadNext()
{
    char szName[0x80];
    if (g_CrowdConcat_8305DEF0.m_bInitialised == 0)
    {
        sprintf(szName, g_szCrowdConcat_82096660);
        g_CrowdConcat_8305DEF0.m_nFile = CrowdFile_Open_8232EFF0(szName);
        g_CrowdConcat_8305DEF0.m_nBufferSize = 0x100;
        g_CrowdConcat_8305DEF0.m_bInitialised = 1;
    }
    DWORD nRead;
    unsigned int aHeader[2]; // [0] offset of the record, [1] its size
    SetFilePointer(g_ahCrowdFiles_82D805F0[g_CrowdConcat_8305DEF0.m_nFile], g_CrowdConcat_8305DEF0.m_nRecord << 3, 0, FILE_BEGIN);
    ReadFile(g_ahCrowdFiles_82D805F0[g_CrowdConcat_8305DEF0.m_nFile], aHeader, 8, &nRead, 0);
    SetFilePointer(g_ahCrowdFiles_82D805F0[g_CrowdConcat_8305DEF0.m_nFile], aHeader[0], 0, FILE_BEGIN);
    cMemoryBlock block(cMemoryAttributes_Contiguous(aHeader[1], 0x1000, (eMemType)0x2F, 4));
    if (block.Attributes().MemoryPool() == eMemoryPool_ContiguousPhysical)
        block.AllocatePhysical();
    else
        block.Allocate();
    void* pData = block.MemoryUser();
    ReadFile(g_ahCrowdFiles_82D805F0[g_CrowdConcat_8305DEF0.m_nFile], pData, aHeader[1], &nRead, 0);
    ++g_CrowdConcat_8305DEF0.m_nRecord;
    ++g_CrowdConcat_8305DEF0.m_nCount;
    return pData;
}
