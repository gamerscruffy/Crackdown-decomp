// z:\rtw\depts\prog\libraries\shared\fundamental\cQList.h inlines (raw-offset pass)
#include "fundamental/Memory.h"

extern char Glob_820A1900[];
extern char Glob_820ADE98[];

// retail 8246D828: PROVISIONAL name; constructor allocating a 1000-node pool block with a free-pointer table
int* cQList_Ctor_8246D828(int* pThis)
{
    pThis[3] = 0;
    pThis[0] = (int)Glob_820A1900;
    pThis[2] = 0;
    pThis[4] = 0;
    pThis[1] = 0;
    int* pBlock = (int*)new ((eMemType)0x3D, "z:\\rtw\\depts\\prog\\libraries\\shared\\fundamental\\cQList.h", 0x84) char[0x3EA0];
    int* pResult = 0;
    if (pBlock != 0)
    {
        pBlock[2] = 0;
        pBlock[3] = 0;
        pBlock[4] = 0;
        pBlock[7] = 0;
        pBlock[5] = (int)(pBlock + 8);
        pBlock[0] = (int)Glob_820ADE98;
        pBlock[6] = (int)((char*)pBlock + 0xFC0);
        pBlock[1] = 0x3E8;
        int* pTable = pBlock + 8;
        char* pNode = (char*)pBlock + 0xFC0;
        int n = 0x3E8;
        do
        {
            *pTable = (int)pNode;
            --n;
            pNode += 0xC;
            ++pTable;
        } while (n != 0);
        pResult = pBlock;
    }
    pThis[1] = (int)pResult;
    pResult[7] = (int)pThis; // ORIGINAL BUG: no null check on a failed allocation
    return pThis;
}
