// z:\rtw\depts\prog\libraries\shared\fundamental\cParser.h (cParser.cpp/.h are real source files)
// Token parser over cLexer, used to read small text files (Version.txt, RunNum.txt, *.ini). Names and the
// 0x78 layout are Burn's (Fun_Runtime::cParser); retail's constructor and token readers touch the same
// offsets (+0x68 token type, +0x6c token name, +0x70 lexeme). Only the members the decompiled code uses are
// declared so far; the bodies are not decompiled yet (retail addresses given for each).
#ifndef CPARSER_H
#define CPARSER_H

namespace Fun_Runtime
{

// Burn's cLexer::etToken; only the string (4, IsString) and end-of-file (9, HaveEOF) values are confirmed.
enum etToken
{
    eToken_String = 4,
    eToken_EOF = 9
};

class cParser
{
public:
    cParser();                                   // retail 8237CC00 (58 callers)
    ~cParser();                                  // retail 8237B5B0 (58 callers)

    // Opens the file and reads the first token. False if the file cannot be opened. retail 8237CC88
    bool Init(const wchar_t* pFileName);

    bool IsInt32(int* pValue);                   // retail 8237CE80 (cParser.cpp asserts in Release)
    // Copies the current string token (quotes stripped) if it fits in nSize - 1 characters. retail 8237D028
    bool IsString(wchar_t* pBuffer, int nSize);

    // Is*() followed by NextToken() on success.
    bool HaveInt32(int* pValue);                 // retail 8237D198
    bool HaveString(wchar_t* pBuffer, int nSize); // retail 8237D3D0 (inlined into cSpew::LoadInclusions)

    // True at end of file, and then steps past it. Inlined (cSpew::LoadInclusions 82377A90).
    bool HaveEOF()
    {
        if (m_eToken != eToken_EOF)
            return false;
        NextToken();
        return true;
    }

    void NextToken();                            // retail 8237CE30

private:

    // cLexer Lex (Burn: 0x68 bytes). Retail's constructor shows a cString at +0x10, a list at +0x38,
    // a cFile at +0x4c (vtable 82088280, handle +0x50) and flags at +0x32..+0x34 and +0x48.
    unsigned char m_Lex[0x68];
    etToken m_eToken;                            // +0x68
    const wchar_t* m_szTokenName;                // +0x6c
    const wchar_t* m_szLexeme;                   // +0x70
    unsigned int m_Pad;                          // +0x74 (Burn's size is 0x78; the lexer holds 8-byte data)
};

} // namespace Fun_Runtime

#endif // CPARSER_H
