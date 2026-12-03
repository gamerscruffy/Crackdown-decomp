// z:\rtw\depts\prog\libraries\shared\savegame\Xenon\SG_X_cFile.cpp
// Retail 8254F500..8254FC30 (PARTIAL: 8254F740 and the open/close methods 8254FB48/8254FC30 need the
// delete/open/close requests).
#include "savegame/xenon/SG_X_cFile.h"
#include "savegame/xenon/SG_X_cDeviceIO.h"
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
