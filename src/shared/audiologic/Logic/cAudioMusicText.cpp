// z:\rtw\depts\prog\libraries\shared\audiologic\logic\caudiomusictext.cpp (source_paths.txt) - XML track-list parser, retail 8227ECC8..82281320.
// The parser object is unmodelled: UTF-8 buffer at +0xE8, read position +0xE0, size +0xE4, file name wstring at +0xB8.
#include <string>
#include <wchar.h>

extern unsigned short sub_82281160(void* pParser);   // retail 82281160 (no row): reads one UTF-8 code point as a wchar
extern void sub_8227FD68(void* pParser); // retail 8227FD68 ("info_short" entry)
extern void sub_8227FE30(void* pParser); // retail 8227FE30 ("info_long" entry)
// retail 822812C0 (PROVISIONAL name): steps the parser's read position (+0xE0) back over nCount UTF-8 characters (skips continuation bytes 10xxxxxx) in the text buffer at +0xE8; used after the lookahead read to rewind over a matched token.
void sub_822812C0(void* pParser, unsigned int nCount)
{
    char* p = (char*)pParser;
    if (nCount == 0)
        return;
    do
    {
        unsigned char c;
        do
        {
            *(int*)(p + 0xE0) = *(int*)(p + 0xE0) - 1;
            c = *(unsigned char*)(*(int*)(p + 0xE8) + *(int*)(p + 0xE0));
            *(int*)(p + 0xE0) = *(int*)(p + 0xE0) + 1;
            *(int*)(p + 0xE0) = *(int*)(p + 0xE0) - 1;
        } while ((c & 0xC0) == 0x80);
        nCount--;
    } while (nCount != 0);
}
std::wstring sub_82280DB8(void* pParser, const std::wstring& sTerminator); // retail 82280DB8: reads up to and including the terminator
extern void sub_8227FEF8(void* pOut, void* pParser, const std::wstring& sTag, int nUnused); // retail 8227FEF8 (reads an opening tag, 1656 B)
extern void sub_82571BE0(void* pContainer);                                  // retail 82571BE0 (ContainerClear_82571BE0)
extern void sub_8227F318(void* pParser);                                     // retail 8227F318 ("entry" element)
extern void sub_82280570(void* pParser, const std::wstring& sTag);           // retail 82280570 (expects a closing tag)
extern void sub_82382308(void* pOut, const wchar_t* pFormat, const wchar_t* pName, int nLine, int nColumn, const wchar_t* pMessage); // cString::Format
extern int* sub_822828C8(int nCount, int nFlag);                               // retail 822828C8 (cAllocator_Allocate_822828C8; map head-node allocation)
extern void sub_822833E0(void* pOut, const std::wstring& sPath);              // retail 822833E0 (normalises a path string)
extern void sub_82186EC0(void* pOutNarrow, const std::wstring& sWide);         // retail 82186EC0 (wide -> narrow std::string)
extern void sub_827126C0(void* pData);                                        // retail 827126C0 (releases the loaded file data)
extern int* g_pListHead_82DE4FA0;                                             // retail 82DE4FA0 (registered resource list: +4 next, +0xC name, +0x18 size, vtbl+0x28 = get data)
extern void sub_8227ECC8(void* pParser, int nOwner, const std::wstring& sFileName);
extern void* sub_8227F810(void* pEntry);                                    // retail 8227F810 (default-constructs a 0xB4-byte track entry)
extern void sub_8227F8B0(void* pEntry);                                      // retail 8227F8B0 (destroys a track entry)
extern void sub_8227F938(void* pParser);                                     // retail 8227F938 ("cue" field)
extern void sub_8227FA08(void* pParser);                                     // retail 8227FA08 ("artist" field)
extern void sub_8227FAD0(void* pParser);                                     // retail 8227FAD0 ("album" field)
extern void sub_8227FB98(void* pParser);                                     // retail 8227FB98 ("track" field)
extern void sub_82281A60(void* pOutEntry, void* pParser);                    // retail 82281A60 (copies the parser's current entry)
extern void sub_822815C0(int* pOut, void* pParser, const std::wstring& sName); // retail 822815C0 (registers the entry under a name)
extern bool AudioPlatform_FindSoundByName_82258440(const char* pName, int* pnOutA, int* pnOutB);
extern unsigned char g_82BAA55F; // retail 82BAA55F (audio platform ready flag)
extern char* g_82D722F0;         // retail 82D722F0 (sound table base, 0x30-byte rows, first member = wchar_t* name)
extern int g_82D722F4;           // retail 82D722F4 (sound table row count)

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

// retail 8227F318 - PROVISIONAL name: reads one <entry> element into the parser's current-entry fields (0x00..0xB0: six wstrings at 0x1C
// stride, then three ints). Field elements (cue/artist/album/track/info_*) run until "</e", then the entry is looked up in the sound table.
void sub_8227F318(void* pParser)
{
    char* p = (char*)pParser;
    char aTag[0x10];
    sub_8227FEF8(aTag, pParser, std::wstring(L"entry"), 0);
    sub_82571BE0(aTag);

    char aDefault[0xB4];
    char* pDef = (char*)sub_8227F810(aDefault);
    for (int i = 0; i < 6; i++)
    {
        ((std::wstring*)(p + i * 0x1C))->assign(*(std::wstring*)(pDef + i * 0x1C), 0, std::wstring::npos);
    }
    *(int*)(p + 0xA8) = *(int*)(pDef + 0xA8);
    *(int*)(p + 0xAC) = *(int*)(pDef + 0xAC);
    *(int*)(p + 0xB0) = *(int*)(pDef + 0xB0);
    sub_8227F8B0(aDefault);

    for (;;)
    {
        sub_822806E0(pParser);
        std::wstring sHead = sub_82280940(pParser, 3);
        for (unsigned int i = 0; i < 3; i++)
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
        if (wcscmp(sHead.c_str(), L"<cu") == 0)
            sub_8227F938(pParser);
        else if (wcscmp(sHead.c_str(), L"<ar") == 0)
            sub_8227FA08(pParser);
        else if (wcscmp(sHead.c_str(), L"<al") == 0)
            sub_8227FAD0(pParser);
        else if (wcscmp(sHead.c_str(), L"<tr") == 0)
            sub_8227FB98(pParser);
        else if (wcscmp(sHead.c_str(), L"<in") == 0)
            sub_8227FC60(pParser);
        else if (wcscmp(sHead.c_str(), L"</e") == 0)
            break;
        else
            sub_82281320(pParser, std::wstring(L"Expected entry or end of track list"));
    }

    if (g_82BAA55F != 0)
    {
        int nA, nB;
        AudioPlatform_FindSoundByName_82258440("Music", &nA, &nB);
        int nRow = 0;
        if (g_82D722F4 > 0)
        {
            int nOffset = 0;
            do
            {
                std::wstring sRow(*(const wchar_t**)(g_82D722F0 + nOffset));
                const std::wstring& sName = *(std::wstring*)p;
                if (sRow.compare(0, sRow.size(), sName.c_str(), sName.size()) == 0)
                {
                    *(int*)(p + 0xA8) = nRow;
                    *(int*)(p + 0xAC) = 0;
                    *(int*)(p + 0xB0) = 0;
                    break;
                }
                nRow++;
                nOffset += 0x30;
            } while (nRow < g_82D722F4);
        }
        if (*(int*)(p + 0xA8) > -1)
        {
            std::wstring sEntryName(*(std::wstring*)p, 0, std::wstring::npos);
            char aCopy[0xB4];
            sub_82281A60(aCopy, pParser);
            sub_822815C0(&nB, *(void**)(p + 0xD0), sEntryName);
            sub_8227F8B0(aCopy);
        }
    }
    sub_82280570(pParser, std::wstring(L"entry"));
}

// retail 8227ECC8 - PROVISIONAL name: loads and parses the audio music text file sFileName (UTF-8 BOM, <?xml ...?> header, <track_list>).
void sub_8227ECC8(void* pParser, int nOwner, const std::wstring& sFileName)
{
    char* p = (char*)pParser;
    *(int*)(p + 0xD0) = nOwner;
    int nSize = 0;
    std::wstring sPath;
    sPath = sFileName;
    {
        char aNorm[0x1C];
        sub_822833E0(aNorm, sPath);
        sPath.assign(*(std::wstring*)aNorm, 0, std::wstring::npos);
    }
    char aNarrow[0x14];
    sub_82186EC0(aNarrow, sPath);
    const char* pNarrow = *(int*)(aNarrow + 0x10) < 0x10 ? aNarrow + 4 : *(const char**)(aNarrow + 4);
    void* pData = 0;
    if (pNarrow != 0 || *(int*)(aNarrow + 0x10) < 0x10)
    {
        for (int* pNode = g_pListHead_82DE4FA0; pNode != 0; pNode = (int*)pNode[1])
        {
            const char* pName = (const char*)pNode[3];
            const char* pSearch = pNarrow;
            if (pName != 0)
            {
                char cA, cB;
                do
                {
                    cA = *pName;
                    cB = *pSearch;
                    if (cA == '\0')
                        break;
                    pName++;
                    pSearch++;
                } while (cA == cB);
                if (cA == cB)
                {
                    nSize = pNode[6];
                    pData = (void*)(*(int (**)(int*))(*pNode + 0x28))(pNode);
                    goto found;
                }
            }
        }
    }
    pData = 0;
found:
    *(int*)(p + 0xE8) = (int)pData;
    *(int*)(p + 0xE0) = 0;
    *(int*)(p + 0xE4) = nSize;
    ((std::wstring*)(p + 0xB4))->assign(sFileName, 0, std::wstring::npos);

    static const unsigned char aBom[3] = { 0xEF, 0xBB, 0xBF };
    for (unsigned int i = 0; i < 3; i++)
    {
        if (*(unsigned int*)(p + 0xE4) <= *(unsigned int*)(p + 0xE0))
            sub_82281320(pParser, std::wstring(L"Not a UTF-8 file"));
        unsigned char b = *(unsigned char*)(*(int*)(p + 0xE8) + *(int*)(p + 0xE0));
        (*(int*)(p + 0xE0))++;
        if (b != aBom[i])
            sub_82281320(pParser, std::wstring(L"Expected UTF-8 header"));
    }
    sub_822806E0(pParser);
    sub_822809F8(pParser, std::wstring(L"<?xml"));
    sub_82280DB8(pParser, std::wstring(L"?>"));
    sub_8227F118(pParser);
    sub_827126C0(pData);
}

// retail 82281438 - PROVISIONAL name: constructs the music-text track map (head node at +4, count at +8) and fills it by parsing sFileName.
// The parser state lives in a 0x100-byte stack object whose current-entry fields are default-constructed first.
int sub_82281438(int pThis, const std::wstring& sFileName)
{
    int* pHead = sub_822828C8(pThis + 1, 1);
    if (pHead != 0)
        *pHead = 0;
    if (pHead + 1 != 0)
        pHead[1] = 0;
    if (pHead + 2 != 0)
        pHead[2] = 0;
    *((unsigned char*)pHead + 0xDD) = 0;
    *(unsigned char*)(pHead + 0x37) = 1;
    *(int**)(pThis + 4) = pHead;
    *((unsigned char*)pHead + 0xDD) = 1;
    int* pSentinel = *(int**)(pThis + 4);
    pSentinel[1] = (int)pSentinel;
    *(int*)*(int*)(pThis + 4) = *(int*)(pThis + 4);
    *(int*)(*(int*)(pThis + 4) + 8) = *(int*)(pThis + 4);
    *(int*)(pThis + 8) = 0;

    char aParser[0x100];
    sub_8227F810(aParser);
    sub_8227ECC8(aParser, pThis, sFileName);
    sub_8227F8B0(aParser);
    return pThis;
}

// retail 82280630 - PROVISIONAL name: reads up to and including the next '<' (82280DB8), then steps the read position back one UTF-8
// character so the '<' is read again by the caller. Used by the <cue>/<artist>/<album>/<track>/<info_short> element parsers.
std::wstring sub_82280630(void* pParser)
{
    char* p = reinterpret_cast<char*>(pParser);
    std::wstring sResult = sub_82280DB8(pParser, std::wstring(L"<", wcslen(L"<")));
    unsigned char nByte;
    do
    {
        *reinterpret_cast<int*>(p + 0xE0) -= 1;
        nByte = (*reinterpret_cast<unsigned char**>(p + 0xE8))[*reinterpret_cast<int*>(p + 0xE0)];
        *reinterpret_cast<int*>(p + 0xE0) += 1;
        *reinterpret_cast<int*>(p + 0xE0) -= 1;
    } while ((nByte & 0xC0) == 0x80);
    return sResult;
}

// retail 822833E0 - PROVISIONAL name: returns the file-name part of a path (text after the last '\\', else after the last '/').
// The intermediate Fun_Runtime::cString copy (82620FC0) is modelled as a plain wstring copy.
void sub_822833E0(void* pOut, const std::wstring& sPath)
{
    std::wstring* pResult = new (pOut) std::wstring();
    std::wstring::size_type nPos = sPath.rfind(L'\\', std::wstring::npos);
    if (nPos == std::wstring::npos)
    {
        nPos = sPath.rfind(L'/', std::wstring::npos);
        if (nPos == std::wstring::npos)
            return;
    }
    std::wstring sTail;
    sTail.assign(sPath, nPos + 1, sPath.size() - nPos - 1);
    pResult->assign(sTail, 0, std::wstring::npos);
}
