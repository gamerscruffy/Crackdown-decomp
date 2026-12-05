// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cIORequest.h
// Asynchronous save game I/O requests, run as small state machines (m_nState: 0 = not started, then each
// request's own waiting/finished values). Base vtable 820C7CF0. Request class names are PROVISIONAL, taken from
// the debug strings their code prints; Update/UpdateMainThread/IsComplete are PROVISIONAL too.
#ifndef SG_X_CIOREQUEST_H
#define SG_X_CIOREQUEST_H

#include <xtl.h>
#include <list>
#include <set>
#include <vector>
#include "fundamental/Memory.h"
#include "fundamental/cString.h"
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
    // Inlined into cFile::Close. Nothing to do (state 1) when the file has no image.
    explicit cFreeImageRequest(const cPtr<cFile>& pFile);
    // Implicit destructor: retail 82550F50 (deleting), folded with the delete request's.
    virtual void UpdateMainThread();                              // retail 82550BE0
    virtual bool IsComplete() const { return m_nState == 1; }     // retail 8254EA50 (leaf, folded)

    cPtr<cFile> m_pFile; // +0x08
};

// PROVISIONAL name: hands out the numbers of the "save<N>" content roots (singleton built at line 57 of
// SG_X_cIORequest.cpp, 0x10 bytes). Freed numbers are reused highest first; m_nNext shrinks back past them.
class cRootIndexPool
{
public:
    cRootIndexPool() : m_nNext(0) {}

    static cRootIndexPool* RetInstance(); // retail 8254FDF8 PROVISIONAL name

    // PROVISIONAL name; inlined into cOpenContainerRequest::Start.
    unsigned int Acquire()
    {
        if (m_Free.empty())
            return m_nNext++;
        std::set<unsigned int, std::less<unsigned int>, Fun_Runtime::cAllocator<unsigned int, eMem_System> >::iterator
            it = --m_Free.end();
        unsigned int nIndex = *it;
        m_Free.erase(it);
        return nIndex;
    }

    // PROVISIONAL name; inlined into cCloseContainerRequest::Poll.
    void Release(unsigned int nIndex)
    {
        m_Free.insert(nIndex);
        while (!m_Free.empty())
        {
            std::set<unsigned int, std::less<unsigned int>, Fun_Runtime::cAllocator<unsigned int, eMem_System> >::iterator
                it = --m_Free.end();
            if (*it + 1 != m_nNext)
                break;
            --m_nNext;
            m_Free.erase(it);
        }
    }

    unsigned int m_nNext; // +0x00 PROVISIONAL name: one past the highest number handed out
    std::set<unsigned int, std::less<unsigned int>, Fun_Runtime::cAllocator<unsigned int, eMem_System> >
        m_Free; // +0x04 PROVISIONAL name: released numbers below m_nNext
};

// "Opening container": maps the file's content to a "save<N>" root (vtable 820C7D20). The subclasses only pick
// the XContentCreateEx flags. States: 0 = start, 1 = wait, 2 = finished.
class cOpenContainerRequest : public cIORequest
{
public:
    explicit cOpenContainerRequest(const cPtr<cFile>& pFile);     // retail 82550788
    // Implicit destructor: retail 825507F0 (deleting 82550858, shared by the subclasses).
    virtual void Update();                                        // retail 825508D0
    virtual bool IsComplete() const { return m_nState == 2; }     // retail 8254EA38 (leaf, folded)
    virtual DWORD GetCreateFlags() const = 0;                     // slot 4, PROVISIONAL name

    void Start(); // retail 825508F0 PROVISIONAL name
    void Poll();  // retail 82550AF0 PROVISIONAL name

    cPtr<cFile> m_pFile;               // +0x08
    Fun_Runtime::cStringc m_RootName;  // +0x10
    XOVERLAPPED m_Overlapped;          // +0x2C
};

// PROVISIONAL name: opens an existing save to read it (vtable 820C7DC0, built by cFile::Open).
class cOpenExistingContainerRequest : public cOpenContainerRequest
{
public:
    explicit cOpenExistingContainerRequest(const cPtr<cFile>& pFile) : cOpenContainerRequest(pFile) {}
    virtual DWORD GetCreateFlags() const { return XCONTENTFLAG_OPENEXISTING | XCONTENTFLAG_NOPROFILE_TRANSFER; } // retail 825508C8
};

// PROVISIONAL name: creates a new save, replacing any old one (vtable 820C7DAC, built by cDevice::CreateSave).
class cCreateContainerRequest : public cOpenContainerRequest
{
public:
    explicit cCreateContainerRequest(const cPtr<cFile>& pFile) : cOpenContainerRequest(pFile) {}
    virtual DWORD GetCreateFlags() const { return XCONTENTFLAG_CREATEALWAYS | XCONTENTFLAG_NOPROFILE_TRANSFER; } // retail 825508C0
};

// "Closing container": unmaps the file's root and frees its number (vtable 820C7D44, built by cFile::Close).
// States: 0 = start, 1 = wait, 2 = finished.
class cCloseContainerRequest : public cIORequest
{
public:
    explicit cCloseContainerRequest(const cPtr<cFile>& pFile);
    // Implicit destructor: retail 82550C50 (deleting).
    virtual void Update();                                        // retail 82550CE0
    virtual bool IsComplete() const { return m_nState == 2; }     // retail 8254EA38 (leaf, folded)

    void Start(); // retail 82550D00 PROVISIONAL name
    void Poll();  // retail 82550E38 PROVISIONAL name

    Fun_Runtime::cStringc m_RootName;  // +0x08
    cPtr<cFile> m_pFile;               // +0x24
    XOVERLAPPED m_Overlapped;          // +0x2C
};

// "Deleting save game file": deletes the file's content (vtable 820C7D68, built by cFile::Delete).
// States: 0 = start, 1 = wait, 2 = finished.
class cDeleteFileRequest : public cIORequest
{
public:
    explicit cDeleteFileRequest(const cPtr<cFile>& pFile);
    // Implicit destructor: retail 82550F50 (deleting), folded with cFreeImageRequest's.
    virtual void Update();                                        // retail 82550FD0
    virtual bool IsComplete() const { return m_nState == 2; }     // retail 8254EA38 (leaf, folded)

    cPtr<cFile> m_pFile;       // +0x08
    XOVERLAPPED m_Overlapped;  // +0x10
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
