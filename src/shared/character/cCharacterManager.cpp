// cCharacterManager (z:\rtw\depts\prog\libraries\shared\character\cCharacterManager.cpp) - raw-offset functional pass.

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern void* sub_82297498(void* pThis, int nArg);          // GOM::cMemoryBlockList::cMemoryBlockList
extern void sub_825F52B8(void* pVec, void* pValue);        // Fun_Runtime::cVector<...>::push_back
extern void sub_82297560(void* pList, int nArg, int nMode); // GOM::cMemoryBlockList::Init
extern char Glob_82089458[];   // retail 82089458 (source file path string)
extern char* g_pUnknown82E52ACC;
extern char* g_pUnknown82E5253C;

// retail 82299B18 - PROVISIONAL name: create the two memory block lists (sizes at +0x3D18 / +0x3D1C) and init them
void AI_cCharacterManager_InitMemoryLists_82299B18(char* pThis)
{
    void* pList = sub_82381650(0xC, 3, Glob_82089458, 0x126);
    void* pStored = 0;
    if (pList != 0)
        pStored = sub_82297498(pList, *(int*)(pThis + 0x3D18));
    sub_825F52B8(pThis + 0x34, &pStored);
    sub_82297560(**(void***)(pThis + 0x38), *(int*)(g_pUnknown82E52ACC + 8), 3);
    pList = sub_82381650(0xC, 3, Glob_82089458, 0x12D);
    pStored = 0;
    if (pList != 0)
        pStored = sub_82297498(pList, *(int*)(pThis + 0x3D1C));
    sub_825F52B8(pThis + 0x34, &pStored);
    sub_82297560(*(void**)(*(char**)(pThis + 0x38) + 4), *(int*)(g_pUnknown82E5253C + 8), 3);
}
