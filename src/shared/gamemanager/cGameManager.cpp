// z:\rtw\depts\prog\libraries\shared\gamemanager\cGameManager.cpp (part)
// The rest of cGameManager (retail size 0x2C0) is not decompiled yet.
#include "physics/vehiclepartnames.h" // header statics: this TU's initialiser run includes them
#include "character/characterconsts.h" // header statics: this TU's initialiser run includes them
#include "core/datadrive.h" // header statics: this TU's initialiser run includes them
#include "cGamePrototype.h"
#include "rws/classfactory.h"
#include "fundamental/cClass.h"
#include "gameobjectmanager/cProtoRegistrar.h"

class cGameManager
{
public:
    // retail 82388120 (13 callers, the static initialisers that register cGameManager's inheritance).
    // PROVISIONAL name. Builds the class descriptor on first use: class ID 9, size 0x2C0.
    static Fun_Runtime::cClass* RetClass();
    static cNonGameBase* SpawnFromPrototype(GOM::cObjectPrototype* pProto, void* pMem); // retail 82387490 (no .pdata)
};

Fun_Runtime::cClass* cGameManager::RetClass()
{
    static Fun_Runtime::cClass* s_pClass = new(eMem_System, __FILE__, 102) Fun_Runtime::cClass(9, "cGameManager", 0x2C0);
    return s_pClass;
}

// retail 82B1FB88: static initialiser caching the class descriptor in 83071074 (PROVISIONAL name).
Fun_Runtime::cClass* g_pClass_cGameManager = cGameManager::RetClass();

// retail 82B1FC18: static initialiser registering the class with the RWS class factory (object 83071079).
RWS_REGISTERCLASS_FN(cGameManager, cGamePrototype::MakePrototype, 0x2C0);

// retail 82B1FC68: static initialiser registering the class's spawn function with the GOM (object 8307107A).
GOM_REGISTER_SPAWNABLE(cGameManager);

class cNonGameBase
{
public:
    static Fun_Runtime::cClass* RetClass(); // retail 823982A8
};

// retail 82B1FBB0: cGameManager inherits cNonGameBase (registrar name PROVISIONAL; cInheritanceRegistrar inlined).
static Fun_Runtime::cInheritanceRegistrar s_Inherit_cGameManager_cNonGameBase(*cGameManager::RetClass(), *cNonGameBase::RetClass());
