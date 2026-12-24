// Z:\RTW\Depts\Prog\Libraries\Shared\SaveGame/Xenon/SG_X_cDevice.h
// Storage devices: cDevice (0x38 bytes, vtable 820C7DA8) holds the open save files; game code reaches it through
// cDeviceManager::RetDevice().
#ifndef SG_X_CDEVICE_H
#define SG_X_CDEVICE_H

#include "savegame/xenon/SG_X_cPtr.h"
#include "savegame/xenon/SG_X_cFile.h"
#include "fundamental/cString.h"
#include "fundamental/Memory.h"
#include <vector>

namespace SaveGame
{

// PROVISIONAL name (class and method): told (vslot 0) once device enumeration has finished.
class cDeviceListener
{
public:
    virtual void OnDevicesEnumerated() = 0;
};

class cDevice
{
public:
    cDevice()
    {
        m_bFlag24 = false;
    }
    virtual ~cDevice(); // retail 8254EBB8 (deleting 8254EB50)

    // PROVISIONAL name: starts a save-game enumeration, or tells pListener at once when nobody is signed in.
    void Enumerate(DWORD dwContentType, cDeviceListener* pListener); // retail 8254ECD8
    // PROVISIONAL name: adds a new "Crackdown.sav" file and, when someone is signed in, queues its creation.
    cPtr<cFile> CreateSave(XCONTENTDEVICEID deviceId, const Fun_Runtime::cString& displayName); // retail 8254EDC8

    std::vector<cPtr<cFile>, Fun_Runtime::cAllocator<cPtr<cFile>, eMem_System> > m_Files; // +0x04 PROVISIONAL name
    std::vector<cDeviceListener*, Fun_Runtime::cAllocator<cDeviceListener*, eMem_System> >
        m_Listeners;  // +0x14 PROVISIONAL name: filled by retail 8254ECD8, notified by the enumeration request
    bool m_bFlag24;   // +0x24 set when enumeration finished or failed (8254ECD8)
    std::vector<cIORequestList::iterator, Fun_Runtime::cAllocator<cIORequestList::iterator, eMem_System> >
        m_PendingRequests; // +0x28 PROVISIONAL name: as cFile::m_PendingRequests
};

// PROVISIONAL name: the 1-byte object built at line 218 of SG_X_cDevice.cpp; callers always fetch it before the device.
class cDeviceManager
{
public:
    static cDeviceManager* RetInstance(); // retail 8254EF58
    // Static: cFile::Delete calls it without fetching the manager.
    static cDevice* RetDevice();          // retail 8254EA68 PROVISIONAL name: creates the device on first use
    void DestroyDevice();                 // retail 8254EB00 PROVISIONAL name

    static cDevice* ms_pDevice; // retail 82DE3FB8
};

// PROVISIONAL name: walks cDevice::m_Files (re-reading it from cDeviceManager::RetDevice() each time) but stops only at
// files of one content type. Skip is out of line: retail 82553D10 (XCONTENTTYPE_SAVEDGAME) and 82554370
// (XCONTENTTYPE_MARKETPLACE).
template <DWORD dwContentType>
class cContentFileIterator
{
public:
    typedef std::vector<cPtr<cFile>, Fun_Runtime::cAllocator<cPtr<cFile>, eMem_System> >::iterator tFileIterator;

    explicit cContentFileIterator(tFileIterator it) : m_nUnknown00(0), m_it(it) { Skip(); }

    // PROVISIONAL name: moves on to the next file of this content type, or to the end.
    void Skip()
    {
        while (m_it != cDeviceManager::RetDevice()->m_Files.end())
        {
            if ((*m_it)->m_ContentData.dwContentType == dwContentType)
                return;
            ++m_it;
        }
    }

    cContentFileIterator& operator++()
    {
        ++m_it;
        Skip();
        return *this;
    }
    bool operator!=(const cContentFileIterator& other) const { return m_it != other.m_it; }
    cFile* operator->() const { return (*m_it).operator->(); }

    int m_nUnknown00; // +0x00 iterator-debug container pointer slot (retail reads the iterator at +0x4)
    tFileIterator m_it;
};

// PROVISIONAL name: the save file currently in use (singleton built at line 239 of SG_X_cDevice.cpp, 0x28 bytes).
// Releasing m_pFile drops the save after a corrupt read.
class cCurrentSave
{
public:
    cCurrentSave()
    {
        m_bFlag08 = false;
    }

    static cCurrentSave* RetInstance(); // retail 8254EFC8 PROVISIONAL name

    cPtr<cFile> m_pFile;          // +0x00
    bool m_bFlag08;               // +0x08
    Fun_Runtime::cString m_sName; // +0x0C
};

} // namespace SaveGame

#endif // SG_X_CDEVICE_H
