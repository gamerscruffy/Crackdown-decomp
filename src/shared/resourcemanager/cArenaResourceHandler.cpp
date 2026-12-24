// z:\rtw\depts\prog\libraries\shared\resourcemanager\cArenaResourceHandler.cpp (part: texture dictionary stream loader only so far)
#include "fundamental/Memory.h"

extern char g_bUnknown82DE3F8F;                                          // retail 82DE3F8F (selects which texture dictionary name is skipped)
extern int sub_82ABD120(const char* pA, const char* pB);                 // retail 82ABD120 (string compare, 0 = equal)
extern int RwStreamSkip_8254ADC0(void* pStream, int nBytes);             // retail 8254ADC0
extern int RwStreamRead_8254AAF8(void* pStream, void* pBuffer, int nLength); // retail 8254AAF8
extern void* sub_82539308(void* pThis, void* pData, const char* pName);  // retail 82539308
extern void sub_8292F608(void* pRes);                                    // retail 8292F608
extern void sub_823BD270(void* pRes, int nSize);                         // retail 823BD270
extern void sub_825384B0(void* pRes);                                    // retail 825384B0
extern void sub_825383E0(void* pRes);                                    // retail 825383E0

// retail 82539420 PROVISIONAL name: skips (without loading) the texture dictionary that does not belong to the current build flavour
// (TextureDictionary.rx2 when 82DE3F8F is set, otherwise TextureDictionary_DEBUG.rx2); otherwise reads nSize bytes from the stream into a
// 0x1000-aligned buffer (*pOutSize = nSize rounded up to 0x200), builds the resource from it and registers it.
// The duplicate-id error path (snwprintf "Id previously loaded in asset ...") is an unwind funclet in retail and is not modelled.
void* cArenaResourceHandler_LoadTextureDictionary_82539420(void* pThis, const char* pName, int, int, void* pStream, int nSize, int* pOutSize)
{
    if (g_bUnknown82DE3F8F)
    {
        if (sub_82ABD120(pName, "TextureDictionary.rx2") == 0)
        {
            RwStreamSkip_8254ADC0(pStream, nSize);
            return 0;
        }
    }
    else
    {
        if (sub_82ABD120(pName, "TextureDictionary_DEBUG.rx2") == 0)
        {
            RwStreamSkip_8254ADC0(pStream, nSize);
            return 0;
        }
    }

    void* pRes = 0;
    if (nSize != 0)
    {
        *pOutSize = (nSize + 0x1ff) & ~0x1ff;
        void* pBuf = Fun_Runtime::FunMalloc(*pOutSize, 0x1000, (eMemType)0x38, false, Fun_Runtime::eMemCtorType_None, __FILE__, 0x200);
        if (pBuf == 0)
            return 0;
        if (RwStreamRead_8254AAF8(pStream, pBuf, nSize) != nSize)
        {
            Fun_Runtime::cMemoryBlock block(pBuf, Fun_Runtime::eMemCtorType_None);
            block.Deallocate();
            return 0;
        }
        pRes = sub_82539308(pThis, pBuf, pName);
        if (pRes != 0)
        {
            sub_8292F608(pRes);
            sub_823BD270(pRes, nSize);
        }
    }
    sub_825384B0(pRes);
    sub_825383E0(pRes);
    return pRes;
}
