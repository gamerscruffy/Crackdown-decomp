// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cFile.h
// A save game file on a storage device (0x168 bytes, vtable 820C7D54, constructor 8254F5B0). Its second base at
// +0x08 is an abstract interface (vtable 820C7CD8: four pure virtuals; cFile's table 820C7D58).
#ifndef SG_X_CFILE_H
#define SG_X_CFILE_H

#include <xtl.h>
#include <vector>
#include "savegame/xenon/SG_X_cPtr.h"
#include "savegame/xenon/SG_X_cIORequest.h"
#include "fundamental/cString.h"

namespace SaveGame
{

// PROVISIONAL name (class and methods): what users of a save file see of it.
class cFileInterface
{
public:
    virtual bool IsOpen() const = 0;
    virtual Fun_Runtime::cStringc GetPath() const = 0;
    virtual bool HasData() const = 0;
    virtual const void* GetData(unsigned int& nSize) const = 0;
};

class cFile : public cPtrTarget, public cFileInterface
{
public:
    cFile(XCONTENTDEVICEID deviceId, const Fun_Runtime::cString& displayName, const Fun_Runtime::cStringc& fileName);
    // Only built inline, from an enumerated save game (cEnumerateDevicesRequest::Poll).
    explicit cFile(const XCONTENT_DATA& contentData)
        : m_bFlag145(false)
    {
        memcpy(&m_ContentData, &contentData, sizeof(m_ContentData));
        m_pImage = 0;
        m_pData = 0;
        m_bOpen = false;
    }
    virtual ~cFile(); // retail 8254F500 (deleting)

    virtual bool IsOpen() const { return m_bOpen; } // retail 8254D8E8, folded with another getter
    virtual Fun_Runtime::cStringc GetPath() const;
    virtual bool HasData() const;
    virtual const void* GetData(unsigned int& nSize) const;

    // PROVISIONAL name; inlined: the same save game on the same device.
    bool IsSameContent(const XCONTENT_DATA& other) const
    {
        return m_ContentData.DeviceID == other.DeviceID && m_ContentData.dwContentType == other.dwContentType
            && memcmp(m_ContentData.szFileName, other.szFileName, XCONTENT_MAX_FILENAME_LENGTH) == 0;
    }

    void Read();  // retail 8254F910 PROVISIONAL name: queues a cReadFileRequest
    void Delete(); // retail 8254F740 PROVISIONAL name: closes the file, queues a cDeleteFileRequest and drops it from the device
    void Open();  // retail 8254FB48 PROVISIONAL name: queues a cOpenExistingContainerRequest
    void Close(); // retail 8254FC30 PROVISIONAL name: queues the free-image and close-container requests
    void Write(); // retail 8254FA18 PROVISIONAL name: queues a cWriteFileRequest when there are unsaved changes

    void FreeData() // PROVISIONAL name; inlined
    {
        if (m_pData)
        {
            delete[] m_pData;
            m_pData = 0;
        }
    }

    XCONTENT_DATA m_ContentData; // +0x0C
    D3DTexture* m_pImage;        // +0x140 the save game's image
    bool m_bOpen;                // +0x144 set by the open/close requests (PROVISIONAL name)
    bool m_bFlag145;             // +0x145 set by the I/O request 82550268
    unsigned int m_nRootIndex;   // +0x148 N of the "saveN" content root (PROVISIONAL name)
    unsigned char* m_pData;      // +0x14C
    unsigned int m_nDataSize;    // +0x150
    bool m_bDirty;               // +0x154 m_pData not yet written out (PROVISIONAL name)
    std::vector<cIORequestList::iterator, Fun_Runtime::cAllocator<cIORequestList::iterator, eMem_System> >
        m_PendingRequests;       // +0x158 PROVISIONAL name: the requests this file queued
};

} // namespace SaveGame

#endif // SG_X_CFILE_H
