// HUD_cText.cpp: owner file evidenced by the source-path string in retail 823D38D8; functions are added in address order.
extern float* sub_823D5990(void* pOut, void* pThis, int nWidth); // text measure, retail 823D5990 (declared in HUD_cPrompt.cpp)

// retail 823D5930 (PROVISIONAL name): returns the cached measured size (2 floats at +0x2C), measuring at width 0x500 on first use
char* HUDText_GetCachedSize_823D5930(char* pThis)
{
    if (pThis[0x28] == 0)
    {
        int aSize[2];
        sub_823D5990(aSize, pThis, 0x500);
        pThis[0x28] = 1;
        *(int*)(pThis + 0x2C) = aSize[0];
        *(int*)(pThis + 0x30) = aSize[1];
    }
    return pThis + 0x2C;
}

extern char* g_p82D94CBC;      // font/text renderer (scale at +0x18/+0x1C)
extern float g_f820ED888;
extern float g_f820722CC[];    // [0] = default scale, [4] = initial extent
extern void sub_824094A0(char* pRenderer, const wchar_t* pText, float* pWidth, float* pHeight, int nFlags);

// retail 823D5990 (PROVISIONAL name): measures the std::wstring at +0x90 with the renderer scaled by +0x64; the width argument is unused.
// ORIGINAL BUG: nWidth is ignored.
float* sub_823D5990(void* pOut, void* pThis, int nWidth)
{
    char* pText = (char*)pThis;
    char* pRenderer = g_p82D94CBC;
    float fScale = *(float*)(pText + 0x64) * g_f820ED888;
    *(float*)(pRenderer + 0x18) = fScale;
    *(float*)(pRenderer + 0x1C) = fScale;
    float aExt[2];
    aExt[0] = g_f820722CC[4];
    aExt[1] = g_f820722CC[4];
    const wchar_t* pStr = *(unsigned*)(pText + 0xA8) >= 8 ? *(const wchar_t**)(pText + 0x94) : (const wchar_t*)(pText + 0x94);
    sub_824094A0(pRenderer, pStr, &aExt[0], &aExt[1], 0);
    *(float*)(pRenderer + 0x18) = g_f820722CC[0];
    *(float*)(pRenderer + 0x1C) = g_f820722CC[0];
    float* pResult = (float*)pOut;
    pResult[0] = aExt[0];
    pResult[1] = aExt[1];
    return pResult;
}
