// z:\rtw\depts\prog\libraries\shared\vfx\shaderfile.cpp
#include <xtl.h>
#include "fundamental/Memory.h"

extern void sub_826B3650(void* pObj, void* pData);

// retail 825F3EB0 PROVISIONAL name: reads the 0x10 byte header, the entry tables and the physical data block, then fixes up both tables.
char* ShaderFile_Load_825F3EB0(void* pObject, HANDLE hFile, int nFlags)
{
    char* pThis = (char*)pObject;
    DWORD nRead;
    ReadFile(hFile, pThis, 0x10, &nRead, 0);
    char* pTables = new ((eMemType)0x2c, "z:\\rtw\\depts\\prog\\libraries\\shared\\vfx\\ShaderFile.cpp", 0x18) char[*(unsigned int*)(pThis + 8)];
    ReadFile(hFile, pTables, *(unsigned int*)(pThis + 8), &nRead, 0);
    *(char**)(pThis + 0x10) = pTables;
    *(char**)(pThis + 0x14) = pTables + *(unsigned int*)pThis * 0xC;
    char* pExtra = *(char**)(pThis + 0x14) + *(unsigned int*)(pThis + 4) * 0xC;
    char* pData = (char*)Fun_Runtime::AllocateNormal(*(unsigned int*)(pThis + 0xC), 0x20, (eMemType)0x2c);
    ReadFile(hFile, pData, *(unsigned int*)(pThis + 0xC), &nRead, 0);
    *(char**)(pThis + 0x18) = pData;
    for (unsigned int i = 0; i < *(unsigned int*)pThis; ++i)
    {
        char* pEntry = *(char**)(pThis + 0x10) + i * 0xC;
        char* pObj = pExtra + *(int*)(pEntry + 4);
        sub_826B3650(pObj, *(char**)(pThis + 0x18) + *(unsigned int*)(pEntry + 8));
        *(int*)(pObj + 0x10) = *(int*)pEntry;
        *(char**)pEntry = pObj;
    }
    for (unsigned int j = 0; j < *(unsigned int*)(pThis + 4); ++j)
    {
        char* pEntry = *(char**)(pThis + 0x14) + j * 0xC;
        char* pObj = pExtra + *(int*)(pEntry + 4);
        for (int k = 0; k < 0x28; k += 8)
            *(long long*)(pObj + k) = 0;
        *(int*)pObj = 7;
        *(int*)(pObj + 4) = 1;
        *(int*)(pObj + 0x14) = 0xffff0000;
        *(char**)(pObj + 0x18) = *(char**)(pThis + 0x18) + *(unsigned int*)(pEntry + 8);
        *(int*)(pObj + 0x10) = *(int*)pEntry;
        *(char**)pEntry = pObj;
    }
    return pThis;
}

// retail 825F41E0 PROVISIONAL name: opens a shader pack file for reading and wraps it in a 0x1C byte file object.
char* ShaderFile_Open_825F41E0(const char* szPath)
{
    char* pFile = 0;
    HANDLE hFile = CreateFileA(szPath, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile != INVALID_HANDLE_VALUE)
    {
        void* pMem = ::operator new(0x1c);
        if (pMem)
            pFile = ShaderFile_Load_825F3EB0(pMem, hFile, 0x2c);
        else
            pFile = 0;
        CloseHandle(hFile);
    }
    return pFile;
}
