// d:\speedtree\speedtree.fx loader (SpeedTree Xenon shader source; owner file name is a guess)
#include <xtl.h>

extern void* Glob_82D006CC;
extern int Glob_82D006D0;
extern int Glob_82D006D4;
extern const char Glob_82000C7C[];
extern int Glob_82D006D8;
extern char Glob_82B8428C;
extern int Glob_82B84288;
extern const D3DVERTEXELEMENT9 Glob_82B8424C[];
extern const char Glob_82000C88[];
extern char Glob_82D01FF4;
extern void sub_8271E2F0();

extern const char Glob_82000C64[];
extern void sub_8274CF00(void* pDevice);
extern void sub_8274CEF0(void* pDevice);
extern void sub_825F4518(void* pDevice, const char* pFile, int* pMacros, const char* pEntry, int b, int* pOut);
extern void sub_825F4708(void* pDevice, const char* pFile, int* pMacros, const char* pEntry, int b, int* pOut);

// retail 8271D8D0: PROVISIONAL name; compile the vertex and pixel shader of the speedtree.fx source with the caller's
// (name, value) macro list plus COMPILE_VS / COMPILE_PS (pSrc and nSize are unused)
int SpeedTreeShader_Compile_8271D8D0(void* pDevice, void* pSrc, DWORD nSize, int a, const char* pEntryVS, const char* pEntryPS, int* pOut1, int* pOut2, int b)
{
    int aMacros[0x40];
    int n = 0;
    const int* pIn = (const int*)a;
    if (pIn != 0)
    {
        while (pIn[1] != 0 || pIn[0] != 0)
        {
            aMacros[n * 2] = pIn[0];
            aMacros[n * 2 + 1] = pIn[1];
            ++n;
            pIn += 2;
        }
    }
    aMacros[n * 2 + 1] = 0;
    aMacros[n * 2 + 3] = 0;
    aMacros[n * 2 + 2] = 0;
    aMacros[n * 2] = (int)"COMPILE_VS";
    sub_8274CF00(pDevice);
    sub_825F4518(pDevice, Glob_82000C64, aMacros, pEntryVS, b, pOut1);
    aMacros[n * 2] = (int)"COMPILE_PS";
    sub_8274CEF0(pDevice);
    sub_825F4708(pDevice, Glob_82000C64, aMacros, pEntryPS, b, pOut2);
    return 1;
}

// retail 8271E070: PROVISIONAL name; one-shot (re)build of the SpeedTree pixel shader pair and vertex declaration
int SpeedTreeShader_Rebuild_8271E070()
{
    if (Glob_82B8428C != 0)
    {
        Glob_82B84288 = 0x14;
        Glob_82B8428C = 0;
        if (Glob_82D006D0 != 0)
        {
            D3DResource_Release((D3DResource*)Glob_82D006D0);
            Glob_82D006D0 = 0;
        }
        if (Glob_82D006D4 != 0)
        {
            D3DResource_Release((D3DResource*)Glob_82D006D4);
            Glob_82D006D4 = 0;
        }
        if (Glob_82D006D8 != 0)
        {
            D3DResource_Release((D3DResource*)Glob_82D006D8);
            Glob_82D006D8 = 0;
        }
        Glob_82D006D8 = (int)D3DDevice_CreateVertexDeclaration(Glob_82B8424C);
        SpeedTreeShader_Compile_8271D8D0(Glob_82D006CC, 0, 0, 0, Glob_82000C7C, Glob_82000C88, &Glob_82D006D0, &Glob_82D006D4, 0);
    }
    return 1;
}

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
    return SpeedTreeShader_Compile_8271D8D0(Glob_82D006CC, pBuf, nSize, 0, Glob_82000C7C, "SpeedTreePS", &Glob_82D006D0, &Glob_82D006D4, 0);
}

// retail 8271E500: EnsureInitialised; one-shot SpeedTree shader and rotation-matrix table setup
int SpeedTreeShader_EnsureInitialised_8271E500()
{
    if (Glob_82D01FF4 == 0)
    {
        Glob_82D01FF4 = 1;
        SpeedTreeShader_Rebuild_8271E070();
        sub_8271E2F0();
    }
    return 1;
}
