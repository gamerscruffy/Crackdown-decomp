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

    void CreateShaders();        // retail 825DBA70 (PROVISIONAL name)
};

// Shader effect objects (size 0x58, PROVISIONAL): the cubemap test shader and the two gaussian blur passes. Each has its
// own vtable; the fields below 0x2C/0x3C..0x54 are cleared before the shared initialiser 825AFEE8 (partly inlined base ctor).
extern char g_vtbl_cCubeMapTestShader_820DA230[];
extern char g_vtbl_cGaussianBlurHShader_820DA260[];
extern char g_vtbl_cGaussianBlurVShader_820DA290[];
extern void sub_825AFEE8(void* pObj, int nId, void* pA, void* pVS, void* pPS, const char* szFile, const char* szVS,
                         const char* szPS, const char* szDefines); // retail 825AFEE8
extern void* g_pCubeMapTestShader_82DE4360; // PROVISIONAL names
extern void* g_pGaussianBlurHShader_82DE4364;
extern void* g_pGaussianBlurVShader_82DE4368;

static void* NewBlurShader(char* pVtbl, void** ppGlobal, const char* szFile, const char* szVS, const char* szPS,
                           const char* szDefines)
{
    char* p = (char*)operator new(0x58);
    if (!p)
        return 0;
    int* pI = (int*)p;
    pI[0x24 / 4 + 2] = 0; // +0x2C
    pI[0x28 / 4 + 2] = 0; // +0x30
    pI[0x2C / 4 + 2] = 0; // +0x34
    pI[0x3C / 4] = 0;
    pI[0x40 / 4] = 0;
    *ppGlobal = p;
    pI[0x44 / 4] = 0;
    pI[0x48 / 4] = 0;
    pI[0x4C / 4] = 0;
    pI[0x50 / 4] = 0;
    pI[0x54 / 4] = 0;
    *(void**)p = pVtbl;
    sub_825AFEE8(p, (int)p / 4, p + 8, p + 0x3C, p + 0x40, szFile, szVS, szPS, szDefines);
    return p;
}

// retail 825DBA70 (PROVISIONAL name; called from the registration function 825DB500): creates the cubemap test shader and the
// two gaussian blur shaders plus their vertex declarations (position + texcoord).
void cCubeMapManager::CreateShaders()
{
    char* pThis = (char*)this;
    D3DVERTEXELEMENT9 aDecl[3];

    *(void**)(pThis + 4) = NewBlurShader(g_vtbl_cCubeMapTestShader_820DA230, &g_pCubeMapTestShader_82DE4360,
                                         "d:\\vfx\\shader_cubemap_test.fx", "vsCubeMapTest", "psCubeMapTest", 0);
    aDecl[0].Stream = 0; aDecl[0].Offset = 0; aDecl[0].Type = (D3DDECLTYPE)0x2A23B9;
    aDecl[0].Method = 0; aDecl[0].Usage = 0; aDecl[0].UsageIndex = 0;
    aDecl[1].Stream = 0; aDecl[1].Offset = 12; aDecl[1].Type = (D3DDECLTYPE)0x2A23B9;
    aDecl[1].Method = 0; aDecl[1].Usage = 5; aDecl[1].UsageIndex = 0;
    aDecl[2].Stream = 0xFF; aDecl[2].Offset = 0; aDecl[2].Type = (D3DDECLTYPE)-1;
    aDecl[2].Method = 0; aDecl[2].Usage = 0; aDecl[2].UsageIndex = 0;
    *(void**)(pThis + 8) = D3DDevice_CreateVertexDeclaration(aDecl);

    *(void**)(pThis + 0xC) = NewBlurShader(g_vtbl_cGaussianBlurHShader_820DA260, &g_pGaussianBlurHShader_82DE4364,
                                           "d:\\vfx\\shader_gaussian_blur.fx", "vsGaussianBlur", "psGaussianBlurH",
                                           "FILTER_WIDTH=5;RADIUS_SCALE=1;AMPLITUDE=1");
    *(void**)(pThis + 0x10) = NewBlurShader(g_vtbl_cGaussianBlurVShader_820DA290, &g_pGaussianBlurVShader_82DE4368,
                                            "d:\\vfx\\shader_gaussian_blur.fx", "vsGaussianBlur", "psGaussianBlurV",
                                            "FILTER_WIDTH=5;RADIUS_SCALE=1;AMPLITUDE=1");
    aDecl[1].Type = (D3DDECLTYPE)0x2C23A5;
    *(void**)(pThis + 0x14) = D3DDevice_CreateVertexDeclaration(aDecl);
}

// retail 825DBD10 PROVISIONAL name: creates the nine 256x256 cube textures on first use
void cCubeMapManager_CreateTextures_825DBD10(char* pThis)
{
    int* pSlot = (int*)(pThis + 0x24);
    if (*(unsigned int*)pSlot == 0)
    {
        int* pIndex = (int*)(pThis + 0xB4);
        unsigned int i = 0;
        do
        {
            pSlot[-1] = 0;
            *pSlot = (int)D3DDevice_CreateTexture(0x100, 0x100, 6, 1, 0, (D3DFORMAT)0x18280186, 0, (D3DRESOURCETYPE)0x12);
            int n = (int)i;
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

// retail 825DB918 PROVISIONAL name: destructor body (called by DeletingDtor_825DB8B0). Deletes the three shader objects (+4, +0xC, +0x10),
// releases the three D3D resources (+8, +0x14, +0x18) and unregisters the six console commands (+0x198 down to +0xF8).
extern char g_vtbl_cCubeMapManager_820DA224[];
extern char g_vtbl_820A1B44[];
extern void D3DResource_Release(void* pResource);
extern void* g_pCommandProcessor_82DE25A4;
extern void sub_8231FE10(void* pProcessor, void* pCommand); // retail 8231FE10 (cCommandProcessor::RemoveCommand)

static inline void CubeMapDeleteObject(void* pObj)
{
    (*(void (**)(void*, int))(*(char**)pObj))(pObj, 1); // vtable slot 0 (deleting destructor)
}

void cCubeMapManager_Dtor_825DB918(void* pThis)
{
    char* c = (char*)pThis;
    *(void**)c = g_vtbl_cCubeMapManager_820DA224;
    if (*(void**)(c + 4))
        CubeMapDeleteObject(*(void**)(c + 4));
    if (*(void**)(c + 0xC))
        CubeMapDeleteObject(*(void**)(c + 0xC));
    if (*(void**)(c + 0x10))
        CubeMapDeleteObject(*(void**)(c + 0x10));
    if (*(void**)(c + 8))
        D3DResource_Release(*(void**)(c + 8));
    if (*(void**)(c + 0x14))
        D3DResource_Release(*(void**)(c + 0x14));
    if (*(void**)(c + 0x18))
        D3DResource_Release(*(void**)(c + 0x18));
    if (g_pCommandProcessor_82DE25A4)
    {
        sub_8231FE10(g_pCommandProcessor_82DE25A4, c + 0x198);
        if (g_pCommandProcessor_82DE25A4)
        {
            sub_8231FE10(g_pCommandProcessor_82DE25A4, c + 0x178);
            if (g_pCommandProcessor_82DE25A4)
            {
                sub_8231FE10(g_pCommandProcessor_82DE25A4, c + 0x158);
                if (g_pCommandProcessor_82DE25A4)
                {
                    sub_8231FE10(g_pCommandProcessor_82DE25A4, c + 0x138);
                    if (g_pCommandProcessor_82DE25A4)
                    {
                        sub_8231FE10(g_pCommandProcessor_82DE25A4, c + 0x118);
                        if (g_pCommandProcessor_82DE25A4)
                            sub_8231FE10(g_pCommandProcessor_82DE25A4, c + 0xF8);
                    }
                }
            }
        }
    }
    *(void**)c = g_vtbl_820A1B44;
}
