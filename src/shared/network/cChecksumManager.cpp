// z:\rtw\depts\prog\libraries\shared\network\cChecksumManager.cpp (path from retail string at 8208DF48)
// PROVISIONAL: layout is raw-offset; manager at 82BAEB78: vector at +0x0C (begin +0x10, end +0x14), lock at +0x1C.
#include "network/cChecksumManager.h"
#include "network/cNetRoleObject.h"

extern void sub_82B672C4(void* pLock);
extern void sub_82B672D4(void* pLock);
extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void sub_825F52B8(void* pVector, void* pValue);
extern const char Glob_8208DF48[];
extern void sub_82299000(...); // retail 82299000 SaveGameSpew: stripped debug-log stub (blr); args vary by caller
extern const char Glob_8208DFAC[], Glob_8208DFC8[], Glob_8208DFE0[], Glob_8208E000[], Glob_8208E020[];
extern unsigned char g_f82DE25C7;

namespace Network
{

// retail 8231B0D0
bool cChecksumManager::RegisterObject(cNetRoleObject* pObject)
{
    char* pThis = (char*)this;
    int* pRec;
    int nIndex;
    int aStack[2];

    sub_82B672C4(pThis + 0x1C);
    pRec = (int*)sub_82381650(0x28, 0x45, Glob_8208DF48, 0x76);
    if (pRec != 0)
    {
        pRec[9] = -1;
    }
    // ORIGINAL BUG: pRec is dereferenced below without a null check after a failed allocation
    if (*(int*)(pThis + 0x10) == 0)
    {
        nIndex = 0;
    }
    else
    {
        nIndex = (*(int*)(pThis + 0x14) - *(int*)(pThis + 0x10)) >> 2;
    }
    pRec[9] = nIndex;
    pRec[0] = (int)pObject;
    *(int**)((char*)pObject + 0x40) = pRec;
    aStack[0] = (int)pRec;
    sub_825F52B8(pThis + 0xC, aStack);
    sub_82B672D4(pThis + 0x1C);
    return true;
}

// retail 8231B8E8 (PROVISIONAL name): under the lock, when checksums are enabled, walks the registered records and
// sums the per-object checksum doubles (+0x38); counts objects with flag +0x4D set at +0x40 and the others at +0x44.
void cChecksumManager::AccumulateChecksums()
{
    char* pThis = (char*)this;
    sub_82B672C4(pThis + 0x1C);
    if (g_f82DE25C7 != 0)
    {
        int** pIt = *(int***)(pThis + 0x10);
        *(double*)(pThis + 0x38) = 0.0;
        *(int*)(pThis + 0x40) = 0;
        *(int*)(pThis + 0x44) = 0;
        if (*(int***)(pThis + 0x14) != pIt)
        {
            do
            {
                char* pObj = (char*)**pIt;
                if (*(char*)(pObj + 0x4D) == 0)
                {
                    *(int*)(pThis + 0x44) = *(int*)(pThis + 0x44) + 1;
                }
                else
                {
                    ((cNetRoleObject*)pObj)->Unknown8231BBD8(1, 1, 0);
                    *(double*)(pThis + 0x38) = *(double*)(pObj + 0x38) + *(double*)(pThis + 0x38);
                    *(int*)(pThis + 0x40) = *(int*)(pThis + 0x40) + 1;
                }
                pIt = pIt + 1;
            } while (*(int***)(pThis + 0x14) != pIt);
        }
    }
    sub_82B672D4(pThis + 0x1C);
}

// retail 8231B9D8 (PROVISIONAL name): zeroes the checksum double (+0x38) of every registered object and of the manager.
// (Retail reads the manager at its fixed address; the caller passes the same object.)
void cChecksumManager::ResetChecksums()
{
    char* pThis = (char*)this;
    int** pIt = *(int***)(pThis + 0x10);
    if (*(int***)(pThis + 0x14) != pIt)
    {
        do
        {
            *(double*)((char*)**pIt + 0x38) = 0.0;
            pIt = pIt + 1;
        } while (*(int***)(pThis + 0x14) != pIt);
    }
    *(double*)(pThis + 0x38) = 0.0;
}

// retail 8231BA58
void cChecksumManager::DebugPrint(void* pPrinter, char* pLines)
{
    char* pThis = (char*)this;
    sub_82299000(pPrinter, pLines + 0x20, Glob_8208DFAC);
    sub_82299000(pPrinter, pLines + 0x40, Glob_8208DFC8, (int)g_f82DE25C7);
    sub_82299000(pPrinter, pLines + 0x50, Glob_8208DFE0, *(int*)(pThis + 0x40));
    sub_82299000(pPrinter, pLines + 0x60, Glob_8208E000, *(int*)(pThis + 0x44));
    sub_82299000(pPrinter, pLines + 0x70, Glob_8208E020, *(double*)(pThis + 0x38));
}

} // namespace Network
