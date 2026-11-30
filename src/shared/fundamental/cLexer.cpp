// z:\rtw\depts\prog\libraries\shared\fundamental\cLexer.cpp
// Retail 8237B250..8237C25C (cLog.cpp follows). Method names are Burn's; the source order follows retail's
// addresses.
#include "cLexer.h"
#include <wctype.h>

namespace Fun_Runtime
{

// retail 82CFF154 (.data). Indexed by etToken. Name provisional.
static const wchar_t* s_szTokenNames[cLexer::LAST_TOKEN] =
{
    L"INT",
    L"FLOAT",
    L"PUNCT",
    L"IDENT",
    L"STRING",
    L"FORCED LINE",
    L"COMMENT",
    L"UNKNOWN",
    L"ERROR",
    L"EOF",
    L"EOL"
};

// retail 8237B250. File mode reads one byte (sign-extended through char, as cFile::ReadLine does) and
// records the position after it; line mode walks m_vSourceFile, moving to the next line once Column passes
// the end of the current one.
// ORIGINAL BUG: in file mode bytes >= 0x80 become U+FF80..U+FFFF, and 0xFF reads as WEOF (end of input).
// ORIGINAL BUG: line mode has no bounds check; reading past the WEOF line indexes past the vector's end
// (the tokenizer always stops at WEOF first).
void cLexer::NextChar()
{
    if (m_bUsingFile)
    {
        m_State.nChar = (char)m_SourceFile.ReadChar();
        if (m_State.nChar == L'\n')
        {
            m_State.Column = 0;
            m_State.Line++;
        }
        else
        {
            m_State.Column++;
        }
        m_State.m_FilePos = m_SourceFile.Tell(); // SetFilePointerEx, retail 82743E50
        return;
    }

    if (m_State.Column >= m_vSourceFile[m_State.Line].size())
    {
        m_State.Line++;
        m_State.Column = 0;
    }
    m_State.nChar = m_vSourceFile[m_State.Line].c_str()[m_State.Column++];
}

// retail 8237B360. Restores the last pushed state (and, in file mode, the file position) and drops it.
void cLexer::PopState()
{
    m_State = m_StateStack.back();
    if (m_bUsingFile)
    {
        LARGE_INTEGER distance;
        LARGE_INTEGER newPosition;
        distance.QuadPart = m_State.m_FilePos;
        SetFilePointerEx(m_SourceFile.m_Handle, distance, &newPosition, FILE_BEGIN); // retail 827438F8
    }
    m_StateStack.pop_back();
}

// retail 8237B3C8 (callers: cParser::Init, InitString, InitAsFile). Reads the first character.
void cLexer::Reset()
{
    m_StateStack.clear();                        // erase(begin(), end()); destroy range is retail 823862F0
    m_State.Column = 0;
    m_State.Lexeme.clear();
    m_State.Line = 0;
    m_State.nChar = 0;
    m_State.m_FilePos = 0;
    m_State.Token = _UNKNOWN;
    NextChar();
}

// retail 8237B470. Opens the file (GENERIC_READ, native byte order); unless m_bUsingFile, reads it a byte
// at a time into lines that keep their '\n'. At EOF a partial last line is kept, then a line holding only
// WEOF is appended. The file is left open either way.
bool cLexer::ReadSourceFile(const wchar_t* pFileName)
{
    cString line;
    m_vSourceFile.clear();                       // retail 823834D0
    if (!m_SourceFile.Open(pFileName, GENERIC_READ, 0, eByteOrder_Native))
        return false;

    if (!m_bUsingFile)
    {
        bool bDone = false;
        do
        {
            if (m_SourceFile.IsEOF())
            {
                if (line.size() != 0)
                {
                    m_vSourceFile.push_back(line); // retail 823833A8
                    line.clear();
                }
                line.push_back((wchar_t)WEOF); // retail 8213C6F0
                m_vSourceFile.push_back(line);
                bDone = true;
            }
            else
            {
                // ORIGINAL BUG: sign-extended through char (bytes >= 0x80 become U+FF80..U+FFFF).
                wchar_t c = (char)m_SourceFile.ReadChar();
                line.append(1, c);           // retail 821E2D48
                if (c == L'\n')
                {
                    m_vSourceFile.push_back(line);
                    line.clear();
                }
            }
        } while (!bDone);
    }
    return true;
}

// retail 8237B5B0. Members only: m_vSourceFile (retail 82401690), m_SourceFile (inlined: closes the handle),
// m_StateStack (retail 82383338), then m_State.Lexeme.
cLexer::~cLexer()
{
}

// retail 8237B628. Letters, digits and '_' (the first character is already known to be a letter or '_').
void cLexer::handle_IDENT()
{
    eatlex();
    while (NextIsLetter() || NextIsDigit())
        eatlex();
    SetToken(_IDENT);
}

// retail 8237B748. The quotes stay in the lexeme. A newline or the end of input before the closing quote
// gives _ERROR.
void cLexer::handle_STRING()
{
    eatlex();
    while (!NextIsQuote() && !NextIsNewline() && !NextIsEof())
        eatlex();
    if (NextIsQuote())
    {
        eatlex();
        SetToken(_STRING);
    }
    else
    {
        SetToken(_ERROR);
    }
}

// retail 8237B8B8. [+-]digits gives _INT; [+-][digits].digits[f|F] gives _FLOAT (the suffix is skipped, not
// kept). Anything else, including "1." and a lone sign, is _ERROR and the caller rewinds.
void cLexer::handle_INT_or_FLOAT()
{
    if (!m_State.m_bIgnoreNumberSign && NextIsPlusMinus())
        eatlex();

    bool bHaveDigits = NextIsDigit();
    while (NextIsDigit())
        eatlex();

    if (NextIsPoint())
    {
        eatlex();
        if (NextIsDigit())
        {
            while (NextIsDigit())
                eatlex();
            if (NextIs(L'f') || NextIs(L'F'))
                NextChar();
            SetToken(_FLOAT);
            return;
        }
    }
    else if (bHaveDigits)
    {
        SetToken(_INT);
        return;
    }
    SetToken(_ERROR);
}

// retail 8237BB28. Called on '/'. "//" runs to the end of the line (the '\n' is not taken); "/*" runs past
// the closing "*/", or gives _ERROR at the end of input. False (nothing recognised) for any other '/'.
bool cLexer::try_handle_MAYBE_COMMENT()
{
    eatlex();
    if (NextIs(L'/'))
    {
        eatlex();
        if (!NextIsNewline())
        {
            while (!NextIsEof())
            {
                eatlex();
                if (NextIsNewline())
                    break;
            }
        }
    }
    else if (NextIs(L'*'))
    {
        eatlex();
        do
        {
            while (!NextIs(L'*') && !NextIsEof())
                eatlex();
            if (NextIsEof())
            {
                SetToken(_ERROR);
                return true;
            }
            eatlex();
        } while (!NextIs(L'/'));
        eatlex();
    }
    else
    {
        return false;
    }
    SetToken(_COMMENT);
    return true;
}

// retail 8237BE08. Skips blank lines, then takes everything up to the newline.
void cLexer::handle_FORCED_LINE()
{
    while (NextIsNewline())
        NextChar();
    while (!NextIsNewline() && !NextIsEof())
        eatlex();
    SetToken(_FORCED_LINE);
}

// Inlined into GetNextToken_core.
void cLexer::retlex(etToken* pToken, const wchar_t** pszTokenName, const wchar_t** pszLexeme)
{
    *pToken = m_State.Token;
    *pszTokenName = s_szTokenNames[m_State.Token];
    *pszLexeme = m_State.Lexeme.c_str();
}

// retail 8237BF40 (1 caller: cParser::NextToken). Skips whitespace (and newlines while m_bIgnoreNewline),
// then reads one token. A character no handler consumed becomes a one-character _UNKNOWN token.
void cLexer::GetNextToken_core(etToken* pToken, const wchar_t** pszTokenName, const wchar_t** pszLexeme)
{
    while (NextIsWhitespace() || (m_State.m_bIgnoreNewline && NextIsNewline()))
        NextChar();

    newlex();
    wchar_t c = m_State.nChar;
    unsigned int nStartLine = m_State.Line;
    unsigned int nStartColumn = m_State.Column;
    unsigned __int64 nStartFilePos = m_State.m_FilePos;

    if (c == (wchar_t)WEOF)
    {
        SetToken(_EOF);
    }
    else if (c == L'\n')
    {
        SetToken(_EOL);
        m_State.Lexeme.append(1, L'\n');
        NextChar();
    }
    else if (NextIsLetter())
    {
        handle_IDENT();
    }
    else if (NextIsQuote())
    {
        handle_STRING();
    }
    else if (NextIsSymbol())
    {
        eatlex();
        SetToken(_xPUNCT);
    }
    else if ((!m_State.m_bIgnoreNumberSign && NextIsPlusMinus()) || NextIsDigit() || NextIsPoint())
    {
        PushState();
        handle_INT_or_FLOAT();
        if (m_State.Token == _ERROR)
            PopState();
        else
            DiscardState();
    }
    else if (NextIs(L'/'))
    {
        PushState();
        // ORIGINAL BUG: when a comment was read the pushed state is never discarded, so every comment
        // leaves one LexState on m_StateStack until the next Reset.
        if (!try_handle_MAYBE_COMMENT())
            PopState();
    }

    bool bNothingRead;
    if (m_bUsingFile)
        bNothingRead = m_State.m_FilePos == nStartFilePos;
    else
        bNothingRead = m_State.Line == nStartLine && m_State.Column == nStartColumn;
    if (bNothingRead && m_State.Token != _EOF)
    {
        m_State.Lexeme.append(1, m_State.nChar);
        NextChar();
        SetToken(_UNKNOWN);
    }

    retlex(pToken, pszTokenName, pszLexeme);
}

} // namespace Fun_Runtime
