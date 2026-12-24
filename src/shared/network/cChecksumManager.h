// z:\rtw\depts\prog\libraries\shared\network\cChecksumManager.h (module known from the string in retail 8231B0D0
// "cChecksumManager.cpp"; the class layout and every name here are PROVISIONAL, only what callers need)
#ifndef CCHECKSUMMANAGER_H
#define CCHECKSUMMANAGER_H

namespace Network
{

class cNetRoleObject;

class cChecksumManager
{
public:
    // PROVISIONAL name. Retail 8231B0D0: takes the manager's lock, allocates a 0x28-byte record that points back to
    // the object, stores it at object+0x40 and appends it to the manager's list.
    bool RegisterObject(cNetRoleObject* pObject);
    // PROVISIONAL name. Retail 8231B8E8: sums the registered objects' checksum doubles under the lock.
    void AccumulateChecksums();
    // PROVISIONAL name. Retail 8231B9D8: zeroes every registered object's checksum double and the manager's.
    void ResetChecksums();
    // PROVISIONAL name. Retail 8231BA58: debug-print of the manager state (empty printer 82299000 in retail).
    void DebugPrint(void* pPrinter, char* pLines);
};

extern cChecksumManager g_ChecksumManager;  // retail 82BAEB78 PROVISIONAL name
extern unsigned char g_bChecksumsEnabled;   // retail 82DE25C7 PROVISIONAL name

} // namespace Network

#endif // CCHECKSUMMANAGER_H
