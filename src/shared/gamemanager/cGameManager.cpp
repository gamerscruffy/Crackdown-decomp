// z:\rtw\depts\prog\libraries\shared\gamemanager\cGameManager.cpp (part)
// The rest of cGameManager (retail size 0x2C0) is not decompiled yet.
#include "fundamental/cClass.h"

class cGameManager
{
public:
    // retail 82388120 (13 callers, the static initialisers that register cGameManager's inheritance).
    // PROVISIONAL name. Builds the class descriptor on first use: class ID 9, size 0x2C0.
    static Fun_Runtime::cClass* RetClass();
};

Fun_Runtime::cClass* cGameManager::RetClass()
{
    static Fun_Runtime::cClass* s_pClass = new(eMem_System, __FILE__, 102) Fun_Runtime::cClass(9, "cGameManager", 0x2C0);
    return s_pClass;
}
