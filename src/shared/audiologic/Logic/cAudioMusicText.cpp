// z:\rtw\depts\prog\libraries\shared\audiologic\logic\caudiomusictext.cpp (source_paths.txt) - XML track-list parser, retail 8227ECC8..82281320.
// The parser object is unmodelled: UTF-8 buffer at +0xE8, read position +0xE0, size +0xE4, file name wstring at +0xB8.
#include <string>
#include <wchar.h>

extern unsigned short sub_82281160(void* pParser);   // retail 82281160 (no row): reads one UTF-8 code point as a wchar
extern void sub_8227FD68(void* pParser); // retail 8227FD68 ("info_short" entry)
extern void sub_8227FE30(void* pParser); // retail 8227FE30 ("info_long" entry)
extern void sub_822812C0(void* pParser, unsigned int nCount); // retail 822812C0 (unmodelled; follows the lookahead read)
std::wstring sub_82280DB8(void* pParser, const std::wstring& sTerminator); // retail 82280DB8: reads up to and including the terminator
extern void sub_8227FEF8(void* pOut, void* pParser, const std::wstring& sTag, int nUnused); // retail 8227FEF8 (reads an opening tag, 1656 B)
extern void sub_82571BE0(void* pContainer);                                  // retail 82571BE0 (ContainerClear_82571BE0)
extern void sub_8227F318(void* pParser);                                     // retail 8227F318 ("entry" element)
extern void sub_82280570(void* pParser, const std::wstring& sTag);           // retail 82280570 (expects a closing tag)
extern void sub_82382308(void* pOut, const wchar_t* pFormat, const wchar_t* pName, int nLine, int nColumn, const wchar_t* pMessage); // cString::Format

// retail 82280940 - PROVISIONAL name: reads up to nCount characters of the parser's buffer into a string.
std::wstring sub_82280940(void* pParser, unsigned int nCount)
{
    char* p = (char*)pParser;
    std::wstring sResult;
    while (nCount != 0 && *(unsigned int*)(p + 0xE0) < *(unsigned int*)(p + 0xE4))
    {
        unsigned short c = sub_82281160(pParser);
        sResult.insert(sResult.end(), (wchar_t)c);
        nCount--;
    }
    return sResult;
}

// retail 82281320 - PROVISIONAL name: formats "Parse error reading audio music file "%s", line %d, column %d - %s" for the parser's current
// position (rescans the buffer from the start, counting newlines). The formatted string is discarded.
void sub_82281320(void* pParser, const std::wstring& sMessage)
{
    char* p = (char*)pParser;
    unsigned int nEnd = *(unsigned int*)(p + 0xE0);
    int nLine = 1;
    int nColumn = 1;
    *(unsigned int*)(p + 0xE0) = 0;
    for (unsigned int i = 0; nEnd != 0; )
    {
        if (*(unsigned int*)(p + 0xE4) <= *(unsigned int*)(p + 0xE0))
            break;
        if (sub_82281160(pParser) == 10)
        {
            nLine++;
            nColumn = 1;
        }
        else
        {
            nColumn++;
        }
        i++;
        if (i >= nEnd)
            break;
    }
    const wchar_t* pName = (*(unsigned int*)(p + 0xCC) < 8) ? (const wchar_t*)(p + 0xB8) : *(const wchar_t**)(p + 0xB8);
    __declspec(align(8)) char aBuffer[0x20];
    sub_82382308(aBuffer, L"Parse error reading audio music file \"%s\", line %d, column %d - %s", pName, nLine, nColumn, sMessage.c_str());
    ((std::wstring*)aBuffer)->~basic_string();
}

// retail 82280DB8 - PROVISIONAL name: reads characters until the buffer's tail equals sTerminator; returns the text before it.
// The terminator is only detected once more characters than its length have been read (strict '<' test in retail).
std::wstring sub_82280DB8(void* pParser, const std::wstring& sTerminator)
{
    char* p = (char*)pParser;
    std::wstring sResult;
    std::wstring sTail;
    for (;;)
    {
        if (*(unsigned int*)(p + 0xE4) <= *(unsigned int*)(p + 0xE0))
        {
            sub_82281320(pParser, std::wstring(L"Reached end of file, looking for \"") + sTerminator + L"\"");
        }
        unsigned short c = sub_82281160(pParser);
        sResult.insert(sResult.end(), (wchar_t)c);
        if (sTerminator.size() < sResult.size())
        {
            sTail = sResult.substr(sResult.size() - sTerminator.size());
        }
        if (sTail.compare(0, sTail.size(), sTerminator.c_str(), sTerminator.size()) == 0)
        {
            break;
        }
    }
    return sResult.substr(0, sResult.size() - sTerminator.size());
}

// retail 822809F8 - PROVISIONAL name: consumes sExpected from the buffer character by character, reporting a parse error on end of
// file or on the first mismatching character.
void sub_822809F8(void* pParser, const std::wstring& sExpected)
{
    char* p = (char*)pParser;
    std::wstring sGot;
    const wchar_t* pExpected = sExpected.c_str();
    while (pExpected != sExpected.c_str() + sExpected.size())
    {
        if (*(unsigned int*)(p + 0xE4) <= *(unsigned int*)(p + 0xE0))
        {
            sub_82281320(pParser, std::wstring(L"Expected \"") + sExpected + L"\"");
        }
        unsigned short c = sub_82281160(pParser);
        sGot.insert(sGot.end(), (wchar_t)c);
        if (c == (unsigned short)*pExpected)
        {
            pExpected++;
        }
        else
        {
            sub_82281320(pParser, std::wstring(L"Expected \"") + sExpected + L"\", got \"" + sGot + L"\"");
        }
    }
}

// retail 822806E0 - PROVISIONAL name: skips whitespace and "<!-- ... -->" comments, leaving the read position on the next token.
// Un-reads whole UTF-8 characters (step back over 10xxxxxx continuation bytes).
void sub_822806E0(void* pParser)
{
    char* p = (char*)pParser;
    for (;;)
    {
        for (;;)
        {
            if (*(unsigned int*)(p + 0xE4) <= *(unsigned int*)(p + 0xE0))
            {
                return;
            }
            unsigned short c = sub_82281160(pParser);
            if (!(c == 0x20 || c == 9 || c == 10 || c == 0xD))
            {
                break;
            }
        }
        unsigned char b;
        do
        {
            (*(int*)(p + 0xE0))--;
            b = *(unsigned char*)(*(int*)(p + 0xE0) + *(int*)(p + 0xE8));
            (*(int*)(p + 0xE0))++;
            (*(int*)(p + 0xE0))--;
        } while ((b & 0xC0) == 0x80);
        std::wstring sHead = sub_82280940(pParser, 4);
        if (sHead.compare(0, sHead.size(), L"<!--", wcslen(L"<!--")) != 0)
        {
            for (unsigned int i = 0; i < 4; i++)
            {
                do
                {
                    (*(int*)(p + 0xE0))--;
                    b = *(unsigned char*)(*(int*)(p + 0xE0) + *(int*)(p + 0xE8));
                    (*(int*)(p + 0xE0))++;
                    (*(int*)(p + 0xE0))--;
                } while ((b & 0xC0) == 0x80);
            }
            return;
        }
        sub_82280DB8(pParser, std::wstring(L"-->", wcslen(L"-->")));
    }
}

// retail 8227FC60 - PROVISIONAL name: after an entry's "<info_" lookahead (same length as L"<info_x"), dispatches to the short/long info readers.
void sub_8227FC60(void* pParser)
{
    unsigned int nLen = (unsigned int)wcslen(L"<info_x");
    std::wstring sTag = sub_82280940(pParser, nLen);
    sub_822812C0(pParser, (unsigned int)wcslen(L"<info_x"));
    if (wcscmp(sTag.c_str(), L"<info_s") == 0)
    {
        sub_8227FD68(pParser);
    }
    else if (wcscmp(sTag.c_str(), L"<info_l") == 0)
    {
        sub_8227FE30(pParser);
    }
    else
    {
        sub_82281320(pParser, std::wstring(L"Expected entry or end of track list"));
    }
}

// retail 8227F118 - PROVISIONAL name: reads the <track_list> element: entries until "</", which must close track_list.
void sub_8227F118(void* pParser)
{
    char* p = (char*)pParser;
    char aTag[0x10];
    sub_8227FEF8(aTag, pParser, std::wstring(L"track_list"), 0);
    sub_82571BE0(aTag);
    for (;;)
    {
        sub_822806E0(pParser);
        std::wstring sHead = sub_82280940(pParser, 2);
        for (unsigned int i = 0; i < 2; i++)
        {
            unsigned char b;
            do
            {
                (*(int*)(p + 0xE0))--;
                b = *(unsigned char*)(*(int*)(p + 0xE8) + *(int*)(p + 0xE0));
                (*(int*)(p + 0xE0))++;
                (*(int*)(p + 0xE0))--;
            } while ((b & 0xC0) == 0x80);
        }
        if (wcscmp(sHead.c_str(), L"<e") == 0)
        {
            sub_8227F318(pParser);
        }
        else if (wcscmp(sHead.c_str(), L"</") == 0)
        {
            sub_82280570(pParser, std::wstring(L"track_list"));
            return;
        }
        else
        {
            sub_82281320(pParser, std::wstring(L"Expected entry or end of track list"));
        }
    }
}

