// ST_cFile.cpp - z:\rtw\depts\prog\libraries\shared\subtitle\ST_cFile.cpp
// Names are PROVISIONAL.
#include <xtl.h>
#include <string>
#include <new>
#include "fundamental/Memory.h"
#include "fundamental/cFile.h"
#include "fundamental/cString.h"
#include <stdlib.h>

struct sSubtitleFile // PROVISIONAL name
{
    Fun_Runtime::cFile m_File; // +0x00
    char* m_pData;             // +0x0c
    unsigned int m_nSize;      // +0x10
    bool m_bLoaded;            // +0x14
};
extern sSubtitleFile g_SubtitleFile_82C63C00;

// retail 8256BD68 - reads the whole subtitle file into a buffer of at least 0x89800 bytes.
void SubtitleFile_Load_8256BD68(void* pUnused, const std::wstring& rPath) // PROVISIONAL name
{
    sSubtitleFile& rFile = g_SubtitleFile_82C63C00;
    if (rFile.m_File.Open(rPath.c_str(), GENERIC_READ, 0, (Fun_Runtime::eByteOrder)1))
    {
        unsigned int nBufferSize = 0x89800;
        LARGE_INTEGER liSize;
        liSize.QuadPart = 0;
        GetFileSizeEx(*(HANDLE*)((char*)&rFile + 4), &liSize);
        rFile.m_nSize = (unsigned int)liSize.QuadPart;
        if ((unsigned int)liSize.QuadPart > nBufferSize)
            nBufferSize = (unsigned int)liSize.QuadPart;
        rFile.m_File.Seek(0);
        DWORD nRead = 0;
        rFile.m_pData = (char*)operator new(nBufferSize, (eMemType)3,
            "z:\\rtw\\depts\\prog\\libraries\\shared\\subtitle\\ST_cFile.cpp", 0x4f);
        ReadFile(*(HANDLE*)((char*)&rFile + 4), rFile.m_pData, rFile.m_nSize, &nRead, 0);
        rFile.m_File.Close();
        rFile.m_bLoaded = true;
    }
}

extern void sub_8261F090(void* pStream, int nPos);   // retail 8261F090 (stream seek)
extern unsigned int sub_826211C0(void* pStream);     // retail 826211C0 (stream tell/position)
extern short sub_8261F1F0(void* pStream);            // retail 8261F1F0 (reads next wide char)
extern void sub_82382308(void* pOut, const wchar_t* pFormat, const wchar_t* pName, int nLine, int nColumn, const wchar_t* pMessage); // cString::Format

// retail 8256EE28: reports a subtitle parse error ("Parse error reading subtitle file ..."). Rescans the stream from the start
// counting newlines; the formatted string is discarded (parser: +0 filename cString*, +0x20 char stream, +0x24 stream, +0x28 length).
void sub_8256EE28(void* pThis, const Fun_Runtime::cString& sMessage)
{
    char* p = (char*)pThis;
    unsigned int nEnd = *(unsigned int*)(p + 0x28);
    sub_8261F090(p + 0x24, 0);
    int nLine = 1;
    int nColumn = 1;
    unsigned int i = 0;
    if (nEnd != 0)
    {
        do
        {
            if (sub_826211C0(p + 0x24) == *(unsigned int*)(p + 0x28))
                break;
            if (sub_8261F1F0(p + 0x20) == 10)
            {
                nLine++;
                nColumn = 1;
            }
            else
            {
                nColumn++;
            }
            i++;
        } while (i < nEnd);
    }
    const std::wstring* pFile = *(const std::wstring**)p;
    __declspec(align(8)) char aBuffer[0x20];
    sub_82382308(aBuffer, L"Parse error reading subtitle file \"%s\", line %d, column %d - %s", pFile->c_str(), nLine, nColumn, sMessage.c_str());
    ((std::wstring*)aBuffer)->~basic_string();
}

// retail 8256EC88: converts a token to a float; reports "Could not convert "<text>" to real" when trailing characters remain.
float SubtitleParser_ToReal_8256EC88(void* pThis, const std::wstring& rText) // PROVISIONAL name
{
    wchar_t* pEnd;
    float fValue = (float)wcstod(rText.c_str(), &pEnd);
    if (*pEnd != 0)
        sub_8256EE28(pThis, Fun_Runtime::cString((std::wstring(L"Could not convert \"") + rText + L"\" to real").c_str()));
    return fValue;
}

// retail 8256ED58: converts a token to an unsigned integer; reports "Could not convert "<text>" to unsigned integer".
unsigned int SubtitleParser_ToUInt_8256ED58(void* pThis, const std::wstring& rText) // PROVISIONAL name
{
    wchar_t* pEnd;
    unsigned int nValue = wcstoul(rText.c_str(), &pEnd, 0);
    if (*pEnd != 0)
        sub_8256EE28(pThis, Fun_Runtime::cString((std::wstring(L"Could not convert \"") + rText + L"\" to unsigned integer").c_str()));
    return nValue;
}
