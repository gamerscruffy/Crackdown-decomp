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
#include <vector>
#include <stdarg.h>
#include <string.h>
#include "Memory.h"

namespace Fun_Runtime
{

class cStringc;

// Retail helpers that belong to the STL instantiation (not yet decompiled, LIBCPMT-style templates):
//   8213BF98 basic_string<wchar_t>(const wchar_t*)        8213BFF8 basic_string<wchar_t>::_Tidy(bool, size)
//   8213C1C0 basic_string<wchar_t>::assign(str, pos, n)   82211E38 operator+(const basic_string<wchar_t>&, const wchar_t*)
//   82620FC0 cString(const basic_string<wchar_t>&)        8213BDF8 basic_string<char>(const char*)
//   8213B6D8 basic_string<char>::_Tidy(bool, size)        821E27D0 basic_string<wchar_t>::rfind(ptr, off, count)
//   8213C750 basic_string<wchar_t>::insert(it, ch)        82186730 basic_string<char>::insert(off, count, ch)
//   821E8D28 basic_string<wchar_t>::append(ptr, count)
// push_back(ch) is insert(end(), ch) and rfind(ch) is rfind(&ch, npos, 1) with ch spilled to the stack;
// both are inlined at every call site, which is why the helpers above take those shapes.
} // namespace Fun_Runtime

// Retail's whole-program LTCG left these string members out of line almost everywhere (_Tidy 8213BFF8 is
// called from 3263 sites, basic_string(const wchar_t*) 8213BF98, char versions 8213B6D8 / 8213BDF8); our
// small partial program would inline them. These explicit specialisations repeat the stock VS2005
// <xstring> bodies verbatim and only add noinline. Known exception: cLocalisedString::Term inlines _Tidy
// inside `delete pString` in retail.
template<> inline __declspec(noinline) void
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    _Tidy(bool _Built, size_type _Newsize)
{
    if (!_Built)
        ;
    else if (_BUF_SIZE <= _Myres)
    {
        wchar_t* _Ptr = _Bx._Ptr;
        if (0 < _Newsize)
            _Traits_helper::copy_s<std::char_traits<wchar_t> >(_Bx._Buf, _BUF_SIZE, _Ptr, _Newsize);
        _Mybase::_Alval.deallocate(_Ptr, _Myres + 1);
    }
    _Myres = _BUF_SIZE - 1;
    _Eos(_Newsize);
}

template<> inline __declspec(noinline)
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    basic_string(const wchar_t* _Ptr)
    : _Mybase()
{
    _Tidy();
    assign(_Ptr);
}

// retail 821E8BA0 (cString::Printf, cLexer::Reset/newlex, ...): clear() is called, erase(begin(), end())
// is inlined into it.
template<> inline __declspec(noinline) void
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    clear()
{
    erase(begin(), end());
}

// retail 8213C390: _Grow stays out of line (append(count, ch) inlined around it in cLexer's eatlex).
template<> inline __declspec(noinline) bool
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    _Grow(size_type _Newsize, bool _Trim)
{
    if (max_size() < _Newsize)
        _String_base::_Xlen();
    if (_Myres < _Newsize)
        _Copy(_Newsize, _Mysize);
    else if (_Trim && _Newsize < _BUF_SIZE)
        _Tidy(true, _Newsize < _Mysize ? _Newsize : _Mysize);
    else if (_Newsize == 0)
        _Eos(0);
    return (0 < _Newsize);
}

// retail 821E2D48: append(count, ch) is called out of line except inside loops (see
// cString::AppendCharInLoop). Stock VS2005 <xstring> body, only noinline added.
template<> inline __declspec(noinline)
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >&
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    append(size_type _Count, wchar_t _Ch)
{
    if (npos - _Mysize <= _Count)
        _String_base::_Xlen();
    size_type _Num;
    if (0 < _Count && _Grow(_Num = _Mysize + _Count))
    {
        _Chassign(_Mysize, _Count, _Ch);
        _Eos(_Num);
    }
    return (*this);
}

// operator+=(ch) has no out-of-line copy in retail: it is inlined into a call of append(1, ch) (821E2D48),
// which LTCG then inlines again inside loops (cLexer's eatlex).
template<> __forceinline
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >&
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    operator+=(wchar_t _Ch)
{
    return (append((size_type)1, _Ch));
}

// retail 82211E38: operator+(str, ptr) stays out of line (our LTCG inlined it inside MemoryLimitTerm's
// loop). Stock VS2005 <string> body, only noinline added.
template<> inline __declspec(noinline)
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >
std::operator+(
    const std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >& _Left,
    const wchar_t* _Right)
{
    return (std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >(_Left) += _Right);
}

// retail 8213C750: insert(it, ch) stays out of line (cFile::ReadLine's loop calls it after inlining
// push_back). Stock VS2005 <xstring> body, only noinline added.
template<> inline __declspec(noinline)
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::iterator
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    insert(iterator _Where, wchar_t _Ch)
{
    size_type _Off = _Pdif(_Where, begin());
    insert(_Off, 1, _Ch);
    return (begin() + _Off);
}

// retail 8213C6F0: push_back(ch) is called out of line (insert(end(), ch), 8213C750, inlined into it)
// except inside loops, where retail's LTCG inlined it (see cString::PushBackInLoop). Stock VS2005 <xstring>
// body, only noinline added.
template<> inline __declspec(noinline) void
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    push_back(wchar_t _Ch)
{
    insert(end(), _Ch);
}

namespace Fun_Runtime
{
// retail 821E2268: wmemcmp (char_traits<wchar_t>::compare body), opaque to LTCG; cStringNoLTCG.cpp.
int StlWmemcmp(const wchar_t* _S1, const wchar_t* _S2, size_t _N);
// retail 82186EA0: basic_string<wchar_t>::_Myptr() const left out of line inside rfind's loop.
__declspec(noinline) inline const wchar_t* StlMyptr(
    const std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, eMem_Default_STL> >* pString)
{
    return pString->c_str();
}
} // namespace Fun_Runtime

// retail 821E27D0: rfind(ptr, off, count) stays out of line (cString::GetPath/RemoveDirSlash/
// AppendDirSlash and 3 more). Stock VS2005 <xstring> body, only noinline added.
template<> inline __declspec(noinline)
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::size_type
std::basic_string<wchar_t, std::char_traits<wchar_t>, Fun_Runtime::cAllocator<wchar_t, eMem_Default_STL> >::
    rfind(const wchar_t* _Ptr, size_type _Off, size_type _Count) const
{
    if (_Count == 0)
        return (_Off < _Mysize ? _Off : _Mysize);
    if (_Count <= _Mysize)
    {
        const wchar_t* _Uptr = _Myptr() + (_Off < _Mysize - _Count ? _Off : _Mysize - _Count);
        for (; ; --_Uptr)
            if (std::char_traits<wchar_t>::eq(*_Uptr, *_Ptr)
                && Fun_Runtime::StlWmemcmp(_Uptr, _Ptr, _Count) == 0)
                return (_Uptr - _Myptr());
            else if (_Uptr == Fun_Runtime::StlMyptr(this))
                break;
    }
    return (npos);
}

template<> inline __declspec(noinline) void
std::basic_string<char, std::char_traits<char>, Fun_Runtime::cAllocator<char, eMem_Default_STL> >::
    _Tidy(bool _Built, size_type _Newsize)
{
    if (!_Built)
        ;
    else if (_BUF_SIZE <= _Myres)
    {
        char* _Ptr = _Bx._Ptr;
        if (0 < _Newsize)
            _Traits_helper::copy_s<std::char_traits<char> >(_Bx._Buf, _BUF_SIZE, _Ptr, _Newsize);
        _Mybase::_Alval.deallocate(_Ptr, _Myres + 1);
    }
    _Myres = _BUF_SIZE - 1;
    _Eos(_Newsize);
}

template<> inline
std::basic_string<char, std::char_traits<char>, Fun_Runtime::cAllocator<char, eMem_Default_STL> >::
    basic_string(const char* _Ptr)
    : _Mybase()
{
    _Tidy();
    assign(_Ptr);
}

namespace Fun_Runtime
{

class cString : public std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, eMem_Default_STL> >
{
public:
    typedef std::basic_string<wchar_t, std::char_traits<wchar_t>, cAllocator<wchar_t, eMem_Default_STL> > MyBase;

    cString() {}
    cString(const wchar_t* p) : MyBase(p) {}
    // Range form (e.g. a narrow gamertag widened per character): the stock iterator constructor,
    // out of line in retail (82435A58 calls the const char* instantiation 8245B630).
    template <class tIter>
    cString(tIter first, tIter last) : MyBase(first, last) {}

    // Modelling only, not a retail member: the stock push_back body, forced inline (loop call sites).
    __forceinline void PushBackInLoop(wchar_t _Ch) { insert(end(), _Ch); }

    // Modelling only, not a retail member: the stock _Tidy(true) body forced inline, for the one temporary
    // whose destruction retail's LTCG inlined inside a loop (cFile::CreateDirTree). The caller builds the
    // temporary in raw storage so no out-of-line destructor runs as well.
    // Modelling only: the stock _Tidy(false) body (what the default constructor runs) forced inline, for
    // loop-body temporaries built in raw storage (cFile::DelTree).
    __forceinline void InitInLoop()
    {
        _Myres = _BUF_SIZE - 1;
        _Eos(0);
    }

    __forceinline void TidyInLoop()
    {
        if (_BUF_SIZE <= _Myres)
        {
            wchar_t* _Ptr = _Bx._Ptr;
            this->_Alval.deallocate(_Ptr, _Myres + 1);
        }
        _Myres = _BUF_SIZE - 1;
        _Eos(0);
    }

    // Modelling only, not a retail member: the stock append(1, ch) body, forced inline. Retail's LTCG
    // inlined append(count, ch) (821E2D48, pinned noinline below) only at call sites inside loops; our
    // partial program would inline it everywhere. Loop sites (cLexer's eatlex_loop) call this instead.
    __forceinline void AppendCharInLoop(wchar_t _Ch)
    {
        if (npos - _Mysize <= 1)
            _String_base::_Xlen();
        size_type _Num;
        if (_Grow(_Num = _Mysize + 1))
        {
            _Chassign(_Mysize, 1, _Ch);
            _Eos(_Num);
        }
    }
    // Widens each char. Out of line in retail (8213C638, 430 callers); the 2007 Test build keeps the
    // cString.h(338) ASSERT(Ptr). The length is taken once, then each char is appended on its own.
    // ORIGINAL BUG: char is signed, so bytes >= 0x80 sign-extend to U+FF80..U+FFFF instead of Latin-1.
    cString(const char* Ptr)
    {
        ASSERT(Ptr);
        unsigned int nLength = (unsigned int)strlen(Ptr);
        for (unsigned int i = 0; i < nLength; i++)
            PushBackInLoop(Ptr[i]);
    }
    // retail 82620FC0: out of line (cLocalisedString::Load, cString::RemoveDirSlash/GetParentDir).
    __declspec(noinline) cString(const MyBase& s) : MyBase(s) {}
    // Modelling only: the same body forced inline. Retail's LTCG inlined the conversion in
    // cLocalisedString::GetLocalisedPath (return value built in place).
    enum eInlineCtor { InlineCtor };
    __forceinline cString(const MyBase& s, eInlineCtor) : MyBase(s) {}
    // Modelling only: that copy constructor's body (out-of-line _Tidy, then assign(s, 0, npos)) run on raw
    // storage, for a string whose destructor retail inlined (MemoryLimitTerm's fileName; see TidyInLoop).
    __forceinline void CopyConstructInPlace(const MyBase& s)
    {
        _Tidy();
        assign(s, 0, npos);
    }
    cString(unsigned int nCount, wchar_t ch) : MyBase(nCount, ch) {} // assign(count, ch) is retail 82283208
    explicit cString(unsigned int n);                // retail 821E8C80: Printf(L"%u", n)
    explicit cString(float f);                        // retail 821E8C20: Printf(L"%.3f", f)

    cStringc c_strc() const;                          // retail 823822A0
    cString(const cStringc& s);                       // defined after cStringc

    // Pads on the right with ch up to nLength characters (Burn's PDB name; inlined in retail, e.g. in
    // MemoryLimitTerm). The padding is built as its own string and appended (append(str, 0, npos), retail
    // 82185618).
    cString& PadWith(unsigned int nLength, wchar_t ch)
    {
        if (size() < nLength)
            *this += cString(nLength - size(), ch);
        return *this;
    }

    // Replaces the contents with the formatted text (sized with _vscwprintf first). retail 821E8A98
    cString& Printf(const wchar_t* pFormat, ...);

    // Path helpers. Names from Burn's PDB (Fun_Runtime::cString); backslash and '/' both count as separators.
    // The 2007 Release build places them in cString.cpp (AppendDirSlash at 82D291F0).
    cString GetPath() const;                          // retail 82386C58: up to and including the last separator
    __declspec(noinline) cString GetParentDir() const; // retail 82386D40 (CreateDirTree calls it)
    void AppendDirSlash();                            // retail 823871F8
    void RemoveDirSlash();                            // retail 82386DC0

    // Formats into a 0x400-wchar stack buffer (truncating) and returns it as a string. retail 82382308
    static cString Format(const wchar_t* pFormat, ...);
};

// Modelling only: cString(const wchar_t*) kept out of line, for the site where retail calls it and uses the
// returned this (cLexer::InitString's temporary).
class cStringOutOfLine : public cString
{
public:
    __declspec(noinline) cStringOutOfLine(const wchar_t* p) : cString(p) {}
};

class cStringc : public std::basic_string<char, std::char_traits<char>, cAllocator<char, eMem_Default_STL> >
{
public:
    typedef std::basic_string<char, std::char_traits<char>, cAllocator<char, eMem_Default_STL> > MyBase;

    cStringc() {}
    __declspec(noinline) cStringc(const char* p) : MyBase(p) {}
    cStringc(const MyBase& s) : MyBase(s) {}
    // Narrows each character by truncation to its low byte (no code page conversion). Out of line in
    // retail (82186EC0, 20 callers). The length is read once before the loop.
    cStringc(const cString& s)
    {
        unsigned int nLength = s.length();
        for (unsigned int i = 0; i < nLength; i++)
            push_back((char)s[i]);
    }

    // Formats into a 0x800-char stack buffer (truncating) and returns it as a string. retail 82382388
    static cStringc Format(const char* pFormat, ...);
};

// Widens each char, the counterpart of cStringc(const cString&). Out of line in retail (821FAB68, 13 callers).
// The length is read once before the loop.
// ORIGINAL BUG: char is signed, so bytes >= 0x80 sign-extend to U+FF80..U+FFFF instead of Latin-1.
inline cString::cString(const cStringc& s)
{
    unsigned int nLength = s.length();
    for (unsigned int i = 0; i < nLength; i++)
        push_back(s[i]);
}

// Bounded printf wrappers. Each truncates (_TRUNCATE) and always zero-terminates the last element of
// the buffer, even when the output was shorter. Names are provisional.
wchar_t* Fun_vsnwprintf(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, va_list args); // retail 82382158
char* Fun_snprintf(char* pBuffer, unsigned int nCount, const char* pFormat, ...);                     // retail 823821B0
wchar_t* Fun_snwprintf(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, ...);           // retail 82382228
int Fun_snwprintf_Count(wchar_t* pBuffer, unsigned int nCount, const wchar_t* pFormat, ...);          // retail 82382408

// Formats a byte count with thousands separators and a unit suffix, e.g. "12,345KB". Name provisional;
// only caller is the memory usage dump (8237FDE8). retail 82382488
cString FormatByteSize(unsigned __int64 nBytes, unsigned int nMinWidth, unsigned int nMaxWidth, unsigned int nStartUnit);

} // namespace Fun_Runtime

// retail 82401690: vector<cString> (eMem_System) destructor, called out of line by ~cLexer and twice by
// cFile::CreateDirTree. Stock VS2005 <vector> body, only noinline added.
template<> inline __declspec(noinline)
std::vector<Fun_Runtime::cString, Fun_Runtime::cAllocator<Fun_Runtime::cString, eMem_System> >::~vector()
{
    _Tidy();
}

// retail 82401618: vector<cString> (eMem_System) _Destroy stays out of line (cFile::CreateDirTree's
// inlined pop_back calls it). Stock VS2005 <vector> body, only noinline added.
template<> inline __declspec(noinline) void
std::vector<Fun_Runtime::cString, Fun_Runtime::cAllocator<Fun_Runtime::cString, eMem_System> >::
    _Destroy(pointer _First, pointer _Last)
{
    _Destroy_range(_First, _Last, this->_Alval);
}

// retail 823834D0: vector<cString> (eMem_System) clear(), out of line in cLexer::ReadSourceFile and
// InitString. Stock VS2005 <vector> body, only noinline added.
template<> inline __declspec(noinline) void
std::vector<Fun_Runtime::cString, Fun_Runtime::cAllocator<Fun_Runtime::cString, eMem_System> >::clear()
{
    erase(begin(), end());
}

#endif // CSTRING_H
