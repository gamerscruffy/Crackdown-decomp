// z:\rtw\depts\prog\libraries\shared\fundamental\cString.cpp
// Retail 82382158..8238295C (printf wrappers, FormatByteSize), plus cString members that LTCG placed
// elsewhere: Printf and the number constructors (821E8A98..821E8CD8) and the path helpers (82386C58..
// 82386EB8, 823871F8). The 2007 Test build's copy of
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
    buffer[0x400 - 1] = 0;
    return cString(buffer);
}

// retail 82382388 (6 callers)
cStringc cStringc::Format(const char* pFormat, ...)
{
    char buffer[0x800];
    va_list args;
    va_start(args, pFormat);
    _vsnprintf_s(buffer, 0x800, _TRUNCATE, pFormat, args);
    buffer[0x800 - 1] = 0;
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

// retail 82382488 (1 caller: the memory usage dump 8237FDE8). nBytes is divided by 1024^nStartUnit, split
// into groups of three digits joined by ',' (inner groups zero-padded) and suffixed with B/KB/MB/GB/TB/PB/EB.
// The result is left-padded with spaces to nMinWidth; if it is still longer than nMaxWidth the next larger
// unit is tried. 0 disables either width.
// This function alone is compiled without optimisation in retail (every local lives on the stack, size(),
// the constructors and the destructor are called out of line, bools go through a temporary), so the
// original most likely wrapped it in #pragma optimize. The statement order below follows that code.
// ORIGINAL BUG: past EB (1024^6) no suffix matches, so the unit is empty; with nMaxWidth set and a 2^64
// divisor (shifted to 0) the next nBytes / nDivisor traps on divide by zero.
#pragma optimize("", off)
cString FormatByteSize(unsigned __int64 nBytes, unsigned int nMinWidth, unsigned int nMaxWidth, unsigned int nStartUnit)
{
    unsigned __int64 nDivisor = 1;
    for (unsigned int i = 0; i < nStartUnit; i++)
        nDivisor <<= 10;

    for (;;)
    {
        cString result;
        unsigned __int64 nValue = nBytes / nDivisor;
        unsigned int nGroup = 1000;
        unsigned int nGroupDigits = 3;
        while (nValue != 0)
        {
            unsigned __int64 nRemainder = nValue % nGroup;
            bool bMostSignificant = (nValue / nGroup) == 0;
            if (result.size() != 0)
                result = L"," + result;
            cString digits((unsigned int)nRemainder);
            while (!bMostSignificant && digits.size() < nGroupDigits)
                digits = L"0" + digits;
            result = digits + result;
            nValue /= nGroup;
        }
        if (result.size() == 0)
            result = L"0";

        cString unit;
        if (nDivisor == 1)
            unit = L"B";
        else if (nDivisor == 0x400)
            unit = L"KB";
        else if (nDivisor == 0x100000)
            unit = L"MB";
        else if (nDivisor == 0x40000000)
            unit = L"GB";
        else if (nDivisor == 0x10000000000)
            unit = L"TB";
        else if (nDivisor == 0x4000000000000)
            unit = L"PB";
        else if (nDivisor == 0x1000000000000000)
            unit = L"EB";
        result = result + unit;

        if (nMinWidth != 0)
        {
            while (result.size() < nMinWidth)
                result = L" " + result;
        }

        if (nMaxWidth != 0 && result.size() > nMaxWidth)
            nDivisor <<= 10;
        else
            return result;
    }
}
#pragma optimize("", on)

// retail 821E8A98 (13 callers). Clears the string, measures the output with _vscwprintf, resizes to fit
// it plus the terminator, formats straight into the buffer, then drops the terminator again.
cString& cString::Printf(const wchar_t* pFormat, ...)
{
    va_list args;
    va_start(args, pFormat);
    clear();                                            // erase(begin(), end()), retail 821E8BA0
    int nLength = _vscwprintf(pFormat, args);           // retail 82ABBC98
    resize(nLength + 1);
    unsigned int nSize = size();
    wchar_t* pBuffer = const_cast<wchar_t*>(c_str());
    _vsnwprintf_s(pBuffer, nSize, _TRUNCATE, pFormat, args);
    pBuffer[nSize - 1] = 0;
    resize(size() - 1);
    return *this;
}

// retail 821E8C20 (float is promoted to double for the varargs call)
cString::cString(float f)
{
    Printf(L"%.3f", f);
}

// retail 821E8C80
cString::cString(unsigned int n)
{
    Printf(L"%u", n);
}

// retail 82386C58 (5 callers). Everything up to and including the last backslash, or failing that the
// last '/'; an empty string when there is neither.
cString cString::GetPath() const
{
    cString result;
    unsigned int nPos = rfind(L'\\');
    if (nPos == npos)
        nPos = rfind(L'/');
    if (nPos != npos)
        result = substr(0, nPos + 1);
    return result; // single return: built in place (NRVO), as in retail
}

// retail 82386DC0 (2 callers). The conversion of substr's result calls cString(const basic_string&) out of
// line (82620FC0). Drops the last character when it is a backslash (else '/'). Each separator
// is found with rfind over the whole string and compared with the last index (size read once, after the
// first search). An empty string also "matches" (size - 1 == npos) and is reassigned to itself.
void cString::RemoveDirSlash()
{
    cString unused; // constructed and destroyed with nothing in between
    unsigned int nPos = rfind(L'\\');
    unsigned int nLast = size() - 1;
    if (nPos != nLast)
    {
        nPos = rfind(L'/');
        if (nPos != nLast)
            return;
    }
    *this = substr(0, nPos);
}

// retail 82386D40 (2 callers: cFile::CreateDirTree, 8253EBD0). The containing directory with its
// trailing separator, e.g. a\b\c\ -> a\b\ (the copy is needed because GetPath keeps the last separator).
cString cString::GetParentDir() const
{
    cString parent(*this);
    parent.RemoveDirSlash();
    return parent.GetPath();
}

// retail 823871F8 (2 callers: platform setup 82377278, cFile::CreateDirTree). Appends a backslash
// (L"\\" at 8209EEB4) unless the string already ends in a backslash or '/'.
void cString::AppendDirSlash()
{
    unsigned int nPos = rfind(L'\\');
    unsigned int nLast = size() - 1; // read after the first search
    if (nPos != nLast && rfind(L'/') != nLast)
        *this += L"\\";
}

} // namespace Fun_Runtime
