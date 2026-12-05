// z:\rtw\depts\prog\libraries\shared\networkcore\cNetBaseManager.h (only what cNonGameBase needs so far)
#ifndef CNETBASEMANAGER_H
#define CNETBASEMANAGER_H

#include "fundamental/cClass.h"
#include "fundamental/result.h"

class cNonGameBase;

class cNetBaseManager
{
public:
    // retail 82463B88. Builds the class descriptor on first use: class ID 1313, size 0x414.
    static Fun_Runtime::cClass* StaticCreateClass();
    // retail 82464130 (string L"cNetBaseManager::RegisterNetBase - Failed To Get ID "). Gives the object its net info
    // (cNonGameBase+0xC4) and registers it under nUniqueID. Not written yet.
    Fun_Runtime::RetVal RegisterNetBase(cNonGameBase* pObject, int nUniqueID);
};

extern cNetBaseManager* g_pNetBaseManager; // retail 82D98EFC PROVISIONAL name

#endif // CNETBASEMANAGER_H
