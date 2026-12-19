#include "crowdConcatRead.h"

// Crowd car (Crowd/Crowd/crowdCarRTW.cpp). Not modeled yet.
extern int g_nCrowdFileNext_82DE2600;                         // retail 82DE2600 (next free slot of the 0x400-entry file handle table 82D805F0)

// retail 8232EFF0 - PROVISIONAL name: opens a file for reading (GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL), stores the handle in the next slot of the crowd file handle table and returns the slot index (the new next slot minus one).
int CrowdFile_Open_8232EFF0(const char* pName)
{
    HANDLE hFile = CreateFileA(pName, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    int nNext = (g_nCrowdFileNext_82DE2600 + 1) & 0x3FF;
    g_ahCrowdFiles_82D805F0[g_nCrowdFileNext_82DE2600] = hFile;
    g_nCrowdFileNext_82DE2600 = nNext;
    return nNext - 1;
}

// retail 82332488 - PROVISIONAL name: reads the next record of crowdConcat.ccf into a new physical block and returns it.
void* CrowdCar_ReadConcatRecord_82332488()
{
    return CrowdConcat_ReadNext();
}
