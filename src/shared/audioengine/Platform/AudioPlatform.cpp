// z:\rtw\depts\prog\libraries\shared\audioengine\Platform/AudioPlatform.cpp - raw-offset functional pass.
#include "fundamental/Memory.h"

extern void* sub_82381650(int nSize, int a, const char* pFile, int nLine);
extern char Glob_820854F8[];   // retail 820854F8 (source file path string)

// retail 82259378 - PROVISIONAL name: (re)allocate the platform sound-info holder (*ppHolder -> {pInfo(0x40 bytes), 2}) and copy 4 words from pSrc
void AI_AudioPlatform_SetSoundInfo_82259378(int* ppHolder, int nUnused, unsigned* pSrc)
{
    if ((int*)*ppHolder != 0)
    {
        int pInfo = *(int*)*ppHolder;
        if (pInfo != 0)
        {
            if (pInfo != 0)
            {
                Fun_Runtime::cMemoryBlock block((void*)pInfo, Fun_Runtime::eMemCtorType_ArrayNew);
                block.Deallocate();
            }
            *(int*)*ppHolder = 0;
        }
        if (*ppHolder != 0)
        {
            Fun_Runtime::cMemoryBlock block((void*)*ppHolder, Fun_Runtime::eMemCtorType_New);
            block.Deallocate();
            *ppHolder = 0;
        }
        *ppHolder = 0;
    }
    *ppHolder = (int)sub_82381650(8, 0x3B, Glob_820854F8, 0x302);
    *(void**)*ppHolder = sub_82381650(0x40, 0x3B, Glob_820854F8, 0x303);
    *(int*)(*ppHolder + 4) = 2;
    **(unsigned**)*ppHolder = pSrc[0];
    *(unsigned*)(*(int*)*ppHolder + 4) = pSrc[1];
    *(unsigned*)(*(int*)*ppHolder + 8) = pSrc[4];
    *(unsigned*)(*(int*)*ppHolder + 0xC) = pSrc[5];
}
