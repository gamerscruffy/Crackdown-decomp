// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cIORequest.h
// Asynchronous save game I/O requests, run as small state machines (m_nState: 0 = not started, then each
// request's own waiting/finished values). Base vtable 820C7CF0. Request class names are PROVISIONAL, taken from
// the debug strings their code prints; Update/UpdateMainThread/IsComplete are PROVISIONAL too.
// Not modelled yet: the open/close container (820C7D20, 820C7D44) and delete (820C7D68) requests, which need the
// Live player singleton (823C65A0) or the root index pool.
#ifndef SG_X_CIOREQUEST_H
#define SG_X_CIOREQUEST_H

#include <xtl.h>
#include <list>
#include <vector>
#include "fundamental/Memory.h"
#include "savegame/xenon/SG_X_cPtr.h"

namespace SaveGame
{

class cFile;
class cDevice;

class cIORequest
{
public:
    virtual ~cIORequest() {}           // retail 8254E9C0 (deleting)
    virtual void Update() {}           // slot 1: the request's work (retail base body is the shared empty 82299000)
    virtual void UpdateMainThread() {} // slot 2: work that must run on the main thread (only cFreeImageRequest)
    virtual bool IsComplete() const = 0;

    int m_nState; // +0x04
};

// "Enumerating devices": lists the save games on the devices and brings cDevice::m_Files in line with them
// (vtable 820C7D98, built by retail 8254ECD8). States: 0 = start, 1 = enumerate, 2 = wait, 3 = finished.
class cEnumerateDevicesRequest : public cIORequest
{
public:
    cEnumerateDevicesRequest(cDevice* pDevice, DWORD dwContentType)
        : m_pDevice(pDevice), m_dwContentType(dwContentType), m_pBuffer(0)
    {
        m_nState = 0;
    }
    virtual ~cEnumerateDevicesRequest();                          // inlined into its deleting form 8254FF08
    virtual void Update();                                        // retail 8254FFA8 (leaf)
    virtual bool IsComplete() const { return m_nState == 3; }     // retail 8254EA20 (leaf)

    void Start();     // retail 8254FFD0 PROVISIONAL name: creates the enumerator (needs the Live player)
    void Enumerate(); // retail 82550158 PROVISIONAL name
    void Poll();      // retail 82550268 PROVISIONAL name

    cDevice* m_pDevice;                // +0x08
    DWORD m_dwContentType;             // +0x0C
    std::vector<cPtr<cFile>, Fun_Runtime::cAllocator<cPtr<cFile>, eMem_System> >
        m_Files;                       // +0x10 the save games found so far
    HANDLE m_hEnum;                    // +0x20
    XCONTENT_DATA* m_pBuffer;          // +0x24
    DWORD m_cbBuffer;                  // +0x28
    bool m_bMore;                      // +0x2C PROVISIONAL name: the enumeration has not run out yet
    XOVERLAPPED m_Overlapped;          // +0x30
};

// The request queue (std::list inside cIORequestQueue) holds raw request pointers; queueing returns the new
// node, which cFile keeps.
typedef std::list<cIORequest*, Fun_Runtime::cAllocator<cIORequest*, eMem_System> > cIORequestList;

// "Freeing save game image": releases the file's image on the main thread (vtable 820C7D34).
class cFreeImageRequest : public cIORequest
{
public:
    virtual void UpdateMainThread();                              // retail 82550BE0
    virtual bool IsComplete() const { return m_nState == 1; }     // retail 8254EA50 (leaf, folded)

    cPtr<cFile> m_pFile; // +0x08
};

// Reads the file's content into a new buffer and hands it to the file (vtable 820C7D78).
class cReadFileRequest : public cIORequest
{
public:
    explicit cReadFileRequest(const cPtr<cFile>& pFile);
    virtual ~cReadFileRequest();                                  // retail 82551178 (deleting 82551110)
    virtual void Update();                                        // retail 825511F8 (leaf)
    virtual bool IsComplete() const { return m_nState == 2; }     // retail 8254EA38 (leaf, folded)

    void Start(); // retail 82551218 PROVISIONAL name
    void Poll();  // retail 82551400 PROVISIONAL name

    cPtr<cFile> m_pFile;        // +0x08
    HANDLE m_hFile;             // +0x10
    unsigned char* m_pBuffer;   // +0x14
    unsigned int m_nSize;       // +0x18
    DWORD m_nBytesRead;         // +0x1C
    OVERLAPPED m_Overlapped;    // +0x20
};

// Writes a copy of the file's data out (vtable 820C7D88).
class cWriteFileRequest : public cIORequest
{
public:
    cWriteFileRequest(const cPtr<cFile>& pFile, const void* pData, unsigned int nSize);
    virtual ~cWriteFileRequest();                                 // retail 82551618 (deleting 825515B0)
    virtual void Update();                                        // retail 82551698
    virtual bool IsComplete() const { return m_nState == 2; }     // retail 8254EA38 (leaf, folded)

    void Start(); // retail 82551778 PROVISIONAL name

    cPtr<cFile> m_pFile;        // +0x08
    HANDLE m_hFile;             // +0x10
    unsigned char* m_pData;     // +0x14
    unsigned int m_nSize;       // +0x18
    DWORD m_nBytesWritten;      // +0x1C
    OVERLAPPED m_Overlapped;    // +0x20
};

} // namespace SaveGame

#endif // SG_X_CIOREQUEST_H
