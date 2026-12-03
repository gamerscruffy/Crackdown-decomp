// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cIORequest.cpp
// Retail 8254FDF8..82551BD8 (PARTIAL: the enumeration, free image, read and write requests; see
// SG_X_cIORequest.h for the rest). Any failed step marks the request finished and drops the save (cDeviceIO::SignalCorruptSave).
#include "savegame/xenon/SG_X_cIORequest.h"
#include "savegame/xenon/SG_X_cFile.h"
#include "savegame/xenon/SG_X_cDeviceIO.h"
#include "savegame/xenon/SG_X_cDevice.h"
#include "live/XL_cPlayer.h"
#include <string.h>

namespace SaveGame
{

// PROVISIONAL name: the save game library's debug print, compiled empty in this build (retail 82299000, the
// shared empty body; being variadic it is still called).
static void SaveGameSpew(const wchar_t* pFormat, ...)
{
}

cEnumerateDevicesRequest::~cEnumerateDevicesRequest()
{
    delete[] m_pBuffer;
}

void cEnumerateDevicesRequest::Update()
{
    switch (m_nState)
    {
    case 0:
        Start();
        break;
    case 1:
        Enumerate();
        break;
    case 2:
        Poll();
        break;
    }
}

void cEnumerateDevicesRequest::Start()
{
    m_Files.clear();
    m_cbBuffer = 0;
    SaveGameSpew(L"Enumerating devices");
    DWORD nResult = XContentCreateEnumerator(Live::cLocalPlayer::Instance().LocalConsoleID(), XCONTENTDEVICE_ANY,
                                             m_dwContentType, 0, 16, &m_cbBuffer, &m_hEnum);
    if (nResult == ERROR_SUCCESS)
    {
        delete[] m_pBuffer;
        m_pBuffer = static_cast<XCONTENT_DATA*>(
            Fun_Runtime::FunMalloc(m_cbBuffer, 0, eMem_System, false, Fun_Runtime::eMemCtorType_None, __FILE__, 172));
        m_nState = 1;
        return;
    }
    if (nResult != ERROR_NO_MORE_FILES)
    {
        m_nState = 3;
        cDeviceIO::SignalCorruptSave();
        return;
    }

    m_pDevice->m_bFlag24 = true;
    for (std::vector<cDeviceListener*, Fun_Runtime::cAllocator<cDeviceListener*, eMem_System> >::iterator it =
             m_pDevice->m_Listeners.begin();
         it != m_pDevice->m_Listeners.end(); ++it)
    {
        (*it)->OnDevicesEnumerated();
    }
    m_pDevice->m_Listeners.clear();
    m_nState = 3;
}

void cEnumerateDevicesRequest::Enumerate()
{
    m_bMore = true;
    for (unsigned int i = 0; i < m_cbBuffer / sizeof(XCONTENT_DATA); ++i)
    {
        m_pBuffer[i].szFileName[0] = 0;
    }
    memset(&m_Overlapped, 0, sizeof(m_Overlapped));

    DWORD nResult = XEnumerate(m_hEnum, m_pBuffer, m_cbBuffer, 0, &m_Overlapped);
    if (nResult != ERROR_SUCCESS)
    {
        if (nResult == ERROR_NO_MORE_FILES)
        {
            m_bMore = false;
            m_nState = 2;
            return;
        }
        if (nResult != ERROR_IO_PENDING)
        {
            m_nState = 3;
            cDeviceIO::SignalCorruptSave();
            return;
        }
    }
    m_nState = 2;
}

void cEnumerateDevicesRequest::Poll()
{
    typedef std::vector<cPtr<cFile>, Fun_Runtime::cAllocator<cPtr<cFile>, eMem_System> > cFileVector;

    DWORD nResult = XGetOverlappedResult(&m_Overlapped, 0, FALSE);
    switch (nResult)
    {
    case ERROR_IO_INCOMPLETE:
    case ERROR_IO_PENDING:
        return;
    case ERROR_SUCCESS:
        break;
    case ERROR_NO_MORE_FILES:
    case ERROR_FUNCTION_FAILED:
        m_bMore = false;
        break;
    default:
        m_nState = 3;
        cDeviceIO::SignalCorruptSave();
        return;
    }

    for (unsigned int i = 0; i < m_cbBuffer / sizeof(XCONTENT_DATA); ++i)
    {
        if (m_pBuffer[i].szFileName[0] == 0)
            break;
        m_Files.push_back(cPtr<cFile>(new(eMem_System, __FILE__, 232) cFile(m_pBuffer[i])));
    }

    if (m_bMore)
    {
        m_nState = 1;
        return;
    }

    CloseHandle(m_hEnum);

    // Drop the device's files that are gone.
    bool bDone;
    do
    {
        bDone = true;
        for (cFileVector::iterator it = m_pDevice->m_Files.begin(); it != m_pDevice->m_Files.end(); ++it)
        {
            cFileVector::iterator found = m_Files.begin();
            while (found != m_Files.end() && !(*found)->IsSameContent((*it)->m_ContentData))
                ++found;
            if (found == m_Files.end())
            {
                m_pDevice->m_Files.erase(it);
                bDone = false;
                break;
            }
        }
    } while (!bDone);

    // Add the new ones.
    for (cFileVector::iterator it = m_Files.begin(); it != m_Files.end(); ++it)
    {
        cFileVector::iterator found = m_pDevice->m_Files.begin();
        while (found != m_pDevice->m_Files.end() && !(*it)->IsSameContent((*found)->m_ContentData))
            ++found;
        if (found == m_pDevice->m_Files.end())
            m_pDevice->m_Files.push_back(*it);
    }

    m_pDevice->m_bFlag24 = true;
    for (std::vector<cDeviceListener*, Fun_Runtime::cAllocator<cDeviceListener*, eMem_System> >::iterator it =
             m_pDevice->m_Listeners.begin();
         it != m_pDevice->m_Listeners.end(); ++it)
    {
        if (*it)
            (*it)->OnDevicesEnumerated();
    }
    m_pDevice->m_Listeners.clear();
    m_nState = 3;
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
