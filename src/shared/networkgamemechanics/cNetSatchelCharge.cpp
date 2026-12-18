// cNetSatchelCharge.cpp - z:\rtw\depts\prog\libraries\shared\networkgamemechanics\cNetSatchelCharge.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"

extern void sub_82475E40(void* pTemp); // retail 82475E40 (cNetGrenade.cpp), declared only
extern unsigned int g_NetSatchelOk_8309153C; // DAT_8309153C

static const char s_cNetSatchelCharge_File[] = "z:\\rtw\\depts\\prog\\libraries\\shared\\networkgamemechanics\\cNetSatchelCharge.cpp";

// 824792B8 - PROVISIONAL name: replaces the prop record's 0x12-byte buffer (+0x2C) with a fresh allocation.
unsigned int* cNetSatchelCharge_ReallocRecordBuffer_824792B8(unsigned int* pOut, int nUnused1, int nUnused2, char* pRec)
{
    unsigned char tmp[16];
    sub_82475E40(tmp);
    if (*(void**)(pRec + 0x2C) != 0) {
        Fun_Runtime::cMemoryBlock block(*(void**)(pRec + 0x2C), Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
        *(void**)(pRec + 0x2C) = 0;
    }
    *(void**)(pRec + 0x2C) = operator new(0x12, eMem_Default, s_cNetSatchelCharge_File, 0x40);
    *pOut = g_NetSatchelOk_8309153C;
    return pOut;
}
