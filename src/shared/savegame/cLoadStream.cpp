// z:\rtw\depts\prog\libraries\shared\savegame\cLoadStream.cpp
// Retail 8254C760..8254D048
#include "savegame/cLoadStream.h"
#include "savegame/xenon/SG_X_cDeviceIO.h"
#include "fundamental/cFile.h"
#include "fundamental/Memory.h"
#include <string.h>

// retail 82186658 PROVISIONAL name: wide to narrow copy.
extern Fun_Runtime::cStringc ToNarrowString(const Fun_Runtime::cString& string);

namespace SaveGame
{

// Largest save image the loader accepts.
static const unsigned int kMaxSaveSize = 0x19000;
static const unsigned int kChunkMagic = 0x4352414B; // 'CRAK'
static const unsigned int kChunkHeaderVersion = 4;  // PROVISIONAL name: second word of every chunk header
static const unsigned int kLastChunk = 23;          // chunk IDs run 1..23

cLoadStream::cLoadStream(const Fun_Runtime::cString& filename)
    : m_bLoaded(false), m_nBufferSize(0), m_pBuffer(0), m_nCurrentSize(0)
{
    Fun_Runtime::cFile file;
    if (file.Open(filename.c_str(), GENERIC_READ, 0, Fun_Runtime::eByteOrder_Native))
    {
        unsigned __int64 nSize = file.GetSize();
        if (nSize <= kMaxSaveSize)
        {
            m_nBufferSize = (unsigned int)nSize;
            m_pBuffer = (unsigned char*)Fun_Runtime::FunMalloc(m_nBufferSize, 0, eMem_Default, false,
                                                               Fun_Runtime::eMemCtorType_None, __FILE__, 43);
            DWORD nRead = 0;
            ReadFile(file.m_Handle, m_pBuffer, m_nBufferSize, &nRead, 0);
            if (nRead == m_nBufferSize)
                m_bLoaded = true;
        }
        file.Close();
    }
}

cLoadStream::cLoadStream(const void* pData, unsigned int nSize)
    : m_bLoaded(false), m_nBufferSize(nSize), m_pBuffer(0), m_nCurrentSize(0)
{
    m_pBuffer = (unsigned char*)Fun_Runtime::AllocateNormal(nSize, 0x10, eMem_Default);
    memcpy(m_pBuffer, pData, nSize);
    m_bLoaded = true;
}

cLoadStream::~cLoadStream()
{
    if (m_pBuffer)
    {
        Fun_Runtime::FunFree(m_pBuffer, Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
        m_pBuffer = 0;
    }
}

int cLoadStream::StartChunk(unsigned int* pSize)
{
    if (!m_bLoaded)
        return 0;
    m_nNextChunk = m_nBufferSize;
    unsigned int nWord;
    if (Read(&nWord, sizeof(nWord)) && nWord == kChunkMagic && Read(&nWord, sizeof(nWord)) && nWord == kChunkHeaderVersion)
    {
        unsigned int nChunk;
        if (Read(&nChunk, sizeof(nChunk)) && nChunk >= 1 && nChunk <= kLastChunk)
        {
            unsigned int nChecksum;
            unsigned int nSize;
            if (Read(&nChecksum, sizeof(nChecksum)) && Read(&nSize, sizeof(nSize)) &&
                m_nCurrentSize + nSize <= m_nBufferSize)
            {
                m_nNextChunk = m_nCurrentSize + nSize;
                unsigned int nSum = 0;
                for (unsigned int i = 0; i < nSize; i++)
                    nSum ^= m_pBuffer[m_nCurrentSize + i];
                if (nSum == nChecksum)
                {
                    if (pSize)
                        *pSize = nSize;
                    return nChunk;
                }
            }
        }
    }
    m_bLoaded = false;
    return 0;
}

void cLoadStream::EndChunk()
{
    if (m_nCurrentSize != m_nNextChunk)
        cDeviceIO::SignalCorruptSave();
    m_nCurrentSize = m_nNextChunk;
}

const bool cLoadStream::Read(void* pData, unsigned int nSize)
{
    if (!m_bLoaded)
        return false;
    unsigned int nEnd = m_nCurrentSize + nSize;
    if (nEnd > m_nNextChunk || nEnd > m_nBufferSize)
    {
        cDeviceIO::SignalCorruptSave();
        m_bLoaded = false;
        return false;
    }
    memcpy(pData, m_pBuffer + m_nCurrentSize, nSize);
    m_nCurrentSize += nSize;
    return true;
}

const bool cLoadStream::ReadInt8(signed char& value, const signed char min, const signed char max)
{
    signed char nRead;
    if (Read(&nRead, sizeof(nRead)) && nRead >= min && nRead <= max)
    {
        value = nRead;
        return true;
    }
    return false;
}

const bool cLoadStream::ReadString(Fun_Runtime::cString& string, const unsigned int nMaxLength)
{
    string.clear();
    unsigned short nLength = 0;
    if (!Read(&nLength, sizeof(nLength)))
        return false;
    if (nMaxLength && nLength > nMaxLength)
    {
        m_bLoaded = false;
        return false;
    }
    for (unsigned short i = 0; i < nLength; i++)
    {
        wchar_t c;
        if (!Read(&c, sizeof(c)))
            return false;
        string.push_back(c);
    }
    return true;
}

float cLoadStream::ReadAndRetReal()
{
    float value;
    if (!Read(&value, sizeof(value)))
        cDeviceIO::SignalCorruptSave();
    return value;
}

// retail 8254CEE0
const char* cLoadStream::ReadAndRetString()
{
    Fun_Runtime::cString sValue;
    const bool bRead = ReadString(sValue, 0);
    if (!bRead)
        cDeviceIO::SignalCorruptSave();
    if (bRead)
    {
        m_sTempNarrowString = ToNarrowString(sValue);
        return m_sTempNarrowString.c_str();
    }
    return 0;
}

bool cLoadStream::ReadAndRetBool()
{
    bool value = false;
    if (!Read(&value, sizeof(value)))
        cDeviceIO::SignalCorruptSave();
    return value;
}

// retail 8254D0B0
const cScriptTypeRegistration* cLoadStream::RetScriptTypeRegistration() const
{
    return &ms_ScriptTypeRegistration;
}

} // namespace SaveGame
