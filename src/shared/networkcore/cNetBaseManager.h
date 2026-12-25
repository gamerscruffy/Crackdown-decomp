// z:\rtw\depts\prog\libraries\shared\networkcore\cNetBaseManager.h (only what cNonGameBase needs so far)
#ifndef CNETBASEMANAGER_H
#define CNETBASEMANAGER_H

#include "fundamental/cClass.h"
#include "fundamental/result.h"

class cNonGameBase;
class cStandInNetInfo;

class cNetBaseManager
{
public:
    // retail 82463B88. Builds the class descriptor on first use: class ID 1313, size 0x414.
    static Fun_Runtime::cClass* StaticCreateClass();
    const Fun_Runtime::cClass& RetClass() const; // retail 8245E8D8 (non-virtual here)
    bool IsA(const Fun_Runtime::cClass& testClass) const; // retail 8245E8E8 (non-virtual here)
    // retail 82464130 (string L"cNetBaseManager::RegisterNetBase - Failed To Get ID "). Gives the object's net info
    // (cNonGameBase+0xC4) and registers it under nUniqueID.
    Fun_Runtime::RetVal RegisterNetBase(cNonGameBase* pObject, int nUniqueID);
    // retail 82463FE0: files the info in the table; nUniqueID 0 asks for a free ID (hosts only when in a session)
    Fun_Runtime::RetVal RegisterNetBase(cStandInNetInfo* pInfo, int nUniqueID);
};

extern cNetBaseManager* g_pNetBaseManager; // retail 82D98EFC PROVISIONAL name

#endif // CNETBASEMANAGER_H
