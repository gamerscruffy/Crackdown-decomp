// z:\rtw\depts\prog\libraries\shared\hud\base\HUD_cDynamicImage.h
// Lazy accessors for the 0x370-byte dynamic image resource singletons (PROVISIONAL names). Each returns the
// object + 0x10 and reports a type id (5 / 6) and a size/flag value (0x22) through its out parameters.
#include "fundamental/Memory.h"

extern void* sub_823D2BF0(void* pMem);
extern void* sub_823D2F40(void* pMem);

static const char kDynamicImageHeader[] = "Z:\\RTW\\Depts\\Prog\\Libraries\\Shared\\HUD/Base/HUD_cDynamicImage.h";

extern void sub_824009C0(void* pMem, int nCount, void* pTemp);

static char* HUD_cDynamicImage_BuildQuad(void* pMem)
{
    int* p = (int*)pMem;
    char sTemp[16];
    *(int**)p = p + 4;
    sub_824009C0(p, 4, sTemp);
    static const float kVerts[4][6] = {
        {  0.5f, -0.5f, 1.0f, 0.0f,  0.5f, -0.5f },
        { -0.5f, -0.5f, 1.0f, 0.0f, -0.5f, -0.5f },
        {  0.5f,  0.5f, 1.0f, 0.0f,  0.5f,  0.5f },
        { -0.5f,  0.5f, 1.0f, 0.0f, -0.5f,  0.5f } };
    for (int i = 0; i < 4; i++)
    {
        float* pV = (float*)(p + 4 + i * 6);
        pV[0] = kVerts[i][0];
        pV[1] = kVerts[i][1];
        pV[2] = kVerts[i][2];
        p[4 + i * 6 + 3] = -1;
        pV[4] = kVerts[i][4];
        pV[5] = kVerts[i][5];
    }
    return (char*)p;
}

// retail 823D2798 - PROVISIONAL name: lazy unit quad (4 vertices of position, colour -1, uv) used by the dynamic image
char* HUD_cDynamicImage_GetQuad_823D2798()
{
    void* pMem;
    static char* s_pQuad = (pMem = new((eMemType)0x33, kDynamicImageHeader, 0x32) char[0x70]) ? HUD_cDynamicImage_BuildQuad(pMem) : 0;
    return s_pQuad;
}

// retail 823D2938
char* HUD_cDynamicImage_GetResource(void*, unsigned* pType, unsigned* pFlags)
{
    void* pMem;
    static char* s_pInstance = (pMem = new((eMemType)0x33, kDynamicImageHeader, 0x6b) char[0x370]) ? (char*)sub_823D2BF0(pMem) : 0;
    *pType = 5;
    *pFlags = 0x22;
    return s_pInstance + 0x10;
}

// retail 823D29C8
char* HUD_cDynamicImageArc_GetResource(void*, unsigned* pType, unsigned* pFlags)
{
    void* pMem;
    static char* s_pInstance = (pMem = new((eMemType)0x33, kDynamicImageHeader, 0x8e) char[0x370]) ? (char*)sub_823D2F40(pMem) : 0;
    *pType = 6;
    *pFlags = 0x22;
    return s_pInstance + 0x10;
}

extern float g_f82C432C4; // retail 82C432C4

struct sHudArcVertex // PROVISIONAL name, 0x18 bytes
{
    float u, v, z;
    unsigned int colour;
    float u1, v1;
};

// retail 823D2F40: PROVISIONAL name; fills the arc's 36-vertex strip (18 u/v pairs).
void HUD_cDynamicImageArc_InitStrip_823D2F40(sHudArcVertex** ppCursor)
{
    *ppCursor = (sHudArcVertex*)(ppCursor + 4);
    sHudArcVertex vert;
    vert.colour = 0xFFFFFFFF;
    for (unsigned uIndex = 0; uIndex < 0x24; uIndex += 2)
    {
        vert.u = (float)uIndex * 0.029411765f;
        vert.v = 0.0f;
        vert.z = g_f82C432C4;
        vert.u1 = vert.u;
        vert.v1 = 0.0f;
        if (*ppCursor != 0)
            **ppCursor = vert;
        sHudArcVertex* pNext = *ppCursor + 1;
        vert.v = 1.0f;
        vert.v1 = 1.0f;
        *ppCursor = pNext;
        vert.z = g_f82C432C4;
        if (pNext != 0)
            *pNext = vert;
        *ppCursor = *ppCursor + 1;
    }
}
