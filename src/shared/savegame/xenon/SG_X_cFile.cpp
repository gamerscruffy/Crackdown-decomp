// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cFile.cpp
// Retail 8254F500..8254FDF8.
#include "savegame/xenon/SG_X_cFile.h"
#include "savegame/xenon/SG_X_cDeviceIO.h"
#include "savegame/xenon/SG_X_cDevice.h"
#include <algorithm>
#include "live/XL_cPlayer.h"
#include <string.h>

namespace SaveGame
{

cFile::~cFile()
{
    FreeData();
}

cFile::cFile(XCONTENTDEVICEID deviceId, const Fun_Runtime::cString& displayName,
             const Fun_Runtime::cStringc& fileName)
    : m_bFlag145(false)
{
    m_ContentData.DeviceID = deviceId;
    m_ContentData.dwContentType = XCONTENTTYPE_SAVEDGAME;

    unsigned int nNameLength = displayName.length();
    if (nNameLength > XCONTENT_MAX_DISPLAYNAME_LENGTH)
        nNameLength = XCONTENT_MAX_DISPLAYNAME_LENGTH;
    memcpy(m_ContentData.szDisplayName, displayName.c_str(), nNameLength * sizeof(WCHAR));

    unsigned int nFileNameLength = fileName.length();
    if (nFileNameLength > XCONTENT_MAX_FILENAME_LENGTH)
        nFileNameLength = XCONTENT_MAX_FILENAME_LENGTH;
    memcpy(m_ContentData.szFileName, fileName.c_str(), nFileNameLength);

    if (nNameLength < XCONTENT_MAX_DISPLAYNAME_LENGTH)
        m_ContentData.szDisplayName[nNameLength] = 0;
    if (nFileNameLength < XCONTENT_MAX_FILENAME_LENGTH)
        m_ContentData.szFileName[nFileNameLength] = 0;

    m_pImage = 0;
    m_pData = 0;
    m_bOpen = false;
}

Fun_Runtime::cStringc cFile::GetPath() const
{
    if (m_ContentData.dwContentType == XCONTENTTYPE_SAVEDGAME)
        return Fun_Runtime::cStringc::Format("%s%d:\\%s", "save", m_nRootIndex, m_ContentData.szFileName);
    else if (m_ContentData.dwContentType == XCONTENTTYPE_MARKETPLACE)
        return Fun_Runtime::cStringc::Format("%s%d:\\", "save", m_nRootIndex);
    return Fun_Runtime::cStringc("");
}

void cFile::Delete()
{
    Close();
    cDeleteFileRequest* pRequest = new(eMem_System, __FILE__, 124) cDeleteFileRequest(cPtr<cFile>(this));
    m_PendingRequests.push_back(cIORequestQueue::RetInstance()->Add(pRequest));

    std::vector<cPtr<cFile>, Fun_Runtime::cAllocator<cPtr<cFile>, eMem_System> >::iterator it =
        std::find(cDeviceManager::RetDevice()->m_Files.begin(), cDeviceManager::RetDevice()->m_Files.end(), cPtr<cFile>(this));
    if (it != cDeviceManager::RetDevice()->m_Files.end())
        cDeviceManager::RetDevice()->m_Files.erase(it);
}

void cFile::Read()
{
    FreeData();
    cReadFileRequest* pRequest = new(eMem_System, __FILE__, 135) cReadFileRequest(cPtr<cFile>(this));
    m_PendingRequests.push_back(cIORequestQueue::RetInstance()->Add(pRequest));
}

void cFile::Write()
{
    if (m_bDirty)
    {
        cWriteFileRequest* pRequest =
            new(eMem_System, __FILE__, 143) cWriteFileRequest(cPtr<cFile>(this), m_pData, m_nDataSize);
        m_PendingRequests.push_back(cIORequestQueue::RetInstance()->Add(pRequest));
    }
}

// Nobody signed in: there is no content to map, so the file only counts as open.
void cFile::Open()
{
    if (!Live::cLocalPlayer::Instance().SignIn())
    {
        m_bOpen = true;
        return;
    }
    cOpenExistingContainerRequest* pRequest =
        new(eMem_System, __FILE__, 197) cOpenExistingContainerRequest(cPtr<cFile>(this));
    m_PendingRequests.push_back(cIORequestQueue::RetInstance()->Add(pRequest));
}

void cFile::Close()
{
    if (!Live::cLocalPlayer::Instance().SignIn())
    {
        m_bOpen = false;
        return;
    }
    cFreeImageRequest* pFreeImage = new(eMem_System, __FILE__, 208) cFreeImageRequest(cPtr<cFile>(this));
    m_PendingRequests.push_back(cIORequestQueue::RetInstance()->Add(pFreeImage));
    cCloseContainerRequest* pClose = new(eMem_System, __FILE__, 209) cCloseContainerRequest(cPtr<cFile>(this));
    m_PendingRequests.push_back(cIORequestQueue::RetInstance()->Add(pClose));
}

bool cFile::HasData() const
{
    return m_pData != 0;
}

const void* cFile::GetData(unsigned int& nSize) const
{
    nSize = m_nDataSize;
    return m_pData;
}

} // namespace SaveGame
