// z:\rtw\depts\prog\libraries\shared\resourcemanager\cArenaResourceHandler.cpp (part: texture dictionary stream loader only so far)
#include "fundamental/Memory.h"
#include <string.h>

extern void sub_823BD550(void* pRes);                                    // retail 823BD550
extern void sub_8292F068(void* pRes);                                    // retail 8292F068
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

// retail 82539638 (vtable 820C7034 slot 4) PROVISIONAL name: unloads the resource and frees its buffer
int cArenaResourceHandler_Unload_82539638(void*, int, void* pRes)
{
    sub_823BD550(pRes);
    sub_8292F068(pRes);
    if (pRes != 0)
    {
        Fun_Runtime::cMemoryBlock block(pRes, Fun_Runtime::eMemCtorType_None);
        block.Deallocate();
    }
    return 1;
}

// retail 82539750 (vtable 820C7034 slot 8) PROVISIONAL name: releases the resource without freeing it
void cArenaResourceHandler_Release_82539750(void*, void* pRes)
{
    if (pRes != 0)
    {
        sub_823BD550(pRes);
        sub_8292F068(pRes);
    }
}

// retail 82539790 (vtable 820C7034 slot 2) PROVISIONAL name: whether the handler accepts the type name
bool cArenaResourceHandler_IsType_82539790(void*, const char* pType)
{
    return strcmp(pType, "RX2") == 0;
}

// retail 8253C5F8 - PROVISIONAL name (vtable 820C7034 slot 36): walks the 4-byte vector [+0x60, +0x64) doing nothing per item.
void cArenaResourceHandler_WalkList_8253C5F8(char* pThis)
{
    int* pEnd = *(int**)(pThis + 0x64);
    int* p = *(int**)(pThis + 0x60);
    if (p != pEnd)
    {
        do
            p++;
        while (p != pEnd);
    }
}

// retail 8253D930 - PROVISIONAL name (vtable 820C7034 slot 10): appends a key to the fixed vector (end pointer +0x30, storage +0x40) if absent.
void cArenaResourceHandler_AddUnique_8253D930(char* pThis, unsigned int nKey)
{
    unsigned int* p = (unsigned int*)(pThis + 0x40);
    unsigned int* pEnd = *(unsigned int**)(pThis + 0x30);
    while (p != pEnd)
    {
        if (*p == nKey)
            return;
        ++p;
    }
    unsigned int* pNew = *(unsigned int**)(pThis + 0x30);
    if (pNew)
        *pNew = nKey;
    ++*(unsigned int**)(pThis + 0x30);
}

// retail 8253DF50 - PROVISIONAL name (vtable 820C7034 slot 39): true when the type name is the RenderWare resource-catalogue entry.
bool cArenaResourceHandler_IsResCatEntry_8253DF50(void*, const char* pType)
{
    return strcmp(pType, "rwID_RESCATENTRY") == 0;
}

extern int g_Unknown830B6F58;                                                  // retail 830B6F58
extern void sub_8253AC48(void* pManager, void* pObject, int nArg);             // retail 8253AC48

// retail 8253DA18 - PROVISIONAL name (vtable 820C7034 slot 13): if the object at +0x60 is in state 7, clears its flag +0x18C and forwards it.
void cArenaResourceHandler_OnState7_8253DA18(char* pThis, int nArg)
{
    char* pObject = *(char**)(pThis + 0x60);
    if (*(int*)(pObject + 0x16C) == 7)
    {
        pObject[0x18C] = 0;
        sub_8253AC48(&g_Unknown830B6F58, pObject, nArg);
    }
}


extern const float g_fUnknown82C6314C; // retail 82C6314C

// retail 8253D978 (PROVISIONAL name; vtable 820C7034 slot 11): removes the first matching entry from the inline array at +0x40 (end pointer +0x30).
void cArenaResourceHandler_Remove_8253D978(char* pThis, void* pEntry)
{
    void** it = (void**)(pThis + 0x40);
    for (; it != *(void***)(pThis + 0x30); ++it) {
        if (*it == pEntry) {
            void** pEnd = *(void***)(pThis + 0x30);
            if (it == pEnd) {
                *(void***)(pThis + 0x30) = pEnd - 1;
            } else {
                int nCount = (int)(pEnd - (it + 1));
                void** pNewEnd = it + nCount;
                if (nCount > 0)
                    memmove_s(it, nCount * 4, it + 1, nCount * 4);
                *(void***)(pThis + 0x30) = pNewEnd;
            }
            return;
        }
    }
}

// retail 8253DA48 (PROVISIONAL name; vtable 820C7034 slot 14): the largest of the constant and each entry's +8 (or +4 when the object's +0x18E flag is clear).
float cArenaResourceHandler_MaxValue_8253DA48(char* pThis)
{
    float fMax = g_fUnknown82C6314C;
    char** it = (char**)(pThis + 0x40);
    if (*(unsigned char*)(*(char**)(pThis + 0x60) + 0x18E) != 0) {
        for (; it != *(char***)(pThis + 0x30); ++it) {
            float f = *(float*)(*it + 8);
            fMax = (fMax - f >= 0.0f) ? fMax : f;
        }
    } else {
        for (; it != *(char***)(pThis + 0x30); ++it) {
            float f = *(float*)(*it + 4);
            fMax = (fMax - f >= 0.0f) ? fMax : f;
        }
    }
    return fMax;
}
