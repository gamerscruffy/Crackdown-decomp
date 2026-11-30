// z:\rtw\depts\prog\libraries\shared\fundamental\cString.h
// Wide (cString) and narrow (cStringc) string classes over the STL basic_string, plus the bounded
// printf wrappers from cString.cpp. Names follow Burn's PDB (Fun_Runtime::cString / cStringc, both 0x1c);
// the free printf wrappers have no surviving names, so theirs are provisional.
//
// VS2005 basic_string layout (both char types): +0x00 allocator (empty, padded), +0x04 _Bx (inline buffer
// of 16 bytes, or the heap pointer once _Myres >= 16 bytes worth of chars), +0x14 _Mysize, +0x18 _Myres.
// c_str() therefore reads +0x04 directly while _Myres < 8 (wchar_t) / < 16 (char), else *(+0x04).
#ifndef CSTRING_H
#define CSTRING_H

#include <string>
#include <stdarg.h>
#include "Memory.h"

namespace Fun_Runtime
{

class cStringc;

// Retail helpers that belong to the STL instantiation (not yet decompiled, LIBCPMT-style templates):
//   8213BF98 basic_string<wchar_t>(const wchar_t*)        8213BFF8 basic_string<wchar_t>::_Tidy(bool, size)
//   8213C1C0 basic_string<wchar_t>::assign(str, pos, n)   82211E38 operator+(const basic_string<wchar_t>&, const wchar_t*)
//   82620FC0 cString(const basic_string<wchar_t>&)        8213BDF8 basic_string<char>(const char*)
//   8213B6D8 basic_string<char>::_Tidy(bool, size)        82186EC0 cStringc(const cString&) (narrows each char)
class cString : public std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, eMem_Default_STL> >
{
public:
    typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, eMem_Default_STL> > MyBase;

    cString() {}
    cString(const wchar_t* p) : MyBase(p) {}
    cString(const char* p);                           // retail 8213C638 (430 callers, widens each char; not yet decompiled)
    cString(const MyBase& s) : MyBase(s) {}

    cStringc c_strc() const;                          // retail 823822A0

    // Formats into a 0x400-wchar stack buffer (truncating) and returns it as a string. retail 82382308
    static cString Format(const wchar_t* pFormat, ...);
};

class cStringc : public std::basic_string<char, std::char_traits<char>, cAllocator<char, eMem_Default_STL> >
{
public:
    typedef std::basic_string<char, std::char_traits<char>, cAllocator<char, eMem_Default_STL> > MyBase;

    cStringc() {}
    cStringc(const char* p) : MyBase(p) {}
    cStringc(const MyBase& s) : MyBase(s) {}
    cStringc(const cString& s);                       // retail 82186EC0 (not yet decompiled)

    // Formats into a 0x800-char stack buffer (truncating) and returns it as a string. retail 82382388
    static cStringc Format(const char* pFormat, ...);
};

// Bounded printf wrappers. Each truncates (_TRUNCATE) and always zero-terminates the last element of
// the buffer, even when the output was shorter. Names are provisional.
wchar_t* Fun_vsnwprintf(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, va_list args); // retail 82382158
char* Fun_snprintf(char* pBuffer, unsigned int nCount, const char* pFormat, ...);                     // retail 823821B0
wchar_t* Fun_snwprintf(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, ...);           // retail 82382228
int Fun_snwprintf_Count(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, ...);          // retail 82382408

} // namespace Fun_Runtime

#endif // CSTRING_H
