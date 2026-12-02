// z:\rtw\depts\prog\libraries\shared\fundamental\cParser.h (cParser.cpp/.h are real source files)
// Token parser over cLexer, used to read small text files (Version.txt, RunNum.txt, *.ini) and console
// commands. Names and the 0x78 layout are Burn's (Fun_Runtime::cParser). Retail cParser.cpp is
// 8237CC00..8237D424. Burn's other members (Is/Have/MustBe for Int16/Int64/Double, ForceReadLine,
// EMIT_TokenInfo, ...) were stripped from this build.
#ifndef CPARSER_H
#define CPARSER_H

#include "cLexer.h"

namespace Fun_Runtime
{

class cParser
{
public:
    // retail 8237CC00 (58 callers). cLexer's constructor is inlined; m_eToken is left uninitialised.
    cParser();
    // No destructor of its own: callers call cLexer::~cLexer (retail 8237B5B0) directly.

    // Opens the file and reads the first token. False if the file cannot be opened. retail 8237CC88
    bool Init(const wchar_t* pFileName);
    // Tokenizes the string. Always true. retail 8237CD08
    bool InitString(const wchar_t* pText);
    // As Init, but streams from the open file instead of reading it whole. retail 8237CDB0
    bool InitAsFile(const wchar_t* pFileName);

    bool IsInt32(int* pValue);                   // retail 8237CE80 (_wtoi)
    bool IsFloat(float* pValue);                 // retail 8237CEE0 (wcstod)
    // An _INT or _FLOAT token as a float. retail 8237CF48
    bool IsFlint(float* pValue);
    // Copies the identifier if it fits in nSize - 1 characters. retail 8237CFB8
    bool IsIdent(wchar_t* pBuffer, int nSize);
    // Copies the current string token (quotes stripped) if it fits in nSize - 1 characters. retail 8237D028
    bool IsString(wchar_t* pBuffer, int nSize);

    // True if the current lexeme is pText (any token type). Inline: retail has no copy of its own (Burn's
    // cParser::Is(const wchar_t*)); wcscmp is retail 82ABAED0.
    bool Is(const wchar_t* pText) { return 0 == wcscmp(pText, m_szLexeme); } // "0 ==" order matters (byte match)
    // Token type and text. Inline (Burn's cParser::Is(etToken, const wchar_t*)).
    bool Is(cLexer::etToken eToken, const wchar_t* pText) { return m_eToken == eToken && Is(pText); }

    // Have*: Is*() followed by NextToken() on success.
    bool Have(cLexer::etToken eToken, const wchar_t* pText); // retail 8237D0A0 (only _xPUNCT, constant-folded)
    bool Have(const wchar_t* pText);             // retail 8237D128 (any token type)
    bool HaveInt32(int* pValue);                 // retail 8237D198
    bool HaveFloat(float* pValue);               // retail 8237D1F8
    bool HaveFlint(float* pValue);               // retail 8237D258
    bool HaveIdent(wchar_t* pBuffer, int nSize); // retail 8237D2B8
    bool HaveString(wchar_t* pBuffer, int nSize); // retail 8237D318 (also inlined into cSpew::LoadInclusions)
    // Not a source function: HaveString with IsString inlined, as retail's LTCG did in cSpew::LoadInclusions
    // only (our partial program cannot reproduce that choice; cParser.cpp is -Ob1, see tools/tuflags.txt).
    __forceinline bool IsString_Inlined(wchar_t* pBuffer, int nSize) // = IsString
    {
        if (m_eToken != cLexer::_STRING)
            return false;
        unsigned int nLength = wcslen(m_szLexeme) - 2;
        if (nLength > (unsigned int)(nSize - 1))
            return false;
        wcsncpy(pBuffer, m_szLexeme + 1, nLength);
        pBuffer[nLength] = 0;
        return true;
    }
    __forceinline bool HaveString_Inlined(wchar_t* pBuffer, int nSize) // = HaveString
    {
        if (!IsString_Inlined(pBuffer, nSize))
            return false;
        NextToken();
        return true;
    }

    // Same result as Have*, but a different body shape (Burn's MustBe* with the Final build's error report
    // compiled out). Names provisional.
    bool MustBeIdent(wchar_t* pBuffer, int nSize);  // retail 8237D378
    bool MustBeString(wchar_t* pBuffer, int nSize); // retail 8237D3D0 (1 caller: ReadNameAndVersionNumber)

    // True at end of file, and then steps past it. Inlined (cSpew::LoadInclusions 82377A90).
    // Burn's IsEOF() + Have shape: the inlined test is materialised as a bool (cntlzw) in retail.
    bool IsEOF() { return m_eToken == cLexer::_EOF; }
    bool HaveEOF()
    {
        if (!IsEOF())
            return false;
        NextToken();
        return true;
    }

    const wchar_t* RetTokenName() const { return m_szTokenName; } // accessors for the console commands' error output (PROVISIONAL names)
    const wchar_t* RetLexeme() const { return m_szLexeme; }

    void NextToken();                            // retail 8237CE30

private:
    cLexer Lex;                                  // +0x00
    cLexer::etToken m_eToken;                    // +0x68
    const wchar_t* m_szTokenName;                // +0x6c
    const wchar_t* m_szLexeme;                   // +0x70 (padded to 0x78: the lexer holds 8-byte data)
};

} // namespace Fun_Runtime

#endif // CPARSER_H
