// ST_cFile.cpp - z:\rtw\depts\prog\libraries\shared\subtitle\ST_cFile.cpp
// Names are PROVISIONAL.
#include <xtl.h>
#include <string>
#include <new>
#include "fundamental/Memory.h"
#include "fundamental/cFile.h"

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
