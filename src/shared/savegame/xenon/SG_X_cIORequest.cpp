// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cIORequest.cpp
// Retail 8254FDF8..82551BD8 (PARTIAL: the free image, read and write requests; see SG_X_cIORequest.h for the
// rest). Any failed step marks the request finished and drops the save (cDeviceIO::SignalCorruptSave).
#include "savegame/xenon/SG_X_cIORequest.h"
#include "savegame/xenon/SG_X_cFile.h"
#include "savegame/xenon/SG_X_cDeviceIO.h"
#include <string.h>

namespace SaveGame
{

// PROVISIONAL name: the save game library's debug print, compiled empty in this build (retail 82299000, the
// shared empty body; being variadic it is still called).
static void SaveGameSpew(const wchar_t* pFormat, ...)
{
}

void cFreeImageRequest::UpdateMainThread()
{
    if (m_nState == 0)
    {
        if (m_pFile->m_pImage)
        {
            SaveGameSpew(L"Freeing save game image");
            m_pFile->m_pImage->Release();
            m_pFile->m_pImage = 0;
        }
        m_nState = 1;
    }
}

cReadFileRequest::cReadFileRequest(const cPtr<cFile>& pFile)
{
    m_pFile = pFile;
    m_nState = 0;
}

cReadFileRequest::~cReadFileRequest()
{
    if (m_pBuffer)
    {
        delete[] m_pBuffer;
        m_pBuffer = 0;
    }
}

void cReadFileRequest::Update()
{
    if (m_nState == 0)
        Start();
    else if (m_nState == 1)
        Poll();
}

void cReadFileRequest::Start()
{
    m_hFile = CreateFile(m_pFile->GetPath().c_str(), GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                         FILE_FLAG_OVERLAPPED, 0);
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        GetLastError(); // ORIGINAL: the error code is fetched but not used in this build
        m_pFile->FreeData();
    }
    else
    {
        LARGE_INTEGER size;
        size.QuadPart = 0;
        if (!GetFileSizeEx(m_hFile, &size))
        {
            m_pFile->FreeData();
            m_nState = 2;
            cDeviceIO::SignalCorruptSave();
            return;
        }

        m_pBuffer = new(eMem_System, __FILE__, 1000) unsigned char[(unsigned int)size.QuadPart];
        m_nSize = (unsigned int)size.QuadPart;
        memset(&m_Overlapped, 0, sizeof(m_Overlapped));
        m_nBytesRead = 0;
        if (ReadFile(m_hFile, m_pBuffer, m_nSize, &m_nBytesRead, &m_Overlapped) ||
            GetLastError() == ERROR_IO_PENDING)
        {
            m_nState = 1;
            return;
        }
    }
    m_nState = 2;
    cDeviceIO::SignalCorruptSave();
}

void cReadFileRequest::Poll()
{
    if (!GetOverlappedResult(m_hFile, &m_Overlapped, &m_nBytesRead, FALSE))
    {
        DWORD dwError = GetLastError();
        if (dwError != ERROR_IO_INCOMPLETE && dwError != ERROR_IO_PENDING)
        {
            m_nState = 2;
            cDeviceIO::SignalCorruptSave();
        }
    }
    else if (!CloseHandle(m_hFile))
    {
        m_pFile->FreeData();
        m_nState = 2;
        cDeviceIO::SignalCorruptSave();
    }
    else if (m_nBytesRead == m_nSize)
    {
        m_pFile->m_pData = m_pBuffer;
        m_pFile->m_nDataSize = m_nSize;
        m_pFile->m_bDirty = false;
        m_pBuffer = 0;
        m_nState = 2;
    }
    else
    {
        m_pFile->FreeData();
        m_nState = 2;
        cDeviceIO::SignalCorruptSave();
    }
}

cWriteFileRequest::cWriteFileRequest(const cPtr<cFile>& pFile, const void* pData, unsigned int nSize)
{
    m_pFile = pFile;
    m_pData = new(eMem_System, __FILE__, 1079) unsigned char[nSize];
    m_nSize = nSize;
    memcpy(m_pData, pData, nSize);
    m_nState = 0;
}

cWriteFileRequest::~cWriteFileRequest()
{
    if (m_pData)
    {
        delete[] m_pData;
        m_pData = 0;
    }
}

void cWriteFileRequest::Update()
{
    if (m_nState == 0)
    {
        Start();
    }
    else if (m_nState == 1)
    {
        if (!GetOverlappedResult(m_hFile, &m_Overlapped, &m_nBytesWritten, FALSE))
        {
            DWORD dwError = GetLastError();
            if (dwError == ERROR_IO_INCOMPLETE || dwError == ERROR_IO_PENDING)
                return;
        }
        else if (CloseHandle(m_hFile) && m_nBytesWritten == m_nSize)
        {
            m_pFile->m_bDirty = false;
            m_nState = 2;
            return;
        }
        m_nState = 2;
        cDeviceIO::SignalCorruptSave();
    }
}

void cWriteFileRequest::Start()
{
    m_hFile = CreateFile(m_pFile->GetPath().c_str(), GENERIC_WRITE, FILE_SHARE_WRITE, 0, CREATE_ALWAYS,
                         FILE_FLAG_OVERLAPPED, 0);
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        m_nState = 2;
        cDeviceIO::SignalCorruptSave();
        return;
    }

    memset(&m_Overlapped, 0, sizeof(m_Overlapped));
    m_nBytesWritten = 0;
    if (WriteFile(m_hFile, m_pData, m_nSize, &m_nBytesWritten, &m_Overlapped) || GetLastError() == ERROR_IO_PENDING)
    {
        m_nState = 1;
    }
    else
    {
        m_nState = 2;
        cDeviceIO::SignalCorruptSave();
    }
}

} // namespace SaveGame
