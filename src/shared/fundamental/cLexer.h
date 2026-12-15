// z:\rtw\depts\prog\libraries\shared\fundamental\cLexer.h (cLexer.cpp is a real source file: the 2007 Test
// build asserts in it; header name inferred)
// Character-level tokenizer under cParser. Names and the 0x68 layout are Burn's (Fun_Runtime::cLexer); retail
// matches them field for field. The source is either read whole into m_vSourceFile (one cString per line,
// newline kept, then a last line holding only WEOF), or streamed from m_SourceFile (m_bUsingFile).
//
// Retail cLexer.cpp is 8237B250..8237C25C. Only what retail keeps is declared; Burn's other members
// (GetText, GetLineRef, PeekNextToken, sLexInfo, ...) were stripped from this build.
#ifndef CLEXER_H
#define CLEXER_H

#include <vector>
#include <wchar.h>
#include "Memory.h"
#include "cString.h"
#include "cFile.h"

namespace Fun_Runtime
{

class cParser;

class cLexer
{
    friend class cParser; // cParser::NextToken reads m_State.m_bIgnoreComments (inlined GetNextToken)

public:
    enum etToken
    {
        _INT = 0,
        _FLOAT = 1,
        _xPUNCT = 2,
        _IDENT = 3,
        _STRING = 4,
        _FORCED_LINE = 5,
        _COMMENT = 6,
        _UNKNOWN = 7,
        _ERROR = 8,
        _EOF = 9,
        _EOL = 10,
        LAST_TOKEN = 11
    };

    // 0x38 bytes.
    struct LexState
    {
        int Line;                                // +0x00 (signed: GetNextToken_core compares with cmpw)
        int Column;                              // +0x04
        unsigned __int64 m_FilePos;              // +0x08 position after nChar (file mode only)
        cString Lexeme;                          // +0x10
        etToken Token;                           // +0x2c
        wchar_t nChar;                           // +0x30 current (look-ahead) character, WEOF at the end
        bool m_bIgnoreComments;                  // +0x32
        bool m_bIgnoreNewline;                   // +0x33
        bool m_bIgnoreNumberSign;                // +0x34

        LexState() {}
        LexState(const LexState& other) { Copy(other); }
        // retail 823861D0 (out of line; used by the stack's push/pop and growth). Field order is retail's.
        // Returns void: retail leaves r3 unset on return.
        __declspec(noinline) void operator=(const LexState& other) { Copy(other); }
        __forceinline void Copy(const LexState& other) // always inlined (retail has no copy of its own)
        {
            m_FilePos = other.m_FilePos;
            Line = other.Line;
            Column = other.Column;
            Lexeme.assign(other.Lexeme, 0, cString::npos); // retail 8213C1C0
            Token = other.Token;
            nChar = other.nChar;
            m_bIgnoreNewline = other.m_bIgnoreNewline;
            m_bIgnoreComments = other.m_bIgnoreComments;
            m_bIgnoreNumberSign = other.m_bIgnoreNumberSign;
        }
    };

    // Both vectors allocate from eMem_System (retail passes 0x23; Burn's cAllocator<.., 34, ..> is its
    // numbering of the same category).
    typedef std::vector<LexState, cAllocator<LexState, eMem_System> > cStateStack;
    typedef std::vector<cString, cAllocator<cString, eMem_System> > cSourceLines;

    // Inlined into cParser::cParser (retail 8237CC00). Line, Column, m_FilePos, Token, nChar and
    // m_bUsingFile are left uninitialised until Reset/Init.
    cLexer();                                    // inline, defined after the STL pins below
    __declspec(noinline) ~cLexer();              // pinned; retail 8237B5B0 (58 callers, through ~cParser)

    // Init*: inlined into cParser's (retail 8237CC88, 8237CDB0, 8237CD08).
    bool Init(const wchar_t* pFileName)
    {
        m_bUsingFile = false;
        if (!ReadSourceFile(pFileName))
            return false;
        Reset();
        return true;
    }
    bool InitAsFile(const wchar_t* pFileName)
    {
        m_bUsingFile = true;
        if (!ReadSourceFile(pFileName))
            return false;
        Reset();
        return true;
    }
    // The text becomes the only line, followed by the WEOF line. The temporaries are destroyed after Reset.
    __forceinline bool InitString(const wchar_t* pText)
    {
        m_bUsingFile = false;
        m_vSourceFile.clear();                   // retail 823834D0
        m_vSourceFile.push_back(cStringOutOfLine(pText)); // retail 823833A8
        cString eofLine;
        eofLine.push_back((wchar_t)WEOF);        // retail 8213C6F0
        m_vSourceFile.push_back(eofLine);
        Reset();
        return true;
    }

    void Reset();                                // retail 8237B3C8

    // retail 82386498 (vector::push_back, out of line)
    void PushState() { m_StateStack.push_back(m_State); }
    void PopState();                             // retail 8237B360
    // retail 823863E0 (vector::pop_back, out of line)
    void DiscardState();                         // inline, defined after the STL pins below

    void SetIgnoreComments(bool b) { m_State.m_bIgnoreComments = b; }
    void SetIgnoreNewline(bool b) { m_State.m_bIgnoreNewline = b; }
    void SetIgnoreNumberSign(bool b) { m_State.m_bIgnoreNumberSign = b; }

    // Inlined into cParser::NextToken (retail 8237CE30): comments are skipped while m_bIgnoreComments.
    void GetNextToken(etToken* pToken, const wchar_t** pszTokenName, const wchar_t** pszLexeme)
    {
        do
        {
            GetNextToken_core(pToken, pszTokenName, pszLexeme);
            if (!m_State.m_bIgnoreComments)
                break;
        } while (*pToken == _COMMENT);
    }

    // retail 8237BE08 (1 caller, 825374F8, which inlines Burn's ForceReadLine around it): the rest of the
    // line as one _FORCED_LINE lexeme. Public here because the caller is outside cLexer.cpp.
    void handle_FORCED_LINE();

private:
    void NextChar();                             // retail 8237B250

    void newlex() { m_State.Lexeme.clear(); }    // retail 821E8BA0 (erase(begin(), end()))
    // Appends the current character to the lexeme and steps past it (append(1, c): retail 821E2D48).
    __forceinline void eatlex()
    {
        m_State.Lexeme += m_State.nChar;
        NextChar();
    }
    // Modelling only: eatlex as retail compiled it inside loops, with append(1, c) inlined.
    __forceinline void eatlex_loop()
    {
        m_State.Lexeme.AppendCharInLoop(m_State.nChar);
        NextChar();
    }
    void SetToken(etToken eToken) { m_State.Token = eToken; }
    void retlex(etToken* pToken, const wchar_t** pszTokenName, const wchar_t** pszLexeme);

    void handle_IDENT();                         // retail 8237B628
    void handle_STRING();                        // retail 8237B748
    void handle_INT_or_FLOAT();                  // retail 8237B8B8
    bool try_handle_MAYBE_COMMENT();             // retail 8237BB28
    void GetNextToken_core(etToken* pToken, const wchar_t** pszTokenName, const wchar_t** pszLexeme); // retail 8237BF40

    // retail 82386468 (leaf, no .pdata): the only NextIs* the compiler left out of line, emitted with the
    // vector instantiations rather than in cLexer.cpp, so it is an inline header member.
    bool NextIsWhitespace()
    {
        return m_State.nChar == L' ' || m_State.nChar == L'\t' || m_State.nChar == L'\r';
    }
    bool NextIsLetter() { wchar_t c = m_State.nChar; return iswalpha(c) || c == L'_'; } // iswalpha: retail 82ABAC10
    bool NextIsDigit() { return 0 != iswdigit(m_State.nChar); }                      // iswdigit: retail 82ABAC18
    // The constant-on-the-left compares are retail's: they make the compiler compare with a register holding
    // the constant (subf/cntlzw) instead of an immediate, as retail does.
    bool NextIsQuote() { return L'"' == m_State.nChar; }
    bool NextIsNewline() { return L'\n' == m_State.nChar; }
    bool NextIsPlusMinus() { wchar_t c = m_State.nChar; return c == L'+' || c == L'-'; }
    bool NextIsPoint() { return m_State.nChar == L'.'; }
    bool NextIsSymbol() { wchar_t c = m_State.nChar; return c == L'{' || c == L'}' || c == L';'; }
    bool NextIsEof() { return (wchar_t)WEOF == m_State.nChar; }
    bool NextIs(int c) { return m_State.nChar == c; }

    // Reads the whole file into m_vSourceFile unless m_bUsingFile; the file stays open. retail 8237B470
    bool ReadSourceFile(const wchar_t* pFileName);

    LexState m_State;                            // +0x00
    cStateStack m_StateStack;                    // +0x38
    bool m_bUsingFile;                           // +0x48
    cFile m_SourceFile;                          // +0x4c
    cSourceLines m_vSourceFile;                  // +0x58
};

} // namespace Fun_Runtime

// retail 823862F0: the state stack's _Destroy stays out of line (this unused, _Destroy_range inlined into
// it) while erase() around it is inlined. Stock VS2005 <vector> body, only noinline added.
template<> inline __declspec(noinline) void
std::vector<Fun_Runtime::cLexer::LexState, Fun_Runtime::cAllocator<Fun_Runtime::cLexer::LexState, eMem_System> >::
    _Destroy(pointer _First, pointer _Last)
{
    _Destroy_range(_First, _Last, this->_Alval);
}

// retail 82383338: the state stack's destructor stays out of line in ~cLexer (the source lines' one is
// pinned in cString.h). Stock VS2005 <vector> body, only noinline added.
template<> inline __declspec(noinline)
std::vector<Fun_Runtime::cLexer::LexState, Fun_Runtime::cAllocator<Fun_Runtime::cLexer::LexState, eMem_System> >::
    ~vector()
{
    _Tidy();
}

// retail 823863E0: pop_back stays out of line (cLexer::PopState, cParser's DiscardState). Stock body
// (no iterator debugging), only noinline added.
template<> inline __declspec(noinline) void
std::vector<Fun_Runtime::cLexer::LexState, Fun_Runtime::cAllocator<Fun_Runtime::cLexer::LexState, eMem_System> >::
    pop_back()
{
    if (!empty())
    {
        _Destroy(_Mylast - 1, _Mylast);
        --_Mylast;
    }
}

// Retail inlines erase()'s copy-down loop (operator= 823861D0 per element) into cLexer::Reset; our partial
// program kept unchecked_copy/_Copy_opt out of line. Stock VS2005 <xutility> bodies, only forceinline added.
template<> __forceinline Fun_Runtime::cLexer::LexState*
std::_Copy_opt<Fun_Runtime::cLexer::LexState*, Fun_Runtime::cLexer::LexState*, std::random_access_iterator_tag>(
    Fun_Runtime::cLexer::LexState* _First, Fun_Runtime::cLexer::LexState* _Last,
    Fun_Runtime::cLexer::LexState* _Dest, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag,
    std::_Range_checked_iterator_tag)
{
    for (; _First != _Last; ++_Dest, ++_First)
        *_Dest = *_First;
    return (_Dest);
}

template<> __forceinline Fun_Runtime::cLexer::LexState*
stdext::unchecked_copy<Fun_Runtime::cLexer::LexState*, Fun_Runtime::cLexer::LexState*>(
    Fun_Runtime::cLexer::LexState* _First, Fun_Runtime::cLexer::LexState* _Last,
    Fun_Runtime::cLexer::LexState* _Dest)
{
    return (_STD _Copy_opt(_CHECKED_BASE(_First), _CHECKED_BASE(_Last), _Dest,
        _STD _Iter_random(_First, _Dest), _STD _Ptr_cat(_First, _Dest), _STD _Range_checked_iterator_tag()));
}

// Retail inlines the state stack's clear() whole into cLexer::Reset, so erase(first, last) and the copy
// below are forced inline. Stock VS2005 <vector> body (no iterator debugging), only forceinline added.
template<> __forceinline
std::vector<Fun_Runtime::cLexer::LexState, Fun_Runtime::cAllocator<Fun_Runtime::cLexer::LexState, eMem_System> >::iterator
std::vector<Fun_Runtime::cLexer::LexState, Fun_Runtime::cAllocator<Fun_Runtime::cLexer::LexState, eMem_System> >::
    erase(iterator _First, iterator _Last)
{
    if (_First != _Last)
    {
        pointer _Ptr = _STDEXT unchecked_copy(_VEC_ITER_BASE(_Last), _Mylast, _VEC_ITER_BASE(_First));
        _Destroy(_Ptr, _Mylast);
        _Mylast = _Ptr;
    }
    return (_First);
}

template<> __forceinline void
std::vector<Fun_Runtime::cLexer::LexState, Fun_Runtime::cAllocator<Fun_Runtime::cLexer::LexState, eMem_System> >::
    clear()
{
    erase(begin(), end());
}

inline Fun_Runtime::cLexer::cLexer()
{
    m_State.m_bIgnoreComments = true;
    m_State.m_bIgnoreNewline = true;
    m_State.m_bIgnoreNumberSign = false;
}

inline void Fun_Runtime::cLexer::DiscardState() { m_StateStack.pop_back(); }

#endif // CLEXER_H
