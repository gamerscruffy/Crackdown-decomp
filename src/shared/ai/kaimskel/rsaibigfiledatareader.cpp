// z:\rtw\depts\prog\libraries\shared\ai\kaimskel/rsaibigfiledatareader.cpp (Kynapse big-file reader; raw-offset pass)
#include "fundamental/Memory.h"

// retail 82163680 (PROVISIONAL name): frees the buffer owned by the descriptor at pSource+8 (its +4) and clears the
// two reader fields at +0x800C / +0x8010.
void rsAiBigFileDataReader_ReleaseBuffer_82163680(char* pThis, char* pSource)
{
    char* pDescriptor = *(char**)(pSource + 8);
    if (*(void**)(pDescriptor + 4) != 0)
    {
        Fun_Runtime::cMemoryBlock block(*(void**)(pDescriptor + 4), Fun_Runtime::eMemCtorType_ArrayNew);
        block.Deallocate();
        *(void**)(pDescriptor + 4) = 0;
    }
    *(int*)(pThis + 0x800C) = 0;
    *(int*)(pThis + 0x8010) = 0;
}

extern char* g_pBigFileReader82DE2388; // retail 82DE2388 (singleton)
extern char Vtbl_8207B4E4[];           // retail 8207B4E4
extern char* sub_82185520(unsigned int nSize);

// retail 82164020 (PROVISIONAL name): creates the 0x8014-byte reader singleton on first use and clears its state
// words at +0x8004 / +0x8008 / +0x800C / +0x8010.
void rsAiBigFileDataReader_CreateInstance_82164020()
{
    if (g_pBigFileReader82DE2388)
        return;
    char* pReader = sub_82185520(0x8014);
    if (pReader)
    {
        *(char**)pReader = Vtbl_8207B4E4;
        *(int*)(pReader + 0x8004) = 0;
        *(int*)(pReader + 0x800C) = 0;
        *(int*)(pReader + 0x8010) = 0;
        *(int*)(pReader + 0x8008) = 0;
    }
    g_pBigFileReader82DE2388 = pReader;
}
