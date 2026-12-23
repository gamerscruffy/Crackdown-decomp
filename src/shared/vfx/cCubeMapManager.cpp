// z:\rtw\depts\prog\libraries\shared\vfx\cCubeMapManager.cpp (part: only the "cm" debug console command callbacks so far)
// Registered by retail 825DB500 (not yet decompiled; called from core init 82322F28) with the manager as pObject.
#include <xtl.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <string.h>

// PROVISIONAL name: the same effect object type as cTSMShader (cTSMShadows.cpp), only the members/method used here.
class cBlurShader
{
public:
    void Compile(const char* szFile, const char* szVertexShader, const char* szPixelShader, void* pVertexShader,
                 void* pPixelShader); // retail 825B0218
    unsigned char m_Unknown00[0x3C];
    void* m_pVertexShader;   // +0x3C
    void* m_pPixelShader;    // +0x40
    unsigned char m_Unknown44[0x54 - 0x44];
    const char* m_szDefines; // +0x54
};

// Partial layout: only the members the console commands touch. Total size not known yet.
class cCubeMapManager
{
public:
    unsigned char m_Unknown000[0xC];
    cBlurShader* m_pBlurH;       // 0x0C PROVISIONAL name (psGaussianBlurH)
    cBlurShader* m_pBlurV;       // 0x10 PROVISIONAL name (psGaussianBlurV)
    unsigned char m_Unknown014[0xDC - 0x14];
    int m_nEnable;               // 0xDC "cmenable": 0=off, 1=dynamic only, 2=dynamic+env
    int m_nFilterWidth;          // 0xE0 "cmfilter"
    unsigned int m_uDynFlags;    // 0xE4 bit 0 = low detail, bit 1 = all (cleared by "cmenvonly x 1"); map 0 = dynamic
    unsigned int m_uEnvFlags;    // 0xE8 same bits for map 1 = env
    float m_fEnvYOffset;         // 0xEC "cmyoffset"
    float m_fDynFarClip;         // 0xF0 "cmfarclip 0 <distance>"
    float m_fEnvFarClip;         // 0xF4 "cmfarclip 1 <distance>"
};

// retail 825DBD10 PROVISIONAL name: creates the nine 256x256 cube textures on first use
void cCubeMapManager_CreateTextures_825DBD10(char* pThis)
{
    int* pSlot = (int*)(pThis + 0x24);
    if (*pSlot == 0)
    {
        int* pIndex = (int*)(pThis + 0xB4);
        int i = 0;
        do
        {
            pSlot[-1] = 0;
            *pSlot = (int)D3DDevice_CreateTexture(0x100, 0x100, 6, 1, 0, (D3DFORMAT)0x18280186, 0, (D3DRESOURCETYPE)0x12);
            int n = i;
            ++i;
            pSlot += 4;
            *pIndex = n;
            ++pIndex;
        } while (i < 9);
        *(int*)(pThis + 0xD8) = 9;
    }
}

// retail 825DCB30: console command "cmenable".
void ConsoleCmd_cmenable(void* pObject, wchar_t* pArgs)
{
    ((cCubeMapManager*)pObject)->m_nEnable = _wtoi(pArgs);
}

// retail 825DCB68: console command "cmfilter", rebuilds the gaussian blur shaders when the width is above 1.
void ConsoleCmd_cmfilter(void* pObject, wchar_t* pArgs)
{
    cCubeMapManager* pManager = (cCubeMapManager*)pObject;
    int nWidth = _wtoi(pArgs);
    pManager->m_nFilterWidth = nWidth;
    if (nWidth > 1)
    {
        char aDefines[0xA0];
        cBlurShader* pH = pManager->m_pBlurH;
        sprintf(aDefines, "FILTER_WIDTH=%d;RADIUS_SCALE=1;AMPLITUDE=1", nWidth);
        pH->m_szDefines = _strdup(aDefines);
        pH->Compile("d:\\vfx\\shader_gaussian_blur.fx", "vsGaussianBlur", "psGaussianBlurH", &pH->m_pVertexShader,
                    &pH->m_pPixelShader);
        cBlurShader* pV = pManager->m_pBlurV;
        sprintf(aDefines, "FILTER_WIDTH=%d;RADIUS_SCALE=1;AMPLITUDE=1", nWidth);
        pV->m_szDefines = _strdup(aDefines);
        pV->Compile("d:\\vfx\\shader_gaussian_blur.fx", "vsGaussianBlur", "psGaussianBlurV", &pV->m_pVertexShader,
                    &pV->m_pPixelShader);
    }
}

// retail 825DCC30: console command "cmyoffset".
void ConsoleCmd_cmyoffset(void* pObject, wchar_t* pArgs)
{
    ((cCubeMapManager*)pObject)->m_fEnvYOffset = (float)_wtof(pArgs);
}

// retail 825DCC68: console command "cmdetail" (params [0=dyn 1=env],[0=low 1=high]; format L"%d %d" at 820B1384).
void ConsoleCmd_cmdetail(void* pObject, wchar_t* pArgs)
{
    cCubeMapManager* pManager = (cCubeMapManager*)pObject;
    int nMap;
    int nHigh;
    swscanf(pArgs, L"%d %d", &nMap, &nHigh);
    unsigned int& uFlags = nMap ? pManager->m_uEnvFlags : pManager->m_uDynFlags;
    if (nHigh)
        uFlags &= ~1u;
    else
        uFlags |= 1;
}

// retail 825DCCE0: console command "cmenvonly" (params [0=dyn 1=env],[0=all 1=envonly]; format L"%d %d").
void ConsoleCmd_cmenvonly(void* pObject, wchar_t* pArgs)
{
    cCubeMapManager* pManager = (cCubeMapManager*)pObject;
    int nMap;
    int nEnvOnly;
    swscanf(pArgs, L"%d %d", &nMap, &nEnvOnly);
    unsigned int& uFlags = nMap ? pManager->m_uEnvFlags : pManager->m_uDynFlags;
    if (nEnvOnly)
        uFlags &= ~2u;
    else
        uFlags |= 2;
}

// retail 825DCD58: console command "cmfarclip" (params [0=dyn 1=env],distance; format L"%d %f" at 820D64A0).
void ConsoleCmd_cmfarclip(void* pObject, wchar_t* pArgs)
{
    cCubeMapManager* pManager = (cCubeMapManager*)pObject;
    int nMap;
    float fFarClip;
    swscanf(pArgs, L"%d %f", &nMap, &fFarClip);
    if (nMap)
        pManager->m_fEnvFarClip = fFarClip;
    else
        pManager->m_fDynFarClip = fFarClip;
}
