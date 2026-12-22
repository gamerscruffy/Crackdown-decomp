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
