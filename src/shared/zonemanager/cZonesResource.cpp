// z:\rtw\depts\prog\libraries\shared\zonemanager\cZonesResource.cpp
#include <string.h>
#include "fundamental/Memory.h"

extern int sub_8254AAF8(void* pSrc, char* pDest, int nSize);

// retail 826A42E8: PROVISIONAL name; unpacks a text resource block into a newly allocated wide string
wchar_t* cZonesResource_LoadText_826A42E8(int, int, int, int, void* pSrc, int nSize, int* pOutBytes)
{
    if (nSize == 0)
        return 0;
    char* pTmp = new ((eMemType)3, "z:\\rtw\\depts\\prog\\libraries\\shared\\zonemanager\\cZonesResource.cpp", 0x1A) char[nSize + 1];
    memset(pTmp, 0, nSize + 1);
    int nLen = sub_8254AAF8(pSrc, pTmp, nSize);
    wchar_t* pText = new ((eMemType)3, "z:\\rtw\\depts\\prog\\libraries\\shared\\zonemanager\\cZonesResource.cpp", 0x1F) wchar_t[nLen + 2];
    int nBytes = (nLen + 2) * 2;
    memset(pText, 0, nBytes);
    int i = 0;
    if (pTmp[0] != 0)
    {
        while (i < nLen)
        {
            pText[i] = (signed char)pTmp[i];
            ++i;
            if (pTmp[i] == 0)
                break;
        }
    }
    pText[i] = 0;
    *pOutBytes = nBytes;
    delete[] pTmp;
    return pText;
}

// retail 826A4448: PROVISIONAL name; matches the chunk type name "rwID_ZONES" (cf. cAnimationProfile's "rwID_ANIMEVENTS" matcher)
bool cZonesResource_IsZonesChunkType_826A4448(void*, const char* pType)
{
    return strcmp(pType, "rwID_ZONES") == 0;
}
