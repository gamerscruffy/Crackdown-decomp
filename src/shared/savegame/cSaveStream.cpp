// z:\rtw\depts\prog\libraries\shared\savegame\cSaveStream.cpp
// Retail 8254D288..8254D898 (PARTIAL: the script functor factory 8254D0C0 is not written yet).
#include "savegame/cSaveStream.h"
#include "fundamental/cFile.h"
#include "fundamental/Memory.h"
#include <string.h>

namespace SaveGame
{

// Largest save image the writer accepts (same limit as cLoadStream's).
static const unsigned int kMaxSaveSize = 0x19000;
static const unsigned int kChunkMagic = 0x4352414B; // 'CRAK'
static const unsigned int kChunkHeaderVersion = 4;  // PROVISIONAL name: second word of every chunk header

// Builds the image in memory only (Burn's version also takes a size hint and a save type).
cSaveStream::cSaveStream()
    : m_bFile(false), m_pBuffer(0), m_nBufferSize(0), m_nTotalSize(0), m_bValid(true)
{
}

cSaveStream::~cSaveStream()
{
    if (m_bFile && m_bValid)
    {
        Fun_Runtime::cFile file;
        bool bOpened;
        if (Fun_Runtime::cFile::DoesFileExist(m_sFilename.c_str()))
            bOpened = file.Open(m_sFilename.c_str(), GENERIC_WRITE, 0, Fun_Runtime::eByteOrder_Native);
        else
            bOpened = file.OpenForWrite(m_sFilename.c_str(), GENERIC_WRITE);
        if (!bOpened)
            m_bValid = false;
        if (!file.Write(m_pBuffer, m_nTotalSize))
            m_bValid = false;
    }
    if (m_pBuffer)
    {
        Fun_Runtime::FunFree(m_pBuffer, Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
        m_pBuffer = 0;
    }
}

void cSaveStream::StartChunk(unsigned int nChunk)
{
    if (m_bValid)
    {
        unsigned int nWord = kChunkMagic;
        Write_Direct(&nWord, sizeof(nWord));
        nWord = kChunkHeaderVersion;
        Write_Direct(&nWord, sizeof(nWord));
        nWord = nChunk;
        Write_Direct(&nWord, sizeof(nWord));
        nWord = 0; // checksum, filled in by the chunk's end
        Write_Direct(&nWord, sizeof(nWord));
        nWord = 0; // size, filled in by the chunk's end
        Write_Direct(&nWord, sizeof(nWord));
        m_nChunkSize = 0;
    }
}

// retail 8254D558 PROVISIONAL name: fills in the header's checksum (XOR of the chunk's bytes) and size.
void cSaveStream::EndChunk()
{
    unsigned int nChecksum = 0;
    unsigned char* pBody = m_pBuffer + m_nTotalSize - m_nChunkSize;
    for (unsigned int i = 0; i < m_nChunkSize; ++i)
        nChecksum ^= pBody[i];
    *reinterpret_cast<unsigned int*>(pBody - 8) = nChecksum;
    unsigned char* pSize = m_pBuffer + m_nTotalSize - m_nChunkSize - 4;
    const unsigned char* pSrc = reinterpret_cast<const unsigned char*>(&m_nChunkSize);
    pSize[0] = pSrc[0];
    pSize[1] = pSrc[1];
    pSize[2] = pSrc[2];
    pSize[3] = pSrc[3];
}

void cSaveStream::Write(const void* pData, unsigned int nSize)
{
    if (m_bValid)
    {
        Write_Direct(pData, nSize);
        m_nChunkSize += nSize;
    }
}

void cSaveStream::Write_Direct(const void* pData, unsigned int nSize)
{
    unsigned int nNewSize = m_nTotalSize + nSize;
    if (nNewSize > kMaxSaveSize)
    {
        m_bValid = false;
        return;
    }
    if (!m_pBuffer || nNewSize > m_nBufferSize)
    {
        unsigned int nNewBufferSize = m_nBufferSize * 2;
        if (nNewSize > nNewBufferSize)
            nNewBufferSize = nNewSize;
        unsigned char* pNewBuffer = (unsigned char*)Fun_Runtime::FunMalloc(nNewBufferSize, 0, eMem_Default, false,
                                                                          Fun_Runtime::eMemCtorType_None, __FILE__, 117);
        memcpy(pNewBuffer, m_pBuffer, m_nBufferSize);
        if (m_pBuffer)
        {
            Fun_Runtime::FunFree(m_pBuffer, Fun_Runtime::eMemCtorType_None, __FILE__, __LINE__);
            m_pBuffer = 0;
        }
        m_pBuffer = pNewBuffer;
        m_nBufferSize = nNewBufferSize;
    }
    memcpy(m_pBuffer + m_nTotalSize, pData, nSize);
    m_nTotalSize += nSize;
}

// retail 8254D738 (WriteInt8 and WriteUInt8 have the same body and fold here).
void cSaveStream::WriteBool(const bool value)
{
    Write(&value, sizeof(value));
}

void cSaveStream::WriteReal(float value)
{
    Write(&value, sizeof(value));
}

void cSaveStream::WriteString(const Fun_Runtime::cString& string)
{
    WriteUInt16((unsigned short)string.size());
    for (unsigned int i = 0; i < string.size(); i++)
        WriteUInt16(string[i]);
}

void cSaveStream::WriteStringFromScript(const char* pString)
{
    WriteString(Fun_Runtime::cString(pString));
}

} // namespace SaveGame
