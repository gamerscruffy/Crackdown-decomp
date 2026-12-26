// z:\rtw\depts\prog\libraries\shared\vfx\cAfterlight.cpp (part: the drop shadow texture reload only so far)
#include "vfx/VFXTexture.h"
#include "gamerenderer/cLODClump.h"
#include <xtl.h>
#include <string.h>
#include "fundamental/Memory.h"

namespace VFX
{

D3DTexture* g_pDropShadowTexture; // retail 82DE40E0 PROVISIONAL name

// retail 8259FC00 PROVISIONAL name: (re)loads d:\VFX\DropShadow.dds, called from cAfterlight's setup (825A52D8)
void LoadDropShadowTexture()
{
    if (g_pDropShadowTexture != 0)
        g_pDropShadowTexture->Release();
    LoadVFXTexture(GameRenderer::g_pD3DDevice, "d:\\VFX\\DropShadow.dds", &g_pDropShadowTexture);
}

// retail 8259FC58 PROVISIONAL name: fills an afterlight parameter block (pThis) from the source light data pSrc (+0x80..+0xFC), an
// 8-byte value (pPair) and a 4x4 matrix (pMatrix).
void Afterlight_FillBlock_8259FC58(char* pThis, const char* pSrc, const void* pPair, const void* pMatrix)
{
    memcpy(pThis + 0xD0, pSrc + 0xFC, 16);
    memcpy(pThis + 0xC0, pSrc + 0xEC, 16);
    *(float*)(pThis + 0xA0) = *(const float*)(pSrc + 0xE0);
    memcpy(pThis + 0xB0, pSrc + 0xD0, 16);
    *(float*)(pThis + 0x70) = *(const float*)(pSrc + 0xE4);
    *(float*)(pThis + 0x74) = *(const float*)(pSrc + 0xE8);
    memcpy(pThis + 0x80, pSrc + 0xB0, 16);
    memcpy(pThis + 0x90, pSrc + 0xC0, 16);
    memcpy(pThis + 0x10, pPair, 8);
    memcpy(pThis + 0x20, pMatrix, 64);
}

extern int g_aDeviceHolder_82D07F98[]; // [1] = device
extern int g_aShaderSet0_82C64000[];   // PROVISIONAL: 3-int slots written by the loaders below
extern int g_aShaderSet1_82C6400C[];
extern int g_aShaderSet2_82C64018[];
extern int g_aShaderSet3_82C64024[];
extern int g_aShaderSet4_82C64030[];
extern int g_nQuality_82DE4228;
extern int g_aShaderTable_82DE4104[];
extern int g_nLastQuality_82BA7054;
extern void sub_825A39A0(int pDevice, int nArg, int* p1, int* p2, int* p3); // cAfterlight shader loaders, declared only
extern void sub_825A4248(int pDevice, int* p1, int* p2, int* p3);
extern void sub_825A4818(int pDevice, int* p1, int* p2, int* p3);
extern void sub_825A4D38(int pDevice, int* p1, int* p2, int* p3);
extern void* XMemAlloc(unsigned nSize, unsigned long long nAttributes);
extern void* sub_826AC8F0(void* pRes, int nFlags, int nA, unsigned nBase, int nB, unsigned nBase2, unsigned nSize, int nC); // retail 826AC8F0 D3D::LockResource
extern void D3DResource_UnlockInline_825A2370(void* pResource, void* pData); // retail 825A2374 inlined Unlock tail (atomic ref drop + cache flush), declared only
extern int g_aVertexBufferSlots_82DE0E68[3];     // retail 82DE0E68 PROVISIONAL name: three 0x196400-byte vertex buffers
extern void* g_pIndexBuffer_82DE4140;            // retail 82DE4140
extern void* g_pVertexDecl_82DE4144;             // retail 82DE4144
extern unsigned char g_bBuffersCreated_82DE4087; // retail 82DE4087
extern unsigned short g_aIndexPattern_82CFF680[]; // retail 82CFF680 (four 32-bit offsets, used as 16-bit index deltas)

// retail 825A2088 PROVISIONAL name: fills the short form of the afterlight parameter block (pThis) from pSrc (+0xFC..+0x104), an
// 8-byte value (pPair) and a 4x4 matrix (pMatrix).
void Afterlight_FillBlockShort_825A2088(char* pThis, const char* pSrc, const void* pPair, const void* pMatrix)
{
    *(float*)(pThis + 0x70) = *(const float*)(pSrc + 0xFC);
    *(float*)(pThis + 0x74) = *(const float*)(pSrc + 0x100);
    *(float*)(pThis + 0x78) = *(const float*)(pSrc + 0x104);
    memcpy(pThis + 0x10, pPair, 8);
    memcpy(pThis + 0x20, pMatrix, 64);
}

struct sAfterlightVec3 { float x, y, z; };

// retail 825A20F8 PROVISIONAL name: stores a by-value 3-float vector into the parameter block at +0x70 (the same slot FillBlockShort fills).
void Afterlight_SetBlockVec_825A20F8(char* pThis, sAfterlightVec3 v)
{
    *(float*)(pThis + 0x70) = v.x;
    *(float*)(pThis + 0x74) = v.y;
    *(float*)(pThis + 0x78) = v.z;
}

// retail 825A2120 (PROVISIONAL name): one-time creation of the afterlight vertex buffers (3 x 0x196400 bytes), the shared index
// buffer (0x6590 bytes, filled with quad indices) and the vertex declaration. Always returns with the buffers created.
void Afterlight_CreateBuffers_825A2120()
{
    if (g_bBuffersCreated_82DE4087 != 0)
        return;
    g_bBuffersCreated_82DE4087 = 1;
    for (int i = 0; i < 3; i++)
    {
        unsigned* pHeader = (unsigned*)XMemAlloc(0x20, 0x64800000ull);
        unsigned* pResult = 0;
        if (pHeader != 0)
        {
            void* pData = XMemAlloc(0x196400, 0xB2800000ull);
            if (pData == 0)
            {
                Fun_Runtime::cMemoryBlock block(pHeader, Fun_Runtime::eMemCtorType_None);
                block.Deallocate();
            }
            else
            {
                pHeader[0] = 0x100001;
                pHeader[1] = 1;
                pHeader[5] = 0xFFFFFFFF;
                pHeader[6] = (unsigned)pData | 3;
                pHeader[7] = (pHeader[7] & 0x08000000) | 0x10196402;
                pResult = pHeader;
            }
        }
        g_aVertexBufferSlots_82DE0E68[i] = (int)pResult;
    }

    unsigned* pIB = (unsigned*)XMemAlloc(0x20, 0x64800000ull);
    unsigned* pIBResult = 0;
    if (pIB != 0)
    {
        void* pData = XMemAlloc(0x6590, 0xB2800000ull);
        if (pData == 0)
        {
            Fun_Runtime::cMemoryBlock block(pIB, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
        }
        else
        {
            pIB[1] = 1;
            pIB[5] = 0xFFFFFFFF;
            pIB[6] = (unsigned)pData;
            pIB[7] = 0x6590;
            pIB[0] = 0x20100002;
            pIBResult = pIB;
        }
    }
    g_pIndexBuffer_82DE4140 = pIBResult;
    unsigned short* pIndices = (unsigned short*)sub_826AC8F0(pIBResult, 0xC, 0, pIBResult[6], 0, pIBResult[6], pIBResult[7], 2);
    const int* pPattern = (const int*)g_aIndexPattern_82CFF680;
    for (int nBase = 0; nBase < 0x32C8; nBase += 4)
        for (int k = 0; k < 4; k++)
            *pIndices++ = (unsigned short)(nBase + pPattern[k]);
    D3DResource_UnlockInline_825A2370(g_pIndexBuffer_82DE4140, pIndices);

    D3DVERTEXELEMENT9 aElements[3];
    memset(aElements, 0, sizeof(aElements));
    aElements[0].Stream = 0;  aElements[0].Offset = 0; aElements[0].Type = 0x1A2360;
    aElements[0].Method = 0;  aElements[0].Usage = 0;  aElements[0].UsageIndex = 0;
    aElements[1].Stream = 0;  aElements[1].Offset = 8; aElements[1].Type = 0x182886;
    aElements[1].Method = 0;  aElements[1].Usage = 5;  aElements[1].UsageIndex = 0;
    aElements[2].Stream = 0xFF; aElements[2].Offset = 0; aElements[2].Type = 0xFFFFFFFF; // D3DDECL_END
    g_pVertexDecl_82DE4144 = D3DDevice_CreateVertexDeclaration(aElements);
}

extern void sub_826ACB80(void* pRes, unsigned nBase, int nFlags); // retail 826ACB80 D3D::UnlockResource
extern unsigned short g_aCubeIndices_82CFF6E8[]; // retail 82CFF6E8 (20 32-bit entries used as 16-bit indices)
extern int g_nCubeBuffersCreated_835AA86C;       // retail 835AA86C

// retail 825A3F50 (PROVISIONAL name): creates the 8-corner unit cube vertex buffer (+-1 per axis) and its 20-entry index buffer.
// *pCount receives 0x12; *ppVB / *ppIB the buffers. ORIGINAL BUG: a failed allocation leaves the buffer null but it is locked anyway.
void Afterlight_CreateCubeBuffers_825A3F50(int pDevice, int* pCount, int* ppVB, int* ppIB)
{
    if (g_nCubeBuffersCreated_835AA86C != 0)
        return;
    g_nCubeBuffersCreated_835AA86C = 1;
    unsigned* pVB = (unsigned*)XMemAlloc(0x20, 0x64800000ull);
    if (pVB != 0)
    {
        void* pData = XMemAlloc(0x60, 0xB2800000ull);
        if (pData == 0)
        {
            Fun_Runtime::cMemoryBlock block(pVB, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
            pVB = 0;
        }
        else
        {
            pVB[1] = 1;
            pVB[5] = 0xFFFFFFFF;
            pVB[0] = 0x100001;
            pVB[6] = (unsigned)pData | 3;
            pVB[7] = (pVB[7] & 0x08000000) | 0x10000062;
        }
    }
    *(unsigned**)ppVB = pVB;
    float* pVertex = (float*)sub_826AC8F0(pVB, 0xA, 0, pVB[6] & ~3u, 0, pVB[6] & ~3u, pVB[7] & 0x03FFFFFC, 0);
    for (int j = 0; j < 8; j++)
    {
        pVertex[0] = (float)((j & 1) * 2 - 1);
        pVertex[1] = (float)(((j >> 1) & 1) * 2 - 1);
        pVertex[2] = (float)(((j >> 2) & 1) * 2 - 1);
        pVertex += 3;
    }
    sub_826ACB80(*(unsigned**)ppVB, ((unsigned*)*(unsigned**)ppVB)[6] & ~3u, 0);

    unsigned* pIB = (unsigned*)XMemAlloc(0x20, 0x64800000ull);
    if (pIB != 0)
    {
        void* pData = XMemAlloc(0x28, 0xB2800000ull);
        if (pData == 0)
        {
            Fun_Runtime::cMemoryBlock block(pIB, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
            pIB = 0;
        }
        else
        {
            pIB[1] = 1;
            pIB[5] = 0xFFFFFFFF;
            pIB[6] = (unsigned)pData;
            pIB[7] = 0x28;
            pIB[0] = 0x20100002;
        }
    }
    *(unsigned**)ppIB = pIB;
    unsigned short* pIndex = (unsigned short*)sub_826AC8F0(pIB, 0xC, 0, pIB[6], 0, pIB[6], pIB[7], 2);
    const int* pSrc = (const int*)g_aCubeIndices_82CFF6E8;
    for (int k = 0; k < 20; k++)
        *pIndex++ = (unsigned short)pSrc[k];
    D3DResource_UnlockInline_825A2370(*(unsigned**)ppIB, pIndex);
    *pCount = 0x12;
}

// retail 825A52D8 PROVISIONAL name: cAfterlight setup - loads the five shader sets, publishes them in the table at 82DE4104 and reloads the drop shadow texture when the quality value changed
void Afterlight_Setup_825A52D8()
{
    int pDevice = g_aDeviceHolder_82D07F98[1];
    sub_825A39A0(pDevice, 8, g_aShaderSet0_82C64000 + 2, g_aShaderSet0_82C64000, g_aShaderSet0_82C64000 + 1);
    Afterlight_CreateCubeBuffers_825A3F50(pDevice, g_aShaderSet1_82C6400C + 2, g_aShaderSet1_82C6400C, g_aShaderSet1_82C6400C + 1);
    sub_825A4248(pDevice, g_aShaderSet2_82C64018 + 2, g_aShaderSet2_82C64018, g_aShaderSet2_82C64018 + 1);
    sub_825A4818(pDevice, g_aShaderSet3_82C64024 + 2, g_aShaderSet3_82C64024, g_aShaderSet3_82C64024 + 1);
    sub_825A4D38(pDevice, g_aShaderSet4_82C64030 + 2, g_aShaderSet4_82C64030, g_aShaderSet4_82C64030 + 1);
    Afterlight_CreateBuffers_825A2120();
    int nQuality = g_nQuality_82DE4228;
    g_aShaderTable_82DE4104[1] = (int)g_aShaderSet0_82C64000;
    g_aShaderTable_82DE4104[2] = (int)g_aShaderSet2_82C64018;
    g_aShaderTable_82DE4104[5] = (int)g_aShaderSet4_82C64030;
    g_aShaderTable_82DE4104[6] = (int)g_aShaderSet4_82C64030;
    g_aShaderTable_82DE4104[7] = (int)g_aShaderSet2_82C64018;
    if (g_nLastQuality_82BA7054 != nQuality)
    {
        g_nLastQuality_82BA7054 = nQuality;
        LoadDropShadowTexture();
    }
}

} // namespace VFX
