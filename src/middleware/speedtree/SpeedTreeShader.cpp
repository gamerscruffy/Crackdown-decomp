// d:\speedtree\speedtree.fx loader (SpeedTree Xenon shader source; owner file name is a guess)
#include <xtl.h>

extern void* Glob_82D006CC;
extern int Glob_82D006D0;
extern int Glob_82D006D4;
extern const char Glob_82000C7C[];
extern int sub_8271D8D0(void* pDevice, void* pSrc, DWORD nSize, int a, const char* pEntryVS, const char* pEntryPS, int* pOut1, int* pOut2, int b);

// retail 8271E150: PROVISIONAL name; read the .fx file from disk and compile the pixel shader "SpeedTreePS"
int SpeedTreeShader_CompilePS_8271E150()
{
    DWORD nRead;
    HANDLE hFile = CreateFileA("d:\\speedtree\\speedtree.fx", GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (hFile == INVALID_HANDLE_VALUE)
        return 0;
    DWORD nSize = GetFileSize(hFile, 0);
    char* pBuf = new char[nSize];
    ReadFile(hFile, pBuf, nSize, &nRead, 0);
    CloseHandle(hFile);
    return sub_8271D8D0(Glob_82D006CC, pBuf, nSize, 0, Glob_82000C7C, "SpeedTreePS", &Glob_82D006D0, &Glob_82D006D4, 0);
}
