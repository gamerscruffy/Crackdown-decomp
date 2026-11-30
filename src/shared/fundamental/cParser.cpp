// z:\rtw\depts\prog\libraries\shared\fundamental\cParser.cpp
// Retail 8237CC00..8237D424 (after cLog.cpp). Method names are Burn's unless marked provisional.
#include "cParser.h"
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

namespace Fun_Runtime
{

// retail 8237CC00
cParser::cParser()
    : m_szTokenName(0),
      m_szLexeme(0)
{
}

// retail 8237CC88
bool cParser::Init(const wchar_t* pFileName)
{
    if (!Lex.Init(pFileName))
        return false;
    NextToken();
    return true;
}

// retail 8237CD08
bool cParser::InitString(const wchar_t* pText)
{
    Lex.InitString(pText);
    NextToken();
    return true;
}

// retail 8237CDB0
bool cParser::InitAsFile(const wchar_t* pFileName)
{
    if (!Lex.InitAsFile(pFileName))
        return false;
    NextToken();
    return true;
}

// retail 8237CE30
void cParser::NextToken()
{
    Lex.GetNextToken(&m_eToken, &m_szTokenName, &m_szLexeme);
}

// retail 8237CE80. _wtoi is retail 82AB61E0.
bool cParser::IsInt32(int* pValue)
{
    if (m_eToken == cLexer::_INT)
    {
        *pValue = _wtoi(m_szLexeme);
        return true;
    }
    return false;
}

// retail 8237CEE0. wcstod is retail 82ABB100.
bool cParser::IsFloat(float* pValue)
{
    if (m_eToken == cLexer::_FLOAT)
    {
        wchar_t* pEnd;
        *pValue = (float)wcstod(m_szLexeme, &pEnd);
        return true;
    }
    return false;
}

// retail 8237CF48
bool cParser::IsFlint(float* pValue)
{
    if (m_eToken == cLexer::_FLOAT || m_eToken == cLexer::_INT)
    {
        wchar_t* pEnd;
        *pValue = (float)wcstod(m_szLexeme, &pEnd);
        return true;
    }
    return false;
}

// retail 8237CFB8. wcslen is retail 82AB61B8, wcsncpy 82AB9DE0. The size test is unsigned, so nSize 0
// accepts any length.
// ORIGINAL BUG: nSize <= 0 wraps nSize - 1 to a huge value and the copy is unbounded.
bool cParser::IsIdent(wchar_t* pBuffer, int nSize)
{
    if (m_eToken == cLexer::_IDENT)
    {
        unsigned int nLength = wcslen(m_szLexeme);
        if (nLength <= (unsigned int)(nSize - 1))
        {
            wcsncpy(pBuffer, m_szLexeme, nLength);
            pBuffer[nLength] = 0;
            return true;
        }
    }
    return false;
}

// retail 8237D028. The lexeme includes both quotes.
// ORIGINAL BUG: nSize <= 0 wraps nSize - 1 to a huge value and the copy is unbounded.
bool cParser::IsString(wchar_t* pBuffer, int nSize)
{
    if (m_eToken == cLexer::_STRING)
    {
        unsigned int nLength = wcslen(m_szLexeme) - 2;
        if (nLength <= (unsigned int)(nSize - 1))
        {
            wcsncpy(pBuffer, m_szLexeme + 1, nLength);
            pBuffer[nLength] = 0;
            return true;
        }
    }
    return false;
}

// retail 8237D0A0. Its only caller (8239F178) passes _xPUNCT, which LTCG folded into the compare, so the
// body ignores r4. wcscmp is retail 82ABAED0.
bool cParser::Have(cLexer::etToken eToken, const wchar_t* pText)
{
    if (m_eToken == eToken && wcscmp(pText, m_szLexeme) == 0)
    {
        NextToken();
        return true;
    }
    return false;
}

// retail 8237D128
bool cParser::Have(const wchar_t* pText)
{
    if (wcscmp(pText, m_szLexeme) == 0)
    {
        NextToken();
        return true;
    }
    return false;
}

// retail 8237D198
bool cParser::HaveInt32(int* pValue)
{
    if (!IsInt32(pValue))
        return false;
    NextToken();
    return true;
}

// retail 8237D1F8
bool cParser::HaveFloat(float* pValue)
{
    if (!IsFloat(pValue))
        return false;
    NextToken();
    return true;
}

// retail 8237D258
bool cParser::HaveFlint(float* pValue)
{
    if (!IsFlint(pValue))
        return false;
    NextToken();
    return true;
}

// retail 8237D2B8
bool cParser::HaveIdent(wchar_t* pBuffer, int nSize)
{
    if (!IsIdent(pBuffer, nSize))
        return false;
    NextToken();
    return true;
}

// retail 8237D318
bool cParser::HaveString(wchar_t* pBuffer, int nSize)
{
    if (!IsString(pBuffer, nSize))
        return false;
    NextToken();
    return true;
}

// retail 8237D378 (name provisional)
bool cParser::MustBeIdent(wchar_t* pBuffer, int nSize)
{
    bool bResult = IsIdent(pBuffer, nSize);
    if (bResult)
        NextToken();
    return bResult;
}

// retail 8237D3D0 (name provisional)
bool cParser::MustBeString(wchar_t* pBuffer, int nSize)
{
    bool bResult = IsString(pBuffer, nSize);
    if (bResult)
        NextToken();
    return bResult;
}

} // namespace Fun_Runtime
