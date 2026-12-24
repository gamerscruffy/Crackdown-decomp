// z:\rtw\depts\prog\libraries\shared\replay\cReplayIndentedOuptut.cpp (original spelling; part: variadic write wrappers)
#include <stdarg.h>

extern bool sub_825379E0(void* pOut, const wchar_t* pFmt, ...);
extern bool sub_8237A480(void* pFile, const void* pData, unsigned int nSize); // retail 8237A480 (cFile::Write)
extern int sub_82382158(wchar_t* pBuf, int nCount, const wchar_t* pFmt, va_list args); // Fun_vsnwprintf
extern int sub_82ABBAF0(wchar_t* pBuf, int nSize, int nCount, const wchar_t* pFmt, va_list args); // _vsnwprintf_s-style
extern void* sub_82ABDE40(void* pDst, int nVal, unsigned nLen); // memset
extern void* sub_82ABDF90(void* pDst, const void* pSrc, unsigned nLen); // memcpy
extern const wchar_t g_w820C65F4[];
extern const wchar_t g_w82083058[];                                       // retail 82083058 (one indent unit)

// retail 825376D8 (format and write text through the file buffer at +8; counts lines at file+0x1C)
bool sub_825376D8(void* pOut, const wchar_t* pFmt, va_list args)
{
    char* pThis = (char*)pOut;
    char* pFile = *(char**)(pThis + 8);
    if (*(int*)(pThis + 0xC) != *(int*)(pFile + 0xC))
    {
        *(int*)(*(char**)(pThis + 8) + 0xC) = *(int*)(pThis + 0xC);
        sub_825379E0(pOut, g_w820C65F4, *(int*)(pThis + 0xC));
    }
    pFile = *(char**)(pThis + 8);
    if (*(int*)(pFile + 0x18) == 0)
    {
        if (*(int*)(pFile + 4) != -1)
        {
            wchar_t wide[0x104];
            char narrow[0x104];
            sub_82382158(wide, 0x104, pFmt, args);
            narrow[0] = 0;
            sub_82ABDE40(narrow + 1, 0, 0x103);
            unsigned int n = 0;
            const wchar_t* pw = wide;
            if (wide[0] != 0)
            {
                do
                {
                    if (n > 0x102)
                        break;
                    wchar_t c = *pw++;
                    narrow[n] = (char)c;
                    n++;
                } while (*pw != 0);
            }
            narrow[n] = 0;
            const char* pe = narrow;
            char c;
            do
            {
                c = *pe++;
            } while (c != 0);
            if (sub_8237A480(*(void**)(pThis + 8), narrow, (unsigned int)(pe - 1 - narrow)))
                goto done;
        }
        return false;
    }
    else
    {
        wchar_t wide[1000];
        char narrow[1000];
        wide[0] = 0;
        sub_82ABDE40(wide + 1, 0, 0x7CE);
        int nLen = sub_82ABBAF0(wide, 999, 999, pFmt, args);
        narrow[0] = 0;
        sub_82ABDE40(narrow + 1, 0, 999);
        unsigned int n = 0;
        const wchar_t* pw = wide;
        if (wide[0] != 0)
        {
            do
            {
                if (n > 0x3E6)
                    break;
                wchar_t c = *pw++;
                narrow[n] = (char)c;
                n++;
            } while (*pw != 0);
        }
        char* pSrc = narrow;
        narrow[n] = 0;
        while (nLen != 0)
        {
            char* pF = *(char**)(pThis + 8);
            int nRoom = (*(int*)(pF + 0x18) - *(int*)(pF + 0x14)) + *(int*)(pF + 0x10);
            void* pDst = *(void**)(*(char**)(pThis + 8) + 0x14);
            if (nLen <= nRoom)
            {
                sub_82ABDF90(pDst, pSrc, nLen);
                *(int*)(*(char**)(pThis + 8) + 0x14) += nLen;
                break;
            }
            sub_82ABDF90(pDst, pSrc, nRoom);
            pSrc += nRoom;
            nLen -= nRoom;
            *(int*)(*(char**)(pThis + 8) + 0x14) += nRoom;
            pF = *(char**)(pThis + 8);
            if (*(unsigned int*)(pF + 0x10) < *(unsigned int*)(pF + 0x14) && *(int*)(pF + 4) != -1)
                sub_8237A480(pF, (void*)*(unsigned int*)(pF + 0x10), *(unsigned int*)(pF + 0x14) - *(unsigned int*)(pF + 0x10));
            sub_82ABDE40(*(void**)(*(char**)(pThis + 8) + 0x10), 0, *(int*)(*(char**)(pThis + 8) + 0x18));
            *(int*)(*(char**)(pThis + 8) + 0x14) = *(int*)(*(char**)(pThis + 8) + 0x10);
        }
    }
done:
    *(int*)(*(char**)(pThis + 8) + 0x1C) += 1;
    return true;
}

// retail 82537990 (write without indentation; always returns true)
bool sub_82537990(void* pOut, const wchar_t* pFmt, ...)
{
    va_list args;
    va_start(args, pFmt);
    sub_825376D8(pOut, pFmt, args);
    va_end(args);
    return true;
}

// retail 825379E0 (write one line, indented by the depth at +4; the callers test the result, always true here)
bool sub_825379E0(void* pOut, const wchar_t* pFmt, ...)
{
    int* p = (int*)pOut;
    va_list args;
    va_start(args, pFmt);
    for (int i = 0; i < p[1]; ++i)
        sub_82537990(pOut, g_w82083058);
    sub_825376D8(pOut, pFmt, args);
    va_end(args);
    return true;
}
