// cNetClientManager.cpp - z:\rtw\depts\prog\libraries\shared\networkcore\cNetClientManager.cpp
// Raw-offset pass; names are PROVISIONAL.
#include "fundamental/Memory.h"
#include <new>

extern char* sub_8246D978(void* pList); // allocates the next entry of the list at +0x2a0
extern char Glob_820AE0D0[]; // vtable
typedef void (*NetClientVfnInit_t)(void* pRetOut, void* pThis);

// 824648E8 - PROVISIONAL name: adds an entry holding a new Client object; the entry's id is its pool slot.
void cNetClientManager_Add_824648E8(char* pThis, unsigned char n8, unsigned char n9, int nC)
{
    char* pEntry = sub_8246D978(pThis + 0x2a0);
    char* pNode = *(char**)(pThis + 0x2a8);
    while (pNode && pNode + 8 != pEntry)
        pNode = *(char**)(pNode + 4);
    *(int*)pEntry = (pNode - *(char**)(pThis + 0xd8)) / 24;
    char* p = (char*)operator new(0x94, (eMemType)0x3d, "z:\\rtw\\depts\\prog\\libraries\\shared\\networkcore\\cNetClientManager.cpp", 0x5d);
    if (p)
    {
        *(int*)(p + 4) = 0;
        *(int*)(p + 0x28) = 0;
        *(void**)p = Glob_820AE0D0;
    }
    int tmp;
    (*(NetClientVfnInit_t**)p)[7](&tmp, p);
    *(char**)(pEntry + 4) = p;
    pEntry[9] = n9;
    pEntry[8] = n8;
    *(int*)(pEntry + 0xc) = nC;
}
