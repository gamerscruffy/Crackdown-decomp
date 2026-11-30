// z:\rtw\depts\prog\libraries\shared\fundamental\cString.cpp
// Only the part of the file at retail 82382158..82382488 is here so far. The 2007 Test build's copy of
// 82382228 (825CE8C8) asserts on its arguments; Final compiles those out.
#include "cString.h"
#include <stdio.h>

namespace Fun_Runtime
{

// retail 82382158 (1 caller: cReplayIndentedOutput)
wchar_t* Fun_vsnwprintf(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, va_list args)
{
    _vsnwprintf_s(pBuffer, nCount, _TRUNCATE, pFormat, args); // retail 82ABBAF0
    pBuffer[nCount - 1] = 0;
    return pBuffer;
}

// retail 823821B0 (18 callers)
char* Fun_snprintf(char* pBuffer, unsigned int nCount, const char* pFormat, ...)
{
    va_list args;
    va_start(args, pFormat);
    _vsnprintf_s(pBuffer, nCount, _TRUNCATE, pFormat, args); // retail 82AC5B10
    pBuffer[nCount - 1] = 0;
    return pBuffer;
}

// retail 82382228 (34 callers)
wchar_t* Fun_snwprintf(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, ...)
{
    va_list args;
    va_start(args, pFormat);
    _vsnwprintf_s(pBuffer, nCount, _TRUNCATE, pFormat, args);
    pBuffer[nCount - 1] = 0;
    return pBuffer;
}

// retail 823822A0 (7 callers). There is no cStringc(const wchar_t*), so c_str() converts to a temporary
// cString first and that is narrowed by cStringc(const cString&).
cStringc cString::c_strc() const
{
    return cStringc(cString(c_str()));
}

// retail 82382308 (86 callers)
cString cString::Format(const wchar_t* pFormat, ...)
{
    wchar_t buffer[0x400];
    va_list args;
    va_start(args, pFormat);
    _vsnwprintf_s(buffer, 0x400, _TRUNCATE, pFormat, args);
    return cString(buffer);
}

// retail 82382388 (6 callers)
cStringc cStringc::Format(const char* pFormat, ...)
{
    char buffer[0x800];
    va_list args;
    va_start(args, pFormat);
    _vsnprintf_s(buffer, 0x800, _TRUNCATE, pFormat, args);
    return cStringc(buffer);
}

// retail 82382408 (2 callers). Returns the character count, or nCount when the output was truncated
// (_vsnwprintf_s returns -1 then).
int Fun_snwprintf_Count(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, ...)
{
    va_list args;
    va_start(args, pFormat);
    int nResult = _vsnwprintf_s(pBuffer, nCount, _TRUNCATE, pFormat, args);
    pBuffer[nCount - 1] = 0;
    if (nResult < 0)
        nResult = nCount;
    return nResult;
}

} // namespace Fun_Runtime
